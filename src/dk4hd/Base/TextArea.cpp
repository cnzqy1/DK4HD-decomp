#include "TextArea.h"

// FUNCTION: DK4HD 0x140065a20
CTextArea::CTextArea(const RECT* pRect, int nLineHeight, const CSize* pMargin, int nAlign) {
    m_nLineHeight = nLineHeight;
    m_nField1C = 0;
    m_nAlign = nAlign;
    if (pRect) {
        SetRect(*pRect);
    }
    if (pMargin) {
        m_szMargin = *pMargin;
    } else {
        m_szMargin.Set(0, 0);
    }
}

// FUNCTION: DK4HD 0x140065b00
CTextArea::~CTextArea() {
}

// FUNCTION: DK4HD 0x140065b90
void CTextArea::ResetPos() {
    m_ptPos.Set(m_rcArea);
}

// FUNCTION: DK4HD 0x140065c20
void CTextArea::SetMargin(const CSize* pMargin) {
    m_szMargin = *pMargin;
}

// FUNCTION: DK4HD 0x140065c90
void CTextArea::SetRect(const RECT& rc) {
    m_rcArea = rc;
    ResetPos();
}

// FUNCTION: DK4HD 0x140065cf0
void CTextArea::SetLineHeight(int nLineHeight) {
    m_nLineHeight = nLineHeight;
}
