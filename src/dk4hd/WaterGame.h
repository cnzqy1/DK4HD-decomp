#pragma once

#include "SurfaceSpriteView.h"
#include "Base/Sprite.h"

class CPerson;

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CVolumeDisplay : public CSurfaceSprite {
public:
    CVolumeDisplay();                                       // 0x1402a0cb0
    virtual ~CVolumeDisplay();                              // 0x1402a15c0

    virtual void Release();                                 // 0x1402a35f0

    BOOL Create();                                          // 0x1402a2140
    void SetVolume(int nVolume, int nMaxVolume);            // 0x1402a5100

    CSurface* m_pBackSurface; // +0x98
};
static_assert(sizeof(CVolumeDisplay) == 0xF8, "CVolumeDisplay size must be 0xF8");

class CMouseSurfaceSprite : public CSurfaceSprite {
public:
    CMouseSurfaceSprite();                                  // 0x1402a0b90
    virtual ~CMouseSurfaceSprite();                         // 0x1402a1500

    virtual void Update();                                  // 0x1402a4500

    void Open(const POINT& pos);                            // 0x1402a48d0
    void Move(const POINT& pos);                            // 0x1402a5000

    POINT m_ptLastMouse; // +0x98
};
static_assert(sizeof(CMouseSurfaceSprite) == 0xF8, "CMouseSurfaceSprite size must be 0xF8");

class CBacketSpritePushButton : public CSolidSprite, public CPushButton {
public:
    CBacketSpritePushButton(int nInitVolume, int nMaxVolume); // 0x1402a0970
    virtual ~CBacketSpritePushButton();                       // 0x1402a13e0

    virtual void Update();                                    // 0x1402a4410
    virtual BOOL DrawSolid(CRenderTarget* pTarget);           // 0x1402a39c0
    virtual BOOL OnFocus(BOOL bFocus);                        // 0x1402a4da0
    virtual void Release();                                   // 0x1402a3560

    void AddVolume(int nVolume);                              // 0x1402a1bd0
    BOOL Create(const RECT& rc, DWORD dwPriority, intptr_t nId, CView* pParent, CVolumeDisplay* pVolumeDisplay); // 0x1402a2020
    int GetFreeVolume() const;                                // 0x1402a4890
    int GetVolume() const;                                    // 0x1402a48b0
    void PourTo(CBacketSpritePushButton* pTarget);            // 0x1402a4be0
    void Reset();                                             // 0x1402a4e70
    void SubVolume(int nVolume);                              // 0x1402a56e0

    int             m_nAnimCount;     // +0x48
    int             m_nInitVolume;    // +0x4C
    int             m_nVolume;        // +0x50
    int             m_nDisplayVolume; // +0x54
    int             m_nMaxVolume;     // +0x58
    CVolumeDisplay* m_pVolumeDisplay; // +0x60
};
static_assert(sizeof(CBacketSpritePushButton) == 0x120, "CBacketSpritePushButton size must be 0x120");

class CWaterGameView : public CSurfaceSpriteView {
public:
    CWaterGameView();                                       // 0x1402a0df0
    virtual ~CWaterGameView();                              // 0x1402a1680

    virtual void Release();                                 // 0x1402a36e0
    virtual void Update();                                  // 0x1402a45f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1402a3fb0
    virtual BOOL OnCancel();                                // 0x1402a4c90

    void PlayAnswer(int nStep);                             // 0x1402a1c50
    BOOL Init();                                            // 0x1402a2270
    CPoint CalcMousePos(CBacketSpritePushButton* pBacket);  // 0x1402a4720
    int GetMoveCount() const;                               // 0x1402a4870
    BOOL IsClear();                                         // 0x1402a4a00
    void Reset();                                           // 0x1402a4f00
    void ShowHint();                                        // 0x1402a5550

    POINT                    m_aPos[11];          // +0xB0..+0x107
    SIZE                     m_aSize[11];         // +0x108..+0x15F
    int                      m_nWaitCount;        // +0x160
    CMouseSurfaceSprite*     m_pMouseSprite;      // +0x168
    CBacketSpritePushButton* m_pSelectBacket;     // +0x170
    CVolumeDisplay*          m_apVolumeDisplay[3];// +0x178..+0x18F
    CPerson*                 m_pHintPerson;       // +0x190
    int                      m_nHintCount;        // +0x198
    int                      m_nMoveCount;        // +0x19C
};
static_assert(sizeof(CWaterGameView) == 0x298, "CWaterGameView size must be 0x298");

#pragma warning(pop)

BOOL RunWaterGame(); // 0x1402a5770
