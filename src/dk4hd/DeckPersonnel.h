#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Character.h"
#include "DeckShip.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPersonButton : public CPushButton {
public:
    CPersonButton(int ePerson);
    virtual ~CPersonButton();

    virtual void OnMouseOver(BOOL bOver);

    int m_ePerson; // +0x10
};
static_assert(sizeof(CPersonButton) == 0xD0, "CPersonButton size must be 0xD0");
static_assert(offsetof(CPersonButton, m_ePerson) == 0x10, "CPersonButton::m_ePerson offset");

class CCabinBestPersonView : public CSurfaceSpriteView {
public:
    CCabinBestPersonView();
    virtual ~CCabinBestPersonView();

    virtual void Release();
    virtual BOOL IsModalBarrier();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);

    BOOL Create(int eCabinKind, BOOL bRat, int nPriority);
    int Exec(int eCabinKind, BOOL bRat, int nPriority);

    POINT m_aPos[11];                // +0xB0..+0x107
    SIZE m_aSize[11];                // +0x108..+0x15F
    int m_aePerson[0xEB];            // +0x160..+0x50B
    int m_nPersonCount;              // +0x50C
    CPersonButton* m_apPersonBtn[8]; // +0x510..+0x54F
    CCharacterManager m_cCharaMgr;   // +0x550..+0x7EF
};
static_assert(sizeof(CCabinBestPersonView) == 0x8E8, "CCabinBestPersonView size must be 0x8E8");
static_assert(offsetof(CCabinBestPersonView, m_aPos) == 0xB0, "CCabinBestPersonView::m_aPos offset");
static_assert(offsetof(CCabinBestPersonView, m_aSize) == 0x108, "CCabinBestPersonView::m_aSize offset");
static_assert(offsetof(CCabinBestPersonView, m_aePerson) == 0x160, "CCabinBestPersonView::m_aePerson offset");
static_assert(offsetof(CCabinBestPersonView, m_nPersonCount) == 0x50C, "CCabinBestPersonView::m_nPersonCount offset");
static_assert(offsetof(CCabinBestPersonView, m_apPersonBtn) == 0x510, "CCabinBestPersonView::m_apPersonBtn offset");
static_assert(offsetof(CCabinBestPersonView, m_cCharaMgr) == 0x550, "CCabinBestPersonView::m_cCharaMgr offset");

class CDeckModeButton : public CSurfaceSpritePushButton {
public:
    CDeckModeButton();
    virtual ~CDeckModeButton();

    virtual void Release();
    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent);
    void SetModeSurface(BOOL bAssignMode);

    CSurface* m_pSurf0; // +0xF0
    CSurface* m_pSurf1; // +0xF8
};
static_assert(sizeof(CDeckModeButton) == 0x218, "CDeckModeButton size must be 0x218");
static_assert(offsetof(CDeckModeButton, m_pSurf0) == 0xF0, "CDeckModeButton::m_pSurf0 offset");
static_assert(offsetof(CDeckModeButton, m_pSurf1) == 0xF8, "CDeckModeButton::m_pSurf1 offset");

class CDeckNoPostButton : public CSurfaceSpritePushButton {
public:
    CDeckNoPostButton();
    virtual ~CDeckNoPostButton();

    virtual void Release();
    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent);
    void SetHasNoPost(BOOL bHasNoPost);

    CSurface* m_pSurf0; // +0xF0
    CSurface* m_pSurf1; // +0xF8
};
static_assert(sizeof(CDeckNoPostButton) == 0x218, "CDeckNoPostButton size must be 0x218");
static_assert(offsetof(CDeckNoPostButton, m_pSurf0) == 0xF0, "CDeckNoPostButton::m_pSurf0 offset");
static_assert(offsetof(CDeckNoPostButton, m_pSurf1) == 0xF8, "CDeckNoPostButton::m_pSurf1 offset");

class CDeckPersonnelView : public CView {
public:
    CDeckPersonnelView();
    virtual ~CDeckPersonnelView();

    virtual BOOL OnDirKey(const DWORD* pKey);
    virtual BOOL IsModalBarrier();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual BOOL OnCancel();
    virtual BOOL OnFunctionKey(EFunctionKey eKey);
    virtual void Release();

    BOOL Create(int nPriority);
    void Exec(int nPriority);
    void UpdateButtons();
    void OpenArrangeButtons(BOOL bOpen);
    void DrawModeTitle();
    void UpdateCharacters();
    void UpdateCabinBoxes();
    void OnClickCabin(EShipCabin eShipCabin);
    void DropHoldPerson();
    void SelectNoPostPerson(BOOL bShowCancel, BOOL bShowEmptyMsg);
    void RegisterArrange();
    void CheckLoafCharacters();
    void SetLoafCharacters();
    void ShowLoafNotice();
    BOOL IsLoafPerson(int ePerson);
    BOOL IsRatCabin(EShipCabin eShipCabin);

    POINT m_aPos[10];                           // +0x80..+0xCF
    SIZE m_aSize[10];                           // +0xD0..+0x11F
    POINT m_ptCursor;                           // +0x120
    CDeckShipView* m_pDeckShipView;             // +0x128
    CStandardGraphicalButton* m_apArrangeBtn[5];// +0x130..+0x157
    CStandardGraphicalButton* m_pListBtn;       // +0x158
    CDeckNoPostButton* m_pNoPostBtn;            // +0x160
    CDeckModeButton* m_pModeBtn;                // +0x168
    CCabinBoxSprite* m_apCabinBox[31];          // +0x170..+0x267
    CSurfaceSprite* m_pTitleSprite;             // +0x268
    BOOL m_bAssignMode;                         // +0x270
    int m_nLoafNoticeState;                     // +0x274
    int m_eHoldPerson;                          // +0x278
    EShipCabin m_eHoldFromCabin;                // +0x27C
    int m_aePerson[0xEB];                       // +0x280..+0x62B
    int m_nPersonCount;                         // +0x62C
    int m_aeLoafPerson[8];                      // +0x630..+0x64F
    int m_nLoafCount;                           // +0x650
    CCharacterManager m_cCharaMgr;              // +0x658..+0x8F7
    CCharacter* m_pHoldChara;                   // +0x8F8
    CCharacter* m_apRatChara[3];                // +0x900..+0x917
    EShipCabin m_aeRatCabin[3];                 // +0x918..+0x923
    int m_nRatCount;                            // +0x924
};
static_assert(sizeof(CDeckPersonnelView) == 0x928, "CDeckPersonnelView size must be 0x928");
static_assert(offsetof(CDeckPersonnelView, m_aPos) == 0x80, "CDeckPersonnelView::m_aPos offset");
static_assert(offsetof(CDeckPersonnelView, m_aSize) == 0xD0, "CDeckPersonnelView::m_aSize offset");
static_assert(offsetof(CDeckPersonnelView, m_ptCursor) == 0x120, "CDeckPersonnelView::m_ptCursor offset");
static_assert(offsetof(CDeckPersonnelView, m_pDeckShipView) == 0x128, "CDeckPersonnelView::m_pDeckShipView offset");
static_assert(offsetof(CDeckPersonnelView, m_apArrangeBtn) == 0x130, "CDeckPersonnelView::m_apArrangeBtn offset");
static_assert(offsetof(CDeckPersonnelView, m_pListBtn) == 0x158, "CDeckPersonnelView::m_pListBtn offset");
static_assert(offsetof(CDeckPersonnelView, m_pNoPostBtn) == 0x160, "CDeckPersonnelView::m_pNoPostBtn offset");
static_assert(offsetof(CDeckPersonnelView, m_pModeBtn) == 0x168, "CDeckPersonnelView::m_pModeBtn offset");
static_assert(offsetof(CDeckPersonnelView, m_apCabinBox) == 0x170, "CDeckPersonnelView::m_apCabinBox offset");
static_assert(offsetof(CDeckPersonnelView, m_pTitleSprite) == 0x268, "CDeckPersonnelView::m_pTitleSprite offset");
static_assert(offsetof(CDeckPersonnelView, m_bAssignMode) == 0x270, "CDeckPersonnelView::m_bAssignMode offset");
static_assert(offsetof(CDeckPersonnelView, m_eHoldPerson) == 0x278, "CDeckPersonnelView::m_eHoldPerson offset");
static_assert(offsetof(CDeckPersonnelView, m_eHoldFromCabin) == 0x27C, "CDeckPersonnelView::m_eHoldFromCabin offset");
static_assert(offsetof(CDeckPersonnelView, m_aePerson) == 0x280, "CDeckPersonnelView::m_aePerson offset");
static_assert(offsetof(CDeckPersonnelView, m_nPersonCount) == 0x62C, "CDeckPersonnelView::m_nPersonCount offset");
static_assert(offsetof(CDeckPersonnelView, m_aeLoafPerson) == 0x630, "CDeckPersonnelView::m_aeLoafPerson offset");
static_assert(offsetof(CDeckPersonnelView, m_nLoafCount) == 0x650, "CDeckPersonnelView::m_nLoafCount offset");
static_assert(offsetof(CDeckPersonnelView, m_cCharaMgr) == 0x658, "CDeckPersonnelView::m_cCharaMgr offset");
static_assert(offsetof(CDeckPersonnelView, m_pHoldChara) == 0x8F8, "CDeckPersonnelView::m_pHoldChara offset");
static_assert(offsetof(CDeckPersonnelView, m_apRatChara) == 0x900, "CDeckPersonnelView::m_apRatChara offset");
static_assert(offsetof(CDeckPersonnelView, m_aeRatCabin) == 0x918, "CDeckPersonnelView::m_aeRatCabin offset");
static_assert(offsetof(CDeckPersonnelView, m_nRatCount) == 0x924, "CDeckPersonnelView::m_nRatCount offset");

void ExecDeckPersonnel();

#pragma warning(pop)
