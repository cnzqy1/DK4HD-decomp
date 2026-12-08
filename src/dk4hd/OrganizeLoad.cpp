#include "Base/UiLayout.h"

#include "OrganizeLoad.h"
#include "ViewManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// Local enum types for operator++ / Inc helpers
enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

enum EShipLoad {
    SHIPLOAD_MIN = 0,
    NUM_SHIPLOAD = 5,
    ORG_SHIPLOAD_NONE = 6,
};

enum ETradingItem {
    TRADINGITEM_MIN = 0,
    NUM_TRADINGITEM = 0x69,
    INVALID_TRADINGITEM = 0x6A,
};

// FUNCTION: DK4HD 0x1401e2ac0
static EFleetShip& operator++(EFleetShip& r) {
    return r = (EFleetShip)(r + 1);
}

// FUNCTION: DK4HD 0x1401e2af0
static EShipLoad& operator++(EShipLoad& r) {
    return r = (EShipLoad)(r + 1);
}

// FUNCTION: DK4HD 0x1401eaa60
EFleetShip& IncEnum(EFleetShip& r) {
    return r = (EFleetShip)(r + 1);
}

// FUNCTION: DK4HD 0x1401eaa90
EShipLoad& IncEnum(EShipLoad& r) {
    return r = (EShipLoad)(r + 1);
}

// FUNCTION: DK4HD 0x1401eaac0
ETradingItem& IncEnum(ETradingItem& r) {
    return r = (ETradingItem)(r + 1);
}

struct SOrgByteField0 { uint8_t m_byVal; int Get() const; };
struct SOrgTownByte   { uint8_t m_byVal; int Get() const; };
struct SOrgByteField1 { uint8_t m_byVal; int Get() const; };
struct SOrgByteField2 { uint8_t m_byVal; int Get() const; };
struct SOrgByteField3 { uint8_t m_byVal; int Get() const; };
struct SOrgByteField4 { uint8_t m_byVal; int Get() const; };
struct SOrgByteField5 { uint8_t m_byVal; int Get() const; };
struct SOrgByteField6 { uint8_t m_byVal; int Get() const; };

// FUNCTION: DK4HD 0x1401ead90
int SOrgByteField0::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401ec9e0
int SOrgTownByte::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401eca00
int SOrgByteField1::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401eca20
int SOrgByteField2::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401eca40
int SOrgByteField3::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401eca60
int SOrgByteField4::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401eca80
int SOrgByteField5::Get() const { return m_byVal; }
// FUNCTION: DK4HD 0x1401ecaa0
int SOrgByteField6::Get() const { return m_byVal; }

struct SOrgUnusedFlag {
    uint8_t m_byFlags;
    static uint8_t BitMask(int nBit);
    int Get(int nBit) const;
};

struct SOrgTradingItemFlag {
    uint8_t m_byFlags;
    static uint8_t BitMask(int nBit);
    int Get(int nBit) const;
};

// FUNCTION: DK4HD 0x1401ea750
int SOrgUnusedFlag::Get(int nBit) const { return m_byFlags & BitMask(nBit); }
// FUNCTION: DK4HD 0x1401ead40
uint8_t SOrgUnusedFlag::BitMask(int nBit) { return (uint8_t)(1 << nBit); }
// FUNCTION: DK4HD 0x1401eaa00
int SOrgTradingItemFlag::Get(int nBit) const { return m_byFlags & BitMask(nBit); }
// FUNCTION: DK4HD 0x1401ecac0
uint8_t SOrgTradingItemFlag::BitMask(int nBit) { return (uint8_t)(1 << nBit); }

// External helpers and game classes
POINT operator*(const POINT& pt, int nScale);                          // 0x14002c510
POINT ScalePoint(POINT pt, int bScale);                                // 0x14002efa0
RECT ScaleRect(RECT rc, int bScale);                                   // 0x14002f050
SIZE MakeSize(int cx, int cy);                                         // 0x1400360c0
RECT MakeRectSize(const POINT& pos, const POINT& size);                // 0x1400308a0
POINT LerpPoint(const POINT& pt1, const POINT& pt2, int nCur, int nMax); // 0x14003c330
BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
int DeckMinInt(int a, int b);                                          // 0x140094060
int GetCrtRandMod(int nMax);                                           // 0x140140ab0
void ShowNarrationMessageId(int nMsgId, ...);                          // 0x1401472a0
BOOL ShowYesNoNarrationId(int nMsgId, ...);                            // 0x1401484c0
char* LongToString(int32_t nValue);                                    // 0x140246370
CBalloon* GetBalloon();                                                // 0x14002f9a0

// Fleet.cpp canonical exports

#define CSurface_CreateRef(pThis, sz) ((pThis)->CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(sz))))
#define CSurfaceTextArea_SetFontSizeRef(pThis, sz) ((pThis)->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(sz))))
#define CSurfaceTextArea_DrawTextCenter(pThis, txt, v, px, py, st) ((pThis)->DrawTextCenter((txt), (v), *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(px, py)), (st)))
#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakePoint(x, y) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((x), (y)))))
#define MakeRectSize(pos, sz) ::MakeRectSize((pos), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define RandInt GetCrtRandMod
#define ShowNarrationMessage ShowNarrationMessageId
#define ShowYesNoMessageId ShowYesNoNarrationId
#define CView_IsModal(p) ((p)->CView::IsModal())  // 0x14009c070 (DeckPersonnel.cpp)

#define LOAD_CLEAR(x) ((x).Clear())
#define LOAD_ITEM(x) ((x).GetTradingItem())
#define LOAD_RANK(x) ((x).GetRank())
#define LOAD_VALID(x) ((x).IsValid())
#define LOAD_SPECIAL(x) (reinterpret_cast<const SShipLoad*>(&(x))->IsSpecial())
#define LOAD_SET(x, i, c, t, p) (reinterpret_cast<SShipLoad*>(&(x))->Set((i), (c), (t), (p)))

class CDisplayManager {
public:
    void Update();                                                     // 0x1400469f0
};
extern CDisplayManager g_DisplayManager;                               // 0x1442967d0

class CDk4Game {
public:
    BOOL IsPkScenario() const;                                         // 0x140112440
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
extern CDk4Game g_Dk4Game;                                             // 0x1442988f0

class CPerson;
extern CPerson* GetPlayerPersonLocal();                                // 0x14009bde0

class CPlayerPerson {
public:
    void SetWaterRate(int nRate);                                      // 0x1401ec260
    int GetWaterRate() const;                                          // 0x1400f53f0 (Fleet.cpp)

    uint8_t m_pad00[0x7C];
    uint8_t m_byWaterRate;                                             // +0x7C
};

class CTradingItem {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual const char* GetName() const;                               // +0x10

    CSurface* CreateLargeIconSurface() const;                          // 0x140290d90
    BOOL IsOnMarket() const;                                           // 0x1401eac60
    enum ETradingItemKind GetKind() const;                             // 0x1400f5050 (Fleet.cpp)

    uint8_t m_pad08[0x0E];                                             // +0x08..+0x15
    SOrgTradingItemFlag m_byFlags;                                     // +0x16
};
extern CTradingItem* GetTradingItem(int eTradingItem);                 // 0x1400bc510

class CShipBase {
public:
    int GetCabinCount(int eCabin) const;                               // 0x14023e530
    CSurface* MakeStillSurface() const;                                // 0x14023ffe0
};

class CShip {
public:
    struct SShipLoad* GetLoad(int);                // 0x1400f2fc0 (Fleet.cpp)
    void ClearLoad(int);                    // 0x1400fce10 (Fleet.cpp)
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual const char* GetName() const;                               // +0x10
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual int GetDurability() const;                                 // +0x50
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void SetDurability(int nVal);                              // +0x70
    virtual void vfunc_78();
    virtual void vfunc_80();
    virtual int GetShipID() const;                                     // +0x88

    int CompactLoads();                                                // 0x1402309b0
    void SetLoad(int eShipLoad, const SShipLoad* pLoad);               // 0x140231940
    int BuildCopy(int eSrcShip, int eDockTown);                        // 0x14022f880
    void SetCapturedFlag();                                            // 0x1401eb8c0

    uint8_t m_pad08[0x46];                                             // +0x08..+0x4D
    uint16_t m_wEquipFlags;                                               // +0x4E
};

class CMobileShip {
public:
    int GetMode() const;                    // 0x1400f49e0 (Fleet.cpp)
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual int GetDurability() const;                                 // +0x50
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void vfunc_70();
    virtual void vfunc_78();
    virtual void vfunc_80();
    virtual int GetShipID() const;                                     // +0x88

    BOOL IsFlag(int nBit) const;                                       // 0x14014acd0
    BOOL IsSunk() const;                                               // 0x1401eacd0
};

enum EFleetShip;
class CFleet {
public:
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int GetCrew();                                      // 0x1400f0fd0 (Fleet.cpp)
    int GetLoadList(void* pasShipLoad);                 // 0x1400f2450 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    class CMobileShip* GetMobileShip(int eFleetShip);   // 0x1400f32a0 (Fleet.cpp)
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
    int GetSupplyCapacity();                            // 0x1400f4d20 (Fleet.cpp)
    CShip* GetShip(EFleetShip eFleetShip);                      // 0x1400a7f00
};

class CShipElement {
public:
    CShip* FindFreeShip();                                             // 0x14022fca0
};
extern CShipElement* GetShipElement();                                 // 0x1402a8a80

class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw();                                  // 0x14009bd40
};
extern CFleetElement* GetFleetElement();                               // 0x1402a7c30

static const POINT ORG_POS_ZERO = { 0, 0 };                            // 0x140584fd0
static const SIZE ORG_CAPTURED_ICON_SIZE = { 0x60, 0x60 };             // 0x140584fd8

static const SPostInfo g_aPostInfo[16] = {
    { "\x8a\xcd\x92\xb7" },
    { "\x95\x9b\x8a\xaf" },
    { "\x8eQ\x96""d" },
    { "\x8e\xe5\x8cv\x92\xb7" },
    { "\x91\xaa\x97\xca\x8em" },
    { "\x91\x80\x94\xbf\x8e\xe8" },
    { "\x91\x80\x91\xc7\x8e\xe8" },
    { "\x8c\xa9\x92\xa3\x82\xe8" },
    { "\x8e""a\x8d\x9e\x91\xe0\x92\xb7" },
    { "\x96""C\x8c\x82\x8e\xe8" },
    { "\x90\xe9\x8b\xb3\x8et" },
    { "\x91""D\x88\xe3" },
    { "\x97\xbf\x97\x9d\x92\xb7" },
    { "\x91""D\x91\xe5\x8dH" },
    { "\x8e\x94\x88\xe7\x88\xf5" },
    { "\x8d""b\x94\xc2\x97v\x88\xf5" },
};

// FUNCTION: DK4HD 0x1401ea7b0
static CFleet* GetPlayerMainFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1401ea5c0
static int GetCapturedLoadSpace(CFleet* pEnemyFleet) {
    int nCount = 0;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; IncEnum(eFleetShip)) {
        CMobileShip* pShip = static_cast<CMobileShip*>(pEnemyFleet->GetMobileShip(eFleetShip));
        if (pShip != NULL && pShip->GetMode() == 4 && !pShip->IsSunk()) {
            nCount += reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10);
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401ec280
static void SwapShipLoadIfGreater(SShipLoad* p1, SShipLoad* p2) {
    if (LOAD_ITEM(*p1) > LOAD_ITEM(*p2) ||
        (LOAD_ITEM(*p1) == LOAD_ITEM(*p2) && LOAD_RANK(*p1) > LOAD_RANK(*p2))) {
        SShipLoad sShipLoad = *p2;
        *p2 = *p1;
        *p1 = sShipLoad;
    }
}

// FUNCTION: DK4HD 0x1401ea990
int SShipLoad::GetPrice() const {
    return m_nPrice;
}

// FUNCTION: DK4HD 0x1401ea9b0
int SShipLoad::GetTown() const {
    return reinterpret_cast<const SOrgTownByte*>(&m_byTown)->Get();
}

// FUNCTION: DK4HD 0x1401eb750
void SShipLoad::ClearBuyInfo() {
    m_byTown = 0x62;
    m_nPrice = 0;
}

// FUNCTION: DK4HD 0x1401eac60
BOOL CTradingItem::IsOnMarket() const {
    return m_byFlags.Get(0) > 0 ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401eacd0
BOOL CMobileShip::IsSunk() const {
    return IsFlag(2);
}

// FUNCTION: DK4HD 0x1401eb8c0
void CShip::SetCapturedFlag() {
    m_wEquipFlags |= 0x8000;
}

// FUNCTION: DK4HD 0x1401ec260
void CPlayerPerson::SetWaterRate(int nRate) {
    m_byWaterRate = (uint8_t)nRate;
}

// FUNCTION: DK4HD 0x1401e1370
CCapturedLoadSprite::CCapturedLoadSprite()
    : m_nStep(0) {
}

// FUNCTION: DK4HD 0x1401e14b0
COrganizeLoadView::COrganizeLoadView(int nMode)
    : m_nMode(nMode)
    , m_eSelectFleetShip(0)
    , m_pBackSprite(NULL)
    , m_pTempBackSprite(NULL)
    , m_pShipInfoSprite(NULL)
    , m_pUnkSurf3C0(NULL)
    , m_pLoadBoxSurf(NULL) {
    int i;
    for (i = 0; i < 5; ++i) {
        m_apShipLoadBtn[i] = NULL;
    }
    for (i = 0; i < 25; ++i) {
        m_apTempLoadBtn[i] = NULL;
    }
    for (i = 0; i < 5; ++i) {
        m_apShipSelectBtn[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1401e1c40
CShipLoadButton::CShipLoadButton() {
    LOAD_CLEAR(m_sShipLoad);
}

// FUNCTION: DK4HD 0x1401e1f90
CSupplyRateView::CSupplyRateView()
    : m_pInfoSprite(NULL) {
}

// FUNCTION: DK4HD 0x1401e26a0
CCapturedLoadSprite::~CCapturedLoadSprite() {
}

// FUNCTION: DK4HD 0x1401e2760
COrganizeLoadView::~COrganizeLoadView() {
}

// FUNCTION: DK4HD 0x1401e27c0
CShipLoadButton::~CShipLoadButton() {
}

// FUNCTION: DK4HD 0x1401e2970
CSupplyRateView::~CSupplyRateView() {
}

// FUNCTION: DK4HD 0x1401e2ee0
void CaptureFleetLoad(CFleet* pEnemyFleet) {
    int nTotalSpace = 0;
    int nInTowCount = 0;
    CShip* apInTowShip[5];

    for (EFleetShip eCaputureShip = FLEETSHIP_MIN; eCaputureShip < NUM_FLEETSHIP; IncEnum(eCaputureShip)) {
        CMobileShip* pMobileShip = static_cast<CMobileShip*>(pEnemyFleet->GetMobileShip(eCaputureShip));
        if (pMobileShip != NULL && pMobileShip->GetMode() == 4 && !pMobileShip->IsSunk()) {
            nTotalSpace += reinterpret_cast<const CShipBase*>(pMobileShip)->GetCabinCount(10);
            if (g_Dk4Game.IsPkScenario()) {
                CShip* pNewShip = GetShipElement()->FindFreeShip();
                if (pNewShip != NULL) {
                    pNewShip->BuildCopy(pMobileShip->GetShipID(), 0x62);
                    pNewShip->SetCapturedFlag();
                    pNewShip->SetDurability(pMobileShip->GetDurability());
                    apInTowShip[nInTowCount] = pNewShip;
                    ++nInTowCount;
                }
            }
        }
    }

    GetPlayerMainFleet()->CompactShips();
    if (nTotalSpace > 0) {
        SShipLoad asShipLoad[25];
        int nLoadCount = pEnemyFleet->GetLoadList(asShipLoad);
        if (nLoadCount > 0 || pEnemyFleet->GetForceID() == 0x1A) {
            COrganizeLoadView cView(g_Dk4Game.IsPkScenario() ? 4 : 3);
            cView.CaptureModal(pEnemyFleet, nTotalSpace, apInTowShip, nInTowCount);
        }
    }
    if (nInTowCount > 0) {
        ShowNarrationMessage(0x143);
    }
}

// FUNCTION: DK4HD 0x1401e3250
void COrganizeLoadView::CaptureModal(CFleet* pEnemyFleet, int nMaxCount, CShip** papInTowShip, int nInTowCount) {
    if (Create(NULL, 0)) {
        Open();
        AnimateCaptureLoads(pEnemyFleet, nMaxCount);
        RunModal();
        Close();
    }
    if (nInTowCount > 0) {
        int nIdx = 0;
        SShipLoad* pLoad;
        for (;;) {
            pLoad = m_apTempLoadBtn[nIdx]->GetShipLoad();
            if (LOAD_VALID(*pLoad)) {
                break;
            }
            ++nIdx;
            if (nIdx >= 25) {
                goto done;
            }
        }
        for (int i = 0; i < nInTowCount; ++i) {
            int nCabins = reinterpret_cast<const CShipBase*>(papInTowShip[i])->GetCabinCount(10);
            for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < nCabins; IncEnum(eShipLoad)) {
                papInTowShip[i]->SetLoad(eShipLoad, pLoad);
                for (;;) {
                    ++nIdx;
                    if (nIdx >= 25) {
                        goto done;
                    }
                    pLoad = m_apTempLoadBtn[nIdx]->GetShipLoad();
                    if (LOAD_VALID(*pLoad)) {
                        break;
                    }
                }
            }
        }
    }
done:
    Release();
}

// FUNCTION: DK4HD 0x1401e3490
BOOL COrganizeLoadView::ConfirmCancel() {
    switch (m_nMode) {
    case 3:
        return ShowYesNoMessageId(0x13D);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401e34f0
BOOL COrganizeLoadView::ConfirmDecide() {
    if (FindEmptyTempLoadSlot()) {
        switch (m_nMode) {
        case 0:
        case 1:
            return ShowYesNoMessageId(0x104);
        case 3:
            return ShowYesNoMessageId(0x13D);
        case 4:
            return ShowYesNoMessageId(0x146);
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401e35a0
BOOL CCapturedLoadSprite::Create(int eTradingItem, const POINT& ptStart, const POINT& ptEnd, int nPriority) {
    BOOL bResult = CSurface::Create(reinterpret_cast<const CSize*>(&ORG_CAPTURED_ICON_SIZE));
    if (bResult) {
        m_ptStart = ptStart;
        m_ptEnd = ptEnd;
        RECT rcArea = MakeRectSize(ptStart, ScaleSize(ORG_CAPTURED_ICON_SIZE, 1));
        Attach(rcArea, nPriority, NULL);
        LoadG1TEx("TItem48.dk4", eTradingItem, NULL, NULL, 0, 0);
    }
    return bResult;
}

// FUNCTION: DK4HD 0x1401e37b0
BOOL COrganizeLoadView::Create(const SShipLoad* pasInitLoad, int nInitCount) {
    int nPriority = 0x191;
    BOOL bResult = CView::Create(0, NULL);
    if (bResult) {
        InitShipLoads();

        m_pBackSprite = new CSurfaceSprite;
        POINT pos = ScalePoint(m_aPos[0], 1);
        SIZE size = ScaleSize(m_aSize[0], 1);
        POINT dist;
        m_pBackSprite->Create(reinterpret_cast<const CSize*>(&size));
        m_pBackSprite->LoadG1TEx("InfoBox2.dk4", 0x0E, NULL, NULL, 0, 0);
        m_pBackSprite->Attach(MakeRectSize(pos, size), nPriority, NULL);

        pos = ScalePoint(m_aPos[14] - m_aPos[0], 1);
        dist = ScalePoint(m_aPos[16] - m_aPos[14], 1);
        size = ScaleSize(m_aSize[14], 1);

        CSurface* pFrameSurf = new CSurface;
        pFrameSurf->LoadFromFile("InfoBox2.dk4", 0x10, 0, 0);
        for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(eFleetShip));
            if (pShip != NULL) {
                RECT rc = MakeRectSize(pos + dist * eFleetShip, size);
                CSurface* pIconSurf = reinterpret_cast<const CShipBase*>(pShip)->MakeStillSurface();
                m_pBackSprite->CopyFrom(pIconSurf, &rc, NULL);
                m_pBackSprite->CopyFrom(pFrameSurf, &rc, NULL);
                if (pIconSurf != NULL) {
                    pIconSurf->Release();
                    delete pIconSurf;
                    pIconSurf = NULL;
                }
            }
        }
        if (pFrameSurf != NULL) {
            pFrameSurf->Release();
            delete pFrameSurf;
            pFrameSurf = NULL;
        }

        m_pTempBackSprite = new CSurfaceSprite;
        pos = ScalePoint(m_aPos[1], 1);
        size = ScaleSize(m_aSize[1], 1);
        m_pTempBackSprite->Create(reinterpret_cast<const CSize*>(&size));
        m_pTempBackSprite->LoadG1TEx("InfoBox2.dk4", 0x0F, NULL, NULL, 0, 0);
        m_pTempBackSprite->Attach(MakeRectSize(pos, size), nPriority, NULL);

        const char* szOrganizeLoadKind[5] = {
            "\x88\xea\x8e\x9e\x92u\x82\xab\x8f\xea",
            "\x88\xea\x8e\x9e\x92u\x82\xab\x8f\xea",
            "\x94z\x95z\x95i",
            "\x90\xed\x97\x98\x95i",
            "\x90\xed\x97\x98\x95i",
        };
        pos = ScalePoint(m_aPos[6] - m_aPos[1], 1);
        size = ScaleSize(m_aSize[6], 1);
        RECT rc = MakeRectSize(pos, size);
        {
            CSurfaceTextArea cWriter(m_pTempBackSprite);
            cWriter.SetRect(rc);
            CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0E, 0x1C }), 1));
            CSurfaceTextArea_DrawTextCenter(&cWriter, szOrganizeLoadKind[m_nMode], FALSE, POINT{ 0, 0 }, NULL);
            cWriter.InitArea();
        }

        m_pLoadBoxSurf = new CSurface;
        m_pLoadBoxSurf->LoadFromFile("InfoBox2.dk4", 0x11, 0, 0);

        pos = ScalePoint(m_aPos[2], 1);
        dist = ScalePoint(m_aPos[19] - m_aPos[17], 1);
        POINT pos2 = ScalePoint(m_aPos[17] + *(const POINT*)&m_aSize[17], 1) + dist * 5;
        size = *(const SIZE*)&(pos2 - pos);

        m_pShipInfoSprite = new CSurfaceSprite;
        m_pShipInfoSprite->Create(reinterpret_cast<const CSize*>(&size));
        m_pShipInfoSprite->Attach(MakeRectSize(pos, size), nPriority, NULL);
        CSurface_FillRectColor(m_pShipInfoSprite, NULL, 0x00FF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pShipInfoSprite, &ORG_POS_ZERO, -1);
        DrawShipInfo();

        pos = ScalePoint(m_aPos[14], 1);
        dist = ScalePoint(m_aPos[16] - m_aPos[14], 1);
        size = ScaleSize(m_aSize[14], 1);
        int i;
        for (i = 0; i < 5; ++i) {
            m_apShipSelectBtn[i] = new CPushButton;
            m_apShipSelectBtn[i]->Create(MakeRectSize(pos + dist * i, size), i + 0x25, this);
            if (reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(i)) != NULL) {
                m_apShipSelectBtn[i]->Open();
            }
        }

        pos = ScalePoint(m_aPos[17], 1);
        dist = ScalePoint(m_aPos[19] - m_aPos[17], 1);
        POINT distFrameItem = ScalePoint(m_aPos[18] - m_aPos[17], 1);
        size = ScaleSize(m_aSize[18], 1);
        for (i = 0; i < 5; ++i) {
            m_apShipLoadBtn[i] = new CShipLoadButton;
            m_apShipLoadBtn[i]->Create(nPriority, MakeRectSize(pos + dist * i + distFrameItem, size), i + 5, this);
        }

        pos = m_aPos[9];
        dist = MakePoint(m_aPos[12].x - m_aPos[9].x, m_aPos[13].y - m_aPos[9].y);
        {
            POINT distFrameItem = m_aPos[10] - m_aPos[9];
            size = m_aSize[10];
            for (i = 0; i < 25; ++i) {
                RECT rc = MakeRectSize(pos + MakePoint(dist.x * (i % 5), dist.y * (i / 5)) + distFrameItem, size);
                m_apTempLoadBtn[i] = new CShipLoadButton;
                m_apTempLoadBtn[i]->Create(nPriority, ScaleRect(rc, 1), i + 0x0B, this);
                m_apTempLoadBtn[i]->Open();
            }
        }

        UpdateShipLoadButtons();
        SetTempLoads(pasInitLoad, nInitCount);

        {
            RECT rc = m_apShipSelectBtn[0]->GetScreenRect();
            GetSelectMarker()->ShowType(rc, 3, NULL, 0x259);
        }

        CStandardGraphicalButton* pBtnUnloadAll = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[4], 1);
        size = ScaleSize(m_aSize[4], 1);
        pBtnUnloadAll->Create(nPriority, MakeRectSize(pos, size), 3, this, "InfoBox.dk4", 0x11,
                              "\x91S\x91""D\x94\xc0\x8fo", TRUE, NULL, FALSE);
        pBtnUnloadAll->Open();

        CStandardGraphicalButton* pBtnUnloadShip = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[5], 1);
        size = ScaleSize(m_aSize[5], 1);
        pBtnUnloadShip->Create(nPriority, MakeRectSize(pos, size), 4, this, "InfoBox.dk4", 0x11,
                               "\x88\xea\x8a\x87\x94\xc0\x8fo", TRUE, NULL, FALSE);
        pBtnUnloadShip->Open();

        CStandardGraphicalButton* pBtnDecide = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[7], 1);
        size = ScaleSize(m_aSize[7], 1);
        pBtnDecide->Create(nPriority, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x14,
                           "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
        pBtnDecide->Open();

        CStandardGraphicalButton* pBtnCancel = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[8], 1);
        size = ScaleSize(m_aSize[8], 1);
        pBtnCancel->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x11,
                           "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
        pBtnCancel->Open();
    }
    return bResult;
}

// FUNCTION: DK4HD 0x1401e5c90
BOOL CShipLoadButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    CSurface_CreateRef(this, GetRectSize(rc));
    CSurface_FillRectColor(this, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(this, &ORG_POS_ZERO, -1);
    Attach(rc, nPriority, NULL);
    SetVisible(FALSE);
    return CRectView::Create(rc, nId, pParent);
}

// FUNCTION: DK4HD 0x1401e5de0
BOOL CSupplyRateView::Create(int nPriority) {
    POINT pos = ScalePoint(m_aPos[0], 1);
    SIZE size = ScaleSize(m_aSize[0], 1);
    BOOL bResult = LoadFromFile("InfoBox2.dk4", 0x12, 0, 0);
    if (bResult) {
        bResult = CModelFlatSpriteView::Create(nPriority, MakeRectSize(pos, size), 0, NULL);
        m_nWaterRate = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetWaterRate();

        m_pInfoSprite = new CSurfaceSprite;
        m_pInfoSprite->Create(reinterpret_cast<const CSize*>(&size));
        CSurface_FillRectColor(m_pInfoSprite, NULL, 0x00FF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pInfoSprite, &ORG_POS_ZERO, -1);
        m_pInfoSprite->Attach(MakeRectSize(pos, size), nPriority, NULL);
        DrawInfo();

        CStandardGraphicalButton* pBtnLeft = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[15] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[15], 1);
        pBtnLeft->Create(nPriority, MakeRectSize(pos, size), 3, this, "InfoBox.dk4", 0, -1, TRUE);
        pBtnLeft->Open();

        CStandardGraphicalButton* pBtnRight = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[16] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[16], 1);
        pBtnRight->Create(nPriority, MakeRectSize(pos, size), 4, this, "InfoBox.dk4", 1, -1, TRUE);
        pBtnRight->Open();

        CStandardGraphicalButton* pBtnDecide = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[13] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[13], 1);
        pBtnDecide->Create(nPriority, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x14,
                           "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
        pBtnDecide->Open();

        CStandardGraphicalButton* pBtnCancel = new CStandardGraphicalButton;
        pos = ScalePoint(m_aPos[14] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[14], 1);
        pBtnCancel->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x11,
                           "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
        pBtnCancel->Open();
    }
    return bResult;
}

// FUNCTION: DK4HD 0x1401e6bd0
void CCapturedLoadSprite::Release() {
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x1401e6c40
void COrganizeLoadView::Release() {
    if (m_pBackSprite != NULL) {
        m_pBackSprite->Release();
        m_pBackSprite->Detach();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pTempBackSprite != NULL) {
        m_pTempBackSprite->Release();
        m_pTempBackSprite->Detach();
        delete m_pTempBackSprite;
        m_pTempBackSprite = NULL;
    }
    if (m_pShipInfoSprite != NULL) {
        m_pShipInfoSprite->Release();
        m_pShipInfoSprite->Detach();
        delete m_pShipInfoSprite;
        m_pShipInfoSprite = NULL;
    }
    if (m_pUnkSurf3C0 != NULL) {
        m_pUnkSurf3C0->Release();
        delete m_pUnkSurf3C0;
        m_pUnkSurf3C0 = NULL;
    }
    if (m_pLoadBoxSurf != NULL) {
        m_pLoadBoxSurf->Release();
        delete m_pLoadBoxSurf;
        m_pLoadBoxSurf = NULL;
    }
    GetSelectMarker()->Release();
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x1401e7180
void CShipLoadButton::Release() {
    CSurface::Release();
    Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x1401e7230
void CSupplyRateView::Release() {
    if (m_pInfoSprite != NULL) {
        m_pInfoSprite->Release();
        m_pInfoSprite->Detach();
        delete m_pInfoSprite;
        m_pInfoSprite = NULL;
    }
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1401e7390
void DistributeFleetLoad(SShipLoad* pasOutLoad, int* pnOutCount) {
    GetPlayerMainFleet()->CompactShips();
    *pnOutCount = 0;
    COrganizeLoadView cView(2);
    cView.DistributeModal(pasOutLoad, pnOutCount);
}

// FUNCTION: DK4HD 0x1401e7480
void COrganizeLoadView::DistributeModal(SShipLoad* pasOutLoad, int* pnOutCount) {
    if (Create(NULL, 0)) {
        Open();
        RunModal();
        Close();
    }
    if (GetModalResult() == 1) {
        for (int i = 0; i < 25; ++i) {
            if (LOAD_ITEM(*m_apTempLoadBtn[i]->GetShipLoad()) != 0x6A) {
                pasOutLoad[*pnOutCount] = *m_apTempLoadBtn[i]->GetShipLoad();
                ++(*pnOutCount);
            }
        }
    }
    Release();
}

// FUNCTION: DK4HD 0x1401e75c0
void COrganizeLoadView::RunModal() {
    BOOL bDone = FALSE;
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && !bDone) {
        EndModal(-1, TRUE);
        SetModal(TRUE);
        while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && CView_IsModal(this)) {
            g_ViewManager.PumpMessage();
        }
        switch (GetModalResult()) {
        case 1:
            if (ConfirmDecide()) {
                bDone = TRUE;
            }
            break;
        case 2:
            if (ConfirmCancel()) {
                bDone = TRUE;
            }
            break;
        default:
            bDone = TRUE;
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1401e7700
void CSupplyRateView::DrawInfo() {
    CSurface_FillRectColor(m_pInfoSprite, NULL, 0x00FF00FF);

    CSurfaceTextArea cWriter(m_pInfoSprite);
    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x10, 0x20 }), 1));

    POINT pos = ScalePoint(m_aPos[11] - m_aPos[0], 1);
    SIZE size = ScaleSize(m_aSize[11], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, LongToString(m_nWaterRate), FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[12] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[12], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, LongToString(100 - m_nWaterRate), FALSE, POINT{ 0, 0 }, NULL);

    cWriter.SetTextColor(0xFFB0E2F5);
    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0C, 0x18 }), 1));

    int nCapacity = GetPlayerMainFleet()->GetSupplyCapacity();
    pos = ScalePoint(m_aPos[2] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[2], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, LongToString(nCapacity * m_nWaterRate / 100), FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[4] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[4], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, LongToString(nCapacity * (100 - m_nWaterRate) / 100), FALSE, POINT{ 0, 0 }, NULL);

    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0C, 0x18 }), 1));

    int anSupply[2];
    GetPlayerMainFleet()->GetSupplies(anSupply);
    int nConsume = (GetPlayerMainFleet()->GetCrew() > 1) ? GetPlayerMainFleet()->GetCrew() : 1;
    int nDays = ((anSupply[0] < anSupply[1]) ? anSupply[0] : anSupply[1]) * 10 / nConsume;
    nDays = (nDays < 999) ? nDays : 999;

    pos = ScalePoint(m_aPos[7] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[7], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, LongToString(nDays), FALSE, POINT{ 0, 0 }, NULL);

    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0E, 0x1C }), 1));

    pos = ScalePoint(m_aPos[10] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[10], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, "\x95\xa8\x8e\x91\x95\xe2\x8b\x8b\x97\xa6\x95\xcf\x8dX", FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[9] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[9], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, "\x90\x85", FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[3] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[3], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, "\x90\x85", FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[8] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[8], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, "\x90H\x97\xbf", FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[1] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[1], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, "\x90H\x97\xbf", FALSE, POINT{ 0, 0 }, NULL);

    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0C, 0x18 }), 1));

    pos = ScalePoint(m_aPos[7] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[7], 1);
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawText("\x96\xf1", FALSE, NULL);
    cWriter.DrawTextRight("\x93\xfa", NULL);

    cWriter.SetTextColor(0xFFEAEAEA);

    pos = ScalePoint(m_aPos[5] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[5], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, "\x91S\x95\xe2\x8b\x8b\x8e\x9e\x90\xcf\x8d\xda\x95\xa8\x8e\x91\x97\xca", FALSE, POINT{ 0, 0 }, NULL);

    pos = ScalePoint(m_aPos[6] - m_aPos[0], 1);
    size = ScaleSize(m_aSize[6], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextRight("\x8c\xbb\x8dq\x8ds\x89\xc2\x94\\\x93\xfa\x90\x94", NULL);

    cWriter.InitArea();
    m_pInfoSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1401e8e90
void COrganizeLoadView::DrawShipInfo() {
    CSurface_FillRectColor(m_pShipInfoSprite, NULL, 0x00FF00FF);

    CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(m_eSelectFleetShip));
    CSurfaceTextArea cWriter(m_pShipInfoSprite);
    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0E, 0x1C }), 1));
    cWriter.SetTextColor(0xFFB0E2F5);

    POINT pos = ScalePoint(m_aPos[3] - m_aPos[2], 1);
    SIZE size = ScaleSize(m_aSize[3], 1);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_DrawTextCenter(&cWriter, pShip->GetName(), FALSE, POINT{ 0, 0 }, NULL);
    cWriter.InitArea();

    pos = ScalePoint(m_aPos[17] - m_aPos[2], 1);
    POINT dist = ScalePoint(m_aPos[19] - m_aPos[17], 1);
    size = ScaleSize(m_aSize[17], 1);
    int nCabins = reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10);
    for (int i = 0; i < nCabins; ++i) {
        POINT posBox = pos + dist * i;
        RECT rcArea = MakeRectSize(posBox, size);
        m_pShipInfoSprite->CopyFrom(m_pLoadBoxSurf, &rcArea, NULL);
    }

    m_pShipInfoSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1401e94b0
void CShipLoadButton::DrawLoad() {
    int eTradingItem = LOAD_ITEM(m_sShipLoad);
    if (eTradingItem != 0x6A) {
        CTradingItem* pItem = GetTradingItem(eTradingItem);
        CSurface* pSurf = pItem->CreateLargeIconSurface();
        CopyFrom(pSurf, NULL, NULL);
        if (pSurf != NULL) {
            pSurf->Release();
            delete pSurf;
            pSurf = NULL;
        }

        POINT pos = ScalePoint(m_aPos[1] - m_aPos[0], 1);
        SIZE size = ScaleSize(m_aSize[1], 1);
        RECT rc = MakeRectSize(pos, size);

        pSurf = new CSurface;
        pSurf->LoadFromFile("InfoBox2.dk4", 0x40, 0, 0);
        CopyFrom(pSurf, &rc, NULL);
        if (pSurf != NULL) {
            pSurf->Release();
            delete pSurf;
            pSurf = NULL;
        }

        CSurfaceTextArea cWriter(this);
        cWriter.SetRect(rc);
        CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x0B, 0x16 }), 1));
        if (LOAD_SPECIAL(m_sShipLoad)) {
            CSurfaceTextArea_DrawTextCenter(&cWriter, "\x81\x9a", FALSE, POINT{ 0, 0 }, NULL);
        } else {
            CSurfaceTextArea_DrawTextCenter(&cWriter, LongToString(LOAD_RANK(m_sShipLoad)), FALSE, POINT{ 0, 0 }, NULL);
        }
        cWriter.InitArea();
    } else {
        CSurface_FillRectColor(this, NULL, 0x00FF00FF);
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x1401e9ac0
void COrganizeLoadView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 5 && nId < 10) {
        int nSlot = (int)(nId - 5);
        SShipLoad* pLoad = &m_asShipLoad[m_eSelectFleetShip][nSlot];
        if (LOAD_ITEM(*pLoad) != 0x6A) {
            int nTempSlot = FindEmptyTempLoadSlot();
            if (nTempSlot != -1) {
                m_apTempLoadBtn[nTempSlot]->SetShipLoad(pLoad);
                LOAD_CLEAR(*pLoad);
                m_apShipLoadBtn[nSlot]->SetShipLoad(pLoad);
                SortTempLoads();
                if (m_apShipLoadBtn[nSlot]->IsMouseOver()) {
                    m_apShipLoadBtn[nSlot]->OnMouseOver(TRUE);
                }
            }
        }
    } else if (nId >= 0x0B && nId < 0x24) {
        int nTempSlot = (int)(nId - 0x0B);
        SShipLoad sShipLoad = *m_apTempLoadBtn[nTempSlot]->GetShipLoad();
        if (LOAD_ITEM(sShipLoad) != 0x6A) {
            int nSlot = (int)FindEmptyShipLoadSlot();
            if (nSlot != 6) {
                LOAD_SET(m_asShipLoad[m_eSelectFleetShip][nSlot],
                    LOAD_ITEM(sShipLoad),
                    LOAD_RANK(sShipLoad),
                    sShipLoad.GetTown(),
                    sShipLoad.GetPrice());
                m_apShipLoadBtn[nSlot]->SetShipLoad(&sShipLoad);
                LOAD_CLEAR(sShipLoad);
                m_apTempLoadBtn[nTempSlot]->SetShipLoad(&sShipLoad);
                SortTempLoads();
                if (m_apTempLoadBtn[nTempSlot]->IsMouseOver()) {
                    m_apTempLoadBtn[nTempSlot]->OnMouseOver(TRUE);
                }
            }
        }
    } else if (nId >= 0x25 && nId < 0x2A) {
        m_eSelectFleetShip = (int)(nId - 0x25);
        DrawShipInfo();
        UpdateShipLoadButtons();
        RECT rc = MakeRectSize(
            m_apShipSelectBtn[m_eSelectFleetShip]->GetScreenPos(),
            GetRectSize(m_apShipSelectBtn[0]->GetScreenRect()));
        GetSelectMarker()->ShowType(rc, 3, NULL, 0x259);
    } else if (nId == 3) {
        UnloadAllShips();
    } else if (nId == 4) {
        UnloadCurrentShip();
    } else if (nId == 1) {
        SaveShipLoads();
        EndModal(1, TRUE);
    } else if (nId == 2) {
        EndModal(2, TRUE);
    }
}

// FUNCTION: DK4HD 0x1401ea2c0
void CSupplyRateView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 1:
        reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetWaterRate(m_nWaterRate);
        EndModal(nId, TRUE);
        break;
    case 2:
        EndModal(nId, TRUE);
        break;
    case 3:
        ChangeRate(TRUE);
        break;
    case 4:
        ChangeRate(FALSE);
        break;
    }
}

// FUNCTION: DK4HD 0x1401ea430
void CCapturedLoadSprite::Update() {
    if (++m_nStep <= 7) {
        SetPos(LerpPoint(m_ptStart, m_ptEnd, m_nStep, 7));
    }
}

// FUNCTION: DK4HD 0x1401ea510
CView* COrganizeLoadView::GetFirstLoadButton() {
    return m_apShipLoadBtn[0];
}

// FUNCTION: DK4HD 0x1401ea6a0
CView* COrganizeLoadView::GetDefaultLoadButton() {
    return m_apShipLoadBtn[0];
}

// FUNCTION: DK4HD 0x1401ea7f0
SShipLoad* CShipLoadButton::GetShipLoad() {
    return &m_sShipLoad;
}

// FUNCTION: DK4HD 0x1401ea810
intptr_t COrganizeLoadView::FindEmptyShipLoadSlot() {
    CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(m_eSelectFleetShip));
    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10); IncEnum(eShipLoad)) {
        if (LOAD_ITEM(m_asShipLoad[m_eSelectFleetShip][eShipLoad]) == 0x6A) {
            return static_cast<uint32_t>(eShipLoad);
        }
    }
    return 6;
}

// FUNCTION: DK4HD 0x1401ea900
int COrganizeLoadView::FindEmptyTempLoadSlot() {
    for (int i = 0; i < 25; ++i) {
        if (LOAD_ITEM(*m_apTempLoadBtn[i]->GetShipLoad()) == 0x6A) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x1401eaaf0
void COrganizeLoadView::InitShipLoads() {
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(eFleetShip));
        if (pShip != NULL) {
            pShip->CompactLoads();
            for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
                m_asShipLoad[eFleetShip][eShipLoad] = *static_cast<SShipLoad*>(pShip->GetLoad(eShipLoad));
            }
        } else {
            for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
                LOAD_CLEAR(m_asShipLoad[eFleetShip][eShipLoad]);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401eadc0
void CShipLoadButton::OnClose() {
    CView::OnClose();
    SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x1401eae80
void CShipLoadButton::OnMouseOver(BOOL bOver) {
    CButton::OnMouseOver(bOver);
    if (bOver) {
        int eTradingItem = LOAD_ITEM(m_sShipLoad);
        if (eTradingItem != 0x6A) {
            GetBalloon()->Show(GetTradingItem(eTradingItem)->GetName(), GetScreenPos(), 0, 0, -4, NULL);
            return;
        }
    }
    GetBalloon()->Hide();
}

// FUNCTION: DK4HD 0x1401eb020
void CShipLoadButton::OnOpen() {
    CView::OnOpen();
    SetVisible(TRUE);
}

// FUNCTION: DK4HD 0x1401eb0c0
void CShipLoadButton::OnTrigger(const STriggerState* pState) {
    NotifyParent(GetId(), pState);
}

// FUNCTION: DK4HD 0x1401eb160
void ShowOrganizeLoadView(const SShipLoad* pasInitLoad, int nInitCount, BOOL bInPort) {
    GetPlayerMainFleet()->CompactShips();
    COrganizeLoadView cView(bInPort ? 0 : 1);
    cView.OrganizeModal(pasInitLoad, nInitCount);
}

// FUNCTION: DK4HD 0x1401eb270
void COrganizeLoadView::OrganizeModal(const SShipLoad* pasInitLoad, int nInitCount) {
    if (Create(pasInitLoad, nInitCount)) {
        Open();
        RunModal();
        Close();
    }
    Release();
}

// FUNCTION: DK4HD 0x1401eb310
void COrganizeLoadView::UnloadAllShips() {
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
            int nTempSlot = FindEmptyTempLoadSlot();
            if (nTempSlot == -1) {
                break;
            }
            if (LOAD_ITEM(m_asShipLoad[eFleetShip][eShipLoad]) != 0x6A) {
                m_apTempLoadBtn[nTempSlot]->SetShipLoad(&m_asShipLoad[eFleetShip][eShipLoad]);
                LOAD_CLEAR(m_asShipLoad[eFleetShip][eShipLoad]);
            }
        }
    }
    UpdateShipLoadButtons();
    SortTempLoads();
}

// FUNCTION: DK4HD 0x1401eb4a0
void COrganizeLoadView::UnloadCurrentShip() {
    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
        int nTempSlot = FindEmptyTempLoadSlot();
        if (nTempSlot == -1) {
            break;
        }
        if (LOAD_ITEM(m_asShipLoad[m_eSelectFleetShip][eShipLoad]) != 0x6A) {
            m_apTempLoadBtn[nTempSlot]->SetShipLoad(&m_asShipLoad[m_eSelectFleetShip][eShipLoad]);
            LOAD_CLEAR(m_asShipLoad[m_eSelectFleetShip][eShipLoad]);
        }
    }
    UpdateShipLoadButtons();
    SortTempLoads();
}

// FUNCTION: DK4HD 0x1401eb610
void ShowSupplyRateView(int nPriority) {
    CSupplyRateView cView;
    if (cView.Create(nPriority)) {
        cView.Open();
        cView.Modal(-1);
        cView.Close();
        cView.Release();
    }
}

// FUNCTION: DK4HD 0x1401eb780
void COrganizeLoadView::SaveShipLoads() {
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; IncEnum(eFleetShip)) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(eFleetShip));
        if (pShip != NULL) {
            for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; IncEnum(eShipLoad)) {
                pShip->ClearLoad(eShipLoad);
                if (LOAD_ITEM(m_asShipLoad[eFleetShip][eShipLoad]) != 0x6A) {
                    pShip->SetLoad(eShipLoad, &m_asShipLoad[eFleetShip][eShipLoad]);
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401eb8f0
int COrganizeLoadView::MakePirateLoot(CFleet* pEnemyFleet, SShipLoad* pasOutLoad) {
    int nMaxCount = GetCapturedLoadSpace(pEnemyFleet);
    int nCount = 0;
    if (nMaxCount > 0) {
        while (nCount < nMaxCount) {
            int nKind;
            switch (RandInt(5)) {
            case 0:
            case 1:
                nKind = 6;
                break;
            case 2:
                nKind = (RandInt(3) == 0) ? 0x0C : 0x0D;
                break;
            case 3:
                nKind = (RandInt(2) == 0) ? 5 : 0x10;
                break;
            default:
                nKind = RandInt(0x13);
                break;
            }

            ETradingItem eTradingItem;
            int aeTradingItem[0x69];
            int nCandidates = 0;
            for (eTradingItem = TRADINGITEM_MIN; eTradingItem < NUM_TRADINGITEM; IncEnum(eTradingItem)) {
                CTradingItem* pItem = GetTradingItem(eTradingItem);
                if (pItem->GetKind() == nKind && pItem->IsOnMarket()) {
                    aeTradingItem[nCandidates] = eTradingItem;
                    ++nCandidates;
                }
            }
            if (nCandidates > 0) {
                eTradingItem = (ETradingItem)aeTradingItem[RandInt(nCandidates)];
                int nLoadUnits;
                int nBoxes = 2;
                switch (RandInt(10)) {
                case 0:
                    nLoadUnits = 1;
                    nBoxes += RandInt(2);
                    break;
                case 1:
                case 2:
                case 3:
                    nLoadUnits = (RandInt(3) == 0) ? 2 : 3;
                    nBoxes += 1 + RandInt(2);
                    break;
                default:
                    nLoadUnits = (RandInt(3) == 0) ? 4 : 5;
                    nBoxes += 1 + RandInt(3);
                    break;
                }
                for (int i = 0; i < nBoxes && nCount < nMaxCount; ++i) {
                    LOAD_SET(pasOutLoad[nCount++], eTradingItem, nLoadUnits, 0x62, 0);
                }
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401ebd70
void CSupplyRateView::ChangeRate(BOOL bIncrease) {
    m_nWaterRate += bIncrease ? 1 : -1;
    m_nWaterRate = Clamp<int>(0x28, m_nWaterRate, 0x3C);
    DrawInfo();
}

// FUNCTION: DK4HD 0x1401ebe20
void CShipLoadButton::SetShipLoad(const SShipLoad* pLoad) {
    m_sShipLoad = *pLoad;
    DrawLoad();
}

// FUNCTION: DK4HD 0x1401ebe80
void COrganizeLoadView::UpdateShipLoadButtons() {
    CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(m_eSelectFleetShip));
    int i;
    int nCabins = reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10);
    for (i = nCabins; i < 5; ++i) {
        if (IsFocusChild(m_apShipLoadBtn[i])) {
            ChangeFocus(m_apTempLoadBtn[0], TRUE);
        }
        m_apShipLoadBtn[i]->Close();
    }
    for (i = 0; i < nCabins; ++i) {
        m_apShipLoadBtn[i]->SetShipLoad(&m_asShipLoad[m_eSelectFleetShip][i]);
        m_apShipLoadBtn[i]->Open();
    }
}

// FUNCTION: DK4HD 0x1401ec150
void COrganizeLoadView::SetTempLoads(const SShipLoad* pasLoad, int nCount) {
    int i;
    for (i = 0; i < nCount; ++i) {
        m_apTempLoadBtn[i]->SetShipLoad(&pasLoad[i]);
    }
    SShipLoad sShipLoad;
    LOAD_CLEAR(sShipLoad);
    for (i = nCount; i < 25; ++i) {
        m_apTempLoadBtn[i]->SetShipLoad(&sShipLoad);
    }
    if (nCount > 0) {
        SortTempLoads();
    }
}

// FUNCTION: DK4HD 0x1401ec380
void COrganizeLoadView::SortTempLoads() {
    for (int i = 0; i < 24; ++i) {
        for (int j = i + 1; j < 25; ++j) {
            SShipLoad sShipLoad1 = *m_apTempLoadBtn[i]->GetShipLoad();
            SShipLoad sShipLoad2 = *m_apTempLoadBtn[j]->GetShipLoad();
            if (LOAD_ITEM(sShipLoad1) > LOAD_ITEM(sShipLoad2) ||
                (LOAD_ITEM(sShipLoad1) == LOAD_ITEM(sShipLoad2) &&
                 LOAD_RANK(sShipLoad1) > LOAD_RANK(sShipLoad2))) {
                m_apTempLoadBtn[i]->SetShipLoad(&sShipLoad2);
                m_apTempLoadBtn[j]->SetShipLoad(&sShipLoad1);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401ec540
void COrganizeLoadView::AnimateCaptureLoads(CFleet* pEnemyFleet, int nMaxCount) {
    SShipLoad asShipLoad[25];
    int nCount = DeckMinInt(pEnemyFleet->GetLoadList(asShipLoad), nMaxCount);
    int i;
    if (nCount == 0 && pEnemyFleet->GetForceID() == 0x1A) {
        nCount = MakePirateLoot(pEnemyFleet, asShipLoad);
    } else {
        for (i = 0; i < nCount; ++i) {
            asShipLoad[i].ClearBuyInfo();
        }
    }

    for (i = 0; i < nCount - 1; ++i) {
        for (int j = i + 1; j < nCount; ++j) {
            SwapShipLoadIfGreater(&asShipLoad[i], &asShipLoad[j]);
        }
    }

    g_ViewManager.SetLocked(TRUE);
    CCapturedLoadSprite acSprite[25];
    for (i = 0; i < nCount; ++i) {
        CPoint end = m_apTempLoadBtn[i]->GetScreenPos();
        POINT pos = MakePoint(end.x, -0x60);
        acSprite[i].Create(LOAD_ITEM(asShipLoad[i]), pos, end, 0x191);
        for (int f = 0; f < 5; ++f) {
            g_DisplayManager.Update();
        }
    }
    for (i = 0; i < nCount; ++i) {
        acSprite[i].Release();
    }
    g_ViewManager.SetLocked(FALSE);
    SetTempLoads(asShipLoad, nCount);
}

// FUNCTION: DK4HD 0x1401ecb10
const SPostInfo* GetPostInfo(int ePost) {
    if (ePost >= 0 && ePost < 16) {
        return &g_aPostInfo[ePost];
    }
    return NULL;
}

#pragma warning(pop)
