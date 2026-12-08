#pragma once

#include "Sprite.h"
#include "Surface.h"

class CModelFlatSprite : public CFlatSprite {
public:
    CModelFlatSprite();
    virtual ~CModelFlatSprite();                           // slot 0
    virtual BOOL IsVisible();                              // slot 1 (0x140030410)
    virtual CRect GetDestRect();                           // slot 2 (0x14002ff00)
    virtual BOOL Draw(CRenderTarget* pTarget);             // slot 3 (0x140065050)
    virtual void Invalidate();                             // slot 6 (0x140065920)
    virtual CSurfaceBase* GetSurface() = 0;                // slot 7 (_purecall)
    virtual void SetPos(const POINT& pt);                  // slot 8 (0x140065550)

    void Attach(const RECT& rcDest, int nPriority, const RECT* pSrcRect);
    void SetDestRect(const RECT& rc);
    void SetPattern(int nIndex, int nDiv);
    void SetSrcRect(const RECT& rc);
    void Detach();
    POINT GetPos();   // 0x14002faf0
    CRect GetRect();  // 0x140035360

    CRect m_rcDest;   // +0x28
    CRect m_rcSrc;    // +0x38
    int m_bAttached;  // +0x48
};
static_assert(sizeof(CModelFlatSprite) == 0x50, "CModelFlatSprite size");
static_assert(offsetof(CModelFlatSprite, m_rcDest) == 0x28, "CModelFlatSprite::m_rcDest");
static_assert(offsetof(CModelFlatSprite, m_rcSrc) == 0x38, "CModelFlatSprite::m_rcSrc");
static_assert(offsetof(CModelFlatSprite, m_bAttached) == 0x48, "CModelFlatSprite::m_bAttached");

class CSimpleFlatSprite : public virtual CModelFlatSprite {
public:
    CSimpleFlatSprite();
    virtual ~CSimpleFlatSprite();
    virtual CSurfaceBase* GetSurface();

    void AttachSurface(const RECT& rcDest, CSurfaceBase* pSurface, int nPriority, const RECT* pSrcRect); // 0x140146790 (Message.cpp)
    void SetSurface(CSurfaceBase* pSurface); // 0x1401483c0 (Message.cpp)

    CSurfaceBase* m_pSurface; // +0x08
};
static_assert(sizeof(CSimpleFlatSprite) == 0x68, "CSimpleFlatSprite size");
static_assert(offsetof(CSimpleFlatSprite, m_pSurface) == 0x08, "CSimpleFlatSprite::m_pSurface");

class CSurfaceSprite : public CSurface, public virtual CModelFlatSprite {
public:
    CSurfaceSprite();
    virtual ~CSurfaceSprite();
    virtual CSurfaceBase* GetSurface() {
        return this;
    }
};
static_assert(sizeof(CSurfaceSprite) == 0xF0, "CSurfaceSprite size");
