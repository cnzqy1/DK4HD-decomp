#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CDatePadView : public CSurfaceSpriteView {
public:
    CDatePadView(BOOL bLeapYear);                                              // 0x1402917e0
    virtual ~CDatePadView();                                                   // 0x140292c50

    virtual void Release();                                                    // 0x140295ff0
    virtual BOOL IsModalBarrier() { return TRUE; }                             // 0x1402979b0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x140296970
    virtual BOOL OnCancel();                                                   // 0x140297a10

    using CRectView::GetPos;

    BOOL Create(const POINT& pos, int nPriority);                              // 0x1402937c0
    void SetMonth(int nMonth);                                                 // 0x140293620
    void DrawSurface();                                                        // 0x140296370
    int GetDays() const;                                                       // 0x140296db0
    RECT GetDayRect(int nDay) const;                                           // 0x140296e30
    BOOL Show(int* pMonth, int* pDay, BOOL bConfirm, int nPriority);           // 0x1402974a0

    POINT m_aPos[9] = {
        {    0,    0 },
        {  510,    5 },
        {  689,  156 },
        {  772,  156 },
        {  689,  212 },
        {  909,   84 },
        {  952,  455 },
        { 1046,  455 },
        { 1190,  454 },
    };                                                                         // +0xB0
    SIZE m_aSize[9] = {
        { 1920, 1080 },
        {  900,  520 },
        {   64,   32 },
        {   64,   32 },
        {   64,   32 },
        {  120,   40 },
        {   68,   45 },
        {   68,   45 },
        {  140,   46 },
    };                                                                         // +0xF8
    BOOL m_bLeapYear;                                                          // +0x140
    int m_nMonth;                                                              // +0x144
    int m_nDay;                                                                // +0x148
    CSurface* m_pBackSurface;                                                  // +0x150
};
static_assert(sizeof(CDatePadView) == 0x250, "CDatePadView size");

class CInvestmentPadView : public CSurfaceSpriteView {
public:
    CInvestmentPadView();                                                      // 0x140291cd0
    virtual ~CInvestmentPadView();                                             // 0x140292da0

    virtual void Release();                                                    // 0x140296130
    virtual BOOL IsModalBarrier() { return TRUE; }                             // 0x1402979d0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x140296b10
    virtual BOOL IsDraggable() { return TRUE; }                                // 0x140297950

    BOOL Create(UINT nUnit, UINT nMaxAmount, int nPriority, const POINT* pPos); // 0x140294500
    UINT GetAmount(int nIndex) const;                                          // 0x140296d30
    UINT GetSelectAmount() const;                                              // 0x140296d60
    UINT Show(UINT nUnit, UINT nMaxAmount, int nPriority);                     // 0x140297120
    void SetSelect(int nSelect);                                               // 0x140297cc0

    UINT m_nUnit;                                                              // +0xB0
    int m_nSelect;                                                             // +0xB4
    int m_nMaxIndex;                                                           // +0xB8
    CSurface* m_pSurfBtn;                                                      // +0xC0
    CSurface* m_pSurfBg;                                                       // +0xC8
    POINT m_aPos[7] = {
        { 318, 108 },
        {  65, 158 },
        { 122, 122 },
        { 380, 683 },
        { 525, 683 },
        { 210,  91 },
        { 393,  89 },
    };                                                                         // +0xD0
    SIZE m_aSize[7] = {
        { 737, 807 },
        { 115, 115 },
        { 115, 115 },
        { 143,  49 },
        { 143,  49 },
        { 130,  26 },
        { 147,  29 },
    };                                                                         // +0x108
    RECT m_aRect[7];                                                           // +0x140
};
static_assert(sizeof(CInvestmentPadView) == 0x2A8, "CInvestmentPadView size");

class CVolumePadView : public CSurfaceSpriteView {
public:
    CVolumePadView();                                                          // 0x140292660
    virtual ~CVolumePadView();                                                 // 0x140292ef0

    virtual void Release();                                                    // 0x140296300
    virtual BOOL IsModalBarrier() { return TRUE; }                             // 0x1402979f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x140296c00
    virtual BOOL IsDraggable() { return TRUE; }                                // 0x140297970

    BOOL Create(const POINT& pos, int nPriority);                              // 0x1402950e0
    BOOL Show(int nType, int nPriority, BOOL bEnable, int nVolume);            // 0x140297730
    void UpdateButtons();                                                      // 0x140297a90
    void SetEnable(BOOL bEnable);                                              // 0x140298370
    void SetVolume(int nVolume);                                               // 0x140298540

    POINT m_aPos[13] = {
        { 249, 255 },
        { 406, 392 },
        { 286, 392 },
        { 554, 392 },
        { 759, 392 },
        { 295, 293 },
        { 377, 293 },
        { 459, 293 },
        { 541, 293 },
        { 623, 293 },
        { 708, 293 },
        { 789, 293 },
        { 874, 293 },
    };                                                                         // +0xB0
    SIZE m_aSize[13] = {
        { 730, 232 },
        { 104,  64 },
        { 104,  64 },
        { 192,  64 },
        { 192,  64 },
        {  64,  64 },
        {  64,  64 },
        {  64,  64 },
        {  64,  64 },
        {  64,  64 },
        {  64,  64 },
        {  64,  64 },
        {  64,  64 },
    };                                                                         // +0x118
    int m_nType;                                                               // +0x180
    int m_nVolume;                                                             // +0x184
    BOOL m_bEnable;                                                            // +0x188
};
static_assert(sizeof(CVolumePadView) == 0x288, "CVolumePadView size");

BOOL ShowVolumePad(int nType, int nPriority);                                  // 0x140293450
UINT ShowInvestmentPad(UINT nUnit, UINT nMaxAmount, int nPriority);            // 0x1402972a0
BOOL ShowDatePad(int* pMonth, int* pDay, BOOL bLeapYear, BOOL bConfirm, int nPriority); // 0x140297390

#pragma warning(pop)
