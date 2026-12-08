#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1442a94e8
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "TownInformationView.h"
#include <stdlib.h>

#define MAKE_CSIZE_PTR(w, h) reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ (w), (h) }))
#define ZERO_CPOINT reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 }))

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

// Distinct enum for DrawTownBaseMarkers loop (emits separate operator++ at 0x14026b120)
enum EBaseShareSlot {
    BASESHARESLOT_MIN = 0,
    NUM_BASESHARESLOT = 3,
};

enum EForceRelation {
    FORCERELATION_WAR = 2,
};

class CFont {
public:
    SIZE GetTextSize(const char* pszText, CSize szFont, int nLineSpace, char bVertical); // 0x140049500
};

class CWorldData {
public:
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const; // 0x1402aba20
};

class CForce : public CSaveObject {
public:
    EForceRelation GetRelation(EForce eForce) const; // 0x14010a440
    uint32_t GetMoney() const;                       // 0x14010a5a0
    const char* GetDisplayName() const;              // 0x14010aba0
    EForce GetOverlord() const;                      // 0x14010acf0
};

class CTradingItem : public CSaveObject {
public:
};

class CShip : public CSaveObject {
public:
};

class CFleet {
public:
    class CShipObject* GetShipObject(EFleetShip eShip); // 0x1400ba4f0
    CShip* GetShip(EFleetShip eSlot); // 0x1400a7f00 [DeckRemodel.cpp]
    int GetFatigue() const;     // 0x1400c54f0
};

class CFleetElement {
public:
    class CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40 [DeckPersonnel.cpp]
};

class CTradingItemElement {
public:
    int GetBoomItem() const; // 0x140141790 (ListView.cpp)
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};

extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

extern RECT MakeRectSize(const POINT& pos, const POINT& size);  // 0x1400308a0
extern SIZE MakeSize(int cx, int cy);                          // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);            // 0x140036210
extern RECT ScaleRect(RECT rc, BOOL bScale);                   // 0x14002f050
extern CFont* GetFont();                                       // 0x140035f20
extern CWorldData* GetWorldData();                             // 0x1402a8d50
extern CTown* GetTownByID(int eTown);                          // 0x1400a8330
extern CCulture* GetCulture(int eCulture);                     // 0x1400bbaf0
extern CTradingItem* GetTradingItem(int eItem);                // 0x1400bc510
extern CForce* GetForce(int eForce);                           // 0x14008c7a0
extern CForce* GetPlayerForce();                               // 0x14008c850
extern int GetPlayerForceIdHelper();                           // 0x1400c6090
extern CFleetElement* GetFleetElement();                       // 0x1402a7c30
extern CTradingItemElement* GetTradingItemElement();           // 0x1402a8c90
extern char* LongToString(int32_t nValue);                     // 0x140246370
extern void fn_1400f3010(void* pLoc, void* pnLon, void* pnLat); // 0x1400f3010 (GetLocatorLonLat)
extern BOOL IsTownSellingBoomItem(int eTown);                  // 0x140141f30

static const SIZE c_sizeInfoWindow = { 708, 936 };             // 0x1405a13e0

// FUNCTION: DK4HD 0x14026b0a0
static ETradingItem GetPresentTradingItem() {
    return static_cast<ETradingItem>(GetTradingItemElement()->GetBoomItem());
}

// FUNCTION: DK4HD 0x14026b0e0
static CFleet* GetPlayerFleetPtr() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1402687a0
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402687d0
static ESpecialProduct& operator++(ESpecialProduct& e) {
    e = (ESpecialProduct)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140268800
static ETownShare& operator++(ETownShare& e) {
    e = (ETownShare)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14026b120
static EBaseShareSlot& operator++(EBaseShareSlot& e) {
    e = (EBaseShareSlot)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14026b060
uint8_t fn_14026b060(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x14026b080
uint8_t fn_14026b080(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x14026b710
uint8_t fn_14026b710(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x14026b730
uint8_t fn_14026b730(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x140268400
CTownInformationView::CTownInformationView() {
    m_eTown = INVALID_TOWN;
    m_pBackSprite = NULL;
    m_pInfoSprite = NULL;
    m_pBarSprite = NULL;
}

// FUNCTION: DK4HD 0x140268650
CTownInformationView::~CTownInformationView() {
}

// FUNCTION: DK4HD 0x140268960
void CTownInformationView::ClearSprites() {
    if (m_pBackSprite != NULL) {
        m_pBackSprite->Release();
        m_pBackSprite->Detach();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pInfoSprite != NULL) {
        m_pInfoSprite->Release();
        m_pInfoSprite->Detach();
        delete m_pInfoSprite;
        m_pInfoSprite = NULL;
    }
    if (m_pBarSprite != NULL) {
        m_pBarSprite->Release();
        m_pBarSprite->Detach();
        delete m_pBarSprite;
        m_pBarSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x140268cb0
BOOL CTownInformationView::Create(ETown eTown, int nPriority, const POINT& pos, intptr_t nId, CView* pParent) {
    SIZE size = { 1920, 1080 };
    BOOL bResult = CSurfaceSpriteView::Create(nPriority, ScaleRect(MakeRectSize(pos, *reinterpret_cast<const POINT*>(&size)), TRUE), nId, pParent);
    if (bResult) {
        SetupSprites(eTown, nPriority);
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140268e70
void CTownInformationView::Release() {
    ClearSprites();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140268ec0
void DrawTownBaseMarkers(CTown* pTown, CSurface* pSurface, int nFlag) {
    (void)nFlag;
    for (EBaseShareSlot eTownShare = BASESHARESLOT_MIN; eTownShare < NUM_BASESHARESLOT; ++eTownShare) {
        FixTownShare* pShare = pTown->GetShareSlot((int)eTownShare);
        if (pShare != NULL) {
            int nBasePoint = pTown->GetHomeBasePoint(pShare->GetForce());
            if (nBasePoint > 0) {
                RECT rc = MakeRectWH(0x180, eTownShare * 0x51 + 0x15E, 0x2C, 0x20);
                pSurface->LoadG1TEx("TownGrp.DK4", 2, &rc, NULL, 0, 0);

                CSurfaceTextArea cWriter(pSurface);
                cWriter.SetFontSize(MAKE_CSIZE_PTR(15, 30));
                cWriter.SetTextColor(0xFFEAEAEA);

                POINT posBaseMaker = { 0x1B4, eTownShare * 0x51 + 0x160 };
                cWriter.SetPos(posBaseMaker);
                cWriter.DrawText(LongToString(nBasePoint), FALSE, NULL);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140269180
void DrawTownStatusBar(CSurfaceSprite* pSprite, ETown eTown, int nOffsetY, int nPriority, BOOL bAttach) {
    int nY = nOffsetY + 0x11;
    if (bAttach) {
        RECT rcSrc = ScaleRect(MakeRectWH(0x4B6, nY, 0x2BC, 0x58), TRUE);
        pSprite->LoadFromFile("TownGrp.DK4", 0x3C, 0, 0);
        pSprite->Attach(rcSrc, nPriority, NULL);
    } else {
        pSprite->FillRect(NULL, 0x00FF00FF);
        pSprite->LoadG1TEx("TownGrp.DK4", 0x3C, NULL, NULL, 0, 0);
    }

    CSurfaceTextArea cWriter(pSprite);
    cWriter.SetTextColor(0xFFEAEAEA);

    int nMonth;
    int nDay;
    int nTime;
    GetWorldData()->GetMonthDayTick(&nMonth, &nDay, &nTime);

    POINT posDate = { 0x28, 0x1B };
    cWriter.SetPos(posDate);
    cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
    cWriter.Printf("%2s\x8c\x8e%2s\x93\xfa", LongToString(nMonth + 1), LongToString(nDay + 1));

    CTown* pTown = GetTownByID(eTown);
    const char* pszState = pTown->GetStateName();
    RECT rcStateKind = MakeRectWH(0xE1, 0x1C, 0xB4, 0x1E);
    cWriter.SetRect(rcStateKind);
    cWriter.SetFontSize(MAKE_CSIZE_PTR(15, 30));
    cWriter.DrawTextCenter(pszState, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    RECT rcCoin = MakeRectWH(0x1A6, 0x16, 0x2A, 0x2A);
    pSprite->LoadG1TEx("TownGrp.DK4", 0x3D, &rcCoin, NULL, 0, 0);

    RECT rcMoney = MakeRectWH(0x1D1, 0x1B, 0xBE, 0x20);
    cWriter.SetRect(rcMoney);
    cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
    cWriter.DrawTextRight(LongToString(GetPlayerForce()->GetMoney()), NULL);
    cWriter.InitArea();

    pSprite->Invalidate();
}

// FUNCTION: DK4HD 0x140269870
void DrawTownInformation(CSurface* pSurface, ETown eTown, BOOL bDrawBaseMarkers, BOOL bDrawFleet) {
    CTown* pTown = GetTownByID(eTown);
    CFleet* pFleet = GetPlayerFleetPtr();
    if (pTown != NULL) {
    if (bDrawBaseMarkers && pTown->IsDiscovered()) {
        DrawTownBaseMarkers(pTown, pSurface, 4);
    }

    CSurfaceTextArea cWriter(pSurface);
    cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
    cWriter.SetTextColor(0xFFB0E2F5);

    POINT posName = { 0x4C, 0x22 };
    cWriter.SetPos(posName);
    cWriter.DrawText(pTown->GetName(), FALSE, NULL);

    cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
    cWriter.SetTextColor(0xFFEAEAEA);

    int nLongitude;
    int nLatitude;
    fn_1400f3010((void*)((const char*)pTown + 8), &nLongitude, &nLatitude);

    RECT rcLongitudeLatitude = MakeRectWH(0x182, 0x22, 0xFA, 0x20);
    cWriter.SetRect(rcLongitudeLatitude);
    const char* pszLonLat = g_RingStringBuffer.Format(
        "(%s%03d %s%03d)",
        (nLatitude < 0) ? "\x96k" : "\x93\xec",
        abs(nLatitude),
        (nLongitude < 0) ? "\x90\xbc" : "\x93\x8c",
        abs(nLongitude));
    cWriter.DrawTextCenter(pszLonLat, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    cWriter.SetFontSize(MAKE_CSIZE_PTR(13, 26));
    cWriter.SetTextColor(0xFFEAEAEA);

    SIZE sizeFont = { 13, 26 };
    const char* pszKindTitle = "\x8e\xed\x97\xde";
    RECT rcKindTitle = MakeRectWH(0x46, 0x84, 0x6A, 0x1C);
    cWriter.SetRect(rcKindTitle);
    cWriter.DrawTextCenter(pszKindTitle, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    cWriter.SetFontSize(MAKE_CSIZE_PTR(13, 26));
    cWriter.SetTextColor(0xFF191919);

    const char* pszKind = pTown->GetKindName();
    SIZE sizeKind = GetFont()->GetTextSize(pszKind, reinterpret_cast<const CSize&>(sizeFont), 0, 0);
    POINT posKind = { 0xC4, 0x84 };
    cWriter.SetPos(posKind);
    cWriter.DrawText(pszKind, FALSE, NULL);

    int eCulture = pTown->GetCultureID();
    if (eCulture != 0x16) {
        const char* pszDot = "\x81""E";
        SIZE sizePoint = GetFont()->GetTextSize(pszDot, reinterpret_cast<const CSize&>(sizeFont), 0, 0);
        POINT posPoint = { sizeKind.cx + 0xC4, 0x84 };
        cWriter.SetPos(posPoint);
        cWriter.DrawText(pszDot, FALSE, NULL);

        POINT posCulture = { sizeKind.cx + sizePoint.cx + 0xC4, 0x84 };
        cWriter.SetPos(posCulture);
        cWriter.DrawText(GetCulture(eCulture)->GetName(), FALSE, NULL);
    }

    cWriter.SetFontSize(MAKE_CSIZE_PTR(13, 26));
    cWriter.SetTextColor(0xFFEAEAEA);

    const char* pszTiredTitle = "\x94\xe6\x98J";
    RECT rcTiredTitle = MakeRectWH(0x46, 0xB7, 0x6A, 0x1C);
    cWriter.SetRect(rcTiredTitle);
    cWriter.DrawTextCenter(pszTiredTitle, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    cWriter.SetFontSize(MAKE_CSIZE_PTR(14, 28));
    cWriter.SetTextColor(0xFF191919);

    POINT posTired = { 0xC4, 0xB6 };
    cWriter.SetPos(posTired);
    cWriter.DrawText(LongToString(reinterpret_cast<const CFleet*>(pFleet)->GetFatigue()), FALSE, NULL);

    if (pTown->IsDiscovered()) {
        cWriter.SetFontSize(MAKE_CSIZE_PTR(13, 26));
        cWriter.SetTextColor(0xFFEAEAEA);

        RECT rcDevelopCommerceName = MakeRectWH(0x1BE, 0x84, 0x6A, 0x1C);
        cWriter.SetRect(rcDevelopCommerceName);
        cWriter.DrawTextCenter(GetTownDevelopName(TOWNDEVELOP_DEVELOP), FALSE, ZERO_CPOINT, NULL);
        cWriter.InitArea();

        cWriter.SetFontSize(MAKE_CSIZE_PTR(14, 28));
        cWriter.SetTextColor(0xFF191919);

        POINT posDevelopCommerceNum = { 0x23D, 0x83 };
        cWriter.SetPos(posDevelopCommerceNum);
        cWriter.DrawText(LongToString(pTown->GetDevelop(TOWNDEVELOP_DEVELOP)), FALSE, NULL);

        cWriter.SetFontSize(MAKE_CSIZE_PTR(13, 26));
        cWriter.SetTextColor(0xFFEAEAEA);

        RECT rcDevelopMilitaryName = MakeRectWH(0x1BE, 0xB7, 0x6A, 0x1C);
        cWriter.SetRect(rcDevelopMilitaryName);
        cWriter.DrawTextCenter(GetTownDevelopName(TOWNDEVELOP_ARMAMENT), FALSE, ZERO_CPOINT, NULL);
        cWriter.InitArea();

        cWriter.SetFontSize(MAKE_CSIZE_PTR(14, 28));
        cWriter.SetTextColor(0xFF191919);

        POINT posDevelopMilitaryNum = { 0x23D, 0xB6 };
        cWriter.SetPos(posDevelopMilitaryNum);
        cWriter.DrawText(LongToString(pTown->GetDevelop(TOWNDEVELOP_ARMAMENT)), FALSE, NULL);

        cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
        cWriter.SetTextColor(0xFFB0E2F5);

        const char* pszShare = "\x83V\x83""F\x83""A";
        RECT rcShare = MakeRectWH(0x63, 0x10F, 0x1F8, 0x20);
        cWriter.SetRect(rcShare);
        cWriter.DrawTextCenter(pszShare, FALSE, ZERO_CPOINT, NULL);
        cWriter.InitArea();

        for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
            FixTownShare* pShare = pTown->GetShareSlot((int)eTownShare);
            if (pShare != NULL) {
                DWORD dwColor = 0xFFEAEAEA;
                EForce eForce = pShare->GetForce();
                if (eForce != static_cast<EForce>(GetPlayerForceIdHelper()) && GetPlayerForce()->GetRelation(eForce) == FORCERELATION_WAR) {
                    dwColor = 0xFF0000FF;
                } else if (pShare->GetShare() >= 100) {
                    dwColor = 0xFF00FFFF;
                } else if (eForce == GetPlayerForce()->GetOverlord()) {
                    dwColor = 0xFF00C0FF;
                }
                cWriter.SetTextColor(dwColor);

                int nShareY = eTownShare * 0x51 + 0x160;
                POINT posShare = { 0x4E, nShareY };
                cWriter.SetPos(posShare);
                cWriter.DrawText(GetForce(pShare->GetForce())->GetDisplayName(), FALSE, NULL);

                RECT rcSharePercent = MakeRectWH(0x21A, nShareY, 0x5C, 0x20);
                cWriter.SetRect(rcSharePercent);
                const char* pszPercent = g_RingStringBuffer.Format("%s\x81\x93", LongToString(pShare->GetShare()));
                cWriter.DrawTextRight(pszPercent, NULL);
                cWriter.InitArea();
            }
        }

        if (!bDrawFleet) {
            cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
            cWriter.SetTextColor(0xFFB0E2F5);

            RECT rcSpecialTitle = MakeRectWH(0x63, 0x265, 0x1F8, 0x20);
            cWriter.SetRect(rcSpecialTitle);
            cWriter.DrawTextCenter("\x93\xc1\x8eY\x95i", FALSE, ZERO_CPOINT, NULL);
            cWriter.InitArea();

            int nCount = 0;
            int nColMax = 3;
            cWriter.SetTextColor(0xFFEAEAEA);

            for (ESpecialProduct eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
                int nRow = nCount % nColMax;
                int nCol = nCount / nColMax;
                ETradingItem eItem = pTown->GetSpecialProductItem(eSpecialProduct, TRUE);
                if (eItem != INVALID_TRADINGITEM) {
                    RECT rcItem = MakeRectWH(nCol * 0x123 + 0x4F, nRow * 0x40 + 0x2A5, 0x30, 0x30);
                    pSurface->LoadG1TEx("TItem48.dk4", (int)eItem, &rcItem, NULL, 0, 0);

                    POINT posSpecialName = { nCol * 0x123 + 0x8B, nRow * 0x40 + 0x2AD };
                    cWriter.SetPos(posSpecialName);
                    if (GetPresentTradingItem() == eItem && IsTownSellingBoomItem(eTown)) {
                        cWriter.SetTextColor(0xFFFFFF00);
                        cWriter.DrawText(GetTradingItem(eItem)->GetName(), FALSE, NULL);
                    } else {
                        cWriter.SetTextColor(0xFFEAEAEA);
                        cWriter.DrawText(GetTradingItem(eItem)->GetName(), FALSE, NULL);
                    }
                    nCount++;
                }
            }
        } else {
            cWriter.SetFontSize(MAKE_CSIZE_PTR(16, 32));
            cWriter.SetTextColor(0xFFB0E2F5);

            const char* pszFleetTitle = "\x8a\xcd\x91\xe0";
            RECT rcFleetTitle = MakeRectWH(0x63, 0x265, 0x1F8, 0x20);
            cWriter.SetRect(rcFleetTitle);
            cWriter.DrawTextCenter(pszFleetTitle, FALSE, ZERO_CPOINT, NULL);
            cWriter.InitArea();

            int nCount = 0;
            int nColMax = 3;
            cWriter.SetFontSize(MAKE_CSIZE_PTR(13, 26));
            cWriter.SetTextColor(0xFFEAEAEA);

            for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                int nRow = eFleetShip % nColMax;
                int nCol = eFleetShip / nColMax;
                CShip* pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(eFleetShip));
                if (pShip != NULL) {
                    POINT posShipName = { nCol * 0x123 + 0x59, nRow * 0x40 + 0x2AD };
                    cWriter.SetPos(posShipName);
                    cWriter.DrawText(pShip->GetName(), FALSE, NULL);
                    nCount++;
                }
            }
        }
    }
    }
}

// FUNCTION: DK4HD 0x14026b1a0
void CTownInformationView::SetupSprites(ETown eTown, int nPriority) {
    int nOffsetY = -12;
    RECT rcSrc = ScaleRect(MakeRectSize(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize(0x4B4, nOffsetY + 0x5D))), *reinterpret_cast<const POINT*>(&c_sizeInfoWindow)), TRUE);

    m_pBackSprite = new CSurfaceSprite();
    m_pBackSprite->LoadFromFile("TownGrp.DK4", 0, 0, 0);
    m_pBackSprite->Attach(rcSrc, nPriority, NULL);

    m_pInfoSprite = new CSurfaceSprite();
    m_pInfoSprite->Create(reinterpret_cast<const CSize*>(&c_sizeInfoWindow));
    DrawTownInformation(m_pInfoSprite, eTown, TRUE, FALSE);
    m_pInfoSprite->Attach(ScaleRect(MakeRectSize(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize(0x4B4, nOffsetY + 0x5D))), *reinterpret_cast<const POINT*>(&c_sizeInfoWindow)), TRUE), nPriority, NULL);

    m_pBarSprite = new CSurfaceSprite();
    DrawTownStatusBar(m_pBarSprite, eTown, nOffsetY, nPriority, TRUE);
}
