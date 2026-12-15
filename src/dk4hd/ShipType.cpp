#include "ShipType.h"
int MaxInt(int a, int b);  // 0x14008d870 (inline, MenuBase.cpp)

// External structures and functions referenced by ShipType.cpp
#pragma pack(push, 1)
struct SFixGun {
    char    m_szName[17];
    uint8_t m_byPower;
    uint8_t m_byPrice;

    int GetPrice() const; // 0x14023f500
};
#pragma pack(pop)
static_assert(sizeof(SFixGun) == 0x13, "SFixGun size");

class CSaveDataFile {
public:
    UINT_PTR ReadByte(uint8_t* pDst, DWORD dwMinVer);   // 0x1400e9ca0
    UINT_PTR WriteByte(const uint8_t* pSrc, DWORD dwMinVer); // 0x1400e9d70
};

class CShip : public CShipObject {
public:
};

class CMobileShip : public CShipObject {
public:
};

class CShipElement {
public:
    CShip* GetShip(int eShip); // 0x1400a8150
};

template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0
extern int GetMaxInt(int nA, int nB);                   // 0x14003ab90
extern int DeckMinInt(int nA, int nB);                  // 0x140094060
extern int fn_1400f8840(void* pThis, int nArea);
extern CShip* GetShipByID(int eShip);                   // 0x1400a8110
extern CMobileShip* GetMobileShip(int eMobileShip);     // 0x1400bbc40
extern const SFixGun* GetFixGun(int eGunType);  // 0x140123340
extern CShipElement* GetShipElement();                  // 0x1402a8a80
extern BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern CShipTypeElement* GetShipTypeElement();          // 0x1402a8b90

static const SIZE s_sizeShipStill = { 0x30, 0x30 };

// FUNCTION: DK4HD 0x14023de30
void CShipObject::AddCrew(int nDelta) {
    if (nDelta > 0) {
        SetCrew(DeckMinInt(GetCrew() + nDelta, GetMaxCrew()));
    } else {
        int nSub = -nDelta;
        int nRem = GetCrew() - nSub;
        SetCrew(nRem > 0 ? nRem : 0);
    }
}

// FUNCTION: DK4HD 0x14023df50
void CShipObject::AddDurability(int nDelta) {
    int nVal = GetDurability() + nDelta;
    SetDurability(Clamp<int>(0, nVal, GetMaxDurability()));
}

// FUNCTION: DK4HD 0x14023dff0
uint16_t SShipEquipFlags::BitMask(int nBit) {
    return static_cast<uint16_t>(1 << nBit);
}

// FUNCTION: DK4HD 0x14023e040
BOOL CShipBase::CanInstallCabin(int eCabinKind, int nSlot) const {
    switch (eCabinKind) {
    case 0:
    case 1:
    case 2:
        return nSlot == 0;
    case 3:
        return nSlot == 1;
    case 4:
    case 5:
    case 6:
        return nSlot == 2;
    case 7:
        return nSlot == 3;
    case 8:
        return nSlot == 4;
    case 14:
        return nSlot == 5;
    case 15:
        return nSlot == 6;
    default:
        return TRUE;
    }
}

// FUNCTION: DK4HD 0x14023e220
int CShipBase::GetRowSpeed() const {
    return (GetCabinCount(0xB) * 10) / GetGradeUnit(GetGrade());
}

// FUNCTION: DK4HD 0x14023e2a0
int SShipEquipFlags::IsFlag(int nBit) const {
    return m_wFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14023e300
uint16_t CShipObject::GetEquipFlags() const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetEquipFlags() : static_cast<uint16_t>(0);
}

// FUNCTION: DK4HD 0x14023e380
int CShipBase::GetEquipBack() const {
    if (HasEquip(1)) {
        return 1;
    } else if (HasEquip(7)) {
        return 7;
    }
    return 0xA;
}

// FUNCTION: DK4HD 0x14023e400
int CShipBase::GetBaseDurability() const {
    CShipType* pType = GetShipType();
    if (pType != NULL) {
        return pType->GetBaseDurability();
    }
    return 0;
}

// FUNCTION: DK4HD 0x14023e460
int CShipType::GetBaseDurability() const {
    return m_wBaseDurability.Get();
}

// FUNCTION: DK4HD 0x14023e4b0
int CShipObject::GetCabinKind(int nCabin) const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetCabinKind(nCabin) : 0x18;
}

// FUNCTION: DK4HD 0x14023e530
int CShipBase::GetCabinCount(int eCabinKind) const {
    int nCount = 0;
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (GetCabinKind(eShipCabin) == eCabinKind) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14023e5e0
int GetCabinTypeFromGrade(int eGrade) {
    switch (eGrade) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 4;
    }
}

// FUNCTION: DK4HD 0x14023e650
int CShipBase::GetHullWeight() const {
    static const int s_anBaseWeight[3] = { 0, 4, 10 };
    int nGrade = GetGrade();
    if (nGrade < 0 || nGrade >= 3) {
        nGrade = 0;
    }
    return s_anBaseWeight[nGrade]
        + (HasEquip(2) ? 1 : 0)
        + (HasEquip(3) ? 1 : 0)
        + (HasEquip(4) ? 2 : 0)
        + (HasEquip(5) ? 2 : 0);
}

// FUNCTION: DK4HD 0x14023e790
int CShipBase::GetSquareSailPower(int nMast) const {
    int nPower = 0;
    if (HasMast(nMast)) {
        nPower += (IsLateenMast(nMast) == 0) ? 8 : 0;
    }
    if (HasSquareTop(nMast)) {
        nPower += 4;
    }
    return nPower;
}

// FUNCTION: DK4HD 0x14023e850
int CShipBase::GetFigureHead() const {
    return 0xD;
}

// FUNCTION: DK4HD 0x14023e860
int CShipObject::GetFigureHead() const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetFigureHead() : 0xD;
}

// FUNCTION: DK4HD 0x14023e8e0
int CShipBase::GetEquipFront() const {
    if (HasEquip(0)) {
        return 0;
    } else if (HasEquip(6)) {
        return 6;
    } else if (HasEquip(8)) {
        return 8;
    }
    return 0xA;
}

// FUNCTION: DK4HD 0x14023e980
int CShipBase::GetGrade() const {
    CShipType* pType = GetShipType();
    if (pType != NULL) {
        return pType->GetGrade();
    }
    return 4;
}

// FUNCTION: DK4HD 0x14023e9e0
int CShipType::GetGrade() const {
    return m_byGrade.Get();
}

// FUNCTION: DK4HD 0x14023ea30
int GetGradeUnit(int eGrade) {
    static const int s_anUnit[3] = { 3, 5, 10 };
    return s_anUnit[eGrade];
}

// FUNCTION: DK4HD 0x14023ea50
int CShipBase::GetExtraCrewCapacity() const {
    return GetCabinCount(7) * 0x3C;
}

// FUNCTION: DK4HD 0x14023eaa0
int GetGunPower(int eGunType, int nGunRoomCount) {
    return GetGunUnitPower(eGunType) * GetGunCountFromRooms(nGunRoomCount);
}

// FUNCTION: DK4HD 0x14023eb00
int CShipBase::GetGunAttack() const {
    return GetGunPowerUnit() * GetGunCount();
}

// FUNCTION: DK4HD 0x14023eb60
int GetGunCountFromRooms(int nRooms) {
    return nRooms * 3 + 1;
}

// FUNCTION: DK4HD 0x14023eb80
int CShipBase::GetGunCount() const {
    return GetGunCountFromRooms(GetCabinCount(8));
}

// FUNCTION: DK4HD 0x14023ebd0
int GetGunUnitPower(int eGunType) {
    if (eGunType != 7) {
        return GetFixGun(eGunType)->m_byPower;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14023ec20
int CShipBase::GetGunPowerUnit() const {
    int nPower = GetGunUnitPower(GetGunType());
    if (GetFigureHead() == 4) {
        return nPower + 2;
    } else {
        return nPower;
    }
}

// FUNCTION: DK4HD 0x14023eca0
int GetGunPrice(int eGunType, int nGunRoomCount, BOOL bHalf) {
    static const uint16_t s_awScale[5] = { 1, 3, 9, 27, 81 };
    uint32_t dwPrice = GetFixGun(eGunType)->GetPrice() * s_awScale[nGunRoomCount] * 0x14;
    if (bHalf) {
        return dwPrice / 2;
    }
    return dwPrice;
}

// FUNCTION: DK4HD 0x14023ed30
int CShipObject::GetGunType() const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetGunType() : 7;
}

// FUNCTION: DK4HD 0x14023edb0
int CShipBase::GetGunCrew() const {
    return GetCabinCount(8) * 0x14 + (HasEquip(6) ? 2 : 0) + (HasEquip(7) ? 2 : 0);
}

// FUNCTION: DK4HD 0x14023ee60
int CShipBase::GetGunCountMax() const {
    int nVal = Clamp<int>(2, GetCabinCount(8) * 0x18, 0x60);
    if (HasEquip(7)) {
        nVal += 6;
    }
    if (HasEquip(6)) {
        nVal += 6;
    }
    return nVal;
}

// FUNCTION: DK4HD 0x14023ef10
int GetMaxCabinsFromGrade(int eGrade) {
    switch (eGrade) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 0x20;
    }
}

// FUNCTION: DK4HD 0x14023ef80
int SShipMastFlags::IsFlag(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14023efe0
uint8_t CShipObject::GetMastFlags(int nMast) const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetMastFlags(nMast) : static_cast<uint8_t>(0);
}

// FUNCTION: DK4HD 0x14023f060
int CShipBase::GetMastCount() const {
    int nCount = 0;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (HasMast(eShipMast)) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14023f100
int CShipBase::GetMainSquareSpeed() const {
    int nPower = GetSquareSailPower(1) + (HasEquip(1) ? 3 : 0);
    return MaxInt(0, nPower * 8 - GetHullWeight());
}

// FUNCTION: DK4HD 0x14023f1b0
int CShipBase::GetMainLateenSpeed() const {
    int nPower = GetLateenSailPower(1) + (HasEquip(0) ? 2 : 0);
    return MaxInt(0, nPower * 8 - GetHullWeight());
}

// FUNCTION: DK4HD 0x14023f260
int CShipBase::GetMaxCrew() const {
    return GetGradeUnit(GetGrade()) * 5 + GetExtraCrewCapacity() + GetMinCrew();
}

// FUNCTION: DK4HD 0x14023f2e0
int CShipBase::GetMaxDurability() const {
    static int s_anArmor[3] = { 6, 8, 10 };
    int nArmor = 0;
    if (HasEquip(2)) {
        ++nArmor;
    }
    if (HasEquip(3)) {
        ++nArmor;
    }
    int nBonus = 0;
    if (GetFigureHead() == 3) {
        nBonus = 10;
    }
    return GetBaseDurability() + nArmor * s_anArmor[GetGrade()] + nBonus;
}

// FUNCTION: DK4HD 0x14023f3e0
int CShipBase::GetMinCrew() const {
    return GetGradeUnit(GetGrade()) + GetSailCrew() + GetRowCrew() + GetGunCrew();
}

// FUNCTION: DK4HD 0x14023f480
int CShipObject::GetPrice() const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetPrice() : 0;
}

// FUNCTION: DK4HD 0x14023f500
int SFixGun::GetPrice() const {
    return m_byPrice;
}

// FUNCTION: DK4HD 0x14023f520
int CShipBase::GetRowCrew() const {
    return GetCabinCount(0xB) * 0x28;
}

// FUNCTION: DK4HD 0x14023f570
int CShipBase::IsLateenMast(int nMast) const {
    if (nMast < 0 || nMast >= 3) {
        return 1;
    }
    return SShipMastFlags{ GetMastFlags(nMast) }.IsFlag(1) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14023f610
int CShipBase::GetSailCrew() const {
    int nUnit = GetGradeUnit(GetGrade());
    int nCrew = 0;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (HasMast(eShipMast)) {
            nCrew += nUnit;
            if (HasSquareTop(eShipMast)) {
                ++nCrew;
            }
            if (HasLateenTop(eShipMast)) {
                nCrew += 2;
            }
        }
    }
    if (HasEquip(0)) {
        ++nCrew;
    }
    if (HasEquip(1)) {
        nCrew += 4;
    }
    return nCrew;
}

// FUNCTION: DK4HD 0x14023f760
CShip* CShipObject::GetShip() const {
    int eShip = GetShipID();
    if (eShip != 0xD0) {
        return ((CShipElement*)GetShipElement())->GetShip(eShip);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14023f7d0
uint32_t MakeShipObjectID(int eKind, int nIndex) {
    switch (eKind) {
    case 0:
        if (nIndex < 0 || nIndex >= 0xCF) {
            return 0xFFFFFFFF;
        }
        break;
    case 1:
        if (nIndex < 0 || nIndex >= 0x14) {
            return 0xFFFFFFFF;
        }
        break;
    }
    return (eKind << 0x18) | nIndex;
}

// FUNCTION: DK4HD 0x14023f870
int GetShipObjectIndex(uint32_t dwID) {
    return dwID & 0xFFFFFF;
}

// FUNCTION: DK4HD 0x14023f890
int GetShipObjectKind(uint32_t dwID) {
    return dwID >> 0x18;
}

// FUNCTION: DK4HD 0x14023f8b0
CShipObject* GetShipObject(uint32_t dwID) {
    switch (GetShipObjectKind(dwID)) {
    case 0:
        return GetShipByID(GetShipObjectIndex(dwID));
    case 1:
        return GetMobileShip(GetShipObjectIndex(dwID));
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14023f930
CShipType* CShipBase::GetShipType() const {
    return GetShipTypeElement()->GetShipType(GetShipTypeID());
}

// FUNCTION: DK4HD 0x14023f990
int CShipObject::GetShipTypeID() const {
    CShip* pShip = GetShip();
    return pShip ? pShip->GetShipTypeID() : INVALID_SHIPTYPE;
}

// FUNCTION: DK4HD 0x14023fa10
int CShipBase::GetSpeed() const {
    return GetTotalSailSpeed() / 8;
}

// FUNCTION: DK4HD 0x14023fa60
int CShipBase::GetSubSquareSpeed() const {
    int nPower = GetSquareSailPower(0) + GetSquareSailPower(2);
    return MaxInt(0, nPower * 6 - GetHullWeight());
}

// FUNCTION: DK4HD 0x14023faf0
int CShipBase::GetSubLateenSpeed() const {
    int nPower = GetLateenSailPower(0) + GetLateenSailPower(2);
    return MaxInt(0, nPower * 5 - GetHullWeight());
}

// FUNCTION: DK4HD 0x14023fb80
int CShipBase::GetLateenSailPower(int nMast) const {
    int nPower = 0;
    if (HasMast(nMast)) {
        nPower += (IsLateenMast(nMast) == 1) ? 7 : 0;
    }
    if (HasLateenTop(nMast)) {
        nPower += 3;
    }
    return nPower;
}

// FUNCTION: DK4HD 0x14023fc40
int CShipBase::GetTotalSailSpeed() const {
    return GetMainLateenSpeed() + GetSubLateenSpeed() + GetMainSquareSpeed() + GetSubSquareSpeed();
}

// FUNCTION: DK4HD 0x14023fcd0
static inline EShipCabin& operator++(EShipCabin& rVal) {
    rVal = static_cast<EShipCabin>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14023fd00
static inline EShipMast& operator++(EShipMast& rVal) {
    rVal = static_cast<EShipMast>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14023fd30
BOOL CShipBase::HasEquip(int eEquip) const {
    return SShipEquipFlags{ GetEquipFlags() }.IsFlag(eEquip) > 0;
}

// FUNCTION: DK4HD 0x14023fdb0
BOOL CShipBase::HasMast(int nMast) const {
    if (nMast < 0 || nMast >= 3) {
        return FALSE;
    }
    return SShipMastFlags{ GetMastFlags(nMast) }.IsFlag(0) > 0;
}

// FUNCTION: DK4HD 0x14023fe50
BOOL CShipBase::HasSquareTop(int nMast) const {
    if (nMast < 0 || nMast >= 3) {
        return FALSE;
    }
    return SShipMastFlags{ GetMastFlags(nMast) }.IsFlag(3) > 0;
}

// FUNCTION: DK4HD 0x14023fef0
BOOL CShipBase::HasLateenTop(int nMast) const {
    if (nMast < 0 || nMast >= 3) {
        return FALSE;
    }
    return SShipMastFlags{ GetMastFlags(nMast) }.IsFlag(2) > 0;
}

// FUNCTION: DK4HD 0x14023ff90
uint8_t SShipMastFlags::BitMask(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}

// FUNCTION: DK4HD 0x14023ffe0
CSurface* CShipBase::MakeStillSurface() const {
    int eShipType = GetShipTypeID();
    if (eShipType < 0x22) {
        CSurface* pSurface = new CSurface();
        pSurface->Create(static_cast<const CSize*>(&s_sizeShipStill));
        pSurface->LoadG1TEx("StlShip.dk4", eShipType, NULL, NULL, 0, 0);
        return pSurface;
    } else {
        CSurface* pSurface = new CSurface();
        pSurface->Create(static_cast<const CSize*>(&s_sizeShipStill));
        CSurface_FillRectColor(pSurface, NULL, 0);
        return pSurface;
    }
}

// FUNCTION: DK4HD 0x1402401c0
int SShipWordVal::Get() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x1402401e0
int SShipByteVal::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140240200
int CShipType::GetID() const {
    return GetShipTypeElement()->GetIndex(this);
}

// FUNCTION: DK4HD 0x1402406d0
uint8_t SShipAreaFlags::BitMask(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}

// FUNCTION: DK4HD 0x140240250
int SShipAreaFlags::IsFlag(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1402402b0
int CShipTypeElement::GetShipTypesByArea(int eArea, int* paOut) const {
    if (eArea == 8) {
        return 0;
    }
    int nCount = 0;
    for (EShipType eShipType = SHIPTYPE_MIN; eShipType < NUM_SHIPTYPE; ++eShipType) {
        if (fn_1400f8840((void*)&m_aShipType[eShipType], eArea)) {
            paOut[nCount] = eShipType;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1402403a0
int CShipTypeElement::GetIndex(const CShipType* pType) const {
    int nIndex = static_cast<int>(pType - m_aShipType);
    return nIndex;
}

// FUNCTION: DK4HD 0x140240400
EShipType& operator++(EShipType& rVal) {
    rVal = static_cast<EShipType>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140240430
void CShipTypeElement::Init(SGameSeed* pSeed) {
    for (int i = 0; i < NUM_SHIPTYPE; ++i) {
        m_aShipType[i].Init(pSeed);
    }
}

// FUNCTION: DK4HD 0x1402404d0
int CShipType::Load(CSaveDataFile* pFile) {
    pFile->ReadByte((uint8_t*)&m_AreaFlags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x140240530
int CShipTypeElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_SHIPTYPE; ++i) {
        m_aShipType[i].Load(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1402405d0
int CShipType::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte((const uint8_t*)&m_AreaFlags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x140240630
int CShipTypeElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_SHIPTYPE; ++i) {
        m_aShipType[i].Save(pFile);
    }
    return 1;
}
