#pragma once

#include "ListView.h"
#include "Ship.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CObject;
class CTown;
class CPerson;
class CFleet;

class CSelectShipPalam {
public:
    CSelectShipPalam(const EShip* paeShip, int nCount, CTown* pTown, int nMode); // 0x140113f30 (GameMenu.cpp)

    CFleet* GetFleet() const;                                                  // 0x14022d110
    int GetMode() const;                                                       // 0x14022d170
    int GetShipCount() const;                                                  // 0x14022d1f0
    int GetShip(int nIndex) const;                                             // 0x14022d210
    CTown* GetTown() const;                                                    // 0x14022d290
    int GetTag() const;                                                        // 0x140176a70 (MpShipyard.cpp)
    void SetTag(int nTag);                                                     // 0x140178290 (MpShipyard.cpp)

    const int* m_paeShip;                                                      // +0x00
    int        m_nShipCount;                                                   // +0x08
    int        m_nPad0C;                                                       // +0x0C
    CFleet*    m_pFleet;                                                       // +0x10
    CTown*     m_pTown;                                                        // +0x18
    int        m_nMode;                                                        // +0x20
    int        m_nTag;                                                         // +0x24
};
static_assert(sizeof(CSelectShipPalam) == 0x28, "CSelectShipPalam size");

class CGoldRoadInfomationView : public CSurfaceSpriteView {
public:
    CGoldRoadInfomationView();                                                 // 0x1402238c0
    virtual ~CGoldRoadInfomationView();                                        // 0x140225810

    virtual void Release();                                                    // 0x140228ce0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14022c6a0
    virtual CView* GetCancelView();                                            // 0x14022cbe0
    virtual CView* GetFirstFocusView();                                        // 0x14022cde0

    BOOL Create(int nPriority);                                                // 0x140226840
    void UpdateRows();                                                         // 0x14022dbb0
    void SortItems();                                                          // 0x14022ee50

    int m_nMaxDisp;                                                            // +0xB0
    POINT m_aSize[5];                                                          // +0xB4..+0xDB
    RECT m_aRect[10];                                                          // +0xDC..+0x17B
    POINT m_aTextPos[8];                                                       // +0x17C..+0x1BB
    int m_nPad1BC;                                                             // +0x1BC
    CStandardGraphicalButton* m_pBackBtn;                                      // +0x1C0
    CStandardGraphicalButton* m_pRewardBtn;                                    // +0x1C8
    CStandardGraphicalButton* m_pProfitBtn;                                    // +0x1D0
    CSurfaceSprite* m_pTitleSprite;                                            // +0x1D8
    CSurfaceSprite* m_apRowSprite[5];                                          // +0x1E0..+0x207
    int m_nItemCount;                                                          // +0x208
    int m_anItemId[0x69];                                                      // +0x20C..+0x3AF
    int m_anSortReward[0x69];                                                  // +0x3B0..+0x553
    int m_anSortProfit[0x69];                                                  // +0x554..+0x6F7
    signed char m_bRewardMode;                                                 // +0x6F8
    uint8_t m_pad6F9[3];                                                       // +0x6F9..+0x6FB
    int m_nPriority;                                                           // +0x6FC
};
static_assert(sizeof(CGoldRoadInfomationView) == 0x7F8, "CGoldRoadInfomationView size");
static_assert(offsetof(CGoldRoadInfomationView, m_pBackBtn) == 0x1C0, "m_pBackBtn");
static_assert(offsetof(CGoldRoadInfomationView, m_bRewardMode) == 0x6F8, "m_bRewardMode");

class CSelectShipDrawLine : public COLBDrawLine {
public:
    CSelectShipDrawLine(CTagButtonManager* pTagMgr, CSelectShipPalam* pParam); // 0x140224050
    virtual void Draw(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                      const RECT& rcLine, BOOL bFocus, BOOL bSelect);          // 0x1402291e0
    virtual ~CSelectShipDrawLine();                                            // 0x140225960

    int GetActiveTag() const;                                                  // 0x14022cb40

    POINT m_aPos[38];                                                          // +0x008..+0x137
    POINT m_aSize[38];                                                         // +0x138..+0x267
    CTagButtonManager* m_pTagMgr;                                              // +0x268
    CTown* m_pTown;                                                            // +0x270
    int m_nMode;                                                               // +0x278
    int m_eFlagShip;                                                           // +0x27C
    CPerson* m_pAdmiral;                                                       // +0x280
    CSurface* m_apBg[2];                                                       // +0x288..+0x297
    CSurface* m_apShip[0x22];                                                  // +0x298..+0x3A7
    CSurface* m_apFigureHead[0x0C];                                            // +0x3A8..+0x407
    CSurface* m_apEquip[7];                                                    // +0x408..+0x43F
    CSurface* m_apLoad[0x6A];                                                  // +0x440..+0x78F
    CSurface* m_apMast[6];                                                     // +0x790..+0x7BF
    CSurface* m_apGun[6];                                                      // +0x7C0..+0x7EF
};
static_assert(sizeof(CSelectShipDrawLine) == 0x7F0, "CSelectShipDrawLine size");
static_assert(offsetof(CSelectShipDrawLine, m_pTagMgr) == 0x268, "m_pTagMgr");
static_assert(offsetof(CSelectShipDrawLine, m_apGun) == 0x7C0, "m_apGun");

class CSelectShipFrameView : public CView {
public:
    CSelectShipFrameView();                                                    // 0x140224f40
    virtual ~CSelectShipFrameView();                                           // 0x140226170

    virtual void Release();                                                    // 0x140228ff0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14022c960
    virtual CView* GetCancelView();                                            // 0x14022cc90
    virtual CView* GetFirstFocusView();                                        // 0x14022ce90
    virtual BOOL OnDirKey(const DWORD* pKey);                                  // 0x14022dad0

    BOOL Create(int nPriority, intptr_t nId, CView* pParent, int nInitTag);    // 0x1402275e0
    CTagButtonManager* GetTagManager() const;                                  // 0x14022d270

    POINT m_aPos[6];                                                           // +0x80..+0xAF
    POINT m_aSize[6];                                                          // +0xB0..+0xDF
    CTagButtonManager* m_pTagMgr;                                              // +0xE0
};
static_assert(sizeof(CSelectShipFrameView) == 0xE8, "CSelectShipFrameView size");
static_assert(offsetof(CSelectShipFrameView, m_pTagMgr) == 0xE0, "m_pTagMgr");

class CSelectShipScrollView : public CScrollBarView {
public:
    // compiler-generated ctor: 0x140225180
    // compiler-generated dtor: 0x1402261d0

    virtual void LoadSurfaces(const RECT& rc);                                 // 0x14022d490

    POINT m_aPos[5] = {                                                        // +0xD8..+0xFF
        { 1509, 68 },
        { 1534, 110 },
        { 1534, 111 },
        { 1534, 133 },
        { 1534, 421 },
    };
    POINT m_aSize[5] = {                                                       // +0x100..+0x127
        { 97, 997 },
        { 46, 946 },
        { 46, 22 },
        { 46, 10 },
        { 46, 22 },
    };
};
static_assert(sizeof(CSelectShipScrollView) == 0x1E8, "CSelectShipScrollView size");
static_assert(offsetof(CSelectShipScrollView, m_aPos) == 0xD8, "m_aPos");
static_assert(offsetof(CSelectShipScrollView, m_aSize) == 0x100, "m_aSize");

class CSelectShipView : public CSelectObjectView {
public:
    CSelectShipView(BOOL bAllowSelect);                                        // 0x1402254a0
    virtual ~CSelectShipView();                                                // 0x140226210

    virtual void Release();                                                    // 0x1402290f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14022ca00
    virtual CView* GetCancelView();                                            // 0x14022cd10
    virtual CView* GetFirstFocusView();                                        // 0x14022cf10
    virtual CView* GetDefaultFocusView();                                      // 0x14022cfd0

    BOOL Create(CSelectShipPalam* pParam, int nPriority);                      // 0x140227ff0
    void SaveTag(CSelectShipPalam* pParam);                                    // 0x14022edd0

    POINT m_aPos[4];                                                           // +0x138..+0x157
    POINT m_aSize[4];                                                          // +0x158..+0x177
    CSelectShipScrollView* m_pShipScroll;                                      // +0x178
    BOOL m_bAllowSelect;                                                       // +0x180
    int* m_panKeys;                                                            // +0x188
    CSelectShipDrawLine* m_pDrawer;                                            // +0x190
};
static_assert(sizeof(CSelectShipView) == 0x290, "CSelectShipView size");
static_assert(offsetof(CSelectShipView, m_pShipScroll) == 0x178, "m_pShipScroll");
static_assert(offsetof(CSelectShipView, m_pDrawer) == 0x190, "m_pDrawer");

void ShowShipList(CSelectShipPalam* pParam);                                   // 0x14022d2b0
int SelectFleetShip(int nTag, int nFilter);                                    // 0x14022eaa0
int SelectShip(CSelectShipPalam* pParam);                                      // 0x14022ebd0

#pragma warning(pop)
