#pragma once

#include "View.h"

class CSurface;
class CSurfaceSprite;
class CSurfaceSpriteStringButton;
class CStandardGraphicalButton;
class CSeaAreaMapView;
class CSeaAreaTownView;
class CObject;
class CLocator;

class CGeneralCommandView : public CRectView {
public:
    CGeneralCommandView();                                                  // 0x1401f62d0
    virtual ~CGeneralCommandView();                                         // 0x1401f6880

    virtual CView* GetFirstFocusView();                                     // slot  5 (+0x28) 0x1401fc200
    virtual BOOL HitTest(const POINT& pos);                                 // slot 11 (+0x58) 0x1401fc850
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);// slot 13 (+0x68) 0x1401fb910
    virtual CView* GetCancelView();                                         // slot 21 (+0xA8) 0x1401fc0c0

    BOOL Create(intptr_t nId, CView* pParent);                              // 0x1401f80e0
    BOOL Set(int eType, int nPriority, int nMode);                          // 0x1401f8940
    POINT GetCommandPos(int nIndex) const;                                  // 0x1401fc150
    POINT GetSideButtonPos(int nIndex) const;                               // 0x1401fc320
};
static_assert(sizeof(CGeneralCommandView) == 0x98, "CGeneralCommandView size must be 0x98");


class CNextAreaView : public CRectView {
public:
    CNextAreaView();                                                        // 0x1401f6480
    virtual ~CNextAreaView();                                               // 0x1401f6a00

    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);// slot 13 (+0x68) 0x1401fb980
};
static_assert(sizeof(CNextAreaView) == 0x98, "CNextAreaView size must be 0x98");

class CForceSelectView : public CRectView {
public:
    CForceSelectView();                                                     // 0x1401f61c0
    virtual ~CForceSelectView();                                            // 0x1401f6820

    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);// slot 13 (+0x68) 0x1401fb7e0
    virtual void Release();                                                 // slot 29 (+0xE8) 0x1401fad00

    BOOL Create(int eSeaArea, int nPriority, intptr_t nId, CView* pParent); // 0x1401f7720
    void UpdateButtons();                                                   // 0x1401fdaa0
    void ScrollTo(int nTopIndex, BOOL bForce);                              // 0x1401fe280
    void RefreshForces();                                                   // 0x1401fe580

    int m_eSeaArea;                                 // +0x98
    int m_aeForces[25];                             // +0x9C..+0xFF
    int m_nForceCount;                              // +0x100
    int m_nTopIndex;                                // +0x104
    CSurfaceSpriteStringButton* m_apButtons[3];     // +0x108..+0x11F
    CStandardGraphicalButton* m_pLeftButton;        // +0x120
    CStandardGraphicalButton* m_pRightButton;       // +0x128
};
static_assert(sizeof(CForceSelectView) == 0x130, "CForceSelectView size must be 0x130");

class CRouteMap : public CView {
public:
    CRouteMap();                                                            // 0x1401f64f0
    virtual ~CRouteMap();                                                   // 0x1401f6a60

    virtual BOOL OnDirKey(const DWORD* pKey);                               // slot  3 (+0x18) 0x1401fcec0
    virtual CView* GetFirstFocusView();                                     // slot  5 (+0x28) 0x1401fc270
    virtual CView* GetDefaultFocusView();                                   // slot  6 (+0x30) 0x1401fc290
    virtual BOOL IsModalBarrier();                                          // slot 12 (+0x60) 0x1401fcab0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);// slot 13 (+0x68) 0x1401fb9f0
    virtual CView* GetCancelView();                                         // slot 21 (+0xA8) 0x1401fc130
    virtual BOOL OnCancel();                                                // slot 22 (+0xB0) 0x1401fcf10
    virtual void Release();                                                 // slot 29 (+0xE8) 0x1401fadb0

    virtual void UpdateOperator(CGeneralCommandView* pOp);                    // slot 30 (+0xF0) 0x1401f9470
    virtual BOOL OnCommandDeck();                                           // slot 31 (+0xF8) 0x1401fcf90
    virtual BOOL OnCommandInfo();                                           // slot 32 (+0x100) 0x1401fd2e0
    virtual BOOL OnCommandDivide();                                         // slot 33 (+0x108) 0x1401fcfe0
    virtual BOOL OnCommandSystem();                                         // slot 34 (+0x110) 0x1401fd290
    virtual BOOL OnStartOcean();                                            // slot 35 (+0x118) 0x1401fda20
    virtual BOOL OnReturnTown();                                            // slot 36 (+0x120) 0x1401fd030
    virtual BOOL OnSelectSeaArea(int eSeaArea);                             // slot 37 (+0x128) 0x1401fd330
    virtual BOOL OnSelectTown(int eTown);                                   // slot 38 (+0x130) 0x1401fd390
    virtual BOOL OnSelectVillage(int eVillage);                             // slot 39 (+0x138) 0x1401fda00
    virtual BOOL OnSelectFleet(int eFleet);                                 // slot 40 (+0x140) 0x1401fd040
    virtual BOOL OnSelectForce(int eForce);                                 // slot 41 (+0x148) 0x1401fd150
    virtual BOOL IsShowTown(int eTown, int eSeaArea);                       // slot 42 (+0x150) 0x1401fcbf0
    virtual BOOL IsShowFleet(int eFleet);                                   // slot 43 (+0x158) 0x1401fcb60
    virtual BOOL IsShowVillage(int eVillage);                               // slot 44 (+0x160) 0x1401fcac0
    virtual const char* GetTipText(CObject* pObj, CLocator* pPos, BOOL bMulti); // slot 45 (+0x168) 0x1401fc730
    virtual void OnCreateTownView(CSeaAreaTownView* pView);                 // slot 46 (+0x170) 0x1401fceb0

    BOOL IsModal() const { return m_bModal; }                               // 0x14009c070
    BOOL Create(int eSeaArea, int nPriority, intptr_t nId);                 // 0x1401f81c0
    void ChangeSeaArea(int eSeaArea);                                       // 0x1401f7050
    void CreateMap(int eSeaArea, int nPriority);                            // 0x1401f95d0
    void ReleaseOperator();                                                 // 0x1401fb0f0
    void ReleaseMap();                                                      // 0x1401fb140
    int GetPriority() const;                                                // 0x1401fc4b0
    int GetSeaArea() const;                                                 // 0x1401fc500
    int GetMapArea() const;                                                 // 0x1401fc580
    void UpdateOperatorView();                                              // 0x1401fda30
    void UpdateMap();                                                       // 0x1401fdaf0
    void OnTickUpdate();                                                    // 0x1401fdc00
    void RefreshCurPos();                                                   // 0x1401fdc50
    void DrawCurPosSprite();                                                // 0x1401fdc90
    void FocusOperator();                                                   // 0x1401fe000

    POINT m_aPos[4];                        // +0x80..+0x9F
    SIZE m_aSize[4];                        // +0xA0..+0xBF
    int m_eSeaArea;                         // +0xC0
    int m_eUnkC4;                           // +0xC4
    CGeneralCommandView* m_pCommandView;    // +0xC8
    CSeaAreaMapView* m_pMapView;            // +0xD0
    CNextAreaView* m_pNextAreaView;         // +0xD8
    CForceSelectView* m_pForceSelectView;   // +0xE0
    CSurfaceSprite* m_pBgSprite;            // +0xE8
    CSurfaceSprite* m_pAreaNameSprite;      // +0xF0
    CSurfaceSprite* m_pCurPosSprite;        // +0xF8
    CSurfaceSprite* m_pTopBgSprite;         // +0x100
    int m_nPriority;                        // +0x108
};
static_assert(sizeof(CRouteMap) == 0x110, "CRouteMap size must be 0x110");

class CSelectTownRouteMap : public CRouteMap {
public:
    CSelectTownRouteMap();                                                  // 0x1401f6750
    virtual ~CSelectTownRouteMap();                                         // 0x1401f6ac0

    virtual BOOL OnSelectTown(int eTown);                                   // slot 38 (+0x130) 0x1401fd9e0
    virtual BOOL OnSelectFleet(int eFleet);                                 // slot 40 (+0x140) 0x1401fd0b0
    virtual BOOL IsShowVillage(int eVillage);                               // slot 44 (+0x160) 0x1401fcae0

    void CloseAndRelease();                                                 // 0x1401fb780
    int SelectTown();                                                       // 0x1401fe070
    BOOL CreateAndOpen(int eSeaArea);                                       // 0x1401fe780

    int m_eSelectedTown;                    // +0x110
};
static_assert(sizeof(CSelectTownRouteMap) == 0x118, "CSelectTownRouteMap size must be 0x118");

class CMarketPriceRouteMap : public CSelectTownRouteMap {
public:
    CMarketPriceRouteMap();                                                 // 0x1401f6340
    virtual ~CMarketPriceRouteMap();                                        // 0x1401f68e0

    virtual BOOL IsShowTown(int eTown, int eSeaArea);                       // slot 42 (+0x150) 0x1401fcb80
    virtual BOOL IsShowFleet(int eFleet);                                   // slot 43 (+0x158) 0x1401fcb00
    virtual const char* GetTipText(CObject* pObj, CLocator* pPos, BOOL bMulti); // slot 45 (+0x168) 0x1401fc5b0
    virtual void OnCreateTownView(CSeaAreaTownView* pView);                 // slot 46 (+0x170) 0x1401fcc80

    CSurface* m_pMarkerSurface;             // +0x118
};
static_assert(sizeof(CMarketPriceRouteMap) == 0x120, "CMarketPriceRouteMap size must be 0x120");

void CommandFleetOnRouteMap(int eFleet, BOOL bCancelable);                  // 0x1401f7360
void ShowRouteMap();                                                        // 0x1401fb660
int SelectTownOnRouteMap(int eSeaArea);                                     // 0x1401fe0e0
