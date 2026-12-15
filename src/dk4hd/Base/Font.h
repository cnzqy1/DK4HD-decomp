#pragma once

#include "BaseTypes.h"

typedef char KTBOOL;

struct SKtglTextureContainer;
class KtDx11VertexBufferWrapper;

DWORD CalcOutlineColor(DWORD dwColor);
DWORD MakeColor(BYTE r, BYTE g, BYTE b, BYTE a);

class CFont {
public:
    CFont();

    KTBOOL Create();
    void Release();
    void DrawChar(const SKtglFloatRect* pDst, const SKtglFloatRect* pSrc, SKtglColor color, float fZ, KTBOOL bGradation);
    RECT GetCenterRect(const RECT& rcBase, const char* pszText, CSize szFont, int nLineSpace);
    int GetShadowType();
    int GetFontTexNo(WORD wCode);
    SIZE GetTextSize(const char* pszText, CSize szFont, int nLineSpace, KTBOOL bVertical);
    const char* PrintWithEffect(int nEffectType, DWORD dwEffectColor, const char* pszText,
                                float fX, float fY, float fZ, float fW, float fH,
                                DWORD dwColor, CSize szFont, int nParam10, int nEffectOffset,
                                KTBOOL bGradation, int nLineSpace, KTBOOL bKinsoku, KTBOOL bHalfAlnum);
    const char* Print(const char* pszText,
                      float fX, float fY, float fZ, float fW, float fH,
                      DWORD dwColor, CSize szFont, int nParam10,
                      KTBOOL bGradation, int nLineSpace, KTBOOL bKinsoku, KTBOOL bHalfAlnum);
    const char* DrawString(const char* pszText,
                           float fX, float fY, float fZ, float fW, float fH,
                           DWORD dwColor, CSize szFont, int nParam10, int nEffectType,
                           KTBOOL bGradation, DWORD dwEffectColor, int nEffectOffset,
                           int nLineSpace, KTBOOL bKinsoku, KTBOOL bHalfAlnum);
    void ConvertHanToZen(char* pszDst, const char* pszSrc);
    void SetShadowType(char cType);

    SKtglTextureContainer* m_pTexturePack; // +0x00
    int m_nEffectType;             // +0x08
    int m_nEffectOffset;           // +0x0C
    DWORD m_dwEffectColor;         // +0x10
    uint8_t m_bFlag14;             // +0x14
    KtDx11VertexBufferWrapper* m_pVertexBuf;     // +0x18
};
static_assert(sizeof(CFont) == 0x20, "CFont size");
static_assert(offsetof(CFont, m_pTexturePack) == 0x00, "CFont::m_pTexturePack");
static_assert(offsetof(CFont, m_nEffectType) == 0x08, "CFont::m_nEffectType");
static_assert(offsetof(CFont, m_nEffectOffset) == 0x0C, "CFont::m_nEffectOffset");
static_assert(offsetof(CFont, m_dwEffectColor) == 0x10, "CFont::m_dwEffectColor");
static_assert(offsetof(CFont, m_bFlag14) == 0x14, "CFont::m_bFlag14");
static_assert(offsetof(CFont, m_pVertexBuf) == 0x18, "CFont::m_pVertexBuf");
