#include "Base/UiLayout.h"

#include "TextPad.h"
#include "Base/TextArea.h"
#include <string.h>
const char* CString_GetStr(const CString* pThis);  // 0x140115290 (GameMenu.cpp)

#pragma warning(disable: 4250) // inherits via dominance

// External types & globals (avoiding dk4_types.h STriggerState redefinition)
class CDk4Game {
public:
    BOOL IsRunning() const;                                                    // 0x1400a8ba0
    int GetScenario() const;                                                   // 0x14002ff40
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
extern CDk4Game g_Dk4Game;

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos);              // 0x140241d80
};
extern CSound g_Sound;

class CPlayerPerson {
public:
    virtual void vfunc_00() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_10() = 0;
    virtual void vfunc_18() = 0;
    virtual void vfunc_20() = 0;
    virtual void vfunc_28() = 0;
    virtual void vfunc_30() = 0;
    virtual void vfunc_38() = 0;
    virtual const char* GetFirstName() const = 0;                              // +0x40
    virtual const char* GetFamilyName() const = 0;                             // +0x48
    virtual const char* GetMiddleName() const = 0;                             // +0x50
};

class CShip {
public:
    virtual void vfunc_00() = 0;
    virtual void vfunc_08() = 0;
    virtual const char* GetName() const = 0;                                   // +0x10
    void SetName(const char* pszName);                                         // 0x140231b30
};

extern POINT ScalePoint(POINT pt, BOOL bScale);                                // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                                   // 0x14002f050
extern RECT MakeRectLTRB(int left, int top, int right, int bottom);            // 0x1400307c0
extern RECT MakeRectSize(const POINT& pos, const POINT& size);                 // 0x1400308a0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect,
                                   DWORD dwColor);                             // 0x140034dc0
extern int ScaleInt(int nVal, BOOL bScale);                                    // 0x140035190
extern SIZE MakeSize(int cx, int cy);                                          // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                            // 0x140036210
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt,
                                          int nFallback);                      // 0x140036de0
extern RECT operator+(const RECT& a, const RECT& b);                           // 0x14003ae00
extern RECT CalcTextCenterRect(const RECT& rcArea, const char* psz,
                               const SIZE& sizeFont, BOOL bVertical);          // 0x14003b5f0
extern POINT GetRectTopRight(const RECT& rc);                                  // 0x140063d60
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern CPerson* GetPlayerPersonLocal();                                        // 0x14009bde0
extern CShip* GetShipByID(int nShipId);                                        // 0x1400a8110
extern RECT operator+(const RECT& rc, const POINT& pt);                        // 0x140139910
extern BOOL IsPointInRect(const POINT& pt, const RECT& rc);                    // 0x14013d640
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);            // 0x140147810
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);                             // 0x1401484c0
extern int SelectFleetShip(int nA, int nB);                                    // 0x14022eaa0
extern void WaitInputRelease();                                                // 0x14029ff20
extern POINT operator+(const POINT& a, const POINT& b);                        // 0x14002c620

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakeRect4 MakeRectLTRB
#define MakeRectSize(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define MakePoint(x, y) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((x), (y)))))
#define GetPlayerPerson() (reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal()))
#define GetShip GetShipByID
#define ShowPersonMessage ShowPersonMessageId
#define ShowYesNoMessage ShowYesNoNarrationId
#define SelectDockShip SelectFleetShip

// FUNCTION: DK4HD 0x14025bf40
const char* CString::GetConstPtr() const {
    return m_pBuf;
}

static const char* s_apszKanaLabels[49] = {
    "\x82\xa0", "\x82\xa2", "\x82\xa4", "\x82\xa6", "\x82\xa8",
    "\x82\xa9", "\x82\xab", "\x82\xad", "\x82\xaf", "\x82\xb1",
    "\x82\xb3", "\x82\xb5", "\x82\xb7", "\x82\xb9", "\x82\xbb",
    "\x82\xbd", "\x82\xbf", "\x82\xc2", "\x82\xc4", "\x82\xc6",
    "\x82\xc8", "\x82\xc9", "\x82\xca", "\x82\xcb", "\x82\xcc",
    "\x82\xcd", "\x82\xd0", "\x82\xd3", "\x82\xd6", "\x82\xd9",
    "\x82\xdc", "\x82\xdd", "\x82\xde", "\x82\xdf", "\x82\xe0",
    "\x82\xe2", "\x82\xe4", "\x82\xe6", "\x82\xed", "\x82\xf0",
    "\x82\xe7", "\x82\xe8", "\x82\xe9", "\x82\xea", "\x82\xeb",
    "\x82\xf1", "\x81[",
    "\x89p\x8c\xea",
    "\x8bL\x8d\x86",
};

static SKanjiGroup s_aExtraKanjiGroup[2] = {
    {
        0x0000, 0x0000,
        "\x89p\x8c\xea",
        "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88"
        "\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f\x82\x90"
        "\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98"
        "\x82\x99\x82\x9a\x82`\x82" "a\x82" "b\x82" "c\x82" "d\x82" "e\x82" "f"
        "\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s"
        "\x82t\x82u\x82v\x82w\x82x\x82y",
    },
    {
        0x0000, 0x0000,
        "\x8bL\x8d\x86",
        "\x81@\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X"
        "\x87T\x87U\x87V\x87W\x87X\x87Y\x87Z\x87[\x87\x5c\x87]"
        "\x81{\x81|\x81^\x81\x96\x81" "D\x81" "C\x81I\x81H\x81" "E\x81" "c"
        "\x81\xf4\x81\x99\x81\x9a\x81\x9b\x81\x9d",
    },
};

// FUNCTION: DK4HD 0x140252620
CCaretSprite::CCaretSprite() {
    m_nBlinkCount = 0;
}

// FUNCTION: DK4HD 0x140252760
CDk4KanjiManager::CDk4KanjiManager() {
}

// FUNCTION: DK4HD 0x140252cc0
CLetterSelectView::CLetterSelectView() {
    m_pScrollBar = NULL;
    m_pTextPad = NULL;
    m_eKanjiIndex = KANJI_INDEX_INVALID;
}

// FUNCTION: DK4HD 0x140252fe0
CPlayerNameView::CPlayerNameView() {
    m_pBackSurface = NULL;
    m_pMarker = NULL;
}

// FUNCTION: DK4HD 0x1402534b0
CTargetStringView::CTargetStringView(int nMaxLen)
    : CString(nMaxLen + 1, NULL) {
    m_nCaretPos = 0;
    m_pCaret = NULL;
    m_ptTextOrigin = POS_ZERO;
}

// FUNCTION: DK4HD 0x140253730
CTextPadView::CTextPadView() {
    m_pTargetString = NULL;
    m_pLetterSelect = NULL;
}

// FUNCTION: DK4HD 0x140253df0
CCaretSprite::~CCaretSprite() {
}

// FUNCTION: DK4HD 0x140253f90
CLetterSelectView::~CLetterSelectView() {
    Release();
}

// FUNCTION: DK4HD 0x140254100
CPlayerNameView::~CPlayerNameView() {
    Release();
}

// FUNCTION: DK4HD 0x140254270
CTargetStringView::~CTargetStringView() {
    Release();
}

// FUNCTION: DK4HD 0x140254410
CTextPadView::~CTextPadView() {
    Release();
}

// FUNCTION: DK4HD 0x1402545b0
ENameArea& operator++(ENameArea& eArea) {
    eArea = (ENameArea)(eArea + 1);
    return eArea;
}

// FUNCTION: DK4HD 0x140254da0
void CTargetStringView::InsertText(const char* pszText) {
    char* pDst = const_cast<char*>(CString::GetBuffer());
    int nIdx = 0;
    while (*pDst != '\0' && nIdx < m_nCaretPos) {
        ++pDst;
        ++nIdx;
    }
    if (*pDst == '\0') {
        const char* pSrc = pszText;
        while (nIdx < CString::GetSize() - 1 && *pSrc != '\0') {
            *pDst = *pSrc;
            ++pDst;
            ++pSrc;
            ++nIdx;
        }
        *pDst = '\0';
        MoveCaretToEnd();
    } else {
        int nAddLen = lstrlenA(pszText);
        if (lstrlenA(const_cast<char*>(CString::GetBuffer())) + nAddLen <= CString::GetSize() - 1) {
            if (*(pDst + 1) != '\0') {
                const char* pEnd = pDst;
                char* pMoveDst = pDst;
                int nTailLen = 0;
                while (*pEnd != '\0') {
                    ++pEnd;
                    ++pMoveDst;
                    ++nTailLen;
                }
                pMoveDst += nAddLen;
                for (int i = 0; i <= nTailLen; ++i) {
                    *pMoveDst = *pEnd;
                    --pMoveDst;
                    --pEnd;
                }
                pEnd = pszText;
                while (*pEnd != '\0') {
                    *pDst = *pEnd;
                    ++pDst;
                    ++pEnd;
                    ++nIdx;
                }
                SetCaretPos(nIdx);
            }
        }
    }
    DrawText();
}

// FUNCTION: DK4HD 0x1402550c0
void CTextPadView::AddText(const char* pszText) {
    m_pTargetString->InsertText(pszText);
}

// FUNCTION: DK4HD 0x140255110
BOOL CTargetStringView::CanInsert() const {
    return GetLength() < GetMaxLength();
}

// FUNCTION: DK4HD 0x140255180
void CTargetStringView::SetCaretPos(int nPos) {
    m_nCaretPos = Clamp<int>(0, nPos, lstrlenA(const_cast<char*>(CString::GetBuffer())));
    if (m_pCaret != NULL) {
        if (strlen(const_cast<char*>(CString::GetBuffer())) > 0) {
            m_ptTextOrigin = GetRectTopLeft(
                CalcTextCenterRect(CModelFlatSprite::GetRect(), const_cast<char*>(CString::GetBuffer()), GetFontSize(), FALSE));
        } else {
            m_ptTextOrigin = GetScreenPos() + MakePoint(GetRectWidth(CModelFlatSprite::GetRect()) / 2, 0);
        }
        m_pCaret->SetPos(m_ptTextOrigin + MakePoint(GetFontSize().cx * m_nCaretPos, 0));
        m_pCaret->ResetBlink();
    }
}

// FUNCTION: DK4HD 0x140255590
void CTargetStringView::MoveCaretToEnd() {
    m_nCaretPos = 0;
    SetCaretPos(lstrlenA(const_cast<char*>(CString::GetBuffer())));
}

// FUNCTION: DK4HD 0x140255610
void CTargetStringView::MoveCaretLeft() {
    SetCaretPos(m_nCaretPos - 2);
}

// FUNCTION: DK4HD 0x140255660
void CTargetStringView::MoveCaretRight() {
    SetCaretPos(m_nCaretPos + 2);
}

// FUNCTION: DK4HD 0x1402556b0
BOOL ChangeShipNameMenu(CPerson* pPerson, int nPriority) {
    BOOL bChanged = FALSE;
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        ShowPersonMessage(pPerson, 0x5d4);
        int nShip = SelectDockShip(0, 0);
        if (nShip != 0xd0) {
            ShowPersonMessage(pPerson, 0x5d5);
            CShip* pShip = GetShip(nShip);
            while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
                char szShipName[19];
                lstrcpyA(szShipName, pShip->GetName());
                if (ShowTextPad(szShipName, 18, nPriority, NULL) && lstrlenA(szShipName) > 0) {
                    if (ShowYesNoMessage(0x136, szShipName)) {
                        pShip->SetName(szShipName);
                        bChanged = TRUE;
                        break;
                    }
                } else {
                    break;
                }
            }
        } else {
            break;
        }
    }
    return bChanged;
}

// FUNCTION: DK4HD 0x140255870
BOOL InputForceName(CString* pForceName, BOOL bConfirm, int nPriority) {
    BOOL bRet = FALSE;
    CString cForceBuffer(*pForceName);
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning()) {
        if (ShowTextPad(const_cast<char*>(CString_GetStr(&cForceBuffer)), 18, nPriority, NULL) && lstrlenA(const_cast<char*>(CString_GetStr(&cForceBuffer))) > 0) {
            BOOL bOk = (!bConfirm || ShowYesNoMessage(0x7d));
            if (bOk) {
                pForceName->Set(const_cast<char*>(CString_GetStr(&cForceBuffer)));
                bRet = TRUE;
                break;
            }
        } else {
            break;
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140255a00
BOOL InputPlayerName(CString* pFirst, CString* pMiddle, CString* pFamily,
                     BOOL bConfirm, int nChara, int nPriority) {
    BOOL bRet = FALSE;
    if (nChara == 8) {
        nChara = g_Dk4Game.GetScenario();
    }
    CPlayerNameView cNameView;
    if (cNameView.Create(nPriority, nChara, NULL)) {
        cNameView.Open();
        POINT posTextPad = GetRectTopRight(cNameView.CModelFlatSprite::GetRect());
        CString cFirstBuffer(*pFirst);
        CString cMiddleBuffer(*pMiddle);
        CString cFamilyBuffer(*pFamily);
        ENameArea eNameArea = NAME_AREA_FIRST;
        while (eNameArea >= NAME_AREA_FIRST && eNameArea < NAME_AREA_DONE && reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning()) {
            if (eNameArea != NAME_AREA_NONE) {
                cNameView.DrawNames(const_cast<char*>(CString_GetStr(&cFirstBuffer)), const_cast<char*>(CString_GetStr(&cMiddleBuffer)), const_cast<char*>(CString_GetStr(&cFamilyBuffer)));
                cNameView.SetFocusArea(eNameArea);
            }
            switch (eNameArea) {
            case NAME_AREA_FIRST:
                if (ShowTextPad(const_cast<char*>(CString_GetStr(&cFirstBuffer)), 16, nPriority, &posTextPad) &&
                    lstrlenA(const_cast<char*>(CString_GetStr(&cFirstBuffer))) > 0) {
                    ++eNameArea;
                } else {
                    eNameArea = NAME_AREA_NONE;
                }
                break;
            case NAME_AREA_MIDDLE:
                if (ShowTextPad(const_cast<char*>(CString_GetStr(&cMiddleBuffer)), 16, nPriority, &posTextPad)) {
                    ++eNameArea;
                } else {
                    eNameArea = (ENameArea)(eNameArea - 1);
                }
                break;
            case NAME_AREA_FAMILY:
                if (ShowTextPad(const_cast<char*>(CString_GetStr(&cFamilyBuffer)), 16, nPriority, &posTextPad) &&
                    lstrlenA(const_cast<char*>(CString_GetStr(&cFamilyBuffer))) > 0) {
                    cNameView.DrawNames(const_cast<char*>(CString_GetStr(&cFirstBuffer)), const_cast<char*>(CString_GetStr(&cMiddleBuffer)), const_cast<char*>(CString_GetStr(&cFamilyBuffer)));
                    BOOL bOk = (!bConfirm || ShowYesNoMessage(0x7d));
                    if (bOk) {
                        pFirst->Set(const_cast<char*>(CString_GetStr(&cFirstBuffer)));
                        pMiddle->Set(const_cast<char*>(CString_GetStr(&cMiddleBuffer)));
                        pFamily->Set(const_cast<char*>(CString_GetStr(&cFamilyBuffer)));
                        eNameArea = NAME_AREA_DONE;
                    } else {
                        eNameArea = NAME_AREA_FIRST;
                    }
                } else {
                    eNameArea = (ENameArea)(eNameArea - 1);
                }
                break;
            default:
                break;
            }
        }
        bRet = (eNameArea == NAME_AREA_DONE);
        cNameView.Close();
    }
    cNameView.Release();
    return bRet;
}

// FUNCTION: DK4HD 0x140256070
BOOL InputShipNameString(CString* pShipName, int nPriority) {
    BOOL bRet = FALSE;
    CString cShipName(19, const_cast<char*>(CString_GetStr(pShipName)));
    if (ShowTextPad(const_cast<char*>(CString_GetStr(&cShipName)), 18, nPriority, NULL) && lstrlenA(const_cast<char*>(CString_GetStr(&cShipName))) > 0) {
        *pShipName = cShipName;
        bRet = TRUE;
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140256180
BOOL InputShipName(CShip* pShip, int nPriority) {
    BOOL bRet = FALSE;
    CString cShipName(19, pShip->GetName());
    if (ShowTextPad(const_cast<char*>(CString_GetStr(&cShipName)), 18, nPriority, NULL) && lstrlenA(const_cast<char*>(CString_GetStr(&cShipName))) > 0) {
        pShip->SetName(const_cast<char*>(CString_GetStr(&cShipName)));
        bRet = TRUE;
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1402562a0
BOOL CLetterSelectView::Create(CTextPadView* pTextPad, int nPriority, const POINT& pos,
                               intptr_t nId, CView* pParent) {
    m_pTextPad = pTextPad;
    static SIZE s_size = ScaleSize(m_aSize[0], TRUE);
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, s_size), nId, pParent);
    if (bRet) {
        LoadG1TEx("InfoBox2.dk4", 0x1f, NULL, NULL, 0, 0);
        m_pBackSurface = new CSurface();
        m_pBackSurface->Create(reinterpret_cast<const CSize*>(&ScaleSize(m_aSize[0], TRUE)));
        m_pBackSurface->LoadG1TEx("InfoBox2.dk4", 0x1f, NULL, NULL, 0, 0);
        for (int nRow = 0; nRow < 5; ++nRow) {
            for (int nCol = 0; nCol < 11; ++nCol) {
                CLetterSelectButton* pBtn = new CLetterSelectButton;
                int nIdx = nRow * 11 + nCol;
                pBtn->Create(GetLetterButtonRect(nIdx), nIdx, this);
                pBtn->Open();
            }
        }
        m_pScrollBar = new CLetterSelectScrollView;
        HideLetters();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140256850
BOOL CPlayerNameView::Create(int nPriority, int nChara, const POINT* pPos) {
    m_pBackSurface = new CSurface();
    RECT rc = ScaleRect(MakeRectSize(POS_ZERO, m_aSize[0]), TRUE);
    m_pBackSurface->Create(reinterpret_cast<const CSize*>(&ScaleSize(m_aSize[0], TRUE)));
    m_pBackSurface->LoadG1TEx("InfoBox2.dk4", 0x21, &rc, NULL, 0, 0);

    CSurface* pBg = new CSurface();
    RECT rc_bg = ScaleRect(MakeRectSize(m_aPos[1] - m_aPos[0], m_aSize[1]), TRUE);
    pBg->LoadFromFile("FirstGrp.dk4", 0x2a, 0, 0);
    m_pBackSurface->CopyFrom(pBg, &rc_bg, NULL);
    if (pBg != NULL) {
        pBg->Release();
        delete pBg;
        pBg = NULL;
    }

    CSurface* pFace = new CSurface();
    RECT rc_Face = ScaleRect(MakeRectSize(m_aPos[1] - m_aPos[0], m_aSize[1]), TRUE);
    pFace->LoadFromFile("FirstGrp.dk4", nChara + 2, 0, 0);
    m_pBackSurface->CopyFrom(pFace, &rc_Face, NULL);
    if (pFace != NULL) {
        pFace->Release();
        delete pFace;
        pFace = NULL;
    }

    CSurface* pFrame = new CSurface();
    RECT rc_Frame = ScaleRect(MakeRectSize(m_aPos[2] - m_aPos[0], m_aSize[2]), TRUE);
    pFrame->LoadFromFile("FirstGrp.dk4", 0, 0, 0);
    m_pBackSurface->CopyFrom(pFrame, &rc_Frame, NULL);
    if (pFrame != NULL) {
        pFrame->Release();
        delete pFrame;
        pFrame = NULL;
    }

    BOOL bRet = FALSE;
    POINT pos = ScalePoint(m_aPos[0], TRUE);
    if (pPos != NULL) {
        pos = *pPos;
    }
    bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, m_pBackSurface->GetSize()), -1, NULL);
    if (bRet) {
        SetBackSurface(m_pBackSurface);
        CSurface_FillRectColor(this, NULL, 0xff00ff);
        CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
        DrawNames(GetPlayerPerson()->GetFirstName(), GetPlayerPerson()->GetMiddleName(),
                  GetPlayerPerson()->GetFamilyName());
    }
    m_pMarker = new CIndicateMarker();
    return bRet;
}

// FUNCTION: DK4HD 0x140257610
BOOL CTargetStringView::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, rc, nId, pParent);
    if (bRet) {
        CSurface_FillRectColor(this, NULL, 0xff00ff);
        CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
        m_pCaret = new CCaretSprite();
        CSize fontSize = GetFontSize();
        m_pCaret->Create(reinterpret_cast<const CSize*>(&MakeSize(fontSize.cx / 4, fontSize.cy)));
        CSurface_FillRectColor(m_pCaret, NULL, 0x00ffff);
        m_pCaret->Attach(MakeRect4(0, 0, fontSize.cx / 4, fontSize.cy), nPriority, NULL);
        MoveCaretToEnd();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140257910
BOOL CTextPadView::Create(const POINT& pos, int nPriority) {
    SIZE size = ScaleSize(m_aSize[2], TRUE);
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), -1, NULL);
    if (bRet) {
        LoadG1TEx("InfoBox2.dk4", 0x1e, NULL, NULL, 0, 0);
        POINT posTarget = ScalePoint(m_aPos[8] - m_aPos[2], TRUE);
        SIZE sizeTarget = ScaleSize(m_aSize[8], TRUE);
        RECT rcTargetString = MakeRectSize(posTarget, sizeTarget);
        m_pTargetString = new CTargetStringView(32);
        m_pTargetString->Create(nPriority, rcTargetString, 5, this);
        m_pTargetString->Open();

        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&ScaleSize((SIZE{ 16, 32 }), TRUE)));
        for (int i = 0; i < 49; ++i) {
            RECT rc = GetKanaButtonRect(i);
            cWriter.SetRect(rc);
            if (i >= 47) {
                cWriter.SetFontSize(reinterpret_cast<const CSize*>(&ScaleSize((SIZE{ 12, 24 }), TRUE)));
            }
            cWriter.DrawText(s_apszKanaLabels[i], FALSE, NULL);
            CPushButton* pBtn = new CPushButton();
            pBtn->Create(rc, i + 6, this);
            pBtn->Open();
        }

        RECT rc;
        CStandardGraphicalButton* pOkBtn = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[7] - m_aPos[2], m_aSize[7]), TRUE);
        pOkBtn->Create(nPriority, rc, 0, this, "InfoBox.dk4", 0x14, "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
        pOkBtn->Open();

        CStandardGraphicalButton* pCancelBtn = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[3] - m_aPos[2], m_aSize[3]), TRUE);
        pCancelBtn->Create(nPriority, rc, 1, this, "InfoBox.dk4", 0x11,
                           "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
        pCancelBtn->Open();

        CStandardGraphicalButton* pDelBtn = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[6] - m_aPos[2], m_aSize[6]), TRUE);
        pDelBtn->Create(nPriority, rc, 2, this, "InfoBox.dk4", 0x3e, "\x8d\xed\x8f\x9c", TRUE, NULL, FALSE);
        pDelBtn->Open();

        CStandardGraphicalButton* pLeftBtn = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[4] - m_aPos[2], m_aSize[4]), TRUE);
        pLeftBtn->Create(nPriority, rc, 3, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, FALSE);
        pLeftBtn->Open();

        CStandardGraphicalButton* pRightBtn = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[5] - m_aPos[2], m_aSize[5]), TRUE);
        pRightBtn->Create(nPriority, rc, 4, this, "InfoBox.dk4", 0x5c, NULL, TRUE, NULL, FALSE);
        pRightBtn->Open();

        m_pLetterSelect = new CLetterSelectView();
        POINT posSelectView = pos + ScalePoint(m_aPos[1] - m_aPos[2], TRUE);
        m_pLetterSelect->Create(this, nPriority, posSelectView, -1, NULL);
        m_pLetterSelect->Open();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140258fb0
void CTargetStringView::DeleteChar() {
    char* pCur = const_cast<char*>(CString::GetBuffer());
    int nIdx = 0;
    while (*pCur != '\0' && nIdx < m_nCaretPos) {
        ++pCur;
        ++nIdx;
    }
    if (*pCur == '\0') {
        if (nIdx >= 1) {
            *(pCur - 1) = '\0';
            if (nIdx >= 2) {
                *(pCur - 2) = '\0';
            }
        }
        MoveCaretToEnd();
    } else if (nIdx >= 2) {
        char* pSrc = pCur;
        char* pDst = pCur - 2;
        while (*pSrc != '\0') {
            *pDst = *pSrc;
            ++pDst;
            ++pSrc;
        }
        *pDst = '\0';
        SetCaretPos(nIdx - 2);
    } else if (nIdx == 0 && *(pCur + 1) != '\0') {
        char* pSrc = pCur + 2;
        while (*pSrc != '\0') {
            *pCur = *pSrc;
            ++pCur;
            ++pSrc;
        }
        *pCur = '\0';
        SetCaretPos(nIdx);
    }
    DrawText();
}

// FUNCTION: DK4HD 0x1402591e0
void CLetterSelectView::Release() {
    if (m_pScrollBar != NULL) {
        m_pScrollBar->Close();
        m_pScrollBar->Release();
        delete m_pScrollBar;
        m_pScrollBar = NULL;
    }
    DestroyChildren();
    if (m_pBackSurface != NULL) {
        m_pBackSurface->Release();
        delete m_pBackSurface;
        m_pBackSurface = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140259420
void CPlayerNameView::Release() {
    if (m_pMarker != NULL) {
        m_pMarker->Release();
        delete m_pMarker;
        m_pMarker = NULL;
    }
    DestroyChildren();
    if (m_pBackSurface != NULL) {
        m_pBackSurface->Release();
        delete m_pBackSurface;
        m_pBackSurface = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1402595e0
void CTargetStringView::Release() {
    if (m_pCaret != NULL) {
        m_pCaret->Detach();
        m_pCaret->Release();
        delete m_pCaret;
        m_pCaret = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140259720
void CTextPadView::Release() {
    DestroyChildren();
    m_pTargetString = NULL;
    if (m_pLetterSelect != NULL) {
        m_pLetterSelect->Close();
        m_pLetterSelect->Release();
        delete m_pLetterSelect;
        m_pLetterSelect = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1402598d0
void CLetterSelectView::DrawBackground() {
    CopyFrom(m_pBackSurface, NULL, NULL);
}

// FUNCTION: DK4HD 0x140259920
void CLetterSelectView::DrawLetters() {
    m_nDisplayCount = 0;
    if (m_pTextPad != NULL && m_eKanjiIndex != KANJI_INDEX_INVALID) {
        char szBuffer[111];
        m_nDisplayCount = m_pTextPad->GetKanjiString(m_eKanjiIndex, szBuffer, GetStartIndex(), 55);
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(&GetFontSize());
        cWriter.SetRect(GetLetterAreaRect());
        cWriter.SetMargin(reinterpret_cast<const CSize*>(&ScaleSize((SIZE{ 10, 20 }), TRUE)));
        cWriter.SetLineHeight(0);
        cWriter.DrawText(szBuffer, FALSE, NULL);
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140259bd0
void CPlayerNameView::DrawNames(const char* pszFirst, const char* pszMiddle, const char* pszFamily) {
    CSurface_FillRectColor(this, NULL, 0xff00ff);
    RECT rc;
    CSurfaceTextArea cWriter(this);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&ScaleSize((SIZE{ 13, 26 }), TRUE)));

    cWriter.SetPos(GetRectTopLeft(GetLabelRect(NAME_AREA_FIRST)));
    cWriter.DrawText("\x83t\x83@\x81[\x83X\x83g\x83l\x81[\x83\x80\x81i\x96\xbc\x81j", FALSE, NULL);
    rc = GetNameRect(NAME_AREA_FIRST);
    cWriter.SetRect(rc);
    cWriter.SetPos(GetRectTopLeft(rc));
    cWriter.DrawTextCenter(pszFirst, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

    cWriter.SetPos(GetRectTopLeft(GetLabelRect(NAME_AREA_MIDDLE)));
    cWriter.DrawText("\x83~\x83h\x83\x8b\x83l\x81[\x83\x80", FALSE, NULL);
    rc = GetNameRect(NAME_AREA_MIDDLE);
    cWriter.SetRect(rc);
    cWriter.SetPos(GetRectTopLeft(rc));
    cWriter.DrawTextCenter(pszMiddle, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

    cWriter.SetPos(GetRectTopLeft(GetLabelRect(NAME_AREA_FAMILY)));
    cWriter.DrawText("\x83t\x83@\x83~\x83\x8a\x81[\x83l\x81[\x83\x80\x81i\x90\xa9\x81j", FALSE, NULL);
    rc = GetNameRect(NAME_AREA_FAMILY);
    cWriter.SetRect(rc);
    cWriter.SetPos(GetRectTopLeft(rc));
    cWriter.DrawTextCenter(pszFamily, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

    cWriter.InitArea();
    Invalidate();
}

// FUNCTION: DK4HD 0x14025a0e0
void CTargetStringView::DrawText() {
    CSurface_FillRectColor(this, NULL, 0xff00ff);
    CSurfaceTextArea cWriter(this);
    cWriter.SetFontSize(&GetFontSize());
    cWriter.SetRect(MakeRectWH(0, 0, GetRectWidth(CModelFlatSprite::GetRect()),
                               GetRectHeight(CModelFlatSprite::GetRect())));
    cWriter.SetPos(POS_ZERO);
    cWriter.DrawTextCenter(const_cast<char*>(CString::GetBuffer()), FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    cWriter.InitArea();
    Invalidate();
}

// FUNCTION: DK4HD 0x14025a3f0
void CLetterSelectView::HideLetters() {
    m_eKanjiIndex = KANJI_INDEX_INVALID;
    DrawBackground();
    Invalidate();
    if (m_pScrollBar->IsActive()) {
        m_pScrollBar->Close();
        m_pScrollBar->Release();
    }
    CView* pChild = GetHeadChild();
    while (pChild != NULL) {
        intptr_t nId = pChild->GetId();
        if (nId >= 0 && nId < 55) {
            pChild->Close();
        }
        pChild = GetNextChild(pChild);
    }
    CView* pParent = GetParent();
    if (pParent != NULL) {
        pParent->ChangeFocus(m_pTextPad, TRUE);
    }
}

// FUNCTION: DK4HD 0x14025a6e0
void CLetterSelectView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId == 56) {
        DrawBackground();
        DrawLetters();
        Invalidate();
    } else if (nId >= 0 && nId < 55) {
        if (m_eKanjiIndex != KANJI_INDEX_INVALID) {
            int nIdx = static_cast<int>(nId);
            if (nIdx >= 0 && nIdx < m_nDisplayCount) {
                char szBuf[3];
                m_pTextPad->GetKanjiString(m_eKanjiIndex, szBuf, GetStartIndex() + nIdx, 1);
                m_pTextPad->AddText(szBuf);
                HideLetters();
            }
        }
    }
}

// FUNCTION: DK4HD 0x14025a8c0
void CTextPadView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
    case 1:
        EndModal(nId, TRUE);
        break;
    case 2:
        m_pTargetString->DeleteChar();
        break;
    case 3:
        m_pTargetString->MoveCaretLeft();
        break;
    case 4:
        m_pTargetString->MoveCaretRight();
        break;
    case 5:
        break;
    default:
        if (nId >= 6 && nId < 55) {
            int nIdx = static_cast<int>(nId - 6);
            m_pLetterSelect->Close();
            if (m_pTargetString->CanInsert()) {
                m_pLetterSelect->SetKanjiGroup(s_apszKanaLabels[nIdx]);
                m_pLetterSelect->Open();
            }
        }
        break;
    }
}

// FUNCTION: DK4HD 0x14025aaf0
void CCaretSprite::Update() {
    if (m_nBlinkCount++ > 15) {
        SetVisible(IsDrawable() ? FALSE : TRUE);
        m_nBlinkCount = 0;
    }
}

// FUNCTION: DK4HD 0x14025abe0
CView* CLetterSelectView::GetCancelView() {
    CView* pChild = GetChild(0);
    if (pChild != NULL) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14025aca0
CView* CTextPadView::GetCancelView() {
    CView* pChild = GetChild(1);
    if (pChild != NULL) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14025ad60
CView* CLetterSelectView::GetFirstFocusView() {
    CView* pChild = GetChild(0);
    if (pChild != NULL) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14025ae20
CView* CTextPadView::GetFirstFocusView() {
    CView* pChild = GetChild(1);
    if (pChild != NULL) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14025aed0
CSize CLetterSelectView::GetFontSize() const {
    return *reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize((SIZE{ 13, 26 }), TRUE)));
}

// FUNCTION: DK4HD 0x14025af50
CSize CTargetStringView::GetFontSize() const {
    return *reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize((SIZE{ 13, 26 }), TRUE)));
}

// FUNCTION: DK4HD 0x14025afd0
int CDk4KanjiManager::GetGroupCount() {
    return 52;
}

// FUNCTION: DK4HD 0x14025afe0
const SKanjiGroup* CDk4KanjiManager::GetGroup(EKanjiIndex eIdx) {
    const SKanjiGroup* pGroup = CKanjiManager::GetGroup(eIdx);
    if (pGroup != NULL) {
        return pGroup;
    }
    if (eIdx >= 50 && eIdx < 52) {
        return &s_aExtraKanjiGroup[eIdx - 50];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14025b080
RECT CTextPadView::GetKanaButtonRect(int nIndex) const {
    if (nIndex < 47) {
        POINT pIndex;
        if (nIndex < 25) {
            pIndex = MakePoint(nIndex % 5, nIndex / 5);
        } else {
            pIndex = MakePoint((nIndex - 25) % 5 + 6, (nIndex - 25) / 5);
        }
        SIZE sizeStandard = ScaleSize(MakeSize(m_aSize[9].cx / 11, m_aSize[9].cy), TRUE);
        POINT posRow = ScalePoint(m_aPos[pIndex.y + 9] - m_aPos[2], TRUE);
        posRow.x += pIndex.x * sizeStandard.cx;
        return MakeRectSize(posRow, sizeStandard);
    } else {
        int nSub = nIndex - 47;
        POINT posRow = ScalePoint(m_aPos[14] - m_aPos[2], TRUE);
        SIZE sizeRow = ScaleSize(m_aSize[14], TRUE);
        sizeRow.cx /= 2;
        posRow.x += nSub * sizeRow.cx;
        return MakeRectSize(posRow, sizeRow);
    }
}

// FUNCTION: DK4HD 0x14025b530
RECT CLetterSelectView::GetLetterButtonRect(int nIndex) const {
    SIZE size = { 13, 26 };
    RECT rc = GetLetterAreaRect();
    POINT pos = GetRectTopLeft(rc);
    pos.x += (ScaleInt(size.cx, TRUE) * 2) * (nIndex % 11);
    pos.y += ScaleInt((size.cy + (ScaleInt(20, TRUE) * size.cy) / 32) * (nIndex / 11), TRUE);
    size.cx *= 2;
    int nExpand = ScaleInt(3, TRUE);
    pos.x -= nExpand;
    pos.y -= nExpand;
    size = ScaleSize(size, TRUE);
    size.cx += nExpand * 2;
    size.cy += nExpand * 2;
    return MakeRectSize(pos, size);
}

// FUNCTION: DK4HD 0x14025b7f0
RECT CLetterSelectView::GetLetterAreaRect() const {
    RECT rcReact = ScaleRect(MakeRectSize(m_aPos[1] - m_aPos[0], m_aSize[1]), TRUE);
    return rcReact;
}

// FUNCTION: DK4HD 0x14025b9b0
int CTargetStringView::GetMaxLength() const {
    return CString::GetSize() - 1;
}

// FUNCTION: DK4HD 0x14025ba00
RECT CPlayerNameView::GetNameRect(ENameArea eArea) const {
    POINT pos = ScalePoint(m_aPos[eArea + 6] - m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[eArea + 6], TRUE);
    return MakeRectSize(pos, size);
}

// FUNCTION: DK4HD 0x14025bbb0
RECT CPlayerNameView::GetLabelRect(ENameArea eArea) const {
    POINT pos = ScalePoint(m_aPos[eArea + 3] - m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[eArea + 3], TRUE);
    return MakeRectSize(pos, size);
}

// FUNCTION: DK4HD 0x14025bd70
CView* CTextPadView::GetNextFocusView(CView* pStart, EFocusDir eDir) {
    CStraightViewSeeker cViewSeeker;
    return SeekFocusView(&cViewSeeker, pStart, eDir);
}

// FUNCTION: DK4HD 0x14025be50
int CTargetStringView::GetLength() const {
    return lstrlenA(CString::GetConstPtr());
}

// FUNCTION: DK4HD 0x14025bea0
int CLetterSelectView::GetStartIndex() const {
    int nStart = 0;
    if (m_pScrollBar->IsActive()) {
        nStart = m_pScrollBar->CScrollBar::GetPos() * 11;
    }
    return nStart;
}

// FUNCTION: DK4HD 0x14025bf90
void CTextPadView::InitTargetString(int nMaxLen, const char* pszInit) {
    m_pTargetString->CString::Create(nMaxLen + 1);
    m_pTargetString->SetText(pszInit);
}

// FUNCTION: DK4HD 0x14025c010
void CLetterSelectScrollView::LoadSurfaces(const RECT& rc) {
    POINT pos = ScalePoint(m_aPos[1] - m_aPos[2], TRUE);
    SIZE size = ScaleSize(m_aSize[1], TRUE);
    m_rcBar = MakeRectSize(pos, size);
    m_sizeArrow = *reinterpret_cast<const SIZE*>(&POS_ZERO);
    m_nBoxCapHeight = 0;
    m_nBoxMidHeight = ScaleSize(m_aSize[0], TRUE).cy;

    m_apSurf[7] = new CSurface();
    m_apSurf[7]->LoadFromFile("FirstGrp.dk4", 0x28, 0, 0);
    m_pBackSprite->LoadG1TEx("FirstGrp.dk4", 0x27, &m_rcBar, NULL, 0, 0);

    SIZE sizeFrame = GetRectSize(rc);
    int nCapHeight = ScaleSize(m_aSize[3], TRUE).cy;
    int nMidHeight = ScaleSize(m_aSize[4], TRUE).cy;
    if (nMidHeight <= sizeFrame.cy) {
        RECT rcUpper = { 0, 0, sizeFrame.cx, nCapHeight };
        RECT rcLower = { 0, sizeFrame.cy - nCapHeight, sizeFrame.cx, sizeFrame.cy };
        for (int y = nCapHeight; y < sizeFrame.cy - nCapHeight; y += nMidHeight) {
            RECT rc = { 0, y, sizeFrame.cx, y + nMidHeight };
            m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 0x25, &rc, NULL, 0, 0);
        }
        m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 0x24, &rcUpper, NULL, 0, 0);
        m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 0x26, &rcLower, NULL, 0, 0);
    } else {
        m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 0x25, NULL, NULL, 0, 0);
    }
}

// FUNCTION: DK4HD 0x14025c6a0
BOOL ShowTextPad(char* pszBuf, int nMaxLen, int nPriority, const POINT* pPos) {
    CTextPadView cTextPadView;
    return cTextPadView.Input(pszBuf, nMaxLen, nPriority, pPos);
}

// FUNCTION: DK4HD 0x14025c7b0
BOOL CTextPadView::Input(char* pszBuf, int nMaxLen, int nPriority, const POINT* pPos) {
    POINT posDefault = ScalePoint(m_aPos[0], TRUE);
    BOOL bRet = FALSE;
    POINT pos = (pPos != NULL) ? *pPos : posDefault;
    BOOL bCreated = Create(pos, nPriority);
    if (bCreated) {
        InitTargetString(nMaxLen, pszBuf);
        Open();
        Modal(-1);
        Close();
    }
    if (GetModalResult() == 0) {
        lstrcpyA(pszBuf, const_cast<char*>(m_pTargetString->CString::GetBuffer()));
        bRet = TRUE;
    }
    Release();
    return bRet;
}

// FUNCTION: DK4HD 0x14025cac0
BOOL CLetterSelectView::IsInLetterArea(const POINT& pos) const {
    return IsPointInRect(pos, GetLetterAreaRect());
}

// FUNCTION: DK4HD 0x14025cb70
BOOL CLetterSelectView::OnCancel() {
    g_Sound.PlaySe(0x10, 2, 1, 0.0f);
    HideLetters();
    WaitInputRelease();
    return TRUE;
}

// FUNCTION: DK4HD 0x14025cc00
void CLetterSelectView::OnClose() {
    CModelFlatSpriteView::OnClose();
    if (m_pScrollBar != NULL) {
        m_pScrollBar->OnClose();
    }
}

// FUNCTION: DK4HD 0x14025cce0
BOOL CLetterSelectView::OnKey(const DWORD* pKey) {
    if (m_pScrollBar != NULL && m_pScrollBar->IsEnable()) {
        if (*pKey & 0x200) {
            WaitInputRelease();
            m_pScrollBar->PageDown();
            return TRUE;
        }
        if (*pKey & 0x100) {
            WaitInputRelease();
            m_pScrollBar->PageUp();
            return TRUE;
        }
    }
    return CView::OnKey(pKey);
}

// FUNCTION: DK4HD 0x14025cdf0
BOOL CTargetStringView::OnLButtonDown(const POINT& pos) {
    int nPos = (pos.x - m_ptTextOrigin.x + GetScreenPos().x) / GetFontSize().cx;
    SetCaretPos((nPos / 2) * 2);
    return TRUE;
}

// FUNCTION: DK4HD 0x14025cf00
void CLetterSelectView::OnMouseMove(const POINT& pos) {
    (void)pos;
    m_bMouseMoved = TRUE;
}

// FUNCTION: DK4HD 0x14025cf80
void CLetterSelectView::OnOpen() {
    CModelFlatSpriteView::OnOpen();
    if (m_pScrollBar != NULL) {
        m_pScrollBar->OnOpen();
    }
}

// FUNCTION: DK4HD 0x14025d050
void CCaretSprite::ResetBlink() {
    SetVisible(TRUE);
    m_nBlinkCount = 0;
}

// FUNCTION: DK4HD 0x14025d0d0
void CPlayerNameView::SetFocusArea(ENameArea eArea) {
    if (eArea != NAME_AREA_NONE) {
        RECT rc = GetNameRect(eArea) + GetScreenPos();
        POINT ptExpand = { 6, 6 };
        ptExpand = ScalePoint(ptExpand, TRUE);
        RECT rcExpand = { -ptExpand.x, -ptExpand.y - 1, ptExpand.x, ptExpand.y - 1 };
        rc = rc + rcExpand;
        m_pMarker->Show(rc, static_cast<DWORD>(0xbca87c), static_cast<void*>(static_cast<CView*>(this)), 0x259);
    } else {
        m_pMarker->Release();
    }
}

// FUNCTION: DK4HD 0x14025d3d0
void CTargetStringView::SetText(const char* pszText) {
    CString::Set(pszText);
    DrawText();
    MoveCaretToEnd();
}

// FUNCTION: DK4HD 0x14025d440
void CLetterSelectView::SetKanjiGroup(const char* pszLabel) {
    if (m_pTextPad != NULL) {
        m_eKanjiIndex = m_pTextPad->FindIndex(pszLabel);
        if (m_pScrollBar->IsActive()) {
            m_pScrollBar->Close();
            m_pScrollBar->Release();
        }
        int nCount = m_pTextPad->GetKanjiString(m_eKanjiIndex, NULL, 0, -1);
        int nRows = (nCount + 10) / 11;
        if (nRows > 5) {
            POINT pos = ScalePoint(m_aPos[2] - m_aPos[0], TRUE);
            SIZE size = ScaleSize(m_aSize[2], TRUE);
            RECT rcScrollBar = MakeRectSize(pos, size);
            m_pScrollBar->Create(0, nRows, 5, 0, GetPriority(), rcScrollBar, 56, this);
            m_pScrollBar->Open();
        }
        DrawBackground();
        DrawLetters();
        Invalidate();
        int nVisible = ((nRows < 5) ? nRows : 5) * 11;
        if (nCount < 11) {
            nVisible = nCount;
        }
        CView* pChild = GetHeadChild();
        while (pChild != NULL) {
            intptr_t nId = pChild->GetId();
            if (nId >= 0 && nId < 55) {
                if (nId < nVisible) {
                    pChild->Open();
                } else {
                    pChild->Close();
                }
            }
            pChild = GetNextChild(pChild);
        }
    }
}
