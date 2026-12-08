#pragma once

#include "SurfaceSpriteView.h"
#include "Ship.h"

class CPerson;

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CShipMoveButton : public CSurfaceSprite, public CPushButton {
public:
    CShipMoveButton();                                                      // 0x140233220
    virtual ~CShipMoveButton();                                             // 0x140233b20

    virtual void Release();                                                 // 0x140238880
    virtual void Move(const POINT& pos);                                    // 0x14023d540
    using CRectView::GetPos;

    BOOL Create(int nIndex, const RECT& rc, int nPriority, intptr_t nId,
                CView* pParent);                                            // 0x140238370
    void DrawShip();                                                        // 0x140239b20
    int GetIndex() const;                                                   // 0x14023aa50
    CShip* GetShip() const;                                                 // 0x14023ac90
    void ClearShip();                                                       // 0x14023c790
    void SetShip(int eShip);                                                // 0x14023dc60
    void SetVisible(BOOL bVisible);                                         // 0x14023dd50

    POINT m_aPos[3];                // +0xA8..+0xBF
    POINT m_aSize[3];               // +0xC0..+0xD7
    int m_nIndex;                   // +0xD8
    int m_nPadDC;                   // +0xDC
    CShip* m_pShip;                 // +0xE0
    CSurfaceSprite* m_pTextSprite;  // +0xE8
};
static_assert(sizeof(CShipMoveButton) == 0x200, "CShipMoveButton size");
static_assert(offsetof(CShipMoveButton, m_aPos) == 0xA8, "CShipMoveButton::m_aPos");
static_assert(offsetof(CShipMoveButton, m_aSize) == 0xC0, "CShipMoveButton::m_aSize");
static_assert(offsetof(CShipMoveButton, m_nIndex) == 0xD8, "CShipMoveButton::m_nIndex");
static_assert(offsetof(CShipMoveButton, m_pShip) == 0xE0, "CShipMoveButton::m_pShip");
static_assert(offsetof(CShipMoveButton, m_pTextSprite) == 0xE8, "CShipMoveButton::m_pTextSprite");

class CShipArrangeView : public CSurfaceSpriteView {
public:
    CShipArrangeView();                                                     // 0x1402322f0
    virtual ~CShipArrangeView();                                            // 0x140233880

    virtual void Release();                                                 // 0x140238780
    virtual void ClickShipMoveButton(CShipMoveButton* pButton);             // slot 11 (+0x58) 0x140234a30
    virtual void ClickOkButton() = 0;                                       // slot 12 (+0x60) pure
    virtual void ClickCancelButton();                                       // slot 13 (+0x68) 0x140238bf0
    virtual void ClickDivideCrewButton();                                   // slot 14 (+0x70) 0x1402391d0

    // CView overrides
    virtual CView* GetFirstFocusView();                                     // 0x14023a840
    virtual BOOL IsModalBarrier();                                          // 0x14023ae20
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);// 0x14023a4b0
    virtual CView* GetCancelView();                                         // 0x14023a760

    void InsertDockShip(int eShip);                                         // 0x140234240
    void UpdateArrowButtons();                                              // 0x140234cf0
    BOOL Create(int nMode, int nPriority);                                  // 0x1402363d0
    void RemoveDockShip(int nDockIndex);                                    // 0x140238680
    CShipMoveButton* GetFocusMoveButton();                                  // 0x14023a8d0
    int FindFleetSlotByButton(CShipMoveButton* pButton);                    // 0x14023aa70
    int FindEmptyFleetSlot();                                               // 0x14023ab10
    int FindDockSlotByIndex(int nBtnIndex);                                 // 0x14023ac10
    void MoveFleetShipToDock(CShipMoveButton* pButton);                     // 0x14023b330
    void MoveDockShipToFleetFromTop(CShipMoveButton* pButton, int nSlot);   // 0x14023b860
    void MoveDockShipToFleet(CShipMoveButton* pButton);                     // 0x14023bd90
    void MoveDockShipToFleetFromBottom(CShipMoveButton* pButton, int nSlot);// 0x14023be90
    void AnimateMoveButtons(int nCount, const POINT* aposStart,
                            const POINT* aposEnd,
                            CShipMoveButton** apMoveButton);                // 0x14023c3c0
    void ScrollDockDown();                                                  // 0x14023c860
    void ScrollDock(BOOL bUp);                                              // 0x14023ce00
    void ScrollDockUp();                                                    // 0x14023ce70
    void SetMoveDockToFleet(POINT* pStart, POINT* pEnd,
                            CShipMoveButton* pButton);                      // 0x14023d670
    void SetMoveFleetToDockTop(POINT* pStart, POINT* pEnd,
                               CShipMoveButton* pButton);                   // 0x14023d770
    void SetMoveDownOne(POINT* pStart, POINT* pEnd,
                        CShipMoveButton* pButton);                          // 0x14023d850
    void SetMoveFromDockBottomOut(POINT* pStart, POINT* pEnd,
                                  CShipMoveButton* pButton);                // 0x14023d930
    void SetMoveToDockBottomOut(POINT* pStart, POINT* pEnd,
                                CShipMoveButton* pButton);                  // 0x14023d9e0
    void SetMoveFromDockTopOut(POINT* pStart, POINT* pEnd,
                               CShipMoveButton* pButton);                   // 0x14023dac0
    void SetMoveUpOne(POINT* pStart, POINT* pEnd,
                      CShipMoveButton* pButton);                            // 0x14023db70

    POINT m_aPos[25];                               // +0xB0..+0x177
    POINT m_aSize[25];                              // +0x178..+0x23F
    int m_nButtonWidth;                             // +0x240
    int m_nButtonStepY;                             // +0x244
    int m_nFleetPosX;                               // +0x248
    int m_nDockPosX;                                // +0x24C
    int m_nDockTopOutY;                             // +0x250
    int m_nDockBottomOutY;                          // +0x254
    int m_nTopPosY;                                 // +0x258
    int m_nBottomPosY;                              // +0x25C
    int m_nMode;                                    // +0x260
    int m_nFleetCount;                              // +0x264
    int m_nDockCount;                               // +0x268
    int m_nDockTopIndex;                            // +0x26C
    int m_aeFleetShip[5];                           // +0x270..+0x283
    int m_aeDockShip[100];                          // +0x284..+0x413
    int m_anFleetBtnId[5];                          // +0x414..+0x427
    int m_anDockBtnId[5];                           // +0x428..+0x43B
    int m_nPriority;                                // +0x43C
    CShipMoveButton* m_apMoveButton[10];            // +0x440..+0x48F
    CStandardGraphicalButton* m_pOkButton;          // +0x490
    CStandardGraphicalButton* m_pCancelButton;      // +0x498
    CStandardGraphicalButton* m_apArrowButton[2];   // +0x4A0..+0x4AF
};
static_assert(sizeof(CShipArrangeView) == 0x5A8, "CShipArrangeView size");
static_assert(offsetof(CShipArrangeView, m_aPos) == 0xB0, "CShipArrangeView::m_aPos");
static_assert(offsetof(CShipArrangeView, m_aSize) == 0x178, "CShipArrangeView::m_aSize");
static_assert(offsetof(CShipArrangeView, m_nButtonWidth) == 0x240, "CShipArrangeView::m_nButtonWidth");
static_assert(offsetof(CShipArrangeView, m_aeFleetShip) == 0x270, "CShipArrangeView::m_aeFleetShip");
static_assert(offsetof(CShipArrangeView, m_aeDockShip) == 0x284, "CShipArrangeView::m_aeDockShip");
static_assert(offsetof(CShipArrangeView, m_anFleetBtnId) == 0x414, "CShipArrangeView::m_anFleetBtnId");
static_assert(offsetof(CShipArrangeView, m_anDockBtnId) == 0x428, "CShipArrangeView::m_anDockBtnId");
static_assert(offsetof(CShipArrangeView, m_apMoveButton) == 0x440, "CShipArrangeView::m_apMoveButton");
static_assert(offsetof(CShipArrangeView, m_pOkButton) == 0x490, "CShipArrangeView::m_pOkButton");
static_assert(offsetof(CShipArrangeView, m_apArrowButton) == 0x4A0, "CShipArrangeView::m_apArrowButton");

class CChangeFormationView : public CShipArrangeView {
public:
    CChangeFormationView();                                                 // 0x140231e60
    virtual ~CChangeFormationView();                                        // 0x1402335e0

    virtual void ClickShipMoveButton(CShipMoveButton* pButton);             // 0x140234580
    virtual void ClickOkButton();                                           // 0x140239250

    BOOL Create();                                                          // 0x140234fc0
    BOOL Exec();                                                            // 0x140238dd0
    void MoveFormationShipBack(CShipMoveButton* pButton, int nSlot);        // 0x14023ae30

    int m_aeOrigFleetShip[5];                       // +0x4B0..+0x4C3
    int m_eOrigFlagship;                            // +0x4C4
};
static_assert(sizeof(CChangeFormationView) == 0x5C0, "CChangeFormationView size");
static_assert(offsetof(CChangeFormationView, m_aeOrigFleetShip) == 0x4B0, "CChangeFormationView::m_aeOrigFleetShip");
static_assert(offsetof(CChangeFormationView, m_eOrigFlagship) == 0x4C4, "CChangeFormationView::m_eOrigFlagship");

class CChangeProxyFleetView : public CShipArrangeView {
public:
    CChangeProxyFleetView(int nArg);                                        // 0x1402320d0
    virtual ~CChangeProxyFleetView();                                       // 0x140233730

    virtual void ClickShipMoveButton(CShipMoveButton* pButton);             // 0x1402349a0
    virtual void ClickOkButton();                                           // 0x1402394d0

    BOOL Create(CPerson* pPerson, int* paShip);                             // 0x1402359b0
    BOOL Exec(CPerson* pPerson, int* paShip);                               // 0x140238fb0

    int* m_paShip;                                  // +0x4B0
    int m_nArg;                                     // +0x4B8
};
static_assert(sizeof(CChangeProxyFleetView) == 0x5B8, "CChangeProxyFleetView size");
static_assert(offsetof(CChangeProxyFleetView, m_paShip) == 0x4B0, "CChangeProxyFleetView::m_paShip");
static_assert(offsetof(CChangeProxyFleetView, m_nArg) == 0x4B8, "CChangeProxyFleetView::m_nArg");

class CShipChangeView : public CShipArrangeView {
public:
    CShipChangeView();                                                      // 0x140232f60
    virtual ~CShipChangeView();                                             // 0x1402339d0

    virtual void Release();                                                 // 0x140238800
    virtual void ClickShipMoveButton(CShipMoveButton* pButton);             // 0x140234c20
    virtual void ClickOkButton();                                           // 0x140239810
    virtual void ClickCancelButton();                                       // 0x140238c90
    virtual void ClickDivideCrewButton();                                   // 0x1402391e0

    BOOL Create();                                                          // 0x140237550
    BOOL Exec();                                                            // 0x140238a10
    void DetachAllFleetShips();                                             // 0x14023a3a0
    void RestoreOriginalShips();                                            // 0x14023c6c0
    void ApplyCurrentFleetShips();                                          // 0x14023d400

    CStandardGraphicalButton* m_pDivideCrewButton;  // +0x4B0
    int m_aeOrigFleetShip[5];                       // +0x4B8..+0x4CB
    int m_eOrigFlagship;                            // +0x4CC
    int m_anOrigCrew[100];                          // +0x4D0..+0x65F
};
static_assert(sizeof(CShipChangeView) == 0x758, "CShipChangeView size");
static_assert(offsetof(CShipChangeView, m_pDivideCrewButton) == 0x4B0, "CShipChangeView::m_pDivideCrewButton");
static_assert(offsetof(CShipChangeView, m_aeOrigFleetShip) == 0x4B8, "CShipChangeView::m_aeOrigFleetShip");
static_assert(offsetof(CShipChangeView, m_eOrigFlagship) == 0x4CC, "CShipChangeView::m_eOrigFlagship");
static_assert(offsetof(CShipChangeView, m_anOrigCrew) == 0x4D0, "CShipChangeView::m_anOrigCrew");

#pragma warning(pop)

BOOL ShipChange();                                                          // 0x140234300
BOOL ChangeFormation();                                                     // 0x1402343c0
BOOL ChangeProxyFleet(CPerson* pPerson, int* paShip, int nArg);             // 0x140234480
