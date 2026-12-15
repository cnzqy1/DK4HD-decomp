#include "KanjiManager.h"
#include <string.h>

// GLOBAL: DK4HD 0x140684470
extern SKanjiGroup g_KanjiTable[50];

// FUNCTION: DK4HD 0x14004d130
CKanjiManager::CKanjiManager() {
}

// FUNCTION: DK4HD 0x14004d190
int CKanjiManager::GetKanjiString(EKanjiIndex eIdx, char* pszOut, int nStart, int nMax) {
    int nExtraCount = GetExtraCount(eIdx);
    int nCopiedExtra = 0;
    int nCopiedRange = 0;
    if (nStart < nExtraCount) {
        nCopiedExtra = GetExtraString(eIdx, pszOut, nStart, nMax);
    }
    if (nMax == -1 || nCopiedExtra < nMax) {
        nCopiedRange = GetRangeString(
            eIdx,
            pszOut ? (pszOut + nCopiedExtra * 2) : NULL,
            nStart - nExtraCount,
            (nMax != -1) ? (nMax - nCopiedExtra) : -1);
    }
    return nCopiedExtra + nCopiedRange;
}

// FUNCTION: DK4HD 0x14004d310
WORD CKanjiManager::GetKanjiCode(EKanjiIndex eIdx, int nPos) {
    if (nPos != -1) {
        char szBuf[3];
        int nRet = GetKanjiString(eIdx, szBuf, nPos, 1);
        return (WORD)((WORD)szBuf[0] * 0x100 + (BYTE)szBuf[1]);
    }
    return 0xffff;
}

// FUNCTION: DK4HD 0x14004d3e0
EKanjiIndex CKanjiManager::GetIndex(int nRow, int nCol) {
    if (nRow >= 0 && nRow < 10 && nCol >= 0 && nCol < 5) {
        return (EKanjiIndex)(nRow * 5 + nCol);
    }
    return (EKanjiIndex)-1;
}

// FUNCTION: DK4HD 0x14004d430
EKanjiIndex CKanjiManager::FindIndex(const char* pszLabel) {
    if (pszLabel) {
        int nMax = GetGroupCount();
        for (EKanjiIndex eKnjIndex = (EKanjiIndex)0; eKnjIndex < nMax; ++eKnjIndex) {
            if (lstrcmpA(GetLabel(eKnjIndex), pszLabel) == 0) {
                return eKnjIndex;
            }
        }
    }
    return (EKanjiIndex)-1;
}

// FUNCTION: DK4HD 0x14004d500
int CKanjiManager::GetGroupCount() {
    return 50;
}

// FUNCTION: DK4HD 0x14004d510
int CKanjiManager::GetExtraString(EKanjiIndex eIdx, char* pszOut, int nStart, int nMax) {
    const SKanjiGroup* pGroup = GetGroup(eIdx);
    if (pGroup) {
        int nIdx = 0;
        int nCount = 0;
        const char* p = pGroup->pszExtra;
        while (*p) {
            if (pszOut) {
                if (nStart <= nIdx) {
                    if (nMax == -1 || nCount < nMax) {
                        pszOut[nCount * 2] = *p;
                        pszOut[nCount * 2 + 1] = *(p + 1);
                        ++nCount;
                    } else {
                        break;
                    }
                }
            } else {
                ++nCount;
            }
            ++nIdx;
            p += 2;
        }
        if (pszOut) {
            pszOut[nCount * 2] = '\0';
        }
        return nCount;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14004d690
int CKanjiManager::GetExtraCount(EKanjiIndex eIdx) {
    const SKanjiGroup* pGroup = GetGroup(eIdx);
    if (pGroup) {
        return (int)(strlen(pGroup->pszExtra) / 2);
    }
    return 0;
}

// FUNCTION: DK4HD 0x14004d710
int CKanjiManager::GetRangeString(EKanjiIndex eIdx, char* pszOut, int nStart, int nMax) {
    const SKanjiGroup* pGroup = GetGroup(eIdx);
    if (pGroup) {
        int nIdx = 0;
        int nCount = 0;
        for (WORD w = pGroup->wStart; w < pGroup->wEnd; ++w) {
            BYTE lo = (BYTE)(w & 0xff);
            if (lo < 0x40) {
                continue;
            }
            if (lo == 0x7f) {
                continue;
            }
            if (lo >= 0xfd) {
                continue;
            }
            if (pszOut) {
                if (nStart <= nIdx) {
                    if (nMax == -1 || nCount < nMax) {
                        pszOut[nCount * 2] = (char)(w >> 8);
                        pszOut[nCount * 2 + 1] = (char)(w & 0xff);
                        ++nCount;
                    } else {
                        break;
                    }
                }
            } else {
                ++nCount;
            }
            ++nIdx;
        }
        if (pszOut) {
            pszOut[nCount * 2] = '\0';
        }
        return nCount;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14004d8e0
const SKanjiGroup* CKanjiManager::GetGroup(EKanjiIndex eIdx) {
    if (eIdx >= 0 && eIdx < 50) {
        return &g_KanjiTable[eIdx];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14004d930
int CKanjiManager::GetRangeCount(EKanjiIndex eIdx) {
    const SKanjiGroup* pGroup = GetGroup(eIdx);
    if (pGroup) {
        WORD loStart = pGroup->wStart & 0xff;
        WORD loEnd = pGroup->wEnd & 0xff;
        int nHiDiff = ((pGroup->wEnd & 0xff00) - (pGroup->wStart & 0xff00)) / 0x100;
        int nLoDiff = loEnd - loStart;
        if (loStart < loEnd) {
            if (loStart < 0x7f && loEnd > 0x7f) {
                --nLoDiff;
            }
        } else if (loEnd < loStart) {
            --nHiDiff;
            nLoDiff += 0xbd;
            if (loStart < 0x7f || loEnd > 0x7f) {
                --nLoDiff;
            }
        }
        return nHiDiff * 0xbc + nLoDiff;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14004dab0
int CKanjiManager::GetMaxCount() {
    int nMax = 0;
    int nGroups = GetGroupCount();
    for (EKanjiIndex eKnjIndex = (EKanjiIndex)0; eKnjIndex < nGroups; ++eKnjIndex) {
        int nCnt = GetTotalCount(eKnjIndex);
        nMax = (nMax < nCnt) ? nCnt : nMax;
    }
    return nMax;
}

// FUNCTION: DK4HD 0x14004db90
const char* CKanjiManager::GetLabel(EKanjiIndex eIdx) {
    const SKanjiGroup* pGroup = GetGroup(eIdx);
    if (pGroup) {
        return pGroup->pszLabel;
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14004dc00
int CKanjiManager::GetTotalCount(EKanjiIndex eIdx) {
    return GetExtraCount(eIdx) + GetRangeCount(eIdx);
}
