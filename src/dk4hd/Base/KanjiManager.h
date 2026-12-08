#pragma once

#include "BaseTypes.h"

enum EKanjiIndex {
    KANJI_INDEX_INVALID = -1,
};

inline EKanjiIndex& operator++(EKanjiIndex& e) {
    e = (EKanjiIndex)(e + 1);
    return e;
}

struct SKanjiGroup {
    WORD wStart;          // +0x00
    WORD wEnd;            // +0x02
    const char* pszLabel; // +0x08
    const char* pszExtra; // +0x10
};
static_assert(sizeof(SKanjiGroup) == 0x18, "SKanjiGroup size");

class CKanjiManager {
public:
    CKanjiManager();
    ~CKanjiManager() {}
    virtual const SKanjiGroup* GetGroup(EKanjiIndex eIdx); // slot 0 (0x14004d8e0)
    virtual int GetGroupCount();                           // slot 1 (0x14004d500)

    int GetKanjiString(EKanjiIndex eIdx, char* pszOut, int nStart, int nMax);
    WORD GetKanjiCode(EKanjiIndex eIdx, int nPos);
    EKanjiIndex GetIndex(int nRow, int nCol);
    EKanjiIndex FindIndex(const char* pszLabel);
    int GetExtraString(EKanjiIndex eIdx, char* pszOut, int nStart, int nMax);
    int GetExtraCount(EKanjiIndex eIdx);
    int GetRangeString(EKanjiIndex eIdx, char* pszOut, int nStart, int nMax);
    int GetRangeCount(EKanjiIndex eIdx);
    int GetMaxCount();
    const char* GetLabel(EKanjiIndex eIdx);
    int GetTotalCount(EKanjiIndex eIdx);
};
static_assert(sizeof(CKanjiManager) == 0x08, "CKanjiManager size");
