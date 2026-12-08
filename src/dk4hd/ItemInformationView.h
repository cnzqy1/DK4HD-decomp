#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Item.h"
#include "MenuBase.h"
#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPerson;

enum ESelectItemTag {
    SELECTITEMTAG_WEAPON = 0,
    SELECTITEMTAG_ARMOR = 1,
    SELECTITEMTAG_EQUIP = 2,
    SELECTITEMTAG_SAIL = 3,
    SELECTITEMTAG_OTHER = 4,
    SELECTITEMTAG_MAP = 5,
    NUM_SELECTITEMTAG = 6,
};

enum ESelectItemMode {
    SELECTITEMMODE_NORMAL = 0,
    SELECTITEMMODE_EQUIP = 1,
    SELECTITEMMODE_SELL = 2,
    SELECTITEMMODE_MUSEUM = 3,
};

class CItemInformationView : public CSurfaceSpriteView {
public:
    CItemInformationView(BOOL bEnableAction);                                              // 0x1401292d0
    virtual ~CItemInformationView();                                                       // 0x14012a900

    virtual void Release();                                                                // 0x140130780
    virtual BOOL IsModalBarrier() { return TRUE; }                                         // 0x140135400
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);               // 0x1401342e0

    void ChangeIndex(int nIndex);                                                          // 0x14012b380
    void ChangePage();                                                                     // 0x14012b410
    BOOL Create(const EItem* peItem, int nItemNum, int nInitIdx, int nPriority,
                const POINT* pPos, intptr_t nId, CView* pParent);                          // 0x14012ba40
    void DrawContents();                                                                   // 0x140131330
    CItem* GetCurItem() const;                                                             // 0x140134d00
    EItem GetCurItemID() const;                                                            // 0x140134da0

    POINT        m_aPos[6];        // +0x0B0..+0x0DF
    POINT        m_aSize[6];       // +0x0E0..+0x10F
    const EItem* m_peItem;         // +0x110
    int          m_nItemNum;       // +0x118
    int          m_nCurIndex;      // +0x11C
    BOOL         m_bEnableAction;  // +0x120
};
static_assert(sizeof(CItemInformationView) == 0x220, "CItemInformationView size");
static_assert(offsetof(CItemInformationView, m_aPos) == 0xB0, "CItemInformationView::m_aPos");
static_assert(offsetof(CItemInformationView, m_peItem) == 0x110, "CItemInformationView::m_peItem");
static_assert(offsetof(CItemInformationView, m_bEnableAction) == 0x120, "CItemInformationView::m_bEnableAction");

class CItemMysteryHunting : public CSurfaceSpriteView {
public:
    CItemMysteryHunting(BOOL bEnableAction);                                               // 0x1401296e0
    virtual ~CItemMysteryHunting();                                                        // 0x14012aa50

    virtual void Release();                                                                // 0x140130800
    virtual BOOL IsModalBarrier() { return TRUE; }                                         // 0x140135420
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);               // 0x140134890

    void ChangeIndex(int nIndex);                                                          // 0x14012b910
    void ChangePage();                                                                     // 0x14012b9a0
    BOOL Create(const EItem* peItem, int nItemNum, int nInitIdx, int nPriority,
                const POINT* pPos, intptr_t nId, CView* pParent);                          // 0x14012cb70
    void DrawItemInfo(CSurface* pSurface, EItem eItem);                                    // 0x140132f20
    CItem* GetCurItem() const;                                                             // 0x140134d50
    EItem GetCurItemID() const;                                                            // 0x140134dd0

    POINT        m_aPos[20];       // +0x0B0..+0x14F
    POINT        m_aSize[20];      // +0x150..+0x1EF
    const EItem* m_peItem;         // +0x1F0
    int          m_nItemNum;       // +0x1F8
    int          m_nCurIndex;      // +0x1FC
    BOOL         m_bEnableAction;  // +0x200
    CSurface*    m_pBgSurface;     // +0x208
    CPushButton* m_apItemBtn[3];   // +0x210..+0x227
};
static_assert(sizeof(CItemMysteryHunting) == 0x320, "CItemMysteryHunting size");
static_assert(offsetof(CItemMysteryHunting, m_peItem) == 0x1F0, "CItemMysteryHunting::m_peItem");
static_assert(offsetof(CItemMysteryHunting, m_apItemBtn) == 0x210, "CItemMysteryHunting::m_apItemBtn");

class CMenuPersonEquipOther : public CMenuData {
public:
    CMenuPersonEquipOther(CPerson* pPerson);                                               // 0x140129f20

    virtual int GetCount();                                                                // 0x140134e00
    virtual const char* GetText(int nIndex);                                               // 0x140135240

    CPerson* m_pPerson; // +0x10
};
static_assert(sizeof(CMenuPersonEquipOther) == 0x18, "CMenuPersonEquipOther size");

class CSelectItemButton : public CSurfaceSprite, public CPushButton {
public:
    CSelectItemButton();                                                                   // 0x140129f90
    virtual ~CSelectItemButton();                                                          // 0x14012aba0

    virtual void Release();                                                                // 0x140130930
    virtual void OnMouseOver(BOOL bOver);                                                  // 0x1401360e0
    virtual BOOL OnFocus(BOOL bFocus);                                                     // 0x140135c40

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent);              // 0x14012ec70
    void SetItem(EItem eItem);                                                             // 0x140137410

    CItem* m_pItem; // +0xA8
};
static_assert(sizeof(CSelectItemButton) == 0x1C0, "CSelectItemButton size");
static_assert(offsetof(CSelectItemButton, m_pItem) == 0xA8, "CSelectItemButton::m_pItem");

class CSelectItemView : public CSurfaceSpriteView {
public:
    CSelectItemView();                                                                     // 0x14012a240
    virtual ~CSelectItemView();                                                            // 0x14012ad50

    virtual void Release();                                                                // 0x1401309e0
    virtual BOOL IsModalBarrier() { return TRUE; }                                         // 0x140135440
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);               // 0x1401349e0
    virtual BOOL OnKey(const DWORD* pKey);                                                 // 0x140136020

    BOOL Create(const EItem* peItem, int nItemNum, int nPriority, BOOL bRemoveButton);     // 0x14012ee00
    void DrawItemInfo(CItem* pItem);                                                       // 0x140131390
    const char* GetBalloonText(EItem eItem, DWORD* pdwColor);                              // 0x140134e10
    void ResetButtons();                                                                   // 0x140136fd0
    EItem Select(const EItem* peItem, int nItemNum, int* pnTag, int nMode,
                 int nPriority, BOOL bRemoveButton);                                       // 0x1401371b0
    void SetupItemTable(const EItem* peItem, int nItemNum);                                // 0x140137600
    void SetupTagButtons();                                                                // 0x140137af0

    int                m_nMode;            // +0x0B0
    CSelectItemButton* m_apItemBtn[0x41];  // +0x0B8..+0x2BF
    CSurfaceSprite*    m_pInfoSprite;      // +0x2C0
    CTagButtonManager* m_pTagMgr;          // +0x2C8
    EItem              m_aeItems[6][0x41]; // +0x2D0..+0x8E7
    int                m_anItemCount[6];   // +0x8E8..+0x8FF
    BOOL               m_bMouseOver;       // +0x900
    CSelectItemButton* m_pFocusBtn;        // +0x908
    POINT              m_aPos[8];          // +0x910..+0x94F
    POINT              m_aSize[8];         // +0x950..+0x98F
    POINT              m_aTextPos[4];      // +0x990..+0x9AF
    POINT              m_aTextSize[4];     // +0x9B0..+0x9CF
};
static_assert(sizeof(CSelectItemView) == 0xAC8, "CSelectItemView size");
static_assert(offsetof(CSelectItemView, m_nMode) == 0xB0, "CSelectItemView::m_nMode");
static_assert(offsetof(CSelectItemView, m_pInfoSprite) == 0x2C0, "CSelectItemView::m_pInfoSprite");
static_assert(offsetof(CSelectItemView, m_aeItems) == 0x2D0, "CSelectItemView::m_aeItems");
static_assert(offsetof(CSelectItemView, m_anItemCount) == 0x8E8, "CSelectItemView::m_anItemCount");
static_assert(offsetof(CSelectItemView, m_aPos) == 0x910, "CSelectItemView::m_aPos");

#pragma warning(pop)

void DeleteDeliverItem(EItem* peItem, int* pnCount);                                       // 0x140130430
void DeleteSpecialItem(EItem* peItem, int* pnCount);                                       // 0x140130590
EItem DoItemInformation(const EItem* peItem, int nItemNum, int nInitIdx,
                        const POINT* pPos, int nPriority);                                 // 0x140130bd0
void DoItemInformation(EItem eItem, const POINT* pPos, int nPriority);                     // 0x140130e60
EItem DoItemMysteryHunting(const EItem* peItem, int nItemNum, int nInitIdx,
                           const POINT* pPos, int nPriority);                              // 0x1401310a0
void DrawItemInformation(CSurface* pSurface, EItem eItem, BOOL bScale, int nOffsetX);      // 0x140131b20
EItem SelectItem(const EItem* peItem, int nItemNum, int* pnTag, int nMode,
                 int nPriority, BOOL bRemoveButton);                                       // 0x140137090
