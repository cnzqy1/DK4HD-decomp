#pragma once

#include <stddef.h>
#include <stdint.h>
#include "View.h"
#include "Base/Sprite.h"
#include "Base/Surface.h"

struct CAngle {
    CAngle(int nVal = 0);
    void Set(int nVal);   // 0x1400786e0
    int Get() const;      // 0x1400b2b70
    void operator+=(int nDelta); // 0x1400b2bf0
    int Cos256() const;   // 0x1401409c0

    uint8_t m_byAngle;
};
static_assert(sizeof(CAngle) == 1, "CAngle size must be 1");

class CDiscoverTitleMiniMap : public CFlatSimpleSprite {
public:
    CDiscoverTitleMiniMap();
    virtual ~CDiscoverTitleMiniMap();
    virtual BOOL Draw(CRenderTarget* pTarget);

    BOOL Create(int eSeaArea, const CRect& rc);
    void Destroy();
    void SetAnimRect(const CRect& rc, int bSpinning);

    int32_t   m_bFlip;      // +0x38
    int32_t   m_bSpinning;  // +0x3C
    int32_t   m_nStep;      // +0x40
    int32_t   m_pad44;      // +0x44
    CSurface* m_pSurfFront; // +0x48
    CSurface* m_pSurfBack;  // +0x50
    CSurface* m_pSurfFull;  // +0x58
};
static_assert(sizeof(CDiscoverTitleMiniMap) == 0x60, "CDiscoverTitleMiniMap size must be 0x60");

class CDiscoverTitleView : public CView, public CFlatSimpleSprite {
public:
    CDiscoverTitleView();
    virtual ~CDiscoverTitleView();

    virtual BOOL IsModalBarrier();
    virtual void Release();
    virtual BOOL Draw(CRenderTarget* pTarget);
    virtual void Update();

    BOOL Create(int eSeaArea);

    CSurface*              m_pMapSurf;    // +0xB8
    int32_t                m_nAngleSpeed; // +0xC0
    int32_t                m_nZoomStep;   // +0xC4
    CAngle                 m_cAngle;      // +0xC8
    uint8_t                m_padC9[3];    // +0xC9..+0xCB
    CRect                  m_rcArea;      // +0xCC
    uint8_t                m_padDC[4];    // +0xDC..+0xDF
    CDiscoverTitleMiniMap* m_pMiniMap;    // +0xE0
    CSurface*              m_pBgSurf;     // +0xE8
    CRect                  m_rcMap;       // +0xF0
};
static_assert(sizeof(CDiscoverTitleView) == 0x100, "CDiscoverTitleView size must be 0x100");
static_assert(offsetof(CDiscoverTitleView, m_pMapSurf) == 0xB8, "m_pMapSurf offset");
static_assert(offsetof(CDiscoverTitleView, m_cAngle) == 0xC8, "m_cAngle offset");
static_assert(offsetof(CDiscoverTitleView, m_rcArea) == 0xCC, "m_rcArea offset");
static_assert(offsetof(CDiscoverTitleView, m_pMiniMap) == 0xE0, "m_pMiniMap offset");
static_assert(offsetof(CDiscoverTitleView, m_rcMap) == 0xF0, "m_rcMap offset");

void ShowDiscoverTitle(int eSeaArea);
