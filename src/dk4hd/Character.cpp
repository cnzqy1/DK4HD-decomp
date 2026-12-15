#include "Character.h"

#include <string.h>

#include "dk4_types.h"
#include "dk4_globals.h"

// Minimal interfaces for external singletons (compatible with dk4_types.h / dk4_globals.h)
class CRingStringBuffer {
public:
    void* vftable;
    int32_t m_nUnk08;
    int32_t m_nIndex;
    char m_aszBuf[128][256];
    char* Format(const char* pszFormat, ...);
};

class CDk4Game {
public:
    int64_t m_pad00[15];
    int32_t m_bFairData;
    int32_t m_eScenario; // +0x7C
    int32_t m_pad80[6];
    BOOL IsSpecialScenario() const;
};
static_assert(offsetof(CDk4Game, m_eScenario) == 0x7C, "CDk4Game::m_eScenario");

class CItem {
public:
    int64_t m_pad00[8]; // 0x40
    int IsOwnedByPlayer() const; // 0x140128600
};
static_assert(sizeof(CItem) == 0x40, "CItem size");

class CItemElement {
public:
    void* m_vftable;
    CItem m_aItem[0xE7]; // +0x08
    CItem* GetItem(int eItem);
};
static_assert(offsetof(CItemElement, m_aItem) == 0x08, "CItemElement::m_aItem");

extern CItemElement* GetItemElement();                               // 0x1402a7e30

// External geometry helpers (AcrossGame.cpp / CatchGame.cpp / Base/Balloon.cpp)
extern RECT MakeRectSize(const POINT& pt, const POINT& size);        // 0x1400308a0
extern RECT ScaleRect(RECT rc, BOOL bScale);                         // 0x14002f050
extern RECT MakeRect(const POINT& ptLT, const POINT& ptRB);          // 0x1400306d0
extern SIZE MakeSize(int cx, int cy);                                // 0x1400360c0
extern SIZE GetRectSize(const RECT& rc);                             // 0x140035c20
extern POINT operator-(const POINT& a, const POINT& b);              // 0x14002c590
extern POINT ScalePoint(POINT pt, BOOL bScale);                      // 0x14002efa0
extern POINT& operator+=(POINT& pt, const POINT& rhs);               // 0x14006a970
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0

// 0x140530960
static const int s_anSeqPattern[24] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
    12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23
};

// 0x1405309c0
static const POINT s_ptZero = { 0, 0 };

// 0x1405309c8
static const SIZE s_sizeDefault = { 112, 96 };

struct SAction12Data {
    int nInterval;
    int nCount;
    int anPattern[18];
};

// 0x140531350
static const SAction12Data s_aAction12[48] = {
    { 6, 5, { 0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 2, 3, 2, 1, 0, 4, 5, 5, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 18, { 0, 1, 2, 0, 1, 2, 0, 3, 3, 4, 5, 6, 4, 5, 6, 4, 5, 6 } },
    { 6, 5, { 0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 0, 1, 0, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 6, { 0, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 5, { 0, 1, 2, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 11, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 13, { 0, 1, 2, 3, 4, 5, 6, 6, 7, 8, 9, 10, 11, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 12, { 0, 1, 2, 0, 1, 2, 0, 3, 4, 5, 6, 5, 0, 0, 0, 0, 0, 0 } },
    { 6, 8, { 0, 1, 2, 1, 2, 3, 4, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 11, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 17, { 0, 1, 1, 1, 0, 0, 1, 1, 2, 3, 0, 4, 5, 6, 7, 6, 7, 0 } },
    { 6, 9, { 0, 1, 0, 1, 2, 3, 4, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 11, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 4, { 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 11, { 0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 13, { 0, 0, 1, 2, 3, 2, 4, 5, 6, 7, 6, 8, 8, 0, 0, 0, 0, 0 } },
    { 3, 11, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 12, { 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0 } },
    { 6, 11, { 0, 1, 2, 5, 0, 1, 2, 5, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 17, { 0, 1, 2, 3, 4, 5, 6, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0 } },
    { 6, 14, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 0, 0, 0, 0 } },
    { 6, 9, { 0, 1, 2, 3, 4, 5, 6, 1, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 6, { 0, 1, 2, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 13, { 0, 1, 2, 2, 2, 3, 2, 5, 4, 5, 4, 2, 2, 0, 0, 0, 0, 0 } },
    { 6, 7, { 0, 0, 1, 2, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 10, { 0, 1, 2, 3, 4, 5, 6, 7, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 0, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
};

// 0x140532250
static const int s_aanAction23Pattern[4][11] = {
    { 0, 1, 2, 3, 4, 5, 11, 12, 12, 13, 13 },
    { 0, 1, 2, 3, 4, 5, 14, 15, 15, 16, 16 },
    { 0, 1, 2, 3, 4, 5, 12, 13, 13, 14, 14 },
    { 0, 1, 2, 3, 4, 5, 10, 11, 11, 12, 12 },
};

struct SActionInfo {
    int nInterval;
    int nCount;
    int nPlayState;
};

// 0x140532330
static const SActionInfo s_aActionInfo[36] = {
    { 1, 1, 0 },
    { 6, 4, 2 },
    { 6, 12, 2 },
    { 6, 16, 2 },
    { 6, 5, 2 },
    { 6, 4, 2 },
    { 6, 7, 2 },
    { 3, 11, 2 },
    { 6, 8, 2 },
    { 4, 4, 2 },
    { 4, 8, 2 },
    { 4, 6, 2 },
    { 6, 1, 2 },
    { 6, 8, 2 },
    { 6, 9, 2 },
    { 6, 7, 2 },
    { 6, 7, 2 },
    { 1, 1, 2 },
    { 6, 8, 2 },
    { 3, 11, 2 },
    { 3, 11, 0 },
    { 3, 11, 2 },
    { 3, 11, 0 },
    { 3, 11, 0 },
    { 3, 31, 0 },
    { 4, 13, 0 },
    { 6, 6, 0 },
    { 4, 8, 0 },
    { 6, 6, 0 },
    { 4, 8, 2 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

// 0x1405324e0
static const int s_aanActionPattern[36][16] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 1, 2, 2, 2, 2, 2, 1, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 },
    { 0, 1, 2, 3, 4, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 6, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 7, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 0, 5, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 2, 3, 4, 3, 2, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 11, 12, 12, 13, 13, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 11, 12, 12, 13, 13, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 8, 9, 8, 0, 0, 0 },
    { 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 8, 7, 8, 8, 9, 7, 8, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

static BOOL GetSubIndexExtra(int* pnIndex, int nCharaID, int nAction);
static BOOL GetSubIndexOther(int* pnIndex, int nCharaID, int nAction);
static BOOL GetSubIndexMain(int* pnIndex, int nCharaID, int nAction);
static BOOL GetSubIndexShip(int* pnIndex, int nCharaID, int nAction);
static int GetSpecialPatternCount(int nSpecialKind);
static int GetSurfaceIndex(int nCharaID, int* pnAction);
static int GetCharaFileIndex(int nCharaID);
CItem* GetItem(int nItemID);

// FUNCTION: DK4HD 0x14006efd0
CAnimeSprite::CAnimeSprite() {
    m_pSurface = NULL;
    m_pnPatternTable = NULL;
    Init();
}

// FUNCTION: DK4HD 0x14006f060
CCharacter::CCharacter() {
    m_nCharaID = 0x38;
    m_nAction = 0x1F;
    m_nFlip = 0;
    m_nSavedPlayState = 0;
    m_sizeFrame = s_sizeDefault;
}

// FUNCTION: DK4HD 0x14006f120
CCharacterManager::CCharacterManager() {
    m_nCount = 0;
    for (int i = 0; i < 0x37; ++i) {
        m_apChara[i] = NULL;
        m_anCharaID[i] = 0x38;
    }
}

// FUNCTION: DK4HD 0x14006f1d0
CAnimeSprite::~CAnimeSprite() {
}

// FUNCTION: DK4HD 0x14006f220
CCharacter::~CCharacter() {
}

// FUNCTION: DK4HD 0x14006f270
CCharacterManager::~CCharacterManager() {
}

// FUNCTION: DK4HD 0x14006f3e0
void CCharacter::SetAction(int nAction) {
    if (m_nAction != nAction) {
        m_nAction = nAction;
        Init();
        if (!LoadSurface()) {
            m_nAction = 0;
            LoadSurface();
        }
        SetActionPattern();
        m_nSavedPlayState = m_nPlayState;
    }
}

// FUNCTION: DK4HD 0x14006f4a0
void CCharacter::Create(int nCharaID, int nPriority) {
    m_nCharaID = nCharaID;
    if (m_nCharaID >= 0 && m_nCharaID < 0x37) {
        if (!IsVisible()) {
            CAnimeSprite::Attach(ScaleRect(MakeRectSize(s_ptZero, *reinterpret_cast<const POINT*>(&s_sizeDefault)), TRUE), nPriority);
            SetAction(0);
        }
        SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x14006f650
CCharacter* CCharacterManager::CreateAt(int nIndex, int nCharaID, int nPriority) {
    if (nIndex >= 0 && nIndex < m_nCount) {
        if (m_anCharaID[nIndex] != 0x38) {
            m_apChara[nIndex]->Destroy();
        }
        m_apChara[nIndex]->Create(nCharaID, nPriority);
        m_anCharaID[nIndex] = nCharaID;
        return m_apChara[nIndex];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14006f740
CCharacter* CCharacterManager::AllocCharacter(int nCharaID, int nPriority) {
    int nSlot = -1;
    int i;
    for (i = 0; i < m_nCount; ++i) {
        if (m_anCharaID[i] == nCharaID) {
            nSlot = i;
            break;
        }
    }
    if (nSlot == -1) {
        for (i = 0; i < m_nCount; ++i) {
            if (m_anCharaID[i] == 0x38) {
                nSlot = i;
                break;
            }
        }
    }
    return CreateAt(nSlot, nCharaID, nPriority);
}

// FUNCTION: DK4HD 0x14006f860
void CCharacter::Destroy() {
    m_nCharaID = 0x38;
    m_nAction = 0x1F;
    CAnimeSprite::Destroy();
}

// FUNCTION: DK4HD 0x14006f8c0
void CAnimeSprite::Update() {
    if (m_nPlayState != 1) {
        if (++m_nTick >= m_nFrameInterval) {
            ++m_nFrameIndex;
            m_nTick = 0;
            if (m_nStopFrame == m_nFrameIndex) {
                m_nPlayState = 1;
            } else if (m_nFrameIndex >= m_nFrameCount) {
                if (m_nPlayState == 2) {
                    m_nFrameIndex = 0;
                    if (m_nStopFrame == m_nFrameIndex) {
                        m_nPlayState = 1;
                    }
                } else {
                    --m_nFrameIndex;
                    m_nPlayState = 1;
                }
            }
            SetPattern(m_pnPatternTable[m_nFrameIndex], m_nDivCount);
        }
    }
}

// FUNCTION: DK4HD 0x14006fa40
static int GetSurfaceIndex(int nCharaID, int* pnAction) {
    int nAction = *pnAction;
    if (*pnAction == 0x16) {
        nAction = 0x13;
    } else if (*pnAction == 0x17) {
        nAction = 0x15;
    }
    int nIndex = 0;
    BOOL bFound = TRUE;
    if (nCharaID < 0x27) {
        bFound = GetSubIndexMain(&nIndex, nCharaID, nAction);
    } else if (nCharaID < 0x31) {
        bFound = GetSubIndexExtra(&nIndex, nCharaID, nAction);
    } else if (nCharaID < 0x33) {
        bFound = GetSubIndexShip(&nIndex, nCharaID, nAction);
    } else {
        bFound = GetSubIndexOther(&nIndex, nCharaID, nAction);
    }
    if (!bFound) {
        *pnAction = 0;
    }
    return nIndex;
}

// FUNCTION: DK4HD 0x14006fb90
static int GetCharaFileIndex(int nCharaID) {
    if (nCharaID < 0x27) {
        return nCharaID;
    } else if (nCharaID < 0x31) {
        return 0x27;
    } else if (nCharaID < 0x33) {
        return 0x28;
    } else if (nCharaID < 0x37) {
        return 0x29;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14006fbf0
int CharaIDToPersonID(int nCharaID) {
    if (nCharaID < 0x27) {
        return nCharaID;
    } else {
        switch (nCharaID) {
        case 0x27:
            return 0x27;
        case 0x29:
            return 0x2A;
        case 0x2A:
            return 0x2C;
        case 0x2B:
            return 0x2D;
        case 0x2C:
            return 0x34;
        case 0x2D:
            return 0x36;
        case 0x2E:
            return 0x48;
        case 0x33:
            return 0xB2;
        case 0x34:
            return 0xD6;
        case 0x35:
            return 0x59;
        }
    }
    return 0xEC;
}

// FUNCTION: DK4HD 0x14006fd20
CCharacter* CCharacterManager::GetCharacterByIndex(int nIndex) {
    if (m_anCharaID[nIndex] != 0x38) {
        return m_apChara[nIndex];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14006fd60
CCharacter* CCharacterManager::GetCharacter(int nCharaID) {
    for (int i = 0; i < m_nCount; ++i) {
        if (m_anCharaID[i] == nCharaID) {
            return m_apChara[i];
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14006fdf0
CCharacter* CCharacterManager::GetCharacterByPerson(int nPersonID) {
    return GetCharacter(PersonIDToCharaID(nPersonID));
}

// FUNCTION: DK4HD 0x14006fe40
CItem* GetItem(int nItemID) {
    return GetItemElement()->GetItem(nItemID);
}

// FUNCTION: DK4HD 0x14006fe80
CItem* CItemElement::GetItem(int eItem) {
    return &m_aItem[eItem];
}

// FUNCTION: DK4HD 0x14006feb0
int PersonIDToCharaID(int nPersonID) {
    if (nPersonID < 0x27) {
        if (nPersonID == 5 && !g_Dk4Game.IsSpecialScenario()) {
            return 0x28;
        }
        return nPersonID;
    } else {
        switch (nPersonID) {
        case 0x27:
            return 0x27;
        case 0x2A:
            return 0x29;
        case 0x2C:
            return 0x2A;
        case 0x2D:
            return 0x2B;
        case 0x34:
            return 0x2C;
        case 0x36:
            return 0x2D;
        case 0x48:
            return 0x2E;
        case 0xB2:
            return 0x33;
        case 0xD6:
            return 0x34;
        case 0x59:
            return 0x35;
        default:
            if (nPersonID < 0x62 || nPersonID == 0xC0 || (nPersonID >= 0xC7 && nPersonID <= 0xC9)) {
                return 0x30;
            }
            break;
        }
    }
    return 0x38;
}

// FUNCTION: DK4HD 0x140070120
int GetSpecialKindFromPerson(int nPersonID) {
    switch (nPersonID) {
    case 3:
    case 0x19:
        return 0;
    case 5:
    case 6:
    case 0x0D:
        return 1;
    case 0x1C:
        return 2;
    case 0x0E:
    case 0x12:
    case 0x17:
        return 5;
    case 1:
    case 4:
    case 0x14:
    case 0x1E:
        return 6;
    case 9:
        return 7;
    case 0x11:
        return 8;
    case 0x0A:
    case 0x0F:
        return 4;
    case 0x0C:
    case 0x13:
    case 0x18:
    case 0x1F:
        return 3;
    case 0x21:
        return 9;
    case 0x25:
        return 10;
    }
    return 12;
}

// FUNCTION: DK4HD 0x140070260
static int GetSpecialPatternCount(int nSpecialKind) {
    int acnPatternTotal[11] = {
        0x0C, 0x14, 0x0C, 0x10, 0x11, 0x15, 0x10, 0x0C, 0x1F, 0x11, 0x15
    };
    return acnPatternTotal[nSpecialKind];
}

// FUNCTION: DK4HD 0x140070350
CRect CAnimeSprite::GetSrcRect() const {
    return m_rcSrc;
}

// FUNCTION: DK4HD 0x140070390
void CAnimeSprite::Init() {
    m_nPlayState = 0;
    m_nTick = 0;
    m_nFrameIndex = 0;
    m_nFrameCount = 0;
    m_nDivCount = 1;
    m_nFrameInterval = 1;
    m_nStopFrame = 0xFFFF;
}

// FUNCTION: DK4HD 0x140070410
void CAnimeSprite::Attach(const RECT& rcDest, int nPriority) {
    CModelFlatSprite::Attach(rcDest, nPriority, NULL);
}

// FUNCTION: DK4HD 0x140070470
void CCharacterManager::Create(int nCount) {
    m_nCount = (nCount < 0x37) ? nCount : 0x37;
    for (int i = 0; i < m_nCount; ++i) {
        m_apChara[i] = new CCharacter();
        m_anCharaID[i] = 0x38;
    }
}

// FUNCTION: DK4HD 0x140070590
BOOL CDk4Game::IsSpecialScenario() const {
    return m_eScenario >= 4;
}

// FUNCTION: DK4HD 0x1400705f0
BOOL HasSpecialAttack(int nPersonID) {
    return GetSpecialKindFromPerson(nPersonID) != 12;
}

// FUNCTION: DK4HD 0x140070650
void CCharacter::ShowAt(const POINT& pt) {
    if (!IsDrawable()) {
        SetVisible(TRUE);
    }
    SetPos(pt);
}

// FUNCTION: DK4HD 0x1400706d0
void CCharacter::ShowAt(int x, int y) {
    ShowAt(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize(x, y))));
}

// FUNCTION: DK4HD 0x140070740
void CAnimeSprite::ReleasePatternTable() {
    if (m_pnPatternTable != NULL) {
        delete[] m_pnPatternTable;
        m_pnPatternTable = NULL;
    }
}

// FUNCTION: DK4HD 0x1400707b0
void CCharacter::Resume() {
    m_nStopFrame = 0xFFFF;
    m_nPlayState = m_nSavedPlayState;
}

// FUNCTION: DK4HD 0x1400707e0
void CCharacter::Restart() {
    m_nTick = 0;
    m_nFrameIndex = 0;
    Resume();
}

// FUNCTION: DK4HD 0x140070840
static BOOL GetSubIndexExtra(int* pnIndex, int nCharaID, int nAction) {
    switch (nAction) {
    case 0:
        *pnIndex = 0;
        break;
    case 0x11:
        *pnIndex = 1;
        break;
    case 0x12:
        *pnIndex = 2;
        break;
    case 0x13:
        *pnIndex = 3;
        break;
    case 0x18:
        *pnIndex = 5;
        break;
    case 0x15:
        switch (nCharaID) {
        case 0x28:
        case 0x2A:
        case 0x2B:
        case 0x2C:
        case 0x2D:
            *pnIndex = 4;
            break;
        default:
            *pnIndex = 3;
            break;
        }
        break;
    default:
        *pnIndex = (nCharaID - 0x27) * 6;
        return FALSE;
    }
    *pnIndex = (nCharaID - 0x27) * 6 + *pnIndex;
    return TRUE;
}

// FUNCTION: DK4HD 0x1400709e0
void CCharacter::SetAction12Pattern() {
    int nIdx = m_nCharaID;
    if (m_nCharaID == 0x1E && GetItem(0x14)->IsOwnedByPlayer()) {
        nIdx = 0x27;
    }
    m_nFrameInterval = s_aAction12[nIdx].nInterval;
    m_nFrameCount = s_aAction12[nIdx].nCount;
    SetPatternTable(s_aAction12[nIdx].anPattern);
}

// FUNCTION: DK4HD 0x140070ad0
void CCharacter::SetActionPattern() {
    if (m_nCharaID == 0x36) {
        int anMouse[5] = { 0, 1, 2, 3, 4 };
        m_nFrameInterval = 3;
        m_nPlayState = 2;
        m_nFrameCount = 5;
        SetPatternTable(anMouse);
    } else {
        m_nFrameInterval = s_aActionInfo[m_nAction].nInterval;
        m_nPlayState = s_aActionInfo[m_nAction].nPlayState;
        if (m_nAction == 0x0C) {
            SetAction12Pattern();
        } else if (m_nAction == 0x14) {
            SetSpecialPattern();
        } else if (m_nAction == 0x15) {
            SetAction21Pattern();
        } else if (m_nAction == 0x17) {
            SetAction23Pattern();
        } else if (m_nAction == 0x18) {
            m_nFrameCount = 0x1F;
            int anDamageEmilio[31] = {
                0, 0, 0, 0, 0, 0,
                1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                11, 12, 13, 14, 15, 16, 17, 18, 19, 18,
                19, 20, 21, 22, 23
            };
            SetPatternTable(anDamageEmilio);
        } else {
            m_nFrameCount = s_aActionInfo[m_nAction].nCount;
            SetPatternTable(s_aanActionPattern[m_nAction]);
        }
    }
}

// FUNCTION: DK4HD 0x140070f40
void CAnimeSprite::SetPatternTable(const int* pnTable) {
    ReleasePatternTable();
    m_pnPatternTable = new int[m_nFrameCount];
    memmove(m_pnPatternTable, pnTable, sizeof(int) * m_nFrameCount);
}

// FUNCTION: DK4HD 0x140071000
void CCharacter::UpdateSrcDestRect() {
    SIZE size = s_sizeDefault;
    switch (m_nAction) {
    case 0x14:
        switch (m_nCharaID) {
        case 1:
        case 4:
        case 0x0A:
        case 0x0F:
        case 0x11:
        case 0x14:
        case 0x1E:
            size = MakeSize(0x100, 0x60);
            SetSrcRect(MakeRect(s_ptZero, *reinterpret_cast<const POINT*>(&size)));
            break;
        case 0x21:
            size = MakeSize(0x100, 0xB0);
            SetSrcRect(MakeRect(s_ptZero, *reinterpret_cast<const POINT*>(&size)));
            break;
        default:
            size = MakeSize(0x70, 0x60);
            SetSrcRect(MakeRect(s_ptZero, *reinterpret_cast<const POINT*>(&size)));
            break;
        }
        break;
    case 0x18: {
        size = MakeSize(0x100, 0xB0);
        SetSrcRect(MakeRect(s_ptZero, *reinterpret_cast<const POINT*>(&size)));
        POINT pos = CModelFlatSprite::GetPos();
        pos += ScalePoint(*reinterpret_cast<const POINT*>(&m_sizeFrame) - *reinterpret_cast<const POINT*>(&size), TRUE);
        SetDestRect(MakeRectSize(pos, ScalePoint(*reinterpret_cast<const POINT*>(&size), TRUE)));
        break;
    }
    default:
        if (m_nCharaID == 0x36) {
            size = MakeSize(0x70, 0x40);
            SetSrcRect(MakeRect(s_ptZero, *reinterpret_cast<const POINT*>(&size)));
        } else {
            SetSrcRect(MakeRect(s_ptZero, *reinterpret_cast<const POINT*>(&s_sizeDefault)));
        }
        break;
    }
    POINT pos = CModelFlatSprite::GetPos();
    if (m_nFlip == 0) {
        pos += ScalePoint(*reinterpret_cast<const POINT*>(&m_sizeFrame) - *reinterpret_cast<const POINT*>(&size), TRUE);
    }
    SetDestRect(MakeRectSize(pos, ScalePoint(*reinterpret_cast<const POINT*>(&size), TRUE)));
    m_sizeFrame = size;
}

// FUNCTION: DK4HD 0x140071670
static BOOL GetSubIndexOther(int* pnIndex, int nCharaID, int nAction) {
    switch (nAction) {
    case 0:
        *pnIndex = 0;
        break;
    case 0x12:
        *pnIndex = 1;
        break;
    case 0x19:
    case 0x1A:
    case 0x1D:
        *pnIndex = 2;
        break;
    case 0x1B:
    case 0x1C:
        *pnIndex = 3;
        break;
    default:
        *pnIndex = (nCharaID - 0x33) * 4;
        return FALSE;
    }
    *pnIndex += (nCharaID - 0x33) * 4;
    return TRUE;
}

// FUNCTION: DK4HD 0x1400717b0
static BOOL GetSubIndexMain(int* pnIndex, int nCharaID, int nAction) {
    if (nAction == 0x15) {
        *pnIndex = 0x13;
        return TRUE;
    }
    if (nAction == 0x14 && !HasSpecialAttack(CharaIDToPersonID(nCharaID))) {
        return FALSE;
    }
    if (nCharaID == 0x1E && nAction == 0x0C && GetItem(0x14)->IsOwnedByPlayer()) {
        *pnIndex = 0x15;
        return TRUE;
    }
    if (nAction >= 0x18) {
        return FALSE;
    }
    *pnIndex = nAction;
    return TRUE;
}

// FUNCTION: DK4HD 0x1400718a0
static BOOL GetSubIndexShip(int* pnIndex, int nCharaID, int nAction) {
    switch (nAction) {
    case 0:
        *pnIndex = 0;
        break;
    case 0x12:
        *pnIndex = 1;
        break;
    case 0x13:
        *pnIndex = 2;
        break;
    default:
        *pnIndex = (nCharaID - 0x31) * 3;
        return FALSE;
    }
    *pnIndex = (nCharaID - 0x31) * 3 + *pnIndex;
    return TRUE;
}

// FUNCTION: DK4HD 0x140071970
void CCharacter::SetGratSwordPattern() {
    int s_anGratSword[14] = {
        0, 1, 2, 3, 4, 11, 11, 12, 13, 11, 12, 13, 13, 13
    };
    m_nFrameCount = 14;
    SetPatternTable(s_anGratSword);
}

// FUNCTION: DK4HD 0x140071aa0
void CAnimeSprite::SetFrame(int nFrame) {
    if (nFrame >= 0 && nFrame < m_nFrameCount) {
        m_nFrameIndex = nFrame;
        m_nTick = 0;
        SetPattern(m_pnPatternTable[m_nFrameIndex], m_nDivCount);
    }
}

// FUNCTION: DK4HD 0x140071b40
void CCharacter::SetFlip(int nFlip) {
    if (m_nFlip != nFlip) {
        m_nFlip = nFlip;
        LoadSurface();
    }
}

// FUNCTION: DK4HD 0x140071bb0
void CCharacter::SetAction21Pattern() {
    switch (m_nCharaID) {
    case 0x28:
    case 0x2A:
    case 0x2C:
        m_nFrameCount = 14;
        break;
    case 0x2B:
        m_nFrameCount = 12;
        break;
    case 0x2D:
        m_nFrameCount = 10;
        break;
    default:
        m_nFrameCount = 11;
        break;
    }
    SetPatternTable(s_anSeqPattern);
}

// FUNCTION: DK4HD 0x140071c80
void CCharacter::SetAction23Pattern() {
    int nType = 0;
    switch (m_nCharaID) {
    case 0x28:
    case 0x2A:
    case 0x2C:
        nType = 1;
        break;
    case 0x2B:
        nType = 2;
        break;
    case 0x2D:
        nType = 3;
        break;
    }
    m_nFrameCount = 11;
    SetPatternTable(s_aanAction23Pattern[nType]);
}

// FUNCTION: DK4HD 0x140071d60
void CCharacter::SetSpecialPattern() {
    int s_anPushingCounter[16] = {
        0, 1, 2, 2, 2, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
    };
    int s_anSpecialEmilio[31] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 13, 14,
        14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 15
    };
    int s_anSpecialSher[21] = {
        0, 1, 2, 2, 3, 2, 1, 0, 0, 4, 0, 1, 2, 2, 3, 5, 6, 7, 8, 9, 10
    };
    m_nFrameCount = GetSpecialPatternCount(GetSpecialKindFromPerson(m_nCharaID));
    const int* pnPattern = s_anSeqPattern;
    switch (GetSpecialKindFromPerson(m_nCharaID)) {
    case 3:
        pnPattern = s_anPushingCounter;
        break;
    case 8:
        pnPattern = s_anSpecialEmilio;
        break;
    case 10:
        pnPattern = s_anSpecialSher;
        break;
    }
    SetPatternTable(pnPattern);
}

// FUNCTION: DK4HD 0x140072230
void CCharacter::SetSpecialDamagePattern(int nSpecialKind) {
    int s_anTreeStab[5][12] = {
        { 0, 0, 0, 11, 11, 11, 12, 11, 12, 13, 13, 13 },
        { 0, 0, 1, 12, 12, 12, 13, 12, 13, 14, 14, 14 },
        { 0, 0, 0, 14, 14, 14, 15, 14, 15, 16, 16, 16 },
        { 0, 0, 0, 10, 10, 10, 11, 10, 11, 12, 12, 12 },
        { 0, 0, 0, 11, 11, 11, 12, 11, 12, 13, 13, 13 },
    };
    int s_anTreeStab2[5][20] = {
        { 0, 0, 0, 0, 0, 11, 11, 11, 12, 11, 11, 12, 16, 17, 11, 11, 11, 11, 12, 13 },
        { 0, 0, 0, 0, 1, 12, 12, 12, 13, 12, 12, 13, 17, 18, 12, 12, 12, 12, 13, 14 },
        { 0, 0, 0, 0, 0, 14, 14, 14, 15, 14, 14, 15, 19, 20, 14, 14, 14, 14, 15, 16 },
        { 0, 0, 0, 0, 0, 10, 10, 10, 11, 10, 10, 11, 14, 15, 10, 10, 10, 10, 11, 12 },
        { 0, 0, 0, 0, 0, 11, 11, 11, 12, 11, 11, 12, 12, 12, 11, 11, 11, 11, 12, 13 },
    };
    int s_anPushingCounter[5][16] = {
        { 0, 1, 2, 3, 4, 5, 6, 7, 19, 20, 21, 21, 21, 21, 22, 23 },
        { 0, 1, 2, 3, 4, 5, 6, 20, 21, 22, 23, 23, 23, 23, 24, 25 },
        { 0, 22, 23, 1, 2, 3, 4, 5, 24, 25, 26, 26, 26, 26, 27, 28 },
        { 0, 1, 2, 3, 4, 5, 6, 6, 17, 18, 10, 10, 10, 10, 11, 12 },
        { 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8, 8, 8, 11, 12, 13 },
    };
    int s_anAfterImage[5][17] = {
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 12, 13, 13, 13, 13, 18 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 12, 13, 14, 14, 14, 14, 19 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 15, 16, 16, 16, 16, 21 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 11, 12, 12, 12, 12, 16 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 12, 13, 13, 13, 13, 11 },
    };
    int s_anFeint[5][21] = {
        { 0, 0, 24, 25, 24, 26, 27, 26, 27, 26, 28, 29, 26, 30, 30, 26, 11, 11, 11, 12, 13 },
        { 0, 1, 26, 27, 26, 28, 29, 28, 29, 28, 30, 31, 28, 32, 32, 28, 12, 12, 12, 13, 14 },
        { 0, 0, 29, 30, 29, 31, 32, 31, 32, 31, 33, 34, 31, 35, 35, 31, 14, 14, 14, 15, 16 },
        { 0, 1, 4, 18, 4, 5, 19, 5, 19, 5, 5, 19, 5, 20, 20, 4, 10, 10, 10, 11, 12 },
        { 0, 0, 10, 10, 10, 9, 10, 9, 10, 10, 9, 10, 10, 10, 9, 10, 11, 11, 11, 12, 13 },
    };
    int s_anPierce[5][16] = {
        { 0, 0, 0, 0, 0, 14, 15, 11, 11, 11, 12, 11, 11, 12, 13, 13 },
        { 0, 0, 0, 0, 1, 15, 16, 12, 12, 12, 13, 12, 12, 13, 14, 14 },
        { 0, 0, 0, 0, 0, 17, 18, 14, 14, 14, 15, 14, 14, 15, 16, 16 },
        { 0, 0, 0, 0, 0, 9, 13, 10, 10, 10, 11, 10, 10, 11, 12, 12 },
        { 0, 0, 0, 0, 0, 12, 12, 11, 11, 11, 12, 11, 11, 12, 13, 13 },
    };
    int s_anDonia[5][17] = {
        { 0, 0, 24, 24, 25, 24, 25, 24, 24, 26, 27, 11, 12, 16, 11, 12, 13 },
        { 0, 0, 26, 26, 27, 26, 27, 26, 26, 28, 29, 12, 13, 17, 12, 13, 14 },
        { 0, 0, 29, 29, 30, 29, 30, 29, 29, 31, 32, 14, 15, 16, 14, 15, 16 },
        { 0, 0, 4, 4, 18, 4, 18, 4, 4, 5, 19, 10, 11, 12, 10, 11, 12 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 12, 13, 13, 13, 13, 11 },
    };
    int s_anSher[5][21] = {
        { 0, 1, 2, 3, 4, 31, 32, 33, 34, 34, 35, 34, 34, 36, 36, 37, 38, 37, 38, 39, 39 },
        { 0, 1, 2, 3, 4, 33, 34, 35, 36, 36, 37, 36, 36, 38, 38, 39, 40, 39, 40, 41, 41 },
        { 0, 1, 2, 3, 4, 36, 37, 38, 39, 39, 40, 39, 39, 41, 41, 42, 43, 42, 43, 44, 44 },
        { 0, 1, 2, 3, 4, 21, 22, 23, 24, 24, 25, 24, 24, 26, 26, 27, 28, 27, 28, 29, 29 },
        { 0, 0, 10, 10, 10, 9, 10, 9, 10, 10, 9, 10, 10, 10, 9, 10, 11, 11, 11, 12, 13 },
    };
    int nType = 0;
    switch (m_nCharaID) {
    case 0x27:
    case 0x29:
    case 0x2E:
    case 0x30:
        nType = 0;
        break;
    case 0x2B:
        nType = 1;
        break;
    case 0x28:
    case 0x2A:
    case 0x2C:
        nType = 2;
        break;
    case 0x2D:
        nType = 3;
        break;
    default:
        nType = 4;
        break;
    }
    m_nFrameCount = GetSpecialPatternCount(nSpecialKind);
    switch (nSpecialKind) {
    case 0:
    case 2:
    case 7:
        SetPatternTable(s_anTreeStab[nType]);
        break;
    case 1:
        SetPatternTable(s_anTreeStab2[nType]);
        break;
    case 3:
        SetPatternTable(s_anPushingCounter[nType]);
        break;
    case 4:
        SetPatternTable(s_anAfterImage[nType]);
        break;
    case 5:
        SetPatternTable(s_anFeint[nType]);
        break;
    case 6:
        SetPatternTable(s_anPierce[nType]);
        break;
    case 9:
        SetPatternTable(s_anDonia[nType]);
        break;
    case 10:
        SetPatternTable(s_anSher[nType]);
        break;
    }
}

// FUNCTION: DK4HD 0x140074b10
void CCharacter::Pause() {
    m_nSavedPlayState = m_nPlayState;
    m_nPlayState = 1;
}

// FUNCTION: DK4HD 0x140074b40
void CCharacter::StopAtFrame(int nFrame) {
    if (nFrame >= 0 && nFrame < m_nFrameCount) {
        m_nStopFrame = nFrame;
    } else {
        m_nStopFrame = m_nFrameCount - 1;
    }
    m_nSavedPlayState = m_nPlayState;
}

// FUNCTION: DK4HD 0x140074bb0
BOOL CCharacter::LoadSurface() {
    const char* pszFile = g_RingStringBuffer.Format("Chara%02d.DK4", GetCharaFileIndex(m_nCharaID));
    if (m_pSurface != NULL) {
        m_pSurface->Release();
        delete m_pSurface;
        m_pSurface = NULL;
    }
    m_pSurface = new CSurface();
    if (!m_pSurface->LoadFromFile(pszFile, GetSurfaceIndex(m_nCharaID, &m_nAction), m_nFlip, 0)) {
        m_pSurface->LoadFromFile(pszFile, 0, m_nFlip, 0);
    }
    CSurfaceBase_SetColorKeyPoint(m_pSurface, &s_ptZero, -1);
    UpdateSrcDestRect();
    int nHeight = GetRectSize(GetSrcRect()).cy;
    m_nDivCount = m_pSurface->GetSize().cy / nHeight;
    return m_nDivCount > 0;
}

// FUNCTION: DK4HD 0x140074f00
void CAnimeSprite::Destroy() {
    ReleasePatternTable();
    if (m_pSurface != NULL) {
        m_pSurface->Release();
        delete m_pSurface;
        m_pSurface = NULL;
    }
    Detach();
}

// FUNCTION: DK4HD 0x140074fe0
void CCharacterManager::Destroy() {
    for (int i = 0; i < m_nCount; ++i) {
        if (m_apChara[i] != NULL) {
            m_apChara[i]->Destroy();
            delete m_apChara[i];
            m_apChara[i] = NULL;
        }
    }
}
