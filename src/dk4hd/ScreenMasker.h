#pragma once

#include "Base/SurfaceSprite.h"

class CScreenMasker {
public:
    CScreenMasker(DWORD dwColor);
    virtual BOOL CreateSurface();
    virtual void ReleaseSurface();
    virtual void FadeOut();
    virtual void FadeIn();
    virtual ~CScreenMasker();

    void Unmask(void* pSrcTexture = NULL);
    BOOL Mask();
    void SetColor(DWORD dwColor) {
        m_dwColor = dwColor;
    }

    BOOL m_bMasked;             // +0x08
    DWORD m_dwColor;            // +0x0C
    CSurfaceSprite* m_pSprite;  // +0x10
};
static_assert(sizeof(CScreenMasker) == 0x18, "CScreenMasker size");

class CSimpleScreenMasker : public CScreenMasker {
public:
    CSimpleScreenMasker(BOOL bBlack, int nFrames);
    virtual void FadeOut();
    virtual void FadeIn();
    virtual ~CSimpleScreenMasker();

    void SetBlack(BOOL bBlack) {
        m_bBlack = bBlack;
        SetColor(bBlack ? 0x000000 : 0xFFFFFF);
    }
    void SetFrames(int nFrames) {
        m_nFrames = nFrames;
    }

    int m_nFrames;              // +0x18
    BOOL m_bBlack;              // +0x1C
};
static_assert(sizeof(CSimpleScreenMasker) == 0x20, "CSimpleScreenMasker size");
