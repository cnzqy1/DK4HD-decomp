#pragma once

#include "Surface.h"

class CDk4Mouse : public CSurface {
public:
    CDk4Mouse();
    virtual ~CDk4Mouse();                             // slot 0
    virtual BOOL Restore();                           // slot 4

    void SetPos(const POINT* pPt);
    void Term();
    BOOL CalcClipRect(const POINT* pPt, RECT* pDestRect, RECT* pSrcRect);
    BOOL LoadCursorG1T();
    BOOL Create();
    BOOL GetClipRects(RECT* pDst, RECT* pSrc); // 0x14003e6d0
    void* GetMouseTexture();                      // 0x14003e810
    BOOL IsVisibleFlag();                         // 0x14003e940
    void SetState(int nState);                    // 0x14003eaa0

    POINT m_ptPrev;  // +0x90
    POINT m_ptCur;   // +0x98
    int m_nVisible;  // +0xA0
    int m_nState;    // +0xA4
};
static_assert(sizeof(CDk4Mouse) == 0xA8, "CDk4Mouse size");
static_assert(offsetof(CDk4Mouse, m_ptPrev) == 0x90, "CDk4Mouse::m_ptPrev");
static_assert(offsetof(CDk4Mouse, m_ptCur) == 0x98, "CDk4Mouse::m_ptCur");
static_assert(offsetof(CDk4Mouse, m_nVisible) == 0xA0, "CDk4Mouse::m_nVisible");
static_assert(offsetof(CDk4Mouse, m_nState) == 0xA4, "CDk4Mouse::m_nState");
