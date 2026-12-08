#include "Item.h"

enum EPersonEquip : int;

class CSurfaceBase {
public:
    int LoadFromFile(const char* pszFileName, int nIndex, int nFlag1, int nFlag2);
};
class CSurface : public CSurfaceBase {
public:
    CSurface();
    uint8_t pad_00[0x90];
};
static_assert(sizeof(CSurface) == 0x90, "CSurface size must be 0x90");

class CSaveDataFile {
public:
    uint64_t ReadByte(uint8_t* pBuf, unsigned long dwVersion);
    uint64_t WriteByte(const uint8_t* pBuf, unsigned long dwVersion);
};

class CPerson {
public:
    EPersonEquip FindEquipSlot(EItem eItem, int bAutoEquip) const;
    void SetEquipItem(EPersonEquip nSlot, EItem eItem);
    EPersonEquip FindEquippedItem(EItem eItem) const;
    int IsPlayerForce() const;
    int IsInPlayerMainFleet() const;
};

class CPersonElement {
public:
    EPerson FindItemOwner(EItem eItem) const;
};

class CShip {
public:
    void SetFigureHead(EFigureHead eFigureHead);
    int RemoveFigureHead();
    int GetCaptainID() const;
};

class CShipElement {
public:
    int64_t FindShipByFigureHead(int eFigureHead);
};

enum EFleetShip;
class CFleet {
public:
    class CShipObject* GetShipObject(EFleetShip eFleetShip); // 0x1400ba4f0 [DivideCrew.cpp]
    CShip* GetShip(EFleetShip eSlot); // 0x1400a7f00 [DeckRemodel.cpp]
};

class CPlayerFleetData {
public:
    ECabinKind GetPersonCabinKind(EPerson ePerson);
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 (CombatCrew.cpp)
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CForce {
public:
    int GetSeaPower(ESeaArea eSeaArea) const;
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);
    void AddMoney(int dwAmount);
};

class CSystemData {
public:
    void SetObtained(EItem eItem); // 0x140128e70
    uint8_t m_pad00[0x14];
    uint8_t m_abItemFlags[32];     // +0x14
};

class CSaveObject {
public:
    void* m_pVtbl;
};

class CEventSeeker {
public:
    void SetEventFlag(int nFlag, int bVal);
};

class CEvent : public CSaveObject, public CEventSeeker {
};

class CDk4Game {
public:
    int GetScenario() const;
    int IsSpecialScenario() const;
};

extern CItemElement* GetItemElement();
extern CPersonElement* GetPersonElement();
extern CShipElement* GetShipElement();
extern CFleetElement* GetFleetElement();
extern CForce* GetPlayerForce();
extern CPerson* GetPerson(int ePerson);
extern CShip* GetShipByID(int eShip);       // 0x1400a8110
extern int GetPlayerPersonIDLocal();        // 0x14009be20
extern int GetCrtRandMod(int nMax);
extern char* LongToString(int nVal);
extern void ShowNarrationMessageId(int nMsgID, ...);

// GLOBAL: DK4HD 0x144298eb0
extern CSystemData g_SystemData;
// GLOBAL: DK4HD 0x144297880
extern CEvent g_Event;
// GLOBAL: DK4HD 0x1442988f0
extern CDk4Game g_Dk4Game;

// GLOBAL: DK4HD 0x1406851b0
static const char* g_apszItemKindName[13] = {
    "\x8c\xb4\x8eY\x95\xa8",
    "\x8dq\x8a""C\x97p\x95i",
    "\x95\x90\x8a\xed",
    "\x96h\x8b\xef",
    "\x91\x95\x94\xf5\x95i",
    "\x91""D\x8e\xf1\x91\x9c",
    "\x93\xe4\x82\xcc\x8f\xac\x95\xa8",
    "\x91\xa1\x82\xe8\x95\xa8",
    "\x94""e\x8e\xd2\x82\xcc\x8f\xd8",
    "\x8f\xd8\x82\xcc\x92n\x90}",
    "\x88\xe2\x90\xd5\x92n\x90}",
    "\x8c`\x8c\xa9\x82\xcc\x95i",
    "\x95\xf3\x82\xcc\x92n\x90}",
};

struct SProofPosEntry {
    int    nItemBase;
    SPoint aPos[8];
};
static_assert(sizeof(SProofPosEntry) == 0x44, "SProofPosEntry size must be 0x44");

// GLOBAL: DK4HD 0x140557c00
static constexpr SProofPosEntry g_aProofPos[7] = {
    { 148, { {20936, 2920}, {20920, 4088}, {21912, 3928}, {22552, 3512}, {20568, 3096}, {19656, 4360}, {21336, 3624}, {22328, 3704} } },
    { 149, { {23624, 6152}, {20808, 5880}, {24072, 5704}, {22984, 5672}, {22248, 6536}, {23592, 6536}, {21112, 6216}, {24360, 5416} } },
    { 150, { {17464, 8200}, {18408, 8872}, {20264, 9288}, {22360, 13832}, {23624, 13064}, {25416, 11480}, {24424, 10872}, {20840, 9496} } },
    { 151, { {27144, 7192}, {28104, 7720}, {28264, 8424}, {25608, 8328}, {28872, 8680}, {29240, 8040}, {29960, 7592}, {30040, 7432} } },
    { 152, { {32168, 8584}, {31144, 10328}, {33640, 9176}, {33992, 10264}, {32176, 10080}, {31224, 8552}, {33448, 9960}, {33736, 8456} } },
    { 153, { {34328, 6920}, {32536, 7592}, {33752, 7320}, {33128, 5768}, {33560, 6520}, {33480, 5448}, {34312, 5800}, {32328, 7784} } },
    { 154, { {11800, 8744}, {11256, 7048}, {12984, 7992}, {10888, 8984}, {10200, 8056}, {9192, 7192}, {9704, 6712}, {9480, 7960} } },
};

static uint8_t ToByteFigureHead(const EFigureHead& e);
static uint8_t ToByteTown(const ETown& e);
static uint8_t BitMask8(int nBit);
// Item.obj keeps its own copy of the flag setter (0x140128f30); Force.cpp's inline CBitFlags8::Set is 0x14010d890
struct CBitFlags8Item : CBitFlags8 {
    void Set(int nBit, int bFlag);
};
static int GetProofPosByte(const TByteEnum<int>* p);
static CFleet* GetPlayerFleetLocal();
static CPlayerFleetData* GetPlayerFleetDataLocal();
static EFleetShip& operator++(EFleetShip& e);
static EItem& operator++(EItem& e);

// FUNCTION: DK4HD 0x140127080
SItemOwner::SItemOwner(EItemOwnerType eType) {
    m_eType = eType;
}

// FUNCTION: DK4HD 0x1401270c0
SItemOwner::SItemOwner(EPerson ePerson) {
    m_eType = ITEMOWNER_PERSON;
    m_nID = ePerson;
}

// FUNCTION: DK4HD 0x140127110
SItemOwner::SItemOwner(EShip eShip) {
    m_eType = ITEMOWNER_SHIP;
    m_nID = eShip;
}

// FUNCTION: DK4HD 0x140127160
SItemOwner::SItemOwner(ETown eTown) {
    m_eType = ITEMOWNER_TOWN;
    m_nID = eTown;
}

// FUNCTION: DK4HD 0x1401271b0
SItemOwner::~SItemOwner() {
}

// FUNCTION: DK4HD 0x140127240
template <>
ECabinKind TByteEnum<ECabinKind>::Get() const {
    return (ECabinKind)m_byValue;
}

// FUNCTION: DK4HD 0x140127260
int CItem::CanDiscover() const {
    return (m_Flags.Get(0) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1401272d0
int CItem::ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip) {
    ReleaseOwner();
    switch (rOwner.m_eType) {
    case ITEMOWNER_PLAYER:
        SetOwnedByPlayer(1);
        g_SystemData.SetObtained(GetID());
        if (GetKind() == 0) {
            g_Event.SetEventFlag(0x1D, 1);
        }
        return 1;
    case ITEMOWNER_DEPOSIT:
        SetDeposited(1);
        return 1;
    case ITEMOWNER_PERSON: {
        CPerson* pPerson = GetPerson((EPerson)rOwner.m_nID);
        if (nEquipSlot == 6) {
            nEquipSlot = pPerson->FindEquipSlot(GetID(), bAutoEquip);
        }
        if (nEquipSlot != 6) {
            pPerson->SetEquipItem((EPersonEquip)nEquipSlot, GetID());
            return 1;
        }
        return 0;
    }
    case ITEMOWNER_SHIP:
        if (GetKind() == 5) {
            CShip* pShip = GetShipByID((EShip)rOwner.m_nID);
            EFigureHead eFig = GetFigureHeadFromItem(GetID());
            pShip->SetFigureHead(eFig);
            return 1;
        }
        return 0;
    case ITEMOWNER_TOWN:
        m_eShopTown.m_byValue = ToByteTown(*(const ETown*)&rOwner.m_nID);
        return 1;
    case ITEMOWNER_DISCOVER:
        static_cast<CBitFlags8Item&>(m_Flags).Set(0, 1);
        return 1;
    case ITEMOWNER_NONE:
        static_cast<CBitFlags8Item&>(m_Flags).Set(0, 0);
        return 1;
    default:
        static_cast<CBitFlags8Item&>(m_Flags).Set(0, 0);
        return 0;
    }
}

// FUNCTION: DK4HD 0x140127590
void CItem::Discover() {
    if (!IsDiscovered()) {
        static_cast<CBitFlags8Item&>(m_Flags).Set(1, 1);
        SetDiscoverable(0);
        ChangeOwner(ITEMOWNER_PLAYER, 6, 0);
        ESeaArea eSeaArea = GetSeaArea();
        if (0 <= eSeaArea && eSeaArea < 7) {
            int nOldPower = GetPlayerForce()->GetSeaPower(eSeaArea);
            uint32_t nAddPower = GetPrice() / 2000;
            switch (g_Dk4Game.GetScenario()) {
            case 0:
            case 5:
                nAddPower *= 2;
                break;
            }
            GetPlayerForce()->AddSeaPower(eSeaArea, nAddPower);
            int nDelta = GetPlayerForce()->GetSeaPower(eSeaArea) - nOldPower;
            if (nDelta > 0) {
                ShowNarrationMessageId(0x12A, LongToString(nDelta));
            }
        }
    }
}

// FUNCTION: DK4HD 0x140127750
void CItem::SetDeposited(int bFlag) {
    static_cast<CBitFlags8Item&>(m_Flags).Set(4, bFlag);
}

// FUNCTION: DK4HD 0x1401277b0
static uint8_t ToByteFigureHead(const EFigureHead& e) {
    return (uint8_t)e;
}

// FUNCTION: DK4HD 0x1401277d0
ECabinKind CItem::GetCabinKind() const {
    return m_eCabinKind.Get();
}

// FUNCTION: DK4HD 0x140127820
int CItem::GetBonus() const {
    return m_byBonus.Get();
}

// FUNCTION: DK4HD 0x140127870
EFigureHead GetFigureHeadFromItem(EItem eItem) {
    switch (eItem) {
    case 0x72: return (EFigureHead)0;
    case 0x73: return (EFigureHead)1;
    case 0x74: return (EFigureHead)2;
    case 0x75: return (EFigureHead)3;
    case 0x76: return (EFigureHead)4;
    case 0x77: return (EFigureHead)5;
    case 0x78: return (EFigureHead)6;
    case 0x79: return (EFigureHead)7;
    case 0x7A: return (EFigureHead)8;
    case 0x7B: return (EFigureHead)9;
    case 0xC7: return (EFigureHead)10;
    case 0xC8: return (EFigureHead)11;
    default:   return INVALID_FIGUREHEAD;
    }
}

// FUNCTION: DK4HD 0x140127a00
EItem CItem::GetID() const {
    return GetItemElement()->GetID(this);
}

// FUNCTION: DK4HD 0x140127a50
EItem GetItemFromFigureHead(EFigureHead eFigureHead) {
    switch (eFigureHead) {
    case 0:  return (EItem)0x72;
    case 1:  return (EItem)0x73;
    case 2:  return (EItem)0x74;
    case 3:  return (EItem)0x75;
    case 4:  return (EItem)0x76;
    case 5:  return (EItem)0x77;
    case 6:  return (EItem)0x78;
    case 7:  return (EItem)0x79;
    case 8:  return (EItem)0x7A;
    case 9:  return (EItem)0x7B;
    case 10: return (EItem)0xC7;
    case 11: return (EItem)0xC8;
    default: return INVALID_ITEM;
    }
}

// FUNCTION: DK4HD 0x140127b60
EItem CItemElement::GetID(const CItem* pItem) const {
    int nID = (int)(pItem - m_aItem);
    return (EItem)nID;
}

// FUNCTION: DK4HD 0x140127bc0
int CItem::GetKind() const {
    return m_byKind;
}

// FUNCTION: DK4HD 0x140127be0
const char* GetItemKindName(int nKind) {
    if (0 <= nKind && nKind < 13) {
        return g_apszItemKindName[nKind];
    }
    return "";
}

// FUNCTION: DK4HD 0x140127c20
const char* CItem::GetKindName() const {
    return GetItemKindName(GetKind());
}

// FUNCTION: DK4HD 0x140127c70
CItem* CItemElement::GetAt(EItem eItem) {
    return &m_aItem[eItem];
}

// FUNCTION: DK4HD 0x140127ca0
int CBitFlags8::Get(int nBit) const {
    return m_byFlags & BitMask8(nBit);
}

// FUNCTION: DK4HD 0x140127d00
int CItemElement::GetProofPosIndex(ESeaArea eSeaArea) const {
    return GetProofPosByte(&m_abyProofPos[eSeaArea]);
}

// FUNCTION: DK4HD 0x140127d60
const char* CItem::GetName() const {
    return m_szName;
}

// FUNCTION: DK4HD 0x140127d80
SItemOwner CItem::GetOwner() const {
    if (IsOwnedByPlayer()) {
        return SItemOwner(ITEMOWNER_PLAYER);
    }
    if (IsDeposited()) {
        return SItemOwner(ITEMOWNER_DEPOSIT);
    }
    if (GetShopTown() != INVALID_TOWN) {
        return SItemOwner(GetShopTown());
    }
    switch (GetKind()) {
    case 2:
    case 3:
    case 4: {
        EPerson ePerson = GetPersonElement()->FindItemOwner(GetID());
        if (ePerson != INVALID_PERSON) {
            return SItemOwner(ePerson);
        }
        break;
    }
    case 5: {
        EFigureHead eFig = GetFigureHeadFromItem(GetID());
        EShip eShip = (EShip)GetShipElement()->FindShipByFigureHead(eFig);
        if (eShip != INVALID_SHIP) {
            return SItemOwner(eShip);
        }
        break;
    }
    }
    if (!IsDiscovered() && CanDiscover()) {
        return SItemOwner(ITEMOWNER_DISCOVER);
    }
    return SItemOwner(ITEMOWNER_NONE);
}

// FUNCTION: DK4HD 0x140128000
static CFleet* GetPlayerFleetLocal() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140128040
static CPlayerFleetData* GetPlayerFleetDataLocal() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140128080
uint32_t CItem::GetPrice() const {
    return m_dwPrice;
}

// FUNCTION: DK4HD 0x1401280a0
ETown CItem::GetShopTown() const {
    return m_eShopTown.Get();
}

// FUNCTION: DK4HD 0x1401280f0
ESeaArea CItem::GetSeaArea() const {
    return m_eSeaArea.Get();
}

// FUNCTION: DK4HD 0x140128140
int CItem::GetIconIndex() const {
    return GetID();
}

// FUNCTION: DK4HD 0x140128180
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401281b0
static EItem& operator++(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401281e0
void CItemElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_ITEM; ++i) {
        m_aItem[i].Init(pInfo);
    }
    for (int i = 0; i < 7; ++i) {
        m_abyProofPos[i].m_byValue = (uint8_t)GetCrtRandMod(8);
    }
    SetupProofPositions();
}

// FUNCTION: DK4HD 0x1401282d0
int CItem::IsDiscovered() const {
    return (m_Flags.Get(1) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140128340
int CItem::IsDeposited() const {
    return (m_Flags.Get(4) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1401283b0
int CItem::IsFlag3() const {
    return (m_Flags.Get(3) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140128420
int CItemElement::CanPersonEquip(EItem eItem, EPerson ePerson) {
    ECabinKind eCabin = GetAt(eItem)->GetCabinKind();
    if (eCabin == INVALID_CABINKIND) {
        return 1;
    }
    if (IsPersonCaptainOrMain(ePerson)) {
        return 1;
    }
    if ((int)eCabin == (int)GetPlayerFleetDataLocal()->GetPersonCabinKind(ePerson)) {
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401284e0
int CItemElement::IsPersonCaptainOrMain(EPerson ePerson) {
    if (ePerson == (EPerson)GetPlayerPersonIDLocal()) {
        return 1;
    }
    CPerson* pPerson = GetPerson(ePerson);
    if (!pPerson->IsPlayerForce()) {
        return 1;
    }
    if (!pPerson->IsInPlayerMainFleet()) {
        return 1;
    }
    CFleet* pFleet = GetPlayerFleetLocal();
    for (EFleetShip eFleetShip = FLEETSHIP_SECOND; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(eFleetShip));
        if (pShip != 0 && pShip->GetCaptainID() == ePerson) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140128600
int CItem::IsOwnedByPlayer() const {
    return (m_Flags.Get(2) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140128670
int CItem::IsFlag5() const {
    return (m_Flags.Get(5) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1401286e0
template <>
int TByteEnum<int>::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x140128700
static uint8_t BitMask8(int nBit) {
    return 1 << nBit;
}

// FUNCTION: DK4HD 0x140128750
static int GetProofPosByte(const TByteEnum<int>* p) {
    return p->m_byValue;
}

// FUNCTION: DK4HD 0x140128770
int CItem::Load(CSaveDataFile* pFile) {
    pFile->ReadByte((uint8_t*)&m_eShopTown, 0);
    pFile->ReadByte((uint8_t*)&m_Flags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1401287f0
int CItemElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_ITEM; ++i) {
        m_aItem[i].Load(pFile);
    }
    for (int i = 0; i < 7; ++i) {
        pFile->ReadByte((uint8_t*)&m_abyProofPos[i], 0);
    }
    SetupProofPositions();
    return 1;
}

// FUNCTION: DK4HD 0x1401288f0
CSurface* CItem::CreateSurface32() const {
    CSurface* pSurface = new CSurface();
    pSurface->LoadFromFile("Item32.dk4", GetIconIndex(), 0, 0);
    return pSurface;
}

// FUNCTION: DK4HD 0x1401289c0
CSurface* CItem::CreateSurface56() const {
    CSurface* pSurface = new CSurface();
    pSurface->LoadFromFile("Item56.dk4", GetIconIndex(), 0, 0);
    return pSurface;
}

// FUNCTION: DK4HD 0x140128a90
void CItem::SetOwnedByPlayer(int bFlag) {
    static_cast<CBitFlags8Item&>(m_Flags).Set(2, bFlag);
}

// FUNCTION: DK4HD 0x140128af0
void CItem::ReleaseOwner() {
    SItemOwner sItemOwner = GetOwner();
    switch (sItemOwner.m_eType) {
    case ITEMOWNER_PERSON: {
        CPerson* pPerson = GetPerson((EPerson)sItemOwner.m_nID);
        int nSlot = pPerson->FindEquippedItem(GetID());
        if (nSlot != 6) {
            pPerson->SetEquipItem((EPersonEquip)nSlot, INVALID_ITEM);
        }
        break;
    }
    case ITEMOWNER_SHIP: {
        CShip* pShip = GetShipByID((EShip)sItemOwner.m_nID);
        pShip->RemoveFigureHead();
        break;
    }
    }
    SetOwnedByPlayer(0);
    SetDeposited(0);
    SetShopTown(INVALID_TOWN);
}

// FUNCTION: DK4HD 0x140128c40
int CItem::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte((const uint8_t*)&m_eShopTown, 0);
    pFile->WriteByte((const uint8_t*)&m_Flags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x140128cc0
int CItemElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_ITEM; ++i) {
        m_aItem[i].Save(pFile);
    }
    for (int i = 0; i < 7; ++i) {
        pFile->WriteByte((const uint8_t*)&m_abyProofPos[i], 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140128db0
template <>
inline ESeaArea TByteEnum<ESeaArea>::Get() const {
    return (ESeaArea)m_byValue;
}

// FUNCTION: DK4HD 0x140128dd0
void CItem::SetDiscoverable(int bFlag) {
    static_cast<CBitFlags8Item&>(m_Flags).Set(0, bFlag);
}

// FUNCTION: DK4HD 0x140128e20
void CShip::SetFigureHead(EFigureHead eFigureHead) {
    *((uint8_t*)this + 0x53) = ToByteFigureHead(eFigureHead);
}

// FUNCTION: DK4HD 0x140128e70
void CSystemData::SetObtained(EItem eItem) {
    m_abItemFlags[eItem / 8] |= (1 << (eItem % 8));
}

// FUNCTION: DK4HD 0x140128f30
void CBitFlags8Item::Set(int nBit, int bFlag) {
    if (bFlag) {
        m_byFlags |= BitMask8(nBit);
    } else {
        m_byFlags &= ~BitMask8(nBit);
    }
}

// FUNCTION: DK4HD 0x140128fd0
void CItemElement::SetupProofPositions() {
    int nBase = g_Dk4Game.IsSpecialScenario() ? 0xC0 : 0x94;
    for (int i = 0; i < 7; ++i) {
        CItem* pItem = GetItem(nBase + i);
        pItem->m_SearchPos = g_aProofPos[i].aPos[m_abyProofPos[i].m_byValue];
    }
}

// FUNCTION: DK4HD 0x1401290c0
void CItem::SetFlag5(int bFlag) {
    static_cast<CBitFlags8Item&>(m_Flags).Set(5, bFlag);
}

// FUNCTION: DK4HD 0x140129120
void CItem::SetShopTown(ETown eTown) {
    m_eShopTown.m_byValue = ToByteTown(eTown);
}

// FUNCTION: DK4HD 0x140129170
template <>
inline ETown TByteEnum<ETown>::Get() const {
    return (ETown)m_byValue;
}

// FUNCTION: DK4HD 0x140129190
static uint8_t ToByteTown(const ETown& e) {
    return (uint8_t)e;
}

// FUNCTION: DK4HD 0x1401291b0
void CItemElement::Update(const SCalendar& rCal) {
    (void)rCal;
    uint32_t dwTotal = 0;
    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        if (m_aItem[eItem].IsDeposited()) {
            dwTotal += m_aItem[eItem].GetPrice() / 50;
        }
    }
    if (dwTotal > 0) {
        ShowNarrationMessageId(0x5B, LongToString(dwTotal));
        GetPlayerForce()->AddMoney((int)dwTotal);
    }
}
