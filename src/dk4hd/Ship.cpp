#include "Ship.h"
#include <windows.h>

enum EItemOwnerType : int;
enum EItem : int;
enum EFigureHead : int;

class CSaveDataFile {
public:
    template <typename T> BOOL Read(T* pDst, DWORD dwVer);
    template <typename T> BOOL Write(const T* pSrc, DWORD dwVer);
    UINT_PTR ReadByte(uint8_t* pDst, DWORD dwVer);             // 0x1400e9ca0
    UINT_PTR WriteByte(const uint8_t* pSrc, DWORD dwVer);      // 0x1400e9d70
    uint64_t Read(uint16_t* pDst, uint32_t dwVer);             // 0x140091a70
    uint64_t Write(const uint16_t* pSrc, uint32_t dwVer);      // 0x140091b40
    BOOL ReadDword(uint32_t* pDst, uint32_t dwVer);            // 0x1400c1ee0
    BOOL WriteDword(const uint32_t* pSrc, uint32_t dwVer);     // 0x1400c1fb0
};

struct SItemOwner {
    SItemOwner(EItemOwnerType eType); // 0x140127080
    virtual ~SItemOwner();            // 0x1401271b0
    int m_nType;
    int m_nID;
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size");

class CItem {
public:
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bFlag); // 0x1401272d0
};

class CTradingItemElement {
public:
    int GetBoomItem() const; // 0x140141790 (ListView.cpp)
};

class CFleet;
class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

extern CPerson* GetPerson(int ePerson);                       // 0x14002fdc0
extern CItem* GetItem(int eItem);                             // 0x14006fe40
extern CShipType* GetShipType(int eShipType);                 // 0x1400bc4a0
extern EItem GetItemFromFigureHead(EFigureHead eFigureHead);  // 0x140127a50
extern CFleetElement* GetFleetElement();                      // 0x1402a7c30
extern CShipElement* GetShipElement();                        // 0x1402a8a80
extern CTradingItemElement* GetTradingItemElement();          // 0x1402a8c90
extern int fn_1400f0ed0(void* pFleet);

// Local bit-flag / compact-value / enum-increment helpers
struct SShipEquipFlagHelper {
    uint16_t m_wFlags;

    static uint16_t BitMask(int nBit);           // 0x14022fa00
    void SetFlag(int nBit, BOOL bSet);           // 0x140231840
};

struct SShipMastFlagHelper {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit);            // 0x140230fa0
    void SetFlag(int nBit, BOOL bSet);           // 0x140231a90
};

static uint8_t CastByteCabin(const int& r);  // 0x14022fa50
struct SByteValFigHd  { uint8_t m_byVal; int Get() const; };
static uint8_t CastByteGun(const int& r);    // 0x140230590
struct SByteValCap    { uint8_t m_byVal; int Get() const; };
static uint8_t CastByteDock(const int& r);   // 0x140231d40
static uint16_t CastWordDur(const int& r);   // 0x140231d60
static uint8_t CastByteType(const int& r);   // 0x140231d80
struct SByteValEx0    { uint8_t m_byVal; int Get() const; };
static uint8_t CastByteTown(const int& r);   // 0x140231dc0
struct SByteValEx1    { uint8_t m_byVal; int Get() const; };
struct SByteValEx2    { uint8_t m_byVal; int Get() const; };
struct SByteValEx3    { uint8_t m_byVal; int Get() const; };
struct SByteValEx4    { uint8_t m_byVal; int Get() const; };

static EShip& IncShip(EShip& r);              // 0x1402305b0
static EShipCabin& IncShipCabin(EShipCabin& r); // 0x1402305e0
static EShipLoad& IncShipLoad(EShipLoad& r);  // 0x140230610
static EShipMast& IncShipMast(EShipMast& r);  // 0x140230640

static int GetSpecialTradingItem();           // 0x14022fa90
static int GetDockSlotFromShip(int eShip);    // 0x140230140
static CFleet* GetPlayerMainFleetShip();      // 0x140230170
static BOOL IsPlayerShipRange(int eShip);     // 0x140230950

// FUNCTION: DK4HD 0x14022f590
BOOL CShip::Build(const CShipBase* pSrc, int eTown) {
    m_byShipType = CastByteType(pSrc->GetShipTypeID());
    lstrcpyA(m_szName, pSrc->GetName());
    m_byCaptain = 0xEC;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; IncShipMast(eShipMast)) {
        m_abyMastFlags[eShipMast] = pSrc->GetMastFlags(eShipMast);
    }
    m_wEquipFlags = pSrc->GetEquipFlags();
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
        m_abyCabinKind[eShipCabin] = CastByteCabin(pSrc->GetCabinKind(eShipCabin));
    }
    m_byGunType = CastByteGun(pSrc->GetGunType());
    m_byFigureHead = 0xD;
    for (int i = 0; i < 2; ++i) {
        m_awSupply[i] = 0;
    }
    for (int i = 0; i < 5; ++i) {
        m_asLoad[i].m_byTradingItem = 0x6A;
    }
    m_wCrew = 0;
    m_byTown = CastByteTown(eTown);
    m_wDurability = CastWordDur(GetMaxDurability());
    return TRUE;
}

// FUNCTION: DK4HD 0x14022f880
BOOL CShip::BuildCopy(int eSrcShip, int eTown) {
    CShip* pSrc = GetShipElement()->GetShipDirect(eSrcShip);
    BOOL bOk = Build(pSrc, eTown);
    if (bOk) {
        int nSlot = GetDockSlotFromShip(GetID());
        if (nSlot != 9) {
            GetShipElement()->SetDockShip(nSlot, eSrcShip);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14022f950
BOOL CShip::BuildFromType(int eShipType, int eTown) {
    BOOL bOk = Build(::GetShipType(eShipType), eTown);
    if (bOk) {
        int nSlot = GetDockSlotFromShip(GetID());
        if (nSlot != 9) {
            GetShipElement()->ClearDockShip(nSlot);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14022fa00
uint16_t SShipEquipFlagHelper::BitMask(int nBit) {
    return static_cast<uint16_t>(1 << nBit);
}

// FUNCTION: DK4HD 0x14022fa50
static uint8_t CastByteCabin(const int& r) {
    return static_cast<uint8_t>(r);
}

// FUNCTION: DK4HD 0x14022fa70
int SByteValFigHd::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14022fa90
static int GetSpecialTradingItem() {
    return GetTradingItemElement()->GetBoomItem();
}

// FUNCTION: DK4HD 0x14022fad0
CPerson* CShip::GetCaptain() const {
    int eCaptain = GetCaptainID();
    if (eCaptain != 0xEC) {
        return GetPerson(eCaptain);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14022fb30
int CShip::GetCaptainID() const {
    if (m_byCaptain != 0xEC) {
        return reinterpret_cast<const SByteValCap*>(&m_byCaptain)->Get();
    }
    return fn_1400f0ed0(GetPlayerMainFleetShip());
}

// FUNCTION: DK4HD 0x14022fba0
int CShipElement::GetDockedShipsByTown(int* paOut, int eTown) {
    int nCount = 0;
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; IncShip(eShip)) {
        CShip* pShip = ((CShipElement*)this)->GetShip(eShip);
        if (pShip != NULL && pShip->IsValid() && pShip->GetTownID() == eTown) {
            paOut[nCount] = eShip;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14022fca0
CShip* CShipElement::FindFreeShip() {
    for (EShip eShip = SHIP_DOCK_END; eShip < SHIP_PLAYER_END; IncShip(eShip)) {
        if (!m_aShip[eShip].IsValid()) {
            return &m_aShip[eShip];
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14022fd70
int CShipElement::GetNpcShipsByType(int eShipType, int* paOut) {
    int nCount = 0;
    for (EShip eShip = SHIP_PLAYER_END; eShip < SHIP_NPC_END; IncShip(eShip)) {
        if (m_aShip[eShip].GetShipTypeID() == eShipType) {
            paOut[nCount] = eShip;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14022fe60
intptr_t CShipElement::FindShipByFigureHead(int eFigureHead) {
    for (EShip eShip = SHIP_MIN; eShip < NUM_SHIP; IncShip(eShip)) {
        if (m_aShip[eShip].IsValid() && m_aShip[eShip].GetFigureHead() == eFigureHead) {
            return static_cast<uint32_t>(eShip);
        }
    }
    return INVALID_SHIP;
}

// FUNCTION: DK4HD 0x14022ff70
int CShip::GetFigureHeadItem() const {
    return GetItemFromFigureHead((EFigureHead)reinterpret_cast<const SByteValFigHd*>(&m_byFigureHead)->Get());
}

// FUNCTION: DK4HD 0x14022ffc0
int CShip::GetGunSellPrice() const {
    return GetGunPrice(GetGunType(), GetCabinCount(8), TRUE);
}

// FUNCTION: DK4HD 0x140230040
int CShip::GetID() const {
    return GetShipElement()->GetIndex(this);
}

// FUNCTION: DK4HD 0x140230090
int CShip::GetLoadCount() const {
    int nCount = 0;
    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; IncShipLoad(eShipLoad)) {
        if (m_asLoad[eShipLoad].IsValid()) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140230140
static int GetDockSlotFromShip(int eShip) {
    if (eShip >= 0 && eShip < 8) {
        return eShip;
    }
    return 9;
}

// FUNCTION: DK4HD 0x140230170
static CFleet* GetPlayerMainFleetShip() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1402301b0
int CShip::GetPrice() const {
    CShipType* pType = GetShipType();
    uint32_t dwPrice = static_cast<uint32_t>(pType->GetPrice()) / 2;
    int nTops = 0;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; IncShipMast(eShipMast)) {
        if (HasLateenTop(eShipMast)) {
            ++nTops;
        }
        if (HasSquareTop(eShipMast)) {
            ++nTops;
        }
    }
    dwPrice += nTops * 100;
    for (int i = 0; i < 9; ++i) {
        if (HasEquip(i)) {
            switch (i) {
            case 0:
                dwPrice += 500;
                break;
            case 1:
            case 6:
            case 7:
            case 8:
                dwPrice += 400;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                dwPrice += 1000;
                break;
            }
        }
    }
    dwPrice += GetGunSellPrice();
    return dwPrice;
}

// FUNCTION: DK4HD 0x1402303b0
intptr_t CShipElement::FindShipByCaptain(int ePerson) {
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; IncShip(eShip)) {
        if (m_aShip[eShip].IsValid() && m_aShip[eShip].GetCaptainID() == ePerson) {
            return static_cast<uint32_t>(eShip);
        }
    }
    return INVALID_SHIP;
}

// FUNCTION: DK4HD 0x1402304a0
int CShipElement::GetIndex(const CShip* pShip) const {
    int nIdx = static_cast<int>(pShip - m_aShip);
    return nIdx;
}

// FUNCTION: DK4HD 0x140230500
CShip* CShipElement::GetShipDirect(int eShip) {
    return &m_aShip[eShip];
}

// FUNCTION: DK4HD 0x140230530
const char* GetSupplyName(int eSupply) {
    return (eSupply == 0) ? "\x90\x85" : "\x90H\x97\xc6";
}

// FUNCTION: DK4HD 0x140230590
static uint8_t CastByteGun(const int& r) {
    return static_cast<uint8_t>(r);
}

// FUNCTION: DK4HD 0x1402305b0
static EShip& IncShip(EShip& r) {
    r = static_cast<EShip>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x1402305e0
static EShipCabin& IncShipCabin(EShipCabin& r) {
    r = static_cast<EShipCabin>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140230610
static EShipLoad& IncShipLoad(EShipLoad& r) {
    r = static_cast<EShipLoad>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140230640
static EShipMast& IncShipMast(EShipMast& r) {
    r = static_cast<EShipMast>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140230670
void CShip::Destroy() {
    if (m_byShipType != 0x28 && IsPlayerShip()) {
        int eItem = RemoveFigureHead();
        if (eItem != 0xE8) {
            GetItem(eItem)->ChangeOwner((EItemOwnerType)0, 6, 0);
        }
        m_byShipType = 0x28;
    }
    int eShip = GetID();
    int nSlot = GetDockSlotFromShip(eShip);
    if (nSlot != 9) {
        GetShipElement()->ClearDockShip(nSlot);
    }
}

// FUNCTION: DK4HD 0x140230780
void CShipElement::Init(SGameSeed* pSeed) {
    for (int i = 0; i < NUM_SHIP; ++i) {
        m_aShip[i].Init(pSeed);
    }
    for (int i = 0; i < 8; ++i) {
        m_abyDockShip[i] = 0xD0;
    }
}

// FUNCTION: DK4HD 0x140230860
BOOL SShipLoad::IsZeroPrice() const {
    return (GetPrice() == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1402308c0
BOOL SShipLoad::IsSpecial() const {
    return (GetTradingItem() == GetSpecialTradingItem() && GetRank() == 1 && !IsZeroPrice()) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140230950
static BOOL IsPlayerShipRange(int eShip) {
    return (eShip >= 0 && eShip < 0x64) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1402309b0
int CShip::CompactLoads() {
    SShipLoad asLoad[5];
    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; IncShipLoad(eShipLoad)) {
        asLoad[eShipLoad] = m_asLoad[eShipLoad];
        m_asLoad[eShipLoad].Clear();
    }
    int nCount = 0;
    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; IncShipLoad(eShipLoad)) {
        if (asLoad[eShipLoad].IsValid()) {
            m_asLoad[nCount] = asLoad[eShipLoad];
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140230b30
int CShip::Load(CSaveDataFile* pFile) {
    if (IsPlayerShip() && IsPlayerShipRange(GetID())) {
        for (int i = 0; i <= 0x12; ++i) {
            pFile->Read<char>(&m_szName[i], 0);
        }
        pFile->ReadByte(&m_byCaptain, 0);
        pFile->ReadByte(&m_byShipType, 0);
        for (int i = 0; i < 3; ++i) {
            pFile->ReadByte(&m_abyMastFlags[i], 0);
        }
        pFile->Read(&m_wEquipFlags, 0);
        for (int i = 0; i < 0x1F; ++i) {
            pFile->ReadByte(&m_abyCabinKind[i], 0);
        }
        pFile->ReadByte(&m_byGunType, 0);
        pFile->ReadByte(&m_byFigureHead, 0);
        pFile->Read(&m_wDurability, 0);
        for (int i = 0; i < 2; ++i) {
            pFile->Read(&m_awSupply[i], 0);
        }
        for (int i = 0; i < 5; ++i) {
            pFile->ReadByte(&m_asLoad[i].m_byTradingItem, 0);
            pFile->ReadByte(&m_asLoad[i].m_byRank, 0);
            pFile->ReadByte(&m_asLoad[i].m_byTown, 0);
            pFile->ReadDword((uint32_t*)&m_asLoad[i].m_nPrice, 0);
        }
        pFile->Read(&m_wCrew, 0);
        pFile->ReadByte(&m_byTown, 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140230ea0
int CShipElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_SHIP; ++i) {
        m_aShip[i].Load(pFile);
    }
    for (int i = 0; i < 8; ++i) {
        pFile->ReadByte(&m_abyDockShip[i], 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140230fa0
uint8_t SShipMastFlagHelper::BitMask(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}

// FUNCTION: DK4HD 0x140230ff0
int SByteValCap::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140231010
void CShip::ReleaseToTown(int eTown) {
    ClearCapturedFlag();
    m_byTown = CastByteTown(eTown);
}

// FUNCTION: DK4HD 0x140231070
BOOL CShipElement::ReleaseCapturedShipsToTown(int eTown) {
    BOOL bFound = FALSE;
    for (EShip eShip = SHIP_DOCK_END; eShip < SHIP_PLAYER_END; IncShip(eShip)) {
        if (m_aShip[eShip].IsCaptured()) {
            bFound = TRUE;
            m_aShip[eShip].ReleaseToTown(eTown);
        }
    }
    return bFound;
}

// FUNCTION: DK4HD 0x140231150
BOOL CShipElement::DestroyCapturedShips() {
    BOOL bFound = FALSE;
    for (EShip eShip = SHIP_DOCK_END; eShip < SHIP_PLAYER_END; IncShip(eShip)) {
        if (m_aShip[eShip].IsCaptured()) {
            bFound = TRUE;
            m_aShip[eShip].ClearCapturedFlag();
            m_aShip[eShip].Destroy();
        }
    }
    return bFound;
}

// FUNCTION: DK4HD 0x140231250
int CShip::RemoveFigureHead() {
    int eItem = GetFigureHeadItem();
    m_byFigureHead = 0xD;
    if (GetMaxDurability() < GetDurability()) {
        SetDurability(GetMaxDurability());
    }
    return eItem;
}

// FUNCTION: DK4HD 0x140231310
void CShip::ClearCapturedFlag() {
    m_wEquipFlags &= ~0x8000;
}

// FUNCTION: DK4HD 0x140231340
void CShipElement::ClearDockShip(int nDockSlot) {
    m_abyDockShip[nDockSlot] = 0xD0;
}

// FUNCTION: DK4HD 0x140231370
int CShip::Save(CSaveDataFile* pFile) const {
    if (IsPlayerShip() && IsPlayerShipRange(GetID())) {
        for (int i = 0; i <= 0x12; ++i) {
            pFile->Write<char>(&m_szName[i], 0);
        }
        pFile->WriteByte(&m_byCaptain, 0);
        pFile->WriteByte(&m_byShipType, 0);
        for (int i = 0; i < 3; ++i) {
            pFile->WriteByte(&m_abyMastFlags[i], 0);
        }
        pFile->Write(&m_wEquipFlags, 0);
        for (int i = 0; i < 0x1F; ++i) {
            pFile->WriteByte(&m_abyCabinKind[i], 0);
        }
        pFile->WriteByte(&m_byGunType, 0);
        pFile->WriteByte(&m_byFigureHead, 0);
        pFile->Write(&m_wDurability, 0);
        for (int i = 0; i < 2; ++i) {
            pFile->Write(&m_awSupply[i], 0);
        }
        for (int i = 0; i < 5; ++i) {
            pFile->WriteByte(&m_asLoad[i].m_byTradingItem, 0);
            pFile->WriteByte(&m_asLoad[i].m_byRank, 0);
            pFile->WriteByte(&m_asLoad[i].m_byTown, 0);
            pFile->WriteDword((const uint32_t*)&m_asLoad[i].m_nPrice, 0);
        }
        pFile->Write(&m_wCrew, 0);
        pFile->WriteByte(&m_byTown, 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1402316e0
int CShipElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_SHIP; ++i) {
        m_aShip[i].Save(pFile);
    }
    for (int i = 0; i < 8; ++i) {
        pFile->WriteByte(&m_abyDockShip[i], 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1402317e0
void CShip::SetEquip(int eEquip, BOOL bSet) {
    reinterpret_cast<SShipEquipFlagHelper*>(&m_wEquipFlags)->SetFlag(eEquip, bSet);
}

// FUNCTION: DK4HD 0x140231840
void SShipEquipFlagHelper::SetFlag(int nBit, BOOL bSet) {
    if (bSet) {
        m_wFlags |= BitMask(nBit);
    } else {
        m_wFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x1402318e0
void CShip::SetCabinKind(int nCabin, int eCabinKind) {
    m_abyCabinKind[nCabin] = CastByteCabin(eCabinKind);
}

// FUNCTION: DK4HD 0x140231940
void CShip::SetLoad(int nSlot, const SShipLoad* pLoad) {
    m_asLoad[nSlot].CopyFrom(pLoad);
}

// FUNCTION: DK4HD 0x1402319a0
void CShip::SetLoadValues(int nSlot, int eTradingItem, int nCount, int eTown, int nPrice) {
    m_asLoad[nSlot].Set(eTradingItem, nCount, eTown, nPrice);
}

// FUNCTION: DK4HD 0x140231a20
void SShipLoad::CopyFrom(const SShipLoad* pSrc) {
    m_byTradingItem = pSrc->m_byTradingItem;
    m_byRank = pSrc->m_byRank;
    m_byTown = pSrc->m_byTown;
    m_nPrice = pSrc->m_nPrice;
}

// FUNCTION: DK4HD 0x140231a90
void SShipMastFlagHelper::SetFlag(int nBit, BOOL bSet) {
    if (bSet) {
        m_byFlags |= BitMask(nBit);
    } else {
        m_byFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x140231b30
void CShip::SetName(const char* pszName) {
    lstrcpyA(m_szName, pszName);
}

// FUNCTION: DK4HD 0x140231b80
void CShipElement::SetDockShip(int nDockSlot, int eShip) {
    m_abyDockShip[nDockSlot] = CastByteDock(eShip);
}

// FUNCTION: DK4HD 0x140231be0
void CShip::SetMastLateen(int nMast, int nType) {
    reinterpret_cast<SShipMastFlagHelper*>(&m_abyMastFlags[nMast])->SetFlag(1, (nType == 1) ? TRUE : FALSE);
}

// FUNCTION: DK4HD 0x140231c60
void CShip::SetSquareTop(int nMast, BOOL bSet) {
    reinterpret_cast<SShipMastFlagHelper*>(&m_abyMastFlags[nMast])->SetFlag(3, bSet);
}

// FUNCTION: DK4HD 0x140231cd0
void CShip::SetLateenTop(int nMast, BOOL bSet) {
    reinterpret_cast<SShipMastFlagHelper*>(&m_abyMastFlags[nMast])->SetFlag(2, bSet);
}

// FUNCTION: DK4HD 0x140231d40
static uint8_t CastByteDock(const int& r) {
    return static_cast<uint8_t>(r);
}

// FUNCTION: DK4HD 0x140231d60
static uint16_t CastWordDur(const int& r) {
    return static_cast<uint16_t>(r);
}

// FUNCTION: DK4HD 0x140231d80
static uint8_t CastByteType(const int& r) {
    return static_cast<uint8_t>(r);
}

// FUNCTION: DK4HD 0x140231da0
int SByteValEx0::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140231dc0
static uint8_t CastByteTown(const int& r) {
    return static_cast<uint8_t>(r);
}

// FUNCTION: DK4HD 0x140231de0
int SByteValEx1::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140231e00
int SByteValEx2::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140231e20
int SByteValEx3::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140231e40
int SByteValEx4::Get() const {
    return m_byVal;
}
