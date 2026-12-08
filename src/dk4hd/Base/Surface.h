#pragma once

#include "SimpleList.h"
#include "TextArea.h"
#include <stdarg.h>

struct STextStyle {
    int nOutlineType;   // +0x00
    BYTE bShadow;       // +0x04
    BYTE pad_05[3];     // +0x05
    DWORD dwSubColor;   // +0x08
    int nOutlineWidth;  // +0x0C
};
static_assert(sizeof(STextStyle) == 0x10, "STextStyle size");

class CSurfaceBase : public CSimpleLink {
public:
    CSurfaceBase();
    virtual ~CSurfaceBase();                          // slot 0 (0x14005fe10)
    virtual BOOL Create(const CSize* pSize);          // slot 1 (0x140061940)
    virtual void Release();                           // slot 2 (0x140061d20)
    virtual BOOL vfunc_18();                          // slot 3 (0x1400601d0)
    virtual BOOL Restore() = 0;                       // slot 4 (_purecall)
    virtual DWORD vfunc_28(void* a2, int a3);         // slot 5 (0x140061860)
    virtual BOOL SetColorKey(DWORD dwColor);          // slot 6 (0x140064050)
    virtual BOOL ClearColorKey();                     // slot 7 (0x140063ee0)
    virtual BOOL GetColorKey(DWORD* pColor);          // slot 8 (0x140063570)
    virtual DWORD ConvertColor(DWORD dwColor) = 0;    // slot 9 (_purecall)
    virtual BOOL IsValid();                           // slot 10 (0x140030430)

    BOOL IsColorKeyValid() const {
        return m_nColorKeyValid;
    }
    void* GetTexture() { // 0x140045830
        return m_pTexture;
    }
    int GetAlpha() { // 0x140045610
        return m_nAlpha;
    }
    SIZE GetSize() { // 0x140035c90
        return m_size;
    }
    RECT GetRect(); // 0x140063ca0

    BOOL LoadFromFile(const char* pszPath, int nIdx, int nFlip, int nFlag); // 0x140061970
    BOOL LoadG1TEx(const char* pszPath, int nIdx, const RECT* pDstRect, const RECT* pSrcRect, int nFlip, int nFlag); // 0x140061b60

    void* m_pTexture;     // +0x18
    char m_szFileName[0x40]; // +0x20..+0x5F
    int m_nAlpha;         // +0x60
    int m_nFlag64;        // +0x64
    int m_nColorKeyValid; // +0x68
    CSize m_size;         // +0x6C
};
static_assert(sizeof(CSurfaceBase) == 0x78, "CSurfaceBase size");
static_assert(offsetof(CSurfaceBase, m_pTexture) == 0x18, "CSurfaceBase::m_pTexture");
static_assert(offsetof(CSurfaceBase, m_szFileName) == 0x20, "CSurfaceBase::m_szFileName");
static_assert(offsetof(CSurfaceBase, m_nAlpha) == 0x60, "CSurfaceBase::m_nAlpha");
static_assert(offsetof(CSurfaceBase, m_nFlag64) == 0x64, "CSurfaceBase::m_nFlag64");
static_assert(offsetof(CSurfaceBase, m_nColorKeyValid) == 0x68, "CSurfaceBase::m_nColorKeyValid");
static_assert(offsetof(CSurfaceBase, m_size) == 0x6C, "CSurfaceBase::m_size");

class CSurface : public CSurfaceBase {
public:
    CSurface();
    virtual ~CSurface();                              // slot 0 (0x14005fda0)
    virtual BOOL Create(const CSize* pSize);          // slot 1 (0x140061880)
    virtual void Release();                           // slot 2 (0x140061c90)
    virtual BOOL vfunc_18();                          // slot 3 (0x1400601c0)
    virtual BOOL Restore();                           // slot 4 (0x140063fa0)
    virtual DWORD ConvertColor(DWORD dwColor);        // slot 9 (0x140061810)

    BOOL DrawBox(const RECT* pRect, DWORD dwColor, int nWidth);                        // 0x140061da0
    BOOL DrawHatch(const RECT* pRect, DWORD dwColor);                                  // 0x1400624c0
    BOOL FillRect(const RECT* pRect, DWORD dwColor);                                   // 0x140062830
    BOOL FillRectAlpha(const RECT* pRect, DWORD dwColor, BYTE alpha);                  // 0x1400628f0
    BOOL CopyFrom(CSurface* pSrc, const RECT* pDstRect, const RECT* pSrcRect);         // 0x140063610
    BOOL BltFromSurface(CSurfaceBase* pSrc, const RECT* pDstRect, const RECT* pSrcRect); // 0x1400637c0
    BOOL BltFromTex(void* pSrcTex, BOOL bColorKey, const RECT* pDstRect, const RECT* pSrcRect, int nAlpha); // 0x140063850
    BOOL BltFastFromSurface(CSurfaceBase* pSrc, const RECT* pDstRect, const RECT* pSrcRect); // 0x140063980
    BOOL BltFastFromTex(void* pSrcTex, BOOL bColorKey, const RECT* pDstRect, const RECT* pSrcRect, int nAlpha); // 0x140063a10

    int m_nSurfaceType; // +0x78
    void* m_pBuffer;    // +0x80
    int m_nFlag88;      // +0x88
};
static_assert(sizeof(CSurface) == 0x90, "CSurface size");
static_assert(offsetof(CSurface, m_nSurfaceType) == 0x78, "CSurface::m_nSurfaceType");
static_assert(offsetof(CSurface, m_pBuffer) == 0x80, "CSurface::m_pBuffer");
static_assert(offsetof(CSurface, m_nFlag88) == 0x88, "CSurface::m_nFlag88");

class CSurfaceTextArea : public CTextArea {
public:
    CSurfaceTextArea(CSurfaceBase* pSurface);
    virtual CSize GetFontSize(); // slot 0 (0x1400635b0)
    virtual ~CSurfaceTextArea(); // slot 1 (0x14005fee0)

    const char* DrawTextCenter(const char* pszText, BOOL bVertical, CPoint ptOffset, const STextStyle* pStyle); // 0x140062290
    void PrintfEx(int nBufSize, const char* pszFmt, ...);                 // 0x1400629c0
    void Printf(const char* pszFmt, ...);                                 // 0x140062a50
    void VPrintf(int nBufSize, const char* pszFmt, va_list vl);           // 0x140062ae0
    void DrawTextLegacyCenter(const char* pszText);                       // 0x140062c00
    const char* DrawTextRight(const char* pszText, const STextStyle* pStyle); // 0x140062ce0
    const char* DrawText(const char* pszText, BOOL bVertical, const STextStyle* pStyle); // 0x140062e60
    void InitArea();                                                      // 0x140063f10
    BOOL SetFontSize(const CSize* pSize);                                 // 0x140064080
    void SetTextColor(DWORD dwColor);                                     // 0x1400640e0

    CSurfaceBase* m_pSurface; // +0x38
    int m_nField40;           // +0x40
    DWORD m_dwTextColor;      // +0x44
    CSize m_sizeFont;         // +0x48
};
static_assert(sizeof(CSurfaceTextArea) == 0x50, "CSurfaceTextArea size");
static_assert(offsetof(CSurfaceTextArea, m_pSurface) == 0x38, "CSurfaceTextArea::m_pSurface");
static_assert(offsetof(CSurfaceTextArea, m_dwTextColor) == 0x44, "CSurfaceTextArea::m_dwTextColor");
static_assert(offsetof(CSurfaceTextArea, m_sizeFont) == 0x48, "CSurfaceTextArea::m_sizeFont");

// Surface texture blit & utility functions (Surface.cpp)
HRESULT BltSurfaceEx(void* pDstTex, const RECT* pDstRect, void* pSrcTex, const RECT* pSrcRect,
                     DWORD dwFlags, const DWORD* pColor, int nFlip, int nAlpha, int nFlag); // 0x140060280
HRESULT BltCircleEx(void* pDstTex, void* pSrcTex, int nCenterX, int nCenterY, int nRadius, int nMode); // 0x1400609f0
HRESULT BltG1tEx(void* pDstTex, const RECT* pDstRect, void* pG1tTex, const RECT* pSrcRect, int nG1tIdx, int nFlip); // 0x140060ee0
HRESULT BltFastEx(void* pDstTex, int nX, int nY, void* pSrcTex, const RECT* pSrcRect, DWORD dwFlags, int nAlpha); // 0x1400613c0
bool ClipRectToTex(void* pTex, RECT* pOutRect, const RECT* pInRect); // 0x1400615f0
