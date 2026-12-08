#pragma once

#include "BaseTypes.h"

class CTextArea {
public:
    CTextArea(const RECT* pRect, int nLineHeight, const CSize* pMargin, int nAlign);
    virtual CSize GetFontSize() = 0; // slot 0
    virtual ~CTextArea();            // slot 1

    void ResetPos();
    void SetMargin(const CSize* pMargin);
    void SetRect(const RECT& rc);
    void SetLineHeight(int nLineHeight);
    void SetField1C(int nVal);       // 0x1402525f0 (SurfaceSpriteView.cpp)
    CPoint GetPos() const;           // 0x14011bca0 (GameMenu.cpp)
    void SetPos(const POINT& pt) { // 0x1400640b0
        m_ptPos = *(const CPoint*)&pt;
    }
    void SetAlign(int nAlign);       // 0x1400d87a0 (inline, EventAnimation.cpp)
    void SetPosXY(int nX, int nY);   // 0x1400d87c0 (inline, EventAnimation.cpp)

    RECT m_rcArea;      // +0x08
    int m_nLineHeight;  // +0x18
    int m_nField1C;     // +0x1C
    CSize m_szMargin;   // +0x20
    CPoint m_ptPos;     // +0x28
    int m_nAlign;       // +0x30
};
static_assert(sizeof(CTextArea) == 0x38, "CTextArea size");
static_assert(offsetof(CTextArea, m_rcArea) == 0x08, "CTextArea::m_rcArea");
static_assert(offsetof(CTextArea, m_nLineHeight) == 0x18, "CTextArea::m_nLineHeight");
static_assert(offsetof(CTextArea, m_szMargin) == 0x20, "CTextArea::m_szMargin");
static_assert(offsetof(CTextArea, m_ptPos) == 0x28, "CTextArea::m_ptPos");
static_assert(offsetof(CTextArea, m_nAlign) == 0x30, "CTextArea::m_nAlign");
