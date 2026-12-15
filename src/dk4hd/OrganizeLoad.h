#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CFleet;
class CShip;

struct SPostInfo {
    const char* m_pszName; // +0x00

    const char* GetName() const; // 0x14009bcd0 (DeckPersonnel.cpp)
};
static_assert(sizeof(SPostInfo) == 0x08, "SPostInfo size must be 0x08");

struct SShipLoad {
    uint8_t m_byTradingItem; // +0x00
    uint8_t m_byRank;        // +0x01
    uint8_t m_byTown;        // +0x02
    uint8_t m_pad03;         // +0x03
    int32_t m_nPrice;        // +0x04

    void Clear();                                                      // 0x1400fce60 (Fleet.cpp)
    int GetTradingItem() const;                                        // 0x1400f5010 (Fleet.cpp)
    int GetRank()  const;                                              // 0x1400f4f80 (Fleet.cpp)
    int IsValid() const;                                               // 0x1400f89b0 (Fleet.cpp)
    int GetPrice() const;                                              // 0x1401ea990
    int GetTown() const;                                               // 0x1401ea9b0
    void ClearBuyInfo();                                               // 0x1401eb750
    BOOL IsSpecial() const;                                            // 0x1402308c0 (Ship.cpp)
    void Set(int eTradingItem, int nRank, int eTown, int nPrice);      // 0x1400fe8b0 (Fleet.cpp)
};
static_assert(sizeof(SShipLoad) == 0x08, "SShipLoad size must be 0x08");

class CCapturedLoadSprite : public CSurfaceSprite {
public:
    CCapturedLoadSprite();                                             // 0x1401e1370
    virtual ~CCapturedLoadSprite();                                    // 0x1401e26a0

    virtual void Release();                                            // 0x1401e6bd0
    virtual void Update();                                             // 0x1401ea430

    BOOL Create(int eTradingItem, const POINT& ptStart, const POINT& ptEnd, int nPriority); // 0x1401e35a0

    POINT m_ptStart;    // +0x98
    POINT m_ptEnd;      // +0xA0
    int   m_nStep;      // +0xA8
    int   m_nPadAC;     // +0xAC
};
static_assert(sizeof(CCapturedLoadSprite) == 0x108, "CCapturedLoadSprite size must be 0x108");
static_assert(offsetof(CCapturedLoadSprite, m_ptStart) == 0x98, "CCapturedLoadSprite::m_ptStart");
static_assert(offsetof(CCapturedLoadSprite, m_ptEnd) == 0xA0, "CCapturedLoadSprite::m_ptEnd");
static_assert(offsetof(CCapturedLoadSprite, m_nStep) == 0xA8, "CCapturedLoadSprite::m_nStep");

class CShipLoadButton : public CSurfaceSprite, public CPushButton {
public:
    CShipLoadButton();                                                 // 0x1401e1c40
    virtual ~CShipLoadButton();                                        // 0x1401e27c0

    virtual void Release();                                            // 0x1401e7180
    virtual void OnOpen();                                             // 0x1401eb020
    virtual void OnClose();                                            // 0x1401eadc0
    virtual void OnMouseOver(BOOL bOver);                              // 0x1401eae80
    virtual void OnTrigger(const STriggerState* pState);               // 0x1401eb0c0

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent); // 0x1401e5c90
    void DrawLoad();                                                   // 0x1401e94b0
    SShipLoad* GetShipLoad();                                          // 0x1401ea7f0
    void SetShipLoad(const SShipLoad* pLoad);                          // 0x1401ebe20

    POINT m_aPos[2] = {
        { 0x0C6, 0x15B },
        { 0x0FC, 0x159 },
    };                                                                 // +0xA8..+0xB7
    SIZE m_aSize[2] = {
        { 0x060, 0x060 },
        { 0x02A, 0x02A },
    };                                                                 // +0xB8..+0xC7
    SShipLoad m_sShipLoad;                                             // +0xC8..+0xCF
};
static_assert(sizeof(CShipLoadButton) == 0x1E0, "CShipLoadButton size must be 0x1E0");
static_assert(offsetof(CShipLoadButton, m_aPos) == 0xA8, "CShipLoadButton::m_aPos");
static_assert(offsetof(CShipLoadButton, m_aSize) == 0xB8, "CShipLoadButton::m_aSize");
static_assert(offsetof(CShipLoadButton, m_sShipLoad) == 0xC8, "CShipLoadButton::m_sShipLoad");

class COrganizeLoadView : public CView {
public:
    COrganizeLoadView(int nMode);                                      // 0x1401e14b0
    virtual ~COrganizeLoadView();                                      // 0x1401e2760

    virtual BOOL IsModalBarrier() { return TRUE; }                     // 0x1401ead10
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401e9ac0
    virtual void Release();                                            // 0x1401e6c40

    void CaptureModal(CFleet* pEnemyFleet, int nMaxCount, CShip** papInTowShip, int nInTowCount); // 0x1401e3250
    BOOL ConfirmCancel();                                              // 0x1401e3490
    BOOL ConfirmDecide();                                              // 0x1401e34f0
    BOOL Create(const SShipLoad* pasInitLoad, int nInitCount);         // 0x1401e37b0
    void DistributeModal(SShipLoad* pasOutLoad, int* pnOutCount);      // 0x1401e7480
    void RunModal();                                                   // 0x1401e75c0
    void DrawShipInfo();                                               // 0x1401e8e90
    CView* GetFirstLoadButton();                                       // 0x1401ea510
    CView* GetDefaultLoadButton();                                     // 0x1401ea6a0
    intptr_t FindEmptyShipLoadSlot();                                  // 0x1401ea810
    int FindEmptyTempLoadSlot();                                       // 0x1401ea900
    void InitShipLoads();                                              // 0x1401eaaf0
    void OrganizeModal(const SShipLoad* pasInitLoad, int nInitCount);  // 0x1401eb270
    void UnloadAllShips();                                             // 0x1401eb310
    void UnloadCurrentShip();                                          // 0x1401eb4a0
    void SaveShipLoads();                                              // 0x1401eb780
    int MakePirateLoot(CFleet* pEnemyFleet, SShipLoad* pasOutLoad);    // 0x1401eb8f0
    void UpdateShipLoadButtons();                                      // 0x1401ebe80
    void SetTempLoads(const SShipLoad* pasLoad, int nCount);           // 0x1401ec150
    void SortTempLoads();                                              // 0x1401ec380
    void AnimateCaptureLoads(CFleet* pEnemyFleet, int nMaxCount);      // 0x1401ec540

    POINT m_aPos[20] = {
        { 0x080, 0x04C },
        { 0x358, 0x04C },
        { 0x0BE, 0x113 },
        { 0x0BE, 0x11B },
        { 0x0BE, 0x1DD },
        { 0x28A, 0x1DD },
        { 0x3B7, 0x0A7 },
        { 0x4D4, 0x35F },
        { 0x56A, 0x35F },
        { 0x3A3, 0x0E7 },
        { 0x3A9, 0x0ED },
        { 0x3DF, 0x0EC },
        { 0x419, 0x0E7 },
        { 0x3A3, 0x15D },
        { 0x0BE, 0x08F },
        { 0x0BE, 0x08F },
        { 0x138, 0x08F },
        { 0x0C0, 0x155 },
        { 0x0C6, 0x15B },
        { 0x139, 0x155 },
    };                                                                 // +0x80..+0x11F
    SIZE m_aSize[20] = {
        { 0x2D8, 0x200 },
        { 0x2DE, 0x388 },
        { 0x11A, 0x02C },
        { 0x11A, 0x01C },
        { 0x08C, 0x02E },
        { 0x08C, 0x02E },
        { 0x0F0, 0x01C },
        { 0x08C, 0x02E },
        { 0x08C, 0x02E },
        { 0x06C, 0x06C },
        { 0x060, 0x060 },
        { 0x02A, 0x02A },
        { 0x06C, 0x06C },
        { 0x06C, 0x06C },
        { 0x070, 0x070 },
        { 0x070, 0x070 },
        { 0x070, 0x070 },
        { 0x06C, 0x06C },
        { 0x060, 0x060 },
        { 0x06C, 0x06C },
    };                                                                 // +0x120..+0x1BF
    int m_nMode;                                                       // +0x1C0
    int m_eSelectFleetShip;                                            // +0x1C4
    SShipLoad m_asShipLoad[5][5];                                      // +0x1C8..+0x28F
    CShipLoadButton* m_apShipLoadBtn[5];                               // +0x290..+0x2B7
    CShipLoadButton* m_apTempLoadBtn[25];                              // +0x2B8..+0x37F
    CPushButton* m_apShipSelectBtn[5];                                 // +0x380..+0x3A7
    CSurfaceSprite* m_pBackSprite;                                     // +0x3A8
    CSurfaceSprite* m_pTempBackSprite;                                 // +0x3B0
    CSurfaceSprite* m_pShipInfoSprite;                                 // +0x3B8
    CSurface* m_pUnkSurf3C0;                                           // +0x3C0
    CSurface* m_pLoadBoxSurf;                                          // +0x3C8
};
static_assert(sizeof(COrganizeLoadView) == 0x3D0, "COrganizeLoadView size must be 0x3D0");
static_assert(offsetof(COrganizeLoadView, m_nMode) == 0x1C0, "COrganizeLoadView::m_nMode");
static_assert(offsetof(COrganizeLoadView, m_asShipLoad) == 0x1C8, "COrganizeLoadView::m_asShipLoad");
static_assert(offsetof(COrganizeLoadView, m_apShipLoadBtn) == 0x290, "COrganizeLoadView::m_apShipLoadBtn");
static_assert(offsetof(COrganizeLoadView, m_apTempLoadBtn) == 0x2B8, "COrganizeLoadView::m_apTempLoadBtn");
static_assert(offsetof(COrganizeLoadView, m_apShipSelectBtn) == 0x380, "COrganizeLoadView::m_apShipSelectBtn");
static_assert(offsetof(COrganizeLoadView, m_pBackSprite) == 0x3A8, "COrganizeLoadView::m_pBackSprite");
static_assert(offsetof(COrganizeLoadView, m_pLoadBoxSurf) == 0x3C8, "COrganizeLoadView::m_pLoadBoxSurf");

class CSupplyRateView : public CSurfaceSpriteView {
public:
    CSupplyRateView();                                                 // 0x1401e1f90
    virtual ~CSupplyRateView();                                        // 0x1401e2970

    virtual void Release();                                            // 0x1401e7230
    virtual BOOL IsModalBarrier() { return TRUE; }                     // 0x1401ead30
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401ea2c0

    BOOL Create(int nPriority);                                        // 0x1401e5de0
    void DrawInfo();                                                   // 0x1401e7700
    void ChangeRate(BOOL bIncrease);                                   // 0x1401ebd70

    POINT m_aPos[17] = {
        { 0x11A, 0x0E3 },
        { 0x270, 0x275 },
        { 0x2EF, 0x23E },
        { 0x270, 0x23D },
        { 0x2EF, 0x277 },
        { 0x159, 0x25C },
        { 0x1BE, 0x2C1 },
        { 0x288, 0x2C1 },
        { 0x293, 0x175 },
        { 0x1FA, 0x175 },
        { 0x1F6, 0x139 },
        { 0x1FC, 0x1CC },
        { 0x295, 0x1CC },
        { 0x25A, 0x303 },
        { 0x2EC, 0x303 },
        { 0x1B4, 0x1C1 },
        { 0x2FD, 0x1C1 },
    };                                                                 // +0xB0..+0x137
    SIZE m_aSize[17] = {
        { 0x2BA, 0x298 },
        { 0x05C, 0x01C },
        { 0x08B, 0x018 },
        { 0x05C, 0x01C },
        { 0x08B, 0x018 },
        { 0x0FE, 0x018 },
        { 0x0BD, 0x018 },
        { 0x0A4, 0x018 },
        { 0x05C, 0x01C },
        { 0x05C, 0x01C },
        { 0x0FC, 0x01C },
        { 0x05A, 0x020 },
        { 0x05A, 0x020 },
        { 0x08C, 0x02E },
        { 0x08C, 0x02E },
        { 0x036, 0x036 },
        { 0x036, 0x036 },
    };                                                                 // +0x138..+0x1BF
    CSurfaceSprite* m_pInfoSprite;                                     // +0x1C0
    int m_nWaterRate;                                                  // +0x1C8
};
static_assert(sizeof(CSupplyRateView) == 0x2C8, "CSupplyRateView size must be 0x2C8");
static_assert(offsetof(CSupplyRateView, m_aPos) == 0xB0, "CSupplyRateView::m_aPos");
static_assert(offsetof(CSupplyRateView, m_aSize) == 0x138, "CSupplyRateView::m_aSize");
static_assert(offsetof(CSupplyRateView, m_pInfoSprite) == 0x1C0, "CSupplyRateView::m_pInfoSprite");
static_assert(offsetof(CSupplyRateView, m_nWaterRate) == 0x1C8, "CSupplyRateView::m_nWaterRate");

void CaptureFleetLoad(CFleet* pEnemyFleet);                            // 0x1401e2ee0
void DistributeFleetLoad(SShipLoad* pasOutLoad, int* pnOutCount);      // 0x1401e7390
void ShowOrganizeLoadView(const SShipLoad* pasInitLoad, int nInitCount, BOOL bInPort); // 0x1401eb160
void ShowSupplyRateView(int nPriority);                                // 0x1401eb610
const SPostInfo* GetPostInfo(int ePost);                               // 0x1401ecb10

#pragma warning(pop)
