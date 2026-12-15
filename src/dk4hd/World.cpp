#include "World.h"

// External globals & canonical helper types referenced by World.cpp
class CDk4Game {
public:
    int IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};

class CTownRoute {
public:
    void Init(); // 0x1401f5070
};

class CDllManager {
public:
    CDllManager(int nDllID); // 0x1400bc580
    virtual ~CDllManager();
    void Free();             // 0x1400bc9a0
    uint8_t m_pad08[8];
};
static_assert(sizeof(CDllManager) == 0x10, "CDllManager size");



// External Fleet.cpp helpers
extern int fn_1400ec860(void* pFleetElem);
extern void fn_1400ed120(void* pFleet, int nOrder, int nTown);
extern int fn_1400ee5a0(void* pFleet, int nCommanderID, int nTown);

// External helper functions
extern int MakeLocatorKey(int nKind, int nID);      // 0x14013fb70
extern uint32_t MakeShipObjectID(int nKind, int nID); // 0x14023f7d0
extern CItem* GetItem(int eItem);                   // 0x14006fe40
extern CRemains* GetRemains(int eRemains);          // 0x1400bc350

CPerson* GetPerson(int nId);  // 0x14002fdc0 (AcrossGame.cpp)
#define World_GetPerson(e) GetPerson(e)
CShip* GetShipByID(int eShip);  // 0x1400a8110 (DeckRemodel.cpp)
#define World_GetShip(e) GetShipByID(e)

extern CDk4Game g_Dk4Game;     // 0x1442988f0
extern CTownRoute g_TownRoute; // 0x14429e670

// GLOBAL: DK4HD 0x1442a9f50
SCalendar g_Calendar;

// GLOBAL: DK4HD 0x1442a9f80
CWorld g_World;

// ============================================================================
// Constructors & Destructors (explicit; entity/element defaults are synthesized)
// ============================================================================

// FUNCTION: DK4HD 0x1402a5a80
CBattleGun::CBattleGun() : m_Angle(0) {
}

// FUNCTION: DK4HD 0x1402a6310
CPlayerFleetData::CPlayerFleetData() : m_cSailAngle(0) {
}

// FUNCTION: DK4HD 0x1402a6b50
CWorld::CWorld() {
}

// FUNCTION: DK4HD 0x1402a6e60
CWorldElement::CWorldElement() noexcept {
}

// FUNCTION: DK4HD 0x1402a7340
CWorld::~CWorld() {
}

// ============================================================================
// Core Simulation Tick & Value / Bit Helpers
// ============================================================================

// FUNCTION: DK4HD 0x1402a77b0
int AdvanceWorld() {
    return g_World.AdvanceTick();
}

// FUNCTION: DK4HD 0x1402a77e0
int CWorld::AdvanceTick() {
    if (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        ++m_dwTime;
        Update();
        fn_1400ec860(GetFleetElement());
        return ((const CDk4Game*)&g_Dk4Game)->IsPlaying();
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402a7870
int SWorldByteValA::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402a7890
int SWorldByteValB::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402a78b0
uint8_t SWorldFlagByteA::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1402a7900
uint16_t CShipType::GetEquipFlags() const {
    return m_wEquipFlags;
}

// FUNCTION: DK4HD 0x1402a7920
int CShipType::GetCabinKind(int nIdx) const {
    return m_aCabinKind[nIdx].Get();
}

// FUNCTION: DK4HD 0x1402a7970
int CMobileShip::GetCrew() const {
    return m_wUnk28.Get();
}

// FUNCTION: DK4HD 0x1402a79c0
int CShipType::GetCrew() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a79d0
SPoint CFleet::GetPos() const {
    return m_Pos;
}

// FUNCTION: DK4HD 0x1402a7a00
SPoint CItem::GetPos() const {
    return m_SearchPos;
}

// FUNCTION: DK4HD 0x1402a7a30
SPoint CMobileShip::GetPos() const {
    return m_Pos.ToCrustPos();
}

// FUNCTION: DK4HD 0x1402a7a90
CCultureElement* GetCultureElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a7af0
int CMobileShip::GetDurability() const {
    return m_wUnk26.Get();
}

// FUNCTION: DK4HD 0x1402a7b40
int CShipType::GetDurability() const {
    return m_wBaseDurability.Get();
}

// FUNCTION: DK4HD 0x1402a7b90
const char* CPlayerPerson::GetFamilyName() const {
    return m_szFamilyName;
}

// FUNCTION: DK4HD 0x1402a7bb0
const char* CPlayerPerson::GetFirstName() const {
    return m_szFirstName;
}

// FUNCTION: DK4HD 0x1402a7bd0
int SWorldFlagByteA::GetFlag(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1402a7c30
CFleetElement* GetFleetElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a7c90
CForceElement* GetForceElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a7cf0
int CShipType::GetGunType() const {
    return m_byGunType.Get();
}

// ============================================================================
// CWorldElement Type IDs (slot [3])
// ============================================================================

// FUNCTION: DK4HD 0x1402a7d40
int CCultureElement::Clear() {
    return 0xA;
}

// FUNCTION: DK4HD 0x1402a7d50
int CFleetElement::Clear() {
    return 6;
}

// FUNCTION: DK4HD 0x1402a7d60
int CForceElement::Clear() {
    return 3;
}

// FUNCTION: DK4HD 0x1402a7d70
int CItemElement::Clear() {
    return 2;
}

// FUNCTION: DK4HD 0x1402a7d80
int CMobileShipElement::Clear() {
    return 7;
}

// FUNCTION: DK4HD 0x1402a7d90
int CPersonElement::Clear() {
    return 1;
}

// FUNCTION: DK4HD 0x1402a7da0
int CRemainsElement::Clear() {
    return 5;
}

// FUNCTION: DK4HD 0x1402a7db0
int CRequestElement::Clear() {
    return 0xE;
}

// FUNCTION: DK4HD 0x1402a7dc0
int CSchemeElement::Clear() {
    return 0xB;
}

// FUNCTION: DK4HD 0x1402a7dd0
int CShipElement::Clear() {
    return 8;
}

// FUNCTION: DK4HD 0x1402a7de0
int CShipTypeElement::Clear() {
    return 9;
}

// FUNCTION: DK4HD 0x1402a7df0
int CTownElement::Clear() {
    return 4;
}

// FUNCTION: DK4HD 0x1402a7e00
int CTradingItemElement::Clear() {
    return 0xC;
}

// FUNCTION: DK4HD 0x1402a7e10
int CVillageElement::Clear() {
    return 0xD;
}

// FUNCTION: DK4HD 0x1402a7e20
int CWorldData::Clear() {
    return 0;
}

// FUNCTION: DK4HD 0x1402a7e30
CItemElement* GetItemElement() {
    return &g_World;
}

// ============================================================================
// CLocator::GetLocatorObject overrides
// ============================================================================

// FUNCTION: DK4HD 0x1402a7e90
int CFleet::GetLocatorObject() const {
    return MakeLocatorKey(1, const_cast<CFleet*>(this)->GetID());
}

// FUNCTION: DK4HD 0x1402a7ef0
int CItem::GetLocatorObject() const {
    return MakeLocatorKey(2, GetID());
}

// FUNCTION: DK4HD 0x1402a7f50
int CMobileShip::GetLocatorObject() const {
    return MakeLocatorKey(3, GetID());
}

// FUNCTION: DK4HD 0x1402a7fb0
int CTown::GetLocatorObject() const {
    return MakeLocatorKey(0, GetID());
}

// FUNCTION: DK4HD 0x1402a8000
uint8_t CShipType::GetMastFlags(int nIdx) const {
    return m_abyMastFlags[nIdx];
}

// FUNCTION: DK4HD 0x1402a8030
const char* CPlayerPerson::GetMiddleName() const {
    return m_szMiddleName;
}

// FUNCTION: DK4HD 0x1402a8050
CMobileShipElement* GetMobileShipElement() {
    return &g_World;
}

// ============================================================================
// CObject::GetName / GetNameLength / GetObjectID / GetObjectType overrides
// ============================================================================

// FUNCTION: DK4HD 0x1402a80b0
const char* CAdman::GetName() const {
    return "\x93\x60\x93\xb9\x8e\x74";
}

// FUNCTION: DK4HD 0x1402a80d0
const char* CBattleGun::GetName() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a80e0
const char* CCulture::GetName() const {
    return m_pszName;
}

// FUNCTION: DK4HD 0x1402a8100
const char* CMobileShip::GetName() const {
    CShip* pShip = GetShip();
    return (pShip != 0) ? pShip->GetName() : 0;
}

// FUNCTION: DK4HD 0x1402a8190
const char* CShell::GetName() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a81a0
const char* CShipType::GetName() const {
    return m_pszName;
}

// FUNCTION: DK4HD 0x1402a81d0
const char* CTradingItem::GetName() const {
    return m_pszName;
}

// FUNCTION: DK4HD 0x1402a81f0
const char* CWorldData::GetName() const {
    return "\x90\xa2\x8a\x45";
}

// FUNCTION: DK4HD 0x1402a8210
int CAdman::GetNameLength() const {
    return 6;
}

// FUNCTION: DK4HD 0x1402a8220
int CBattleGun::GetNameLength() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a8230
int CBattleResult::GetNameLength() const {
    return 0x12;
}

// FUNCTION: DK4HD 0x1402a8240
int CCulture::GetNameLength() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1402a8250
int CFleet::GetNameLength() const {
    return 0x1A;
}

// FUNCTION: DK4HD 0x1402a8260
int CForce::GetNameLength() const {
    return 0x12;
}

// FUNCTION: DK4HD 0x1402a8270
int CForceFailure::GetNameLength() const {
    return 0x12;
}

// FUNCTION: DK4HD 0x1402a8280
int CItem::GetNameLength() const {
    return 0x18;
}

// FUNCTION: DK4HD 0x1402a8290
int CMobileShip::GetNameLength() const {
    return 0x12;
}

// FUNCTION: DK4HD 0x1402a82a0
int CRemains::GetNameLength() const {
    return 0x18;
}

// FUNCTION: DK4HD 0x1402a82b0
int CRequest::GetNameLength() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a82c0
int CScheme::GetNameLength() const {
    return 0xA;
}

// FUNCTION: DK4HD 0x1402a82d0
int CShell::GetNameLength() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a82e0
int CShipType::GetNameLength() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1402a82f0
int CTown::GetNameLength() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1402a8300
int CTradingItem::GetNameLength() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1402a8310
int CWorldData::GetNameLength() const {
    return 4;
}

// FUNCTION: DK4HD 0x1402a8320
int CAdman::GetObjectID() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a8330
int CBattleGun::GetObjectID() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a8340
int CBattleResult::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8380
int CCulture::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a83c0
int CFleet::GetObjectID() const {
    return const_cast<CFleet*>(this)->GetID();
}

// FUNCTION: DK4HD 0x1402a8400
int CForce::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8440
int CForceFailure::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8480
int CItem::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a84c0
int CMobileShip::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8510
int CPlayerFleetData::GetObjectID() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a8520
int CRemains::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8560
int CRequest::GetObjectID() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a8570
int CScheme::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a85b0
int CShell::GetObjectID() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a85c0
int CShipType::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8610
int CTown::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8650
int CTradingItem::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8690
int CWorldData::GetObjectID() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402a86a0
int CAdman::GetObjectType() const {
    return 6;
}

// FUNCTION: DK4HD 0x1402a86b0
int CBattleGun::GetObjectType() const {
    return 0xE;
}

// FUNCTION: DK4HD 0x1402a86c0
int CBattleResult::GetObjectType() const {
    return 0x12;
}

// FUNCTION: DK4HD 0x1402a86d0
int CCulture::GetObjectType() const {
    return 0xC;
}

// FUNCTION: DK4HD 0x1402a86e0
int CFleet::GetObjectType() const {
    return 8;
}

// FUNCTION: DK4HD 0x1402a86f0
int CForce::GetObjectType() const {
    return 4;
}

// FUNCTION: DK4HD 0x1402a8700
int CForceFailure::GetObjectType() const {
    return 0xF;
}

// FUNCTION: DK4HD 0x1402a8710
int CItem::GetObjectType() const {
    return 3;
}

// FUNCTION: DK4HD 0x1402a8720
int CMobileShip::GetObjectType() const {
    return 0xE;
}

// FUNCTION: DK4HD 0x1402a8730
int CPlayerFleetData::GetObjectType() const {
    return 0xB;
}

// FUNCTION: DK4HD 0x1402a8740
int CPlayerPerson::GetObjectType() const {
    return 2;
}

// FUNCTION: DK4HD 0x1402a8750
int CRemains::GetObjectType() const {
    return 3;
}

// FUNCTION: DK4HD 0x1402a8760
int CRequest::GetObjectType() const {
    return 0x14;
}

// FUNCTION: DK4HD 0x1402a8770
int CScheme::GetObjectType() const {
    return 0xD;
}

// FUNCTION: DK4HD 0x1402a8780
int CShell::GetObjectType() const {
    return 0xE;
}

// FUNCTION: DK4HD 0x1402a8790
int CShipType::GetObjectType() const {
    return 0xA;
}

// FUNCTION: DK4HD 0x1402a87a0
int CTown::GetObjectType() const {
    return 5;
}

// FUNCTION: DK4HD 0x1402a87b0
int CTradingItem::GetObjectType() const {
    return 0x11;
}

// FUNCTION: DK4HD 0x1402a87c0
int CWorldData::GetObjectType() const {
    return 0;
}

// ============================================================================
// Remaining Accessors, Enum Operators & CWorld::Init
// ============================================================================

// FUNCTION: DK4HD 0x1402a87d0
CPersonElement* GetPersonElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8830
int CShipType::GetPrice() const {
    return m_nPrice;
}

// FUNCTION: DK4HD 0x1402a8850
int CSystemData::IsRemainsDiscovered(int eRemains) const {
    return m_abRemainsFlags[eRemains / 8] & (1 << (eRemains % 8));
}

// FUNCTION: DK4HD 0x1402a88e0
CRemainsElement* GetRemainsElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8940
int SWorldFlagByteB::GetFlag(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1402a89a0
CRequestElement* GetRequestElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8a00
int GetWorldDllID(int nScenario) {
    if (nScenario < 4) {
        return 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1402a8a20
CSchemeElement* GetSchemeElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8a80
CShipElement* GetShipElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8ae0
int CMobileShip::GetShipID() const {
    return m_byShip.Get();
}

// FUNCTION: DK4HD 0x1402a8b30
int CMobileShip::GetV13() const {
    return MakeShipObjectID(1, GetID());
}

// FUNCTION: DK4HD 0x1402a8b80
int CMobileShip::GetV12() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402a8b90
CShipTypeElement* GetShipTypeElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8bf0
int CShipType::GetShipTypeID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a8c30
CTownElement* GetTownElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8c90
CTradingItemElement* GetTradingItemElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8cf0
CVillageElement* GetVillageElement() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8d50
CWorldData* GetWorldData() {
    return &g_World;
}

// FUNCTION: DK4HD 0x1402a8d60
int SWorldByteValC::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402a8d80
EFleet& operator++(EFleet& rVal) {
    rVal = (EFleet)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402a8db0
static inline EFleetShip& operator++(EFleetShip& rVal) {
    rVal = (EFleetShip)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402a8de0
EForce& operator++(EForce& rVal) {
    rVal = (EForce)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402a8e10
EItem& operator++(EItem& rVal) {
    rVal = (EItem)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402a8e40
ERemains& operator++(ERemains& rVal) {
    rVal = (ERemains)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402a8e70
void CWorld::Init(SGameSeed* pSeed) {
    SGameSeed sGameSeed(*pSeed);
    sGameSeed.m_pDllMgr = new CDllManager(GetWorldDllID(sGameSeed.m_nScenario));

    CWorldData::Init(&sGameSeed);
    CFleetElement::Init(&sGameSeed);
    CMobileShipElement::Init(&sGameSeed);
    CItemElement::Init(&sGameSeed);
    CPersonElement::Init(&sGameSeed);
    CTownElement::Init(&sGameSeed);
    CRemainsElement::Init(&sGameSeed);
    CForceElement::Init(&sGameSeed);
    CShipTypeElement::Init(&sGameSeed);
    CShipElement::Init(&sGameSeed);
    CCultureElement::Init(&sGameSeed);
    CSchemeElement::Init(&sGameSeed);
    CTradingItemElement::Init(&sGameSeed);
    CVillageElement::Init(&sGameSeed);
    CRequestElement::Init(&sGameSeed);

    sGameSeed.m_pDllMgr->Free();
    delete sGameSeed.m_pDllMgr;
    sGameSeed.m_pDllMgr = 0;

    switch (pSeed->m_nScenario) {
    case 0:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x0B)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x0C)->SetDiscovered(1);
        break;
    case 1:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(7)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x0A)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(9)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(8)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(6)->SetDiscovered(1);
        break;
    case 2:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(2)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(3)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(5)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0)->SetDiscovered(1);
        break;
    case 3:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x36)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x37)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x55)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x38)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x39)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x3A)->SetDiscovered(1);
        break;
    case 4:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x3A)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x3B)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x3C)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x31)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x34)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x30)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x5D)->SetDiscovered(1);
        break;
    case 5:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x26)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x27)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x28)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x29)->SetDiscovered(1);
        break;
    case 6:
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x41)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x42)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x43)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x44)->SetDiscovered(1);
        ((CTownElement*)((char*)this + 0xC340))->GetTown(0x46)->SetDiscovered(1);
        CForceElement::Get(0x13)->GetLeader()->SetInfoLevel((EInfoLevel)2, 1);
        break;
    }

    CFleet* pPlayerFleet = ((CFleetElement*)((char*)this + sizeof(CWorldData)))->GetPlayerFleetRaw();
    pPlayerFleet->SetFlag(0, 0);
    g_TownRoute.Init();

    for (EForce eForce = (EForce)0; eForce < NUM_FORCE; ++eForce) {
        CForceElement::Get(eForce)->UpdatePolicy();
    }

    int aeShip[5];
    for (EFleet eFleet = (EFleet)0; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = CFleetElement::Get(eFleet);
        if (pFleet->GetShipIDs(aeShip, 0, 1) == 0 && pFleet->GetLeaderPersonId() != 0xEC) {
            pFleet->SetFlag(4, 1);
        }
    }

    CFleet* pMainFleet = ((CFleetElement*)((char*)this + sizeof(CWorldData)))->GetPlayerFleetRaw();
    int nShipID = 8;
    int nTown = pMainFleet->GetTownID();
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        int eShip = pMainFleet->GetShipID(eFleetShip);
        if (eShip != 0xD0) {
            pMainFleet->DetachShip(eFleetShip, 0x62);
            int eNewShip = 0xD0;
            if (eFleetShip == 0) {
                eNewShip = 0;
            } else {
                eNewShip = nShipID++;
            }
            CShip* pShip = ((CShipElement*)((char*)this + 0x10800))->GetShip(eNewShip);
            if (pShip != 0) {
                pShip->BuildCopy(eShip, nTown);
                pMainFleet->AddShip(pShip->GetID(), eFleetShip);
                pShip->SetCrew((pShip->GetMinCrew() + pShip->GetMaxCrew()) / 2);
                pShip->SetCaptainId(((const SWorldByteValD*)&GetFixShip(eShip)->captain)->Get());
            }
        }
    }

    if (pSeed->m_nScenario == 5) {
        CFleet* pFleet22 = CFleetElement::Get(0x22);
        CPerson* pCmdr = (CPerson*)pFleet22->GetLeaderPerson();
        CFleet* pFleet44 = CFleetElement::Get(0x44);
        fn_1400ee5a0(pFleet44, pCmdr->GetID(), nTown);
        for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            int eShip = pFleet22->GetShipID(eFleetShip);
            if (eShip != 0xD0) {
                int eNewShip = nShipID++;
                CShip* pShip = ((CShipElement*)((char*)this + 0x10800))->GetShip(eNewShip);
                if (pShip != 0) {
                    pShip->BuildCopy(eShip, nTown);
                    pFleet44->AddShip(pShip->GetID(), eFleetShip);
                    pShip->SetCrew((pShip->GetMinCrew() + pShip->GetMaxCrew()) / 2);
                }
            }
        }
        fn_1400ed120(pFleet44, 1, nTown);
        pFleet22->Dissolve(1);
    }

    if (pSeed->m_nScenario >= 4) {
        CItem* pItem = CItemElement::GetItem(0x20);
        pItem->ChangeOwner((EPerson)0x13, 6, 0);
    }

    if (nTown != 0x62 && pSeed->m_nScenario != 4) {
        CFleetElement::GetPlayerFleet()->SetSeaArea((ESeaArea)nTown);
    }
}

// ============================================================================
// IsValid / IsPlayer / IsValidShellID / SCalendar::IsNewYear
// ============================================================================

// FUNCTION: DK4HD 0x1402aa170
int CAdman::IsValid() const {
    return m_byGoods != 0x6A;
}

// FUNCTION: DK4HD 0x1402aa1d0
int CBattleGun::IsValid() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402aa1e0
int CBattleResult::IsValid() const {
    return m_byForce != 0x1A;
}

// FUNCTION: DK4HD 0x1402aa240
int CCulture::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa250
int CFleet::IsValid() const {
    return !IsSailing();
}

// FUNCTION: DK4HD 0x1402aa2b0
int CForce::IsValid() const {
    return m_byHomeTown != 0x62;
}

// FUNCTION: DK4HD 0x1402aa310
int CForceFailure::IsValid() const {
    return m_byForce != 0x1A;
}

// FUNCTION: DK4HD 0x1402aa370
int CItem::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa380
int CMobileShip::IsValid() const {
    return m_byShip.m_byValue != 0xD0;
}

// FUNCTION: DK4HD 0x1402aa3f0
int CPlayerFleetData::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa400
int CPlayerPerson::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa410
int CRemains::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa420
int CRequest::IsValid() const {
    return m_byKind != 0xF;
}

// FUNCTION: DK4HD 0x1402aa480
int CScheme::IsValid() const {
    return m_byKind != 0xB;
}

// FUNCTION: DK4HD 0x1402aa4e0
int CShell::IsValid() const {
    return 0;
}

// FUNCTION: DK4HD 0x1402aa4f0
int CShipType::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa510
int CTown::IsValid() const {
    return IsExists();
}

// FUNCTION: DK4HD 0x1402aa550
int CTradingItem::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa560
int CWorldData::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa570
int CPlayerPerson::IsPlayer() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402aa580
int IsValidShellID_World(int nID) {
    return (nID >= 0 && nID < 0x64);
}

// FUNCTION: DK4HD 0x1402aa5e0
int SCalendar::IsNewYear() const {
    return (m_nMonthPhase == 0 && (m_nMonth % 12) == 0);
}

// ============================================================================
// Load / Save / Bit Setters / Value Getters / Update
// ============================================================================

// FUNCTION: DK4HD 0x1402aa650
int CWorld::Load(CSaveDataFile* pFile) {
    CWorldData::Load(pFile);
    CFleetElement::Load(pFile);
    CMobileShipElement::Load(pFile);
    CItemElement::Load(pFile);
    CPersonElement::Load(pFile);
    CTownElement::Load(pFile);
    CRemainsElement::Load(pFile);
    CForceElement::Load(pFile);
    CShipTypeElement::Load(pFile);
    CShipElement::Load(pFile);
    CCultureElement::Load(pFile);
    CSchemeElement::Load(pFile);
    CTradingItemElement::Load(pFile);
    CVillageElement::Load(pFile);
    CRequestElement::Load(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1402aa930
int SWorldByteValD::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402aa950
int SWorldByteValE::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402aa970
uint8_t SWorldFlagByteB::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1402aa9c0
int CWorld::SaveWorld(CSaveDataFile* pFile) const {
    CWorldData::Save(pFile);
    ((CFleetElement*)((char*)this + 0x20))->CFleetElement::Save(pFile);
    CMobileShipElement::Save(pFile);
    ((CItemElement*)((char*)this + 0x5CD8))->CItemElement::Save(pFile);
    CPersonElement::Save(pFile);
    ((CTownElement*)((char*)this + 0xC340))->CTownElement::Save(pFile);
    CRemainsElement::Save(pFile);
    ((CForceElement*)((char*)this + 0xF268))->CForceElement::Save(pFile);
    CShipTypeElement::Save(pFile);
    CShipElement::Save(pFile);
    ((CCultureElement*)((char*)this + 0x16F90))->CCultureElement::Save(pFile);
    ((CSchemeElement*)((char*)this + 0x182A0))->CSchemeElement::Save(pFile);
    CTradingItemElement::Save(pFile);
    CVillageElement::Save(pFile);
    CRequestElement::Save(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1402aabc0
void SWorldFlagByteA::SetFlag(int nBit, int bVal) {
    if (bVal) {
        m_byFlags |= BitMask(nBit);
    } else {
        m_byFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x1402aac60
void CSystemData::SetRemainsDiscovered(int eRemains) {
    m_abRemainsFlags[eRemains / 8] |= (1 << (eRemains % 8));
}

// FUNCTION: DK4HD 0x1402aad20
int SWorldByteValF::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402aad40
int SWorldWordValA::Get() const {
    return m_wValue;
}

// FUNCTION: DK4HD 0x1402aad60
int SWorldWordValB::Get() const {
    return m_wValue;
}

// FUNCTION: DK4HD 0x1402aad80
int SWorldWordValC::Get() const {
    return m_wValue;
}

// FUNCTION: DK4HD 0x1402aada0
int SWorldWordValD::Get() const {
    return m_wValue;
}

// FUNCTION: DK4HD 0x1402aadc0
int SWorldByteValG::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x1402aade0
void CWorld::Update() {
    g_Calendar = GetCalendar();
    int bDayStart = g_Calendar.IsDayStart();
    if (bDayStart) {
        CWorldData::Update(g_Calendar);
    }
    CFleetElement::Update(g_Calendar);
    if (g_Calendar.IsMonthEnd()) {
        CItemElement::Update(g_Calendar);
    }
    if (bDayStart) {
        CPersonElement::Update(g_Calendar);
    }
    if (bDayStart || g_Calendar.IsMonthEnd()) {
        CTownElement::Update(g_Calendar);
    }
    if (((const SCalendar*)&g_Calendar)->IsMonthStart() || g_Calendar.IsHalfYearStart()) {
        CForceElement::Update(g_Calendar);
    }
    if (bDayStart) {
        CSchemeElement::Update(g_Calendar);
    }
    if (((const SCalendar*)&g_Calendar)->IsMonthStart()) {
        CRequestElement::Update(g_Calendar);
    }
    if (g_Calendar.IsNewYear()) {
        CTradingItemElement::Update(g_Calendar);
    }
    if (((const SCalendar*)&g_Calendar)->IsMonthStart()) {
        CTradingItemElement::UpdateGoldRoadRewards((const SCalendar*)&g_Calendar);
    }
}

// FUNCTION: DK4HD 0x1402ab050
void CWorldElement::Update(const SCalendar&) {
}

// FUNCTION: DK4HD 0x1402ab060
void CSystemData::UpdateDiscoveries() {
    for (EItem eItem = (EItem)0; eItem < NUM_ITEM; ++eItem) {
        if (!HasItem(eItem)) {
            SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
            int bDiscovered = 0;
            switch (sItemOwner.m_eType) {
            case 0:
            case 1:
                bDiscovered = 1;
                break;
            case 2:
                if (World_GetPerson(sItemOwner.m_nID)->IsPlayerForce()) {
                    bDiscovered = 1;
                }
                break;
            case 3:
                if (World_GetShip(sItemOwner.m_nID)->IsPlayerShip()) {
                    bDiscovered = 1;
                }
                break;
            }
            if (bDiscovered) {
                SetObtained(eItem);
            }
        }
    }
    for (ERemains eRemains = (ERemains)0; eRemains < NUM_REMAINS; ++eRemains) {
        if (!IsRemainsDiscovered(eRemains)) {
            if (GetRemains(eRemains)->IsFlag0Set()) {
                SetRemainsDiscovered(eRemains);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1402ab270
void CWorld::UpdateIfTickZero() {
    if (m_dwTime == 0) {
        Update();
    }
}
