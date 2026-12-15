#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

struct SDollFlags {
    static DWORD BitMask(int nBit);     // 0x14006d690
    BOOL Get(int nBit) const;           // 0x14006e120
    BOOL Toggle(int nBit);              // 0x14006e9f0
    void Set(int nBit, BOOL bVal);      // 0x14006ed40

    DWORD m_dwFlags;                    // +0x00
};
static_assert(sizeof(SDollFlags) == 4, "SDollFlags size");

class CDollSprite : public CModelFlatSprite {
public:
    CDollSprite(const POINT& ptCoord);  // 0x14006a240
    virtual ~CDollSprite();             // 0x14006a740
    virtual void Update();              // 0x14006dcd0
    virtual CSurfaceBase* GetSurface(); // 0x14006e190

    BOOL Create(int nG1tIdx);           // 0x14006ccf0
    void Release();                     // 0x14006d510
    const POINT& GetCoord() const { return m_ptCoord; } // 0x14006e100
    BOOL IsCaught() const { return GetFlag(0); }         // 0x14006e270
    BOOL IsCelebrating() const { return GetFlag(3); }    // 0x14006e2b0
    BOOL GetFlag(int nBit) const { return m_Flags.Get(nBit); } // 0x14006e2f0
    BOOL IsAdjacentTo(const POINT& ptCoord) const;       // 0x14006e3f0
    void MoveTo(const POINT& ptCoord);  // 0x14006e4b0
    void Reset();                       // 0x14006e7f0
    void ToggleFlag(int nBit) { m_Flags.Toggle(nBit); }  // 0x14006e9a0
    void SetCaught() { SetFlag(0, TRUE); }               // 0x14006ea60
    void StartCelebrate();              // 0x14006ebe0
    void SetFlag(int nBit, BOOL bVal) { m_Flags.Set(nBit, bVal); } // 0x14006ece0
    void CalcTargetPos();               // 0x14006edd0
    void SnapToTarget();                // 0x14006eed0

    SIZE m_size;                        // +0x50
    POINT m_ptInitCoord;                // +0x58
    SDollFlags m_Flags;                 // +0x60
    int m_nMoveFrame;                   // +0x64
    POINT m_ptCoord;                    // +0x68
    POINT m_ptTargetPos;                // +0x70
    CSurface* m_pSurfNormal;            // +0x78
    CSurface* m_pSurfFlip;              // +0x80
};
static_assert(sizeof(CDollSprite) == 0x88, "CDollSprite size");
static_assert(offsetof(CDollSprite, m_size) == 0x50, "CDollSprite::m_size");
static_assert(offsetof(CDollSprite, m_Flags) == 0x60, "CDollSprite::m_Flags");
static_assert(offsetof(CDollSprite, m_ptCoord) == 0x68, "CDollSprite::m_ptCoord");
static_assert(offsetof(CDollSprite, m_ptTargetPos) == 0x70, "CDollSprite::m_ptTargetPos");
static_assert(offsetof(CDollSprite, m_pSurfNormal) == 0x78, "CDollSprite::m_pSurfNormal");
static_assert(offsetof(CDollSprite, m_pSurfFlip) == 0x80, "CDollSprite::m_pSurfFlip");

class CMoveTergetButton : public CSurfaceSpritePushButton {
public:
    CMoveTergetButton();                // 0x14006a310
    virtual ~CMoveTergetButton();       // 0x14006a790

    void MoveToCoord(const POINT& ptCoord); // 0x14006eab0
};
static_assert(sizeof(CMoveTergetButton) == 0x208, "CMoveTergetButton size");

class CCatchGameView : public CSurfaceSpriteView {
public:
    CCatchGameView();                   // 0x140069e20
    virtual ~CCatchGameView();          // 0x14006a5f0

    virtual void Release();             // 0x14006d0d0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14006d710
    virtual void Update();              // 0x14006d970

    void OpenMoveTargets(const POINT& ptBase, BOOL bInit); // 0x14006ac90
    void CheckCatch();                  // 0x14006aed0
    int EvaluateChickenCell(const POINT& ptCoord); // 0x14006b350
    void MoveChicken(CDollSprite* pChicken); // 0x14006b4f0
    BOOL Create();                      // 0x14006bbf0
    int GetTurnCount() const { return m_nTurnCount; } // 0x14006e170
    void Reset();                       // 0x14006e870

    POINT m_aPos[4];                    // +0xB0
    SIZE m_aSize[4];                    // +0xD0
    SIZE m_sizeTarget;                  // +0xF0
    int m_nWait;                        // +0xF8
    int m_nTurn;                        // +0xFC
    int m_nTurnCount;                   // +0x100
    BOOL m_bCleared;                    // +0x104
    CSurface* m_pTargetSurfNormal;      // +0x108
    CSurface* m_pTargetSurfPressed;     // +0x110
    union {
        CDollSprite* m_apAllDoll[4];
        struct {
            CDollSprite* m_apPlayerDoll[2];  // +0x118
            CDollSprite* m_apChickenDoll[2]; // +0x128
        };
    };
};
static_assert(sizeof(CCatchGameView) == 0x230, "CCatchGameView size");
static_assert(offsetof(CCatchGameView, m_aPos) == 0xB0, "CCatchGameView::m_aPos");
static_assert(offsetof(CCatchGameView, m_aSize) == 0xD0, "CCatchGameView::m_aSize");
static_assert(offsetof(CCatchGameView, m_sizeTarget) == 0xF0, "CCatchGameView::m_sizeTarget");
static_assert(offsetof(CCatchGameView, m_nWait) == 0xF8, "CCatchGameView::m_nWait");
static_assert(offsetof(CCatchGameView, m_pTargetSurfNormal) == 0x108, "CCatchGameView::m_pTargetSurfNormal");
static_assert(offsetof(CCatchGameView, m_apPlayerDoll) == 0x118, "CCatchGameView::m_apPlayerDoll");
static_assert(offsetof(CCatchGameView, m_apChickenDoll) == 0x128, "CCatchGameView::m_apChickenDoll");

BOOL RunCatchGame();                    // 0x14006afe0

#pragma warning(pop)
