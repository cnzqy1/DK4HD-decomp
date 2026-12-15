#pragma once

#include <stddef.h>
#include <stdint.h>
#include "DeckShip.h"
#include "Base/String.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CShip;
class CPerson;

enum EGunType {
    GUNTYPE_MIN     = 0,
    NUM_GUNTYPE     = 6,
    INVALID_GUNTYPE = 7,
};

enum ERemodelButton {
    REMODELBTN_NAME   = 0,
    REMODELBTN_GUN    = 1,
    REMODELBTN_OK     = 2,
    REMODELBTN_CANCEL = 3,
    NUM_REMODELBTN    = 4,
};

struct SRemodelCabinBackup {
    uint8_t m_byPerson;    // +0x00
    uint8_t m_byCabinKind; // +0x01
};
static_assert(sizeof(SRemodelCabinBackup) == 2, "SRemodelCabinBackup size");

class CRemodelTextSurfaceSprite : public CSurfaceSprite {
public:
    CRemodelTextSurfaceSprite();
    virtual ~CRemodelTextSurfaceSprite();

    virtual void Release();

    void ClearText();
    void Init(const RECT& rc, int nPriority);

    CSurfaceSprite* GetTextSprite() { return m_pTextSprite; }

    CSurfaceSprite* m_pTextSprite; // +0x98
};
static_assert(sizeof(CRemodelTextSurfaceSprite) == 0xF8, "CRemodelTextSurfaceSprite size");
static_assert(offsetof(CRemodelTextSurfaceSprite, m_pTextSprite) == 0x98, "CRemodelTextSurfaceSprite::m_pTextSprite");

class CSelectGunTypeView : public CSurfaceSpriteView {
public:
    CSelectGunTypeView();
    virtual ~CSelectGunTypeView();

    virtual void Release();
    virtual BOOL IsModalBarrier() { return TRUE; }
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
        (void)pSender;
        (void)pParam;
        EndModal(nId, TRUE);
    }

    BOOL Create(CShip* pShip, int nPriority);
    EGunType Select(CShip* pShip, int nPriority);

    POINT m_aPos[8];           // +0xB0..+0xEF
    POINT m_aSize[8];          // +0xF0..+0x12F
    CSurfaceSprite* m_pSprite; // +0x130
};
static_assert(sizeof(CSelectGunTypeView) == 0x230, "CSelectGunTypeView size");
static_assert(offsetof(CSelectGunTypeView, m_aPos) == 0xB0, "CSelectGunTypeView::m_aPos");
static_assert(offsetof(CSelectGunTypeView, m_aSize) == 0xF0, "CSelectGunTypeView::m_aSize");
static_assert(offsetof(CSelectGunTypeView, m_pSprite) == 0x130, "CSelectGunTypeView::m_pSprite");

class CDeckRemodelView : public CView {
public:
    CDeckRemodelView();
    virtual ~CDeckRemodelView();

    virtual BOOL OnDirKey(const DWORD* pKey) {
        return MoveFocusByOrderKey(pKey);
    }
    virtual BOOL IsModalBarrier() { return TRUE; }
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    void ChangeAddPartsBack();
    void RestoreFlagshipCabins();
    void ApplyArmorDurability();
    void ChangeFigureHead();
    void ChangeAddPartsFront();
    void ChangeHoldCabin(EShipCabin eShipCabin, ECabinKind eCabinKind);
    void ChangeArmor1();
    void ChangeMastSail(EShipMast eShipMast);
    void ChangeArmor2();
    void ChangeCabin(EShipCabin eShipCabin);
    void UpdateShipTypeForMast(EShipMast eShipMast);
    void ChangeStaySail(EShipMast eShipMast);
    void ChangeTalentCabin(EShipCabin eShipCabin, ECabinKind eCabinKind);
    void ChangeTopSail(EShipMast eShipMast);
    BOOL PayCost(CPerson* pPerson);
    BOOL Create(int eShip, int nPriority);
    void CreateBoxSprites(int nPriority);
    void DoModal(int eShip, int nPriority);
    BOOL ConfirmRemodel();
    void ApplyRemodel();
    void DrawDays();
    void DrawMoney();
    void DrawGunType();
    void DrawPrice();
    void DrawShipName();
    void InitWorkShip();
    BOOL CanInstallCabin(EShipCabin eShipCabin, ECabinKind eCabinKind);
    BOOL CanRemoveCabin(ECabinKind eCabinKind);
    void UpdateSingleCargoVisibility(BOOL bSingleCargo);
    void RedistributeOverflowCrew();
    void RedistributeSupplies();
    void UpdateMastBoxes();
    void UpdateDays();
    void UpdatePrice();
    void SetArmor2BoxVisible(BOOL bVisible);
    void SetStaySailBoxVisible(EShipMast eShipMast, BOOL bVisible);

    POINT m_aPos[16];                            // +0x80..+0xFF
    POINT m_aSize[16];                           // +0x100..+0x17F
    CDeckShipView* m_pDeckShipView;              // +0x180
    CStandardGraphicalButton* m_apButton[4];     // +0x188..+0x1A7
    CRemodelTextSurfaceSprite* m_pMoneySprite;   // +0x1A8
    CRemodelTextSurfaceSprite* m_pPriceSprite;   // +0x1B0
    CRemodelTextSurfaceSprite* m_pDaySprite;     // +0x1B8
    CRemodelTextSurfaceSprite* m_pNameSprite;    // +0x1C0
    CRemodelTextSurfaceSprite* m_pGunSprite;     // +0x1C8
    CCabinBoxSprite* m_apCabinBox[31];           // +0x1D0..+0x2C7
    CCabinBoxSprite* m_apTopSailBox[3];          // +0x2C8..+0x2DF
    CCabinBoxSprite* m_apStaySailBox[3];         // +0x2E0..+0x2F7
    CCabinBoxSprite* m_apAddPartsBox[4];         // +0x2F8..+0x317
    CCabinBoxSprite* m_pFigureHeadBox;           // +0x318
    CString m_strShipName;                       // +0x320..+0x337
    CShip* m_pOrigShip;                          // +0x338
    CShip* m_pWorkShip;                          // +0x340
    int m_eFigureHeadItem;                       // +0x348
    int m_nCost;                                 // +0x34C
    uint8_t m_byDays;                            // +0x350
    SRemodelCabinBackup m_aCabinBackup[31];      // +0x351..+0x38E
    uint8_t m_pad38F;                            // +0x38F
};
static_assert(sizeof(CDeckRemodelView) == 0x390, "CDeckRemodelView size");
static_assert(offsetof(CDeckRemodelView, m_aPos) == 0x80, "CDeckRemodelView::m_aPos");
static_assert(offsetof(CDeckRemodelView, m_aSize) == 0x100, "CDeckRemodelView::m_aSize");
static_assert(offsetof(CDeckRemodelView, m_pDeckShipView) == 0x180, "CDeckRemodelView::m_pDeckShipView");
static_assert(offsetof(CDeckRemodelView, m_apButton) == 0x188, "CDeckRemodelView::m_apButton");
static_assert(offsetof(CDeckRemodelView, m_pMoneySprite) == 0x1A8, "CDeckRemodelView::m_pMoneySprite");
static_assert(offsetof(CDeckRemodelView, m_apCabinBox) == 0x1D0, "CDeckRemodelView::m_apCabinBox");
static_assert(offsetof(CDeckRemodelView, m_apTopSailBox) == 0x2C8, "CDeckRemodelView::m_apTopSailBox");
static_assert(offsetof(CDeckRemodelView, m_apStaySailBox) == 0x2E0, "CDeckRemodelView::m_apStaySailBox");
static_assert(offsetof(CDeckRemodelView, m_apAddPartsBox) == 0x2F8, "CDeckRemodelView::m_apAddPartsBox");
static_assert(offsetof(CDeckRemodelView, m_pFigureHeadBox) == 0x318, "CDeckRemodelView::m_pFigureHeadBox");
static_assert(offsetof(CDeckRemodelView, m_strShipName) == 0x320, "CDeckRemodelView::m_strShipName");
static_assert(offsetof(CDeckRemodelView, m_pOrigShip) == 0x338, "CDeckRemodelView::m_pOrigShip");
static_assert(offsetof(CDeckRemodelView, m_pWorkShip) == 0x340, "CDeckRemodelView::m_pWorkShip");
static_assert(offsetof(CDeckRemodelView, m_eFigureHeadItem) == 0x348, "CDeckRemodelView::m_eFigureHeadItem");
static_assert(offsetof(CDeckRemodelView, m_nCost) == 0x34C, "CDeckRemodelView::m_nCost");
static_assert(offsetof(CDeckRemodelView, m_byDays) == 0x350, "CDeckRemodelView::m_byDays");
static_assert(offsetof(CDeckRemodelView, m_aCabinBackup) == 0x351, "CDeckRemodelView::m_aCabinBackup");

void OpenShipRemodelView(int eShip);

#pragma warning(pop)
