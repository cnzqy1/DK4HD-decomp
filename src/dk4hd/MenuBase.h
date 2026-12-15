#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

extern const SIZE SIZE_ZERO; // 0x1405488b0

struct SMenuOption {
    BOOL m_bDisableCancel;  // +0x00
    int m_nDefaultIndex;    // +0x04
};
static_assert(sizeof(SMenuOption) == 0x08, "SMenuOption size");

struct SElementalMenuItem {
    const char* pszText;    // +0x00
    BOOL bVisible;          // +0x08
    BOOL bEnabled;          // +0x0C
    DWORD dwFlags;          // +0x10
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size");

struct SElementalProcMenuItem {
    SElementalMenuItem item; // +0x00
    BOOL (*pfnProc)();       // +0x18
};
static_assert(sizeof(SElementalProcMenuItem) == 0x20, "SElementalProcMenuItem size");

struct SStringProcMenuItem {
    const char* pszText;    // +0x00
    BOOL (*pfnProc)();      // +0x08
};
static_assert(sizeof(SStringProcMenuItem) == 0x10, "SStringProcMenuItem size");

POINT CalcMenuButtonPos(int nIndex, int nCount, const SIZE& rBtnSize, const SIZE& rMargin); // 0x140142e60
POINT CalcMenuButtonPos(int nIndex, int nCount, const SIZE& rBtnSize);                      // 0x140143020

class CMenuData {
public:
    CMenuData(const SMenuOption* pOption = NULL);                           // 0x1400dfce0

    virtual int GetCount() = 0;                                             // slot 0 (+0x00)
    virtual const char* GetText(int nIndex) = 0;                            // slot 1 (+0x08)
    virtual BOOL IsVisible(int nIndex) { (void)nIndex; return TRUE; }       // slot 2 (+0x10) 0x1400e45b0
    virtual BOOL IsEnabled(int nIndex) { (void)nIndex; return TRUE; }       // slot 3 (+0x18) 0x1400e45d0
    virtual int GetCancelIndex();                                           // slot 4 (+0x20) 0x140142d20
    virtual BOOL IsCancelIndex(int nIndex);                                 // slot 5 (+0x28) 0x1401432f0
    virtual POINT GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize); // slot 6 (+0x30) 0x140142ca0
    virtual BOOL OnCancel(const POINT* pPos, int* pnResult);                // slot 7 (+0x38) 0x140143950
    virtual BOOL IsCenterText() { return TRUE; }                            // slot 8 (+0x40) 0x1400e43a0
    virtual BOOL HasDimBackground() { return FALSE; }                       // slot 9 (+0x48) 0x1400e44e0
    virtual SIZE GetMinButtonSize() { return SIZE_ZERO; }                   // slot 10 (+0x50) 0x1400e45f0
    virtual BOOL UseSubButton() { return FALSE; }                           // slot 11 (+0x58) 0x1400e4410

    int GetDefaultIndex();                                                  // 0x140142e00
    BOOL IsDisableCancel();                                                 // 0x140143360

    const SMenuOption* m_pOption;   // +0x08
};
static_assert(sizeof(CMenuData) == 0x10, "CMenuData size");

class CElementalMenuData : public CMenuData {
public:
    CElementalMenuData(int nCount, const SElementalMenuItem* pItems, const SMenuOption* pOption = NULL); // 0x1401423e0

    virtual int GetCount();                                                 // 0x140142dc0
    virtual const char* GetText(int nIndex);                                // 0x1401431b0
    virtual BOOL IsVisible(int nIndex);                                     // 0x1401433e0
    virtual BOOL IsEnabled(int nIndex);                                     // 0x1401434a0
    virtual BOOL IsCancelIndex(int nIndex);                                 // 0x140143270
    virtual const SElementalMenuItem* GetItem(int nIndex);                  // slot 12 (+0x60) 0x1401430f0

    const SElementalMenuItem* m_pItems; // +0x10
    int m_nCount;                       // +0x18
};
static_assert(sizeof(CElementalMenuData) == 0x20, "CElementalMenuData size");

class CElementalProcMenuData : public CElementalMenuData {
public:
    CElementalProcMenuData(int nCount, const SElementalProcMenuItem* pItems); // 0x140142470

    virtual const SElementalMenuItem* GetItem(int nIndex);                  // 0x140143120

    const SElementalProcMenuItem* m_pProcItems; // +0x20
};
static_assert(sizeof(CElementalProcMenuData) == 0x28, "CElementalProcMenuData size");

class CStringMenuData : public CMenuData {
public:
    CStringMenuData(int nCount, const char** ppszItems, const SMenuOption* pOption = NULL); // 0x1401426d0

    virtual int GetCount();                                                 // 0x140142de0
    virtual const char* GetText(int nIndex);                                // 0x140143200
    virtual BOOL IsVisible(int nIndex);                                     // 0x140143430
    virtual BOOL IsEnabled(int nIndex);                                     // 0x1401434f0
    virtual const char* GetString(int nIndex);                              // slot 12 (+0x60) 0x140143150

    const char** m_ppszItems;   // +0x10
    int m_nCount;               // +0x18
};
static_assert(sizeof(CStringMenuData) == 0x20, "CStringMenuData size");

class CStringProcMenuData : public CStringMenuData {
public:
    CStringProcMenuData(int nCount, const SStringProcMenuItem* pItems);     // 0x140142760

    virtual const char* GetString(int nIndex);                              // 0x140143180

    const SStringProcMenuItem* m_pProcItems;    // +0x20
};
static_assert(sizeof(CStringProcMenuData) == 0x28, "CStringProcMenuData size");

class CMenuBaseView : public CPushButton {
public:
    CMenuBaseView(CMenuData* pMenuData);                                    // 0x1401424f0

    virtual void Release();                                                 // 0x140142b40
    virtual BOOL OnKey(const DWORD* pKey);                                  // 0x140143750
    virtual BOOL OnCancel();                                                // 0x140143650
    virtual void OnButton(const POINT* pPos);                               // 0x140143570
    virtual BOOL IsFocusCursor() { return FALSE; }                          // 0x140143260
    virtual BOOL IsOverCursor() { return FALSE; }                           // 0x1401433d0: overrides CButton's slot (adjustor 0x1401433bc)

    BOOL Create(const RECT& rc, intptr_t nId, CView* pParent);              // 0x140142950

    CMenuData* m_pMenuData;         // +0x10
    CSurfaceSprite* m_pDimSprite;   // +0x18
};
static_assert(sizeof(CMenuBaseView) == 0xE0, "CMenuBaseView size");

int ShowMenu(CMenuData* pMenuData);                                         // 0x1401439f0
void RunElementalProcMenu(const SElementalProcMenuItem* pItems, int nCount);// 0x1401437d0
void RunStringProcMenu(const SStringProcMenuItem* pItems, int nCount);      // 0x140143890
int ShowStringMenu(const char** ppszItems, int nCount, const SMenuOption* pOption);     // 0x140144340
int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption); // 0x1401443f0

#pragma warning(pop)
