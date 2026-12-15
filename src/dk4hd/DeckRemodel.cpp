#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x144297800
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);
// GLOBAL: DK4HD 0x144297808
static const POINT s_layoutBoxSize = ScalePoint(POINT{ 114, 114 }, TRUE);

#include "DeckRemodel.h"
#include "ViewManager.h"
#include <string.h>

struct SSpriteScreenState;
class CDisplayManager {
public:
    CSize GetPrimarySize();                                 // 0x140092900
    void PopSpriteScreen();                                 // 0x140044bf0
    BOOL PushSpriteScreen(const SSpriteScreenState* pState);// 0x1400454a0
};
extern CDisplayManager g_DisplayManager; // 0x1442967d0

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// Local enums for distinct Inc()/operator++ instantiations
enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

enum EItem {
    ITEM_MIN     = 0,
    NUM_ITEM     = 0xE7,
    INVALID_ITEM = 0xE8,
};

enum EShip {
    SHIP_MIN        = 0,
    SHIP_PLAYER_END = 0x64,
    INVALID_SHIP    = 0xD0,
};


enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
};

enum ETownDevelop;
enum EPost;

enum EPerson {
    INVALID_PERSON = 0xEC,
};

enum ETown {
    INVALID_TOWN = 0x62,
};

enum EShipType {
    INVALID_SHIPTYPE = 0x28,
};

// Prefix operator++ (0x14009fe00..0x14009fef0)
// EDeckAddParts, EShipCabin, EShipMast: this TU's own static copies (0x14009fe30, 0x14009fec0, 0x14009fef0).
// FUNCTION: DK4HD 0x14009fe00
static EAddParts& operator++(EAddParts& rVal) {
    rVal = static_cast<EAddParts>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14009fe30
static EDeckAddParts& operator++(EDeckAddParts& e) {
    e = (EDeckAddParts)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14009fe60
static EGunType& operator++(EGunType& rVal) {
    rVal = static_cast<EGunType>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14009fe90
static ERemodelButton& operator++(ERemodelButton& rVal) {
    rVal = static_cast<ERemodelButton>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14009fec0
static EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14009fef0
static EShipMast& operator++(EShipMast& e) {
    e = (EShipMast)(e + 1);
    return e;
}

// Separate Inc helpers (0x1400a83e0..0x1400a84d0)
// FUNCTION: DK4HD 0x1400a83e0
static EAddParts& IncAddParts(EAddParts& rVal) {
    rVal = static_cast<EAddParts>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400a8410
static EFleetShip& IncFleetShip(EFleetShip& rVal) {
    rVal = static_cast<EFleetShip>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400a8440
static EGunType& IncGunType(EGunType& rVal) {
    rVal = static_cast<EGunType>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400a8470
static EItem& IncItem(EItem& rVal) {
    rVal = static_cast<EItem>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400a84a0
static EShip& IncShip(EShip& rVal) {
    rVal = static_cast<EShip>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400a84d0
static EShipCabin& IncShipCabin(EShipCabin& rVal) {
    rVal = static_cast<EShipCabin>(rVal + 1);
    return rVal;
}

// Packed byte/word conversion helpers (16B each)
// FUNCTION: DK4HD 0x1400a03b0
static int UnpackCabinKindByte(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400a03d0
static uint8_t PackCabinKindByte(const int& rVal) {
    return static_cast<uint8_t>(rVal);
}

// FUNCTION: DK4HD 0x1400a7990
static int UnpackFigureHeadByte(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400a83a0
static int UnpackGunTypeByte(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400a83c0
static uint8_t PackGunTypeByte(const EGunType& rVal) {
    return static_cast<uint8_t>(rVal);
}

// FUNCTION: DK4HD 0x1400a8c50
static int UnpackPersonByte(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400a8c70
static uint8_t PackPersonByte(const int& rVal) {
    return static_cast<uint8_t>(rVal);
}

// FUNCTION: DK4HD 0x1400aa810
static uint16_t PackCrewWord(const int& rVal) {
    return static_cast<uint16_t>(rVal);
}

// FUNCTION: DK4HD 0x1400aa830
static int UnpackCrewWord(const uint16_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400aa850
static uint16_t PackDurabilityWord(const int& rVal) {
    return static_cast<uint16_t>(rVal);
}

// FUNCTION: DK4HD 0x1400aa870
static int UnpackDurabilityWord(const uint16_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400aa890
static int UnpackShipTypeByte(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400aa8b0
static uint8_t PackShipTypeByte(const int& rVal) {
    return static_cast<uint8_t>(rVal);
}

// FUNCTION: DK4HD 0x1400aa920
static uint16_t PackSupplyWord(const int& rVal) {
    return static_cast<uint16_t>(rVal);
}

// FUNCTION: DK4HD 0x1400aa940
static int UnpackSupplyWord(const uint16_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400aa960
static int UnpackTownByte(const uint8_t& rVal) {
    return rVal;
}

// External declarations
struct SGameSeed;
class CSaveDataFile;

extern POINT operator*(const POINT& ptIn, int nScale);  // 0x14002c510
extern POINT operator/(const SIZE& a, int n);           // 0x140033f30
extern POINT ScalePoint(POINT pt, BOOL bScale);         // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);            // 0x14002f050
extern SIZE GetRectSize(const RECT& rc);                // 0x140035c20

extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);           // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern BOOL CheckEventFlag(int nFlag);                  // 0x14009bb80
extern uint32_t MakeShipObjectID(int eKind, int nIdx);  // 0x14023f7d0
extern int GetGunPrice(int eGunType, int nGunRoomCount, BOOL bHalf); // 0x14023eca0
extern BOOL InputShipNameString(CString* pShipName, int nPriority);  // 0x140256070
extern int AdvanceWorld();                              // 0x1402a77b0
extern char* LongToString(int32_t nValue);              // 0x140246370
extern void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...);        // 0x140147620
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);              // 0x140147810
extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...);        // 0x140147a10
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);                // 0x1401487a0
extern void DeleteDeliverItem(EItem* peItem, int* pnCount);                      // 0x140130430
extern EItem SelectItem(const EItem* peItem, int nItemNum, int* pnTag, int nMode, int nPriority, BOOL bFlag); // 0x140137090


extern const int g_anRemodelDiscountMsgTable[10]; // 0x14055f858

#define GetIndicateMarker() GetSelectMarker()

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};
extern CSound g_Sound; // 0x14429f990

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

// FUNCTION: DK4HD 0x1400a82a0
const char* CString::GetBuffer() const {
    return m_pBuf;
}

struct SFixGun {
    char m_szName[0x11]; // +0x00
    uint8_t m_byPower;   // +0x11

    // FUNCTION: DK4HD 0x1400a7fa0
    const char* GetName() const {
        return m_szName;
    }

    // FUNCTION: DK4HD 0x1400a80e0
    int GetPower() const {
        return m_byPower;
    }
};
extern const SFixGun* GetFixGun(int nType);    // 0x140123340
extern CSurface* CreateGunSurface(int nIndex); // 0x140123380

struct SItemOwner {
    SItemOwner(EItemOwnerType eType); // 0x140127080
    SItemOwner(EShip eShip);          // 0x140127110
    virtual ~SItemOwner();            // 0x1401271b0

    int m_eType; // +0x08
    int m_nID;   // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size");

class CItem {
public:
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bFlag); // 0x1401272d0
    EItem GetID() const;            // 0x140127a00
    int GetKind() const;            // 0x140127bc0
    SItemOwner GetOwner() const;    // 0x140127d80
};
extern CItem* GetItem(int nItemID); // 0x14006fe40

class CPerson {
public:
    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect); // 0x1401c82a0
    void AddPhysicalExp(uint32_t dwPhysicalExp, BOOL bShowEffect);       // 0x1401c8470
    int GetTotalLevel() const;                                 // 0x1401c92a0
};

class CForce {
public:
    void AddMoney(int nDelta);     // 0x1401064d0
    uint32_t GetMoney() const;     // 0x14010a5a0

    // FUNCTION: DK4HD 0x1400aa8d0
    void SubMoney(uint32_t ulAmount) {
        AddMoney(-static_cast<int>(ulAmount));
    }
};
extern CForce* GetPlayerForce(); // 0x14008c850

class CTown {
public:
    void* GetGuildPerson(int nArg) const;                 // 0x140260c00
    void ApplyStatePriceRate(uint32_t* pdwValue) const;   // 0x140261ac0
    int GetDevelop(ETownDevelop eDevelop) const;          // 0x140262580

    uint8_t m_pad[0x78];
};
static_assert(sizeof(CTown) == 0x78, "CTown size");

class CTownElement {
public:
    // FUNCTION: DK4HD 0x1400a8370
    CTown* GetTown(int eTown) {
        return &m_aTown[eTown];
    }

    void* m_pVtbl;       // +0x00
    CTown m_aTown[0x61]; // +0x08
};
extern CTownElement* GetTownElement(); // 0x1402a8c30

enum ESceneMapPoint : int;

struct SSceneDesc {
    uint8_t m_pad00[0x10];
    int32_t m_nParam0; // +0x10 town: the map point
    uint8_t m_pad14[0x14];

    // FUNCTION: DK4HD 0x1400a7e90
    ESceneMapPoint GetMapPoint() const {
        return (ESceneMapPoint)m_nParam0;
    }
};

class CDk4Game {
public:
    int GetScenario() const; // 0x14002ff40

    // FUNCTION: DK4HD 0x1400a7e40
    int GetCurrentFacility() const {
        return m_curDesc.GetMapPoint();
    }

    // FUNCTION: DK4HD 0x1400a8b10
    BOOL IsQuit() const {
        return m_nState == 5;
    }

    // FUNCTION: DK4HD 0x1400a8ba0
    BOOL IsRunning() const {
        return !IsQuit();
    }

    void* m_pVftable;          // +0x00
    SSceneDesc m_curDesc;      // +0x08
    uint8_t m_pad30[0x58];     // +0x30..+0x87
    int m_nState;              // +0x88
};
extern CDk4Game g_Dk4Game; // 0x1442988f0

// CShip hierarchy with exact inline ctors, dtors, and virtuals emitted in DeckRemodel.obj
// CObject / CSaveObject: their ctors are Village.cpp 0x14009f380 and Event.cpp 0x14009f4f0
class CObject {
public:
    CObject() noexcept;

    virtual int GetObjectType() const = 0;
    virtual int GetObjectID() const = 0;
    virtual const char* GetName() const = 0;
    virtual int GetNameLength() const = 0;
    virtual BOOL IsValid() const = 0;
};

class CSaveObject : public CObject {
public:
    CSaveObject() noexcept;

    virtual void Init(SGameSeed* pSeed) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};

class CShipBase {
public:
    // FUNCTION: DK4HD 0x14009fa40
    CShipBase() throw() {}

    // FUNCTION: DK4HD 0x14009fda0
    virtual ~CShipBase() {}

    // FUNCTION: DK4HD 0x1400a8b00
    virtual BOOL IsValid() const { return FALSE; }

    // FUNCTION: DK4HD 0x1400a7f90
    virtual const char* GetName() const { return NULL; }

    // FUNCTION: DK4HD 0x1400a8290
    virtual int GetShipTypeID() const { return INVALID_SHIPTYPE; }

    // FUNCTION: DK4HD 0x1400a8100
    virtual int GetPrice() const { return 0; }

    // FUNCTION: DK4HD 0x1400a7ee0
    virtual uint8_t GetMastFlags(int nMast) const { (void)nMast; return 0; }

    // FUNCTION: DK4HD 0x1400a79f0
    virtual uint16_t GetEquipFlags() const { return 0; }

    // FUNCTION: DK4HD 0x1400a7b20
    virtual int GetCabinKind(int nCabin) const { (void)nCabin; return INVALID_CABINKIND; }

    // FUNCTION: DK4HD 0x1400a7e30
    virtual int GetGunType() const { return INVALID_GUNTYPE; }

    virtual int GetFigureHead() const;  // 0x14023e850 (ShipType.cpp)

    // FUNCTION: DK4HD 0x1400a7bf0
    virtual int GetDurability() const { return 0; }

    // FUNCTION: DK4HD 0x1400a7b90
    virtual int GetCrew() const { return 0; }

    int GetCabinCount(int eCabinKind) const;  // 0x14023e530
    int GetGrade() const;                     // 0x14023e980
    int GetMaxCrew() const;                   // 0x14023f260
    int GetMaxDurability() const;             // 0x14023f2e0
    int IsLateenMast(int nMast) const;        // 0x14023f570
    BOOL HasEquip(int eEquip) const;          // 0x14023fd30
    BOOL HasMast(int nMast) const;            // 0x14023fdb0
    BOOL HasSquareTop(int nMast) const;       // 0x14023fe50
    BOOL HasLateenTop(int nMast) const;       // 0x14023fef0
};

class CShipObject : public CShipBase {
public:
    // FUNCTION: DK4HD 0x14009fa70
    CShipObject() throw() {}

    virtual int GetShipTypeID() const;             // 0x14023f990
    virtual int GetPrice() const;                  // 0x14023f480
    virtual uint8_t GetMastFlags(int nMast) const; // 0x14023efe0
    virtual uint16_t GetEquipFlags() const;        // 0x14023e300
    virtual int GetCabinKind(int nCabin) const;    // 0x14023e4b0
    virtual int GetGunType() const;                // 0x14023ed30
    virtual int GetFigureHead() const;             // 0x14023e860

    // FUNCTION: DK4HD 0x1400a8230
    virtual int GetV12() const { return 3; }

    // FUNCTION: DK4HD 0x1400a8210
    virtual int GetV13() const { return -1; }

    virtual void SetDurability(int nDur) = 0;
    virtual void ClearShip() = 0;
    virtual void SetCrew(int nCrew) = 0;
    virtual int GetShipID() const = 0;

    void AddCrew(int nDelta); // 0x14023de30
};

struct SShipLoad {
    uint8_t m_abyUnk00[8];
};

class CShip : public CShipObject, public CSaveObject {
public:
    // FUNCTION: DK4HD 0x14009f9c0
    CShip() throw() {}

    // FUNCTION: DK4HD 0x1400a8a90
    virtual BOOL IsValid() const {
        return m_byShipType != INVALID_SHIPTYPE;
    }

    // FUNCTION: DK4HD 0x1400a7f60
    virtual const char* GetName() const {
        return m_szName;
    }

    // FUNCTION: DK4HD 0x1400a8240
    virtual int GetShipTypeID() const {
        return UnpackShipTypeByte(m_byShipType);
    }

    virtual int GetPrice() const; // 0x1402301b0

    // FUNCTION: DK4HD 0x1400a7eb0
    virtual uint8_t GetMastFlags(int nMast) const {
        return m_abyMastFlags[nMast];
    }

    // FUNCTION: DK4HD 0x1400a79d0
    virtual uint16_t GetEquipFlags() const {
        return static_cast<uint16_t>(m_wEquipFlags & ~0x8000);
    }

    // FUNCTION: DK4HD 0x1400a7ad0
    virtual int GetCabinKind(int nCabin) const {
        return UnpackCabinKindByte(m_abyCabinKind[nCabin]);
    }

    // FUNCTION: DK4HD 0x1400a7de0
    virtual int GetGunType() const {
        return UnpackGunTypeByte(m_byGunType);
    }

    // FUNCTION: DK4HD 0x1400a7c20
    virtual int GetFigureHead() const {
        return UnpackFigureHeadByte(m_byFigureHead);
    }

    // FUNCTION: DK4HD 0x1400a7ba0
    virtual int GetDurability() const {
        return UnpackDurabilityWord(m_wDurability);
    }

    // FUNCTION: DK4HD 0x1400a7b40
    virtual int GetCrew() const {
        return UnpackCrewWord(m_wCrew);
    }

    // FUNCTION: DK4HD 0x1400a8220
    virtual int GetV12() const { return 0; }

    // FUNCTION: DK4HD 0x1400a81c0
    virtual int GetV13() const {
        return static_cast<int>(MakeShipObjectID(0, GetID()));
    }

    // FUNCTION: DK4HD 0x1400a8f80
    virtual void SetDurability(int nDur) {
        m_wDurability = PackDurabilityWord(nDur);
    }

    // FUNCTION: DK4HD 0x1400a5b40
    virtual void ClearShip() {
        Destroy();
    }

    // FUNCTION: DK4HD 0x1400a8f30
    virtual void SetCrew(int nCrew) {
        m_wCrew = PackCrewWord(nCrew);
    }

    // FUNCTION: DK4HD 0x1400a8180
    virtual int GetShipID() const {
        return GetID();
    }

    // CSaveObject virtuals
    // FUNCTION: DK4HD 0x1400a8010
    virtual int GetObjectType() const { return 9; }

    // FUNCTION: DK4HD 0x1400a7fc0
    virtual int GetObjectID() const {
        return GetID();
    }

    // FUNCTION: DK4HD 0x1400a7fb0
    virtual int GetNameLength() const { return 0x12; }

    virtual void Init(SGameSeed* pSeed);              // 0x1402adf40
    virtual int Save(CSaveDataFile* pFile) const;     // 0x140231370
    virtual int Load(CSaveDataFile* pFile);           // 0x140230b30

    // Inline non-virtual helpers in DeckRemodel
    // FUNCTION: DK4HD 0x1400a7a80
    int GetTownID() const {
        return UnpackTownByte(m_byTown);
    }

    // FUNCTION: DK4HD 0x1400a82c0
    int GetSupply(int nType) const {
        return UnpackSupplyWord(m_awSupply[nType]);
    }

    // FUNCTION: DK4HD 0x1400a8fd0
    void SetGunType(EGunType eGunType) {
        m_byGunType = PackGunTypeByte(eGunType);
    }

    // FUNCTION: DK4HD 0x1400aa640
    void SetShipType(int eShipType) {
        m_byShipType = PackShipTypeByte(eShipType);
    }

    // FUNCTION: DK4HD 0x1400aa7b0
    void SetSupply(int nType, int nVal) {
        m_awSupply[nType] = PackSupplyWord(nVal);
    }

    // External methods (Ship.cpp)
    int GetFigureHeadItem() const;                   // 0x14022ff70
    int GetID() const;                               // 0x140230040
    int GetLoadCount() const;                        // 0x140230090
    void Destroy();                                  // 0x140230670
    int CompactLoads();                              // 0x1402309b0
    int RemoveFigureHead();                          // 0x140231250
    void SetEquip(int eEquip, BOOL bSet);            // 0x1402317e0
    void SetCabinKind(int nCabin, int eCabinKind);   // 0x1402318e0
    void SetName(const char* pszName);               // 0x140231b30
    void SetMastLateen(int nMast, int nType);        // 0x140231be0
    void SetSquareTop(int nMast, BOOL bSet);         // 0x140231c60
    void SetLateenTop(int nMast, BOOL bSet);         // 0x140231cd0

    char             m_szName[0x13];       // +0x10..+0x22
    uint8_t          m_abyMastFlags[3];    // +0x23..+0x25
    uint8_t          m_abyCabinKind[0x1F]; // +0x26..+0x44
    uint8_t          m_pad45;              // +0x45
    uint16_t         m_awSupply[2];        // +0x46..+0x49
    uint16_t         m_wDurability;        // +0x4A..+0x4B
    uint16_t         m_wCrew;              // +0x4C..+0x4D
    uint16_t         m_wEquipFlags;        // +0x4E..+0x4F
    uint8_t          m_byCaptain;          // +0x50
    uint8_t          m_byShipType;         // +0x51
    uint8_t          m_byGunType;          // +0x52
    uint8_t          m_byFigureHead;       // +0x53
    uint8_t          m_byTown;             // +0x54
    uint8_t          m_pad55[3];           // +0x55..+0x57
    SShipLoad        m_asLoad[5];          // +0x58..+0x7F
};
static_assert(sizeof(CShip) == 0x80, "CShip size");

class CShipElement {
public:
    // FUNCTION: DK4HD 0x1400a8150
    CShip* GetShip(int eShip) {
        return &m_aShip[eShip];
    }

    void* m_pVtbl;      // +0x00
    CShip m_aShip[0xCF]; // +0x08
};
extern CShipElement* GetShipElement(); // 0x1402a8a80

class CFleetShip {
public:
    CShip* GetShip() const; // 0x1400f4830 (Fleet.cpp)

    uint8_t m_pad00[0x10];
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size");

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    void SetSupplies(int nFood, int nWater, int bAddCurrent); // 0x1400fed90 (Fleet.cpp)
    CShip* GetFlagShip(); // 0x14009bc20

    // FUNCTION: DK4HD 0x1400a7f00
    CShip* GetShip(EFleetShip eSlot) {
        return static_cast<CShip*>(m_aShip[eSlot].GetShip());
    }

    uint8_t m_pad00[0x18];
    CFleetShip m_aShip[5]; // +0x18
};

class CPlayerFleetData {
public:
    EPerson GetCabinPerson(EShipCabin eCabin);                 // 0x1401dd7a0
    EShipCabin FindEmptyCabin(ECabinKind eKind);                   // 0x1401dd7f0
    CPerson* GetPostPersonPtr(EPost ePost);                    // 0x1401de860
    void ResetCabins();                                        // 0x1401dfc60
    void ClearCabin(EShipCabin eCabin);                        // 0x1401dfd20
    void SetCabinPerson(EShipCabin nSlot, EPerson ePerson);    // 0x1401e0280
};

class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 (CombatCrew.cpp)
};
extern CFleetElement* GetFleetElement(); // 0x1402a7c30

// FUNCTION: DK4HD 0x1400a7a00
inline CDeckAddPartsButton* CDeckShipView::GetAddPartsButton(EDeckAddParts eDeckAddParts) {
    return m_apAddPartsButton[eDeckAddParts];
}

// FUNCTION: DK4HD 0x1400a7c00
inline CFigureHeadButton* CDeckShipView::GetFigureHeadButton() {
    return m_pFigureHeadButton;
}

// Helpers in DeckRemodel.cpp
// FUNCTION: DK4HD 0x1400a8020
static CFleet* GetMainFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1400a8060
static CPlayerFleetData* GetMainPlayerFleet() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400a80a0
static CShip* GetMainFlagShip() {
    return GetFleetElement()->GetPlayerFleetRaw()->GetFlagShip();
}

// FUNCTION: DK4HD 0x1400a8110
CShip* GetShipByID(int eShip) {
    return GetShipElement()->GetShip(eShip);
}

// FUNCTION: DK4HD 0x1400a8330
CTown* GetTownByID(int eTown) {
    return GetTownElement()->GetTown(eTown);
}

// FUNCTION: DK4HD 0x1400a7a30
static CTown* GetCurrentTown() {
    int eTown = GetMainFleet()->GetTownID();
    if (eTown != INVALID_TOWN) {
        return GetTownByID(eTown);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1400a0300
static void AddOverflowCrewToShip(CShip* pShip, int* pnAddCrew) {
    int nSpace = pShip->GetMaxCrew() - pShip->GetCrew();
    if (nSpace > 0) {
        pShip->AddCrew(*pnAddCrew);
        *pnAddCrew -= nSpace;
    }
}

// FUNCTION: DK4HD 0x1400a7c70
static int GetFigureHeadItemList(EItem* paeItem) {
    int nTotal = 0;
    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; IncItem(eItem)) {
        CItem* pItem = GetItem(eItem);
        if (pItem->GetKind() == 5) {
            SItemOwner sItemOwner = pItem->GetOwner();
            if (sItemOwner.m_eType == 0) {
                paeItem[nTotal] = pItem->GetID();
                ++nTotal;
            } else if (sItemOwner.m_eType == 3 && eItem != 0x79) {
                paeItem[nTotal] = pItem->GetID();
                ++nTotal;
            }
        }
    }
    DeleteDeliverItem(paeItem, &nTotal);
    return nTotal;
}

// ============================================================================
// CRemodelTextSurfaceSprite
// ============================================================================

// FUNCTION: DK4HD 0x14009f3b0
CRemodelTextSurfaceSprite::CRemodelTextSurfaceSprite()
    : m_pTextSprite(NULL)
{
}

// FUNCTION: DK4HD 0x14009fb50
CRemodelTextSurfaceSprite::~CRemodelTextSurfaceSprite() {
}

// FUNCTION: DK4HD 0x1400a1f40
void CRemodelTextSurfaceSprite::ClearText() {
    CSurface_FillRectColor(m_pTextSprite, NULL, 0x00FF00FF);
}

// FUNCTION: DK4HD 0x1400a5860
void CRemodelTextSurfaceSprite::Release() {
    if (m_pTextSprite) {
        m_pTextSprite->Release();
        m_pTextSprite->Detach();
        delete m_pTextSprite;
        m_pTextSprite = NULL;
    }
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x1400a8500
void CRemodelTextSurfaceSprite::Init(const RECT& rc, int nPriority) {
    Attach(rc, nPriority, NULL);
    CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);

    m_pTextSprite = new CSurfaceSprite();
    m_pTextSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
    CSurface_FillRectColor(m_pTextSprite, NULL, 0x00FF00FF);
    m_pTextSprite->Attach(rc, nPriority, NULL);
    CSurfaceBase_SetColorKeyPoint(m_pTextSprite, &POS_ZERO, -1);
}

// ============================================================================
// CSelectGunTypeView
// ============================================================================

// FUNCTION: DK4HD 0x14009f550
CSelectGunTypeView::CSelectGunTypeView()
    : m_aPos{
        { 0x2E5, 0x132 },
        { 0x2E5, 0x0CF },
        { 0x2AA, 0x08F },
        { 0x406, 0x32E },
        { 0x0B3, 0x038 },
        { 0x129, 0x038 },
        { 0x049, 0x011 },
        { 0x0B3, 0x00F },
    }
    , m_aSize{
        { 0x1B5, 0x065 },
        { 0x1B5, 0x065 },
        { 0x22C, 0x308 },
        { 0x08E, 0x02F },
        { 0x060, 0x019 },
        { 0x04A, 0x019 },
        { 0x040, 0x040 },
        { 0x094, 0x01E },
    }
    , m_pSprite(NULL)
{
}

// FUNCTION: DK4HD 0x14009fc10
CSelectGunTypeView::~CSelectGunTypeView() {
}

// FUNCTION: DK4HD 0x1400a34a0
BOOL CSelectGunTypeView::Create(CShip* pShip, int nPriority) {
    int eTown = GetMainFleet()->GetTownID();
    CTown* pTown = GetTownByID(eTown);
    int nArmament = pTown->GetDevelop(static_cast<ETownDevelop>(1));
    int anNecessaryDevelopment[6] = { 1, 1, 2000, 3500, 5000, 7000 };
    int nGunCount = 0;
    EGunType eGunType;
    for (eGunType = GUNTYPE_MIN; eGunType < NUM_GUNTYPE; IncGunType(eGunType)) {
        if (nArmament >= anNecessaryDevelopment[eGunType]) {
            ++nGunCount;
        }
    }

    POINT posBox = ScalePoint(m_aPos[1] - m_aPos[2], TRUE);
    POINT sizeBox = ScalePoint(m_aSize[1], TRUE);
    POINT distBox = ScalePoint(m_aPos[0] - m_aPos[1], TRUE);

    POINT pos;
    POINT size = ScalePoint(m_aSize[2], TRUE);
    size.y -= distBox.y * (6 - nGunCount);
    pos = (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(*reinterpret_cast<const POINT*>(&static_cast<const CSize&>(g_DisplayManager.GetPrimarySize())) - size))) / 2;
    RECT rcBase = MakeRectSize(pos, size);

    BOOL bRet = CSurfaceSpriteView::Create(nPriority, rcBase, 0, NULL);
    if (bRet) {
        DrawInfoBoxFrame(this);
        m_pSprite = new CSurfaceSprite();
        CSurfaceTextArea cWriter(this);

        for (eGunType = GUNTYPE_MIN; eGunType < nGunCount; ++eGunType) {
            POINT posGun = posBox + distBox * eGunType;
            RECT rcGun = MakeRectSize(posGun, sizeBox);
            LoadG1TEx("InfoBox2.dk4", 0x42, &rcGun, NULL, 0, 0);

            CPushButton* pBtn = new CPushButton();
            pBtn->Create(rcGun, static_cast<intptr_t>(eGunType + 3), this);
            pBtn->Open();

            pos = posGun + ScalePoint(m_aPos[6], TRUE);
            size = ScalePoint(m_aSize[6], TRUE);
            RECT rcIcon = MakeRectSize(pos, size);
            CSurface* pGunSurf = CreateGunSurface(eGunType);
            CopyFrom(pGunSurf, &rcIcon, NULL);
            if (pGunSurf) {
                pGunSurf->Release();
                delete pGunSurf;
                pGunSurf = NULL;
            }

            const SFixGun* pGun = GetFixGun(eGunType);
            pos = posGun + ScalePoint(m_aPos[7], TRUE);
            cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 15, 30 }, TRUE))));
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetPos(pos);
            cWriter.DrawText(pGun->GetName(), FALSE, NULL);

            pos = posGun + ScalePoint(m_aPos[4], TRUE);
            cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.SetPos(pos);
            cWriter.Printf("\x88\xd0\x97\xcd%s", LongToString(pGun->GetPower()));

            pos = posGun + ScalePoint(m_aPos[5], TRUE);
            cWriter.SetPos(pos);
            switch (eGunType) {
            case 1:
            case 5:
                cWriter.DrawText("\x92\xb7\x8e\xcb\x92\xf6", FALSE, NULL);
                break;
            }

            if (pShip->GetGunType() == eGunType) {
                RECT rc = pBtn->GetScreenRect();
                GetIndicateMarker()->ShowType(rc, 3, NULL, 0x259);
            }
        }

        pos = ScalePoint((m_aPos[2] + m_aSize[2]) - m_aPos[3], TRUE);
        pos = *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(GetRectSize(rcBase))) - pos;
        size = ScalePoint(m_aSize[3], TRUE);
        CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
        pCloseBtn->Create(nPriority, MakeRectSize(pos, size), 2, this,
                          "InfoBox.dk4", 0x11, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, 0);
        pCloseBtn->Open();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400a59d0
void CSelectGunTypeView::Release() {
    GetIndicateMarker()->Release();
    if (m_pSprite) {
        m_pSprite->Release();
        m_pSprite->Detach();
        delete m_pSprite;
        m_pSprite = NULL;
    }
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1400a8d70
EGunType CSelectGunTypeView::Select(CShip* pShip, int nPriority) {
    EGunType eRet = INVALID_GUNTYPE;
    if (Create(pShip, nPriority)) {
        Open();
        Modal(-1);
        Close();
        if (GetModalResult() >= 3 && GetModalResult() < 9) {
            eRet = static_cast<EGunType>(GetModalResult() - 3);
        }
    }
    Release();
    return eRet;
}

// ============================================================================
// CDeckRemodelView
// ============================================================================

// FUNCTION: DK4HD 0x14009eac0
CDeckRemodelView::CDeckRemodelView()
    : m_aPos{
        { 0x57D, 0x332 },
        { 0x591, 0x33D },
        { 0x14D, 0x387 },
        { 0x163, 0x392 },
        { 0x1DE, 0x392 },
        { 0x14D, 0x3BE },
        { 0x167, 0x3C9 },
        { 0x2E2, 0x3BE },
        { 0x2FC, 0x3C9 },
        { 0x2A7, 0x387 },
        { 0x33E, 0x392 },
        { 0x2BC, 0x392 },
        { 0x4B5, 0x3B0 },
        { 0x575, 0x3B0 },
        { 0x4B5, 0x36A },
        { 0x575, 0x36A },
    }
    , m_aSize{
        { 0x0B4, 0x030 },
        { 0x08C, 0x01A },
        { 0x14E, 0x030 },
        { 0x06C, 0x01A },
        { 0x0A2, 0x01A },
        { 0x18A, 0x036 },
        { 0x156, 0x020 },
        { 0x18E, 0x036 },
        { 0x156, 0x020 },
        { 0x14E, 0x030 },
        { 0x0A2, 0x01A },
        { 0x06C, 0x01A },
        { 0x0C2, 0x042 },
        { 0x0C2, 0x042 },
        { 0x0C2, 0x042 },
        { 0x0C2, 0x042 },
    }
    , m_pDeckShipView(NULL)
    , m_pMoneySprite(NULL)
    , m_pPriceSprite(NULL)
    , m_pDaySprite(NULL)
    , m_pNameSprite(NULL)
    , m_pGunSprite(NULL)
    , m_strShipName(0, NULL)
    , m_pOrigShip(NULL)
    , m_pWorkShip(NULL)
    , m_eFigureHeadItem(INVALID_ITEM)
    , m_nCost(0)
    , m_byDays(0)
{
    for (ERemodelButton eButton = REMODELBTN_NAME; eButton < NUM_REMODELBTN; ++eButton) {
        m_apButton[eButton] = NULL;
    }
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        m_apCabinBox[eShipCabin] = NULL;
    }
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        m_apTopSailBox[eShipMast] = NULL;
        m_apStaySailBox[eShipMast] = NULL;
    }
    for (EDeckAddParts eDeckAddParts = DECKADDPARTS_FIRST; eDeckAddParts < DECKADDPARTS_COUNT; ++eDeckAddParts) {
        m_apAddPartsBox[eDeckAddParts] = NULL;
    }
    m_pFigureHeadBox = NULL;
}

// FUNCTION: DK4HD 0x14009fad0
CDeckRemodelView::~CDeckRemodelView() {
}

// FUNCTION: DK4HD 0x1400a03f0
void CDeckRemodelView::ChangeAddPartsBack() {
    CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(static_cast<EDeckAddParts>(1));
    EAddParts eOld = pBtn->GetAddParts();
    if (eOld != ADDPARTS_NONE) {
        m_pWorkShip->SetEquip(eOld, FALSE);
    }

    EAddParts eNew = ADDPARTS_NONE;
    switch (eOld) {
    case 1:
        eNew = static_cast<EAddParts>(7);
        break;
    case 7:
        break;
    default:
        if (m_pWorkShip->GetGrade() == 2) {
            eNew = static_cast<EAddParts>(1);
        } else {
            eNew = static_cast<EAddParts>(7);
        }
        break;
    }

    pBtn->SetAddParts(eNew);
    if (eNew != ADDPARTS_NONE) {
        m_pWorkShip->SetEquip(eNew, TRUE);
    }
}

// FUNCTION: DK4HD 0x1400a0520
void CDeckRemodelView::RestoreFlagshipCabins() {
    CPlayerFleetData* pFleet = GetMainPlayerFleet();
    pFleet->ResetCabins();
    pFleet->ClearCabin(static_cast<EShipCabin>(0x0E));
    for (int i = 0; i < NUM_SHIPCABIN; ++i) {
        int ePerson = UnpackPersonByte(m_aCabinBackup[i].m_byPerson);
        if (ePerson != INVALID_PERSON) {
            int nSlot = pFleet->FindEmptyCabin(static_cast<ECabinKind>(UnpackCabinKindByte(m_aCabinBackup[i].m_byCabinKind)));
            if (nSlot != CABINSURFACE_NONE) {
                pFleet->SetCabinPerson(static_cast<EShipCabin>(nSlot), static_cast<EPerson>(ePerson));
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400a0630
void CDeckRemodelView::ApplyArmorDurability() {
    int anAddArmorSizeTable[3] = { 6, 8, 10 };
    int nDelta = 0;
    for (EAddParts eAddParts = static_cast<EAddParts>(2); eAddParts <= 3; IncAddParts(eAddParts)) {
        if (m_pWorkShip->HasEquip(eAddParts)) {
            if (!m_pOrigShip->HasEquip(eAddParts)) {
                nDelta += anAddArmorSizeTable[m_pWorkShip->GetGrade()];
            }
        } else if (m_pOrigShip->HasEquip(eAddParts)) {
            nDelta -= anAddArmorSizeTable[m_pWorkShip->GetGrade()];
        }
    }
    int nNewDur = Clamp<int>(1, m_pWorkShip->GetDurability() + nDelta, m_pWorkShip->GetMaxDurability());
    m_pWorkShip->SetDurability(nNewDur);
}

// FUNCTION: DK4HD 0x1400a0880
void CDeckRemodelView::ChangeFigureHead() {
    EItem aeItem[NUM_ITEM];
    int nCount = GetFigureHeadItemList(aeItem);
    if (nCount > 0) {
        int eItemTag = 3;
        m_eFigureHeadItem = SelectItem(aeItem, nCount, &eItemTag, 0, 0x191, TRUE);
        CFigureHeadButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetFigureHeadButton();
        pBtn->SetFigureHead(m_eFigureHeadItem);
    }
}

// FUNCTION: DK4HD 0x1400a09c0
void CDeckRemodelView::ChangeAddPartsFront() {
    CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(static_cast<EDeckAddParts>(0));
    EAddParts eOld = pBtn->GetAddParts();
    if (eOld != ADDPARTS_NONE) {
        m_pWorkShip->SetEquip(eOld, FALSE);
    }

    EAddParts eNew = ADDPARTS_NONE;
    switch (eOld) {
    case 0:
        eNew = static_cast<EAddParts>(6);
        break;
    case 6:
        eNew = static_cast<EAddParts>(8);
        break;
    case 8:
        break;
    default:
        if (m_pWorkShip->GetGrade() != 0) {
            eNew = static_cast<EAddParts>(0);
        } else {
            eNew = static_cast<EAddParts>(6);
        }
        break;
    }

    pBtn->SetAddParts(eNew);
    if (eNew != ADDPARTS_NONE) {
        m_pWorkShip->SetEquip(eNew, TRUE);
    }
}

// FUNCTION: DK4HD 0x1400a0b00
void CDeckRemodelView::ChangeHoldCabin(EShipCabin eShipCabin, ECabinKind eCabinKind) {
    ECabinKind aeHoldCabin[8] = {
        static_cast<ECabinKind>(7),
        static_cast<ECabinKind>(8),
        static_cast<ECabinKind>(9),
        static_cast<ECabinKind>(10),
        static_cast<ECabinKind>(7),
        static_cast<ECabinKind>(8),
        static_cast<ECabinKind>(9),
        static_cast<ECabinKind>(10),
    };
    ECabinKind eNew = eCabinKind;
    int nStart = eCabinKind - 7;

    if (eShipCabin != 0x18 && eShipCabin != 0x1E) {
        if (CanRemoveCabin(eCabinKind)) {
            for (int i = 1; i < 4; ++i) {
                if (CanInstallCabin(eShipCabin, aeHoldCabin[nStart + i])) {
                    eNew = aeHoldCabin[nStart + i];
                    break;
                }
            }
        }
    } else {
        if (CanRemoveCabin(eCabinKind)) {
            if (nStart >= 4) {
                nStart = -1;
            }
            for (; nStart < 4; ++nStart) {
                if (nStart == 3) {
                    if (eShipCabin == 0x18) {
                        eNew = static_cast<ECabinKind>(0x15);
                    } else {
                        eNew = static_cast<ECabinKind>(0x16);
                    }
                    break;
                } else {
                    if (CanInstallCabin(eShipCabin, aeHoldCabin[nStart + 1])) {
                        eNew = aeHoldCabin[nStart + 1];
                        break;
                    }
                }
            }
            switch (eShipCabin) {
            case 0x18:
                m_pWorkShip->SetEquip(4, eNew != 0x15);
                break;
            case 0x1E:
                m_pWorkShip->SetEquip(5, eNew != 0x16);
                break;
            }
        }
    }

    CDeckCabinButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetCabinButton(eShipCabin);
    pBtn->SetCabinKind(eNew);
    pBtn->OnMouseOver(TRUE);
    m_pWorkShip->SetCabinKind(eShipCabin, eNew);
    UpdateSingleCargoVisibility(m_pWorkShip->GetCabinCount(9) == 1);
}

// FUNCTION: DK4HD 0x1400a0f20
void CDeckRemodelView::ChangeArmor1() {
    CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(static_cast<EDeckAddParts>(2));
    if (m_pWorkShip->HasEquip(2)) {
        if (!m_pWorkShip->HasEquip(3)) {
            m_pWorkShip->SetEquip(2, FALSE);
            pBtn->SetAddParts(ADDPARTS_NONE);
            SetArmor2BoxVisible(FALSE);
        }
    } else {
        m_pWorkShip->SetEquip(2, TRUE);
        pBtn->SetAddParts(static_cast<EAddParts>(2));
        if (CheckEventFlag(0x1E)) {
            SetArmor2BoxVisible(TRUE);
        }
    }
}

// FUNCTION: DK4HD 0x1400a1050
void CDeckRemodelView::ChangeMastSail(EShipMast eShipMast) {
    int nOld = m_pWorkShip->IsLateenMast(eShipMast);
    int nNew = (nOld == 0) ? 1 : 0;
    if (nNew == 0) {
        for (EShipMast _eShipMast = static_cast<EShipMast>(eShipMast + 1); _eShipMast < NUM_SHIPMAST; ++_eShipMast) {
            if (m_pWorkShip->HasMast(_eShipMast) && m_pWorkShip->IsLateenMast(_eShipMast) == 1) {
                return;
            }
        }
        m_pWorkShip->SetSquareTop(eShipMast, FALSE);
        m_pDeckShipView->SetStaySailVisible(eShipMast, FALSE);
    } else {
        for (EShipMast _eShipMast = SHIPMAST_MIN; _eShipMast < eShipMast; ++_eShipMast) {
            if (m_pWorkShip->HasMast(_eShipMast) && m_pWorkShip->IsLateenMast(_eShipMast) == 0) {
                return;
            }
        }
    }

    m_pWorkShip->SetMastLateen(eShipMast, nNew);
    m_pDeckShipView->DrawMastSail(eShipMast, nNew);
    SetStaySailBoxVisible(eShipMast, nNew == 1);
    UpdateMastBoxes();
    if (nNew != nOld) {
        if (!(m_pWorkShip->GetShipTypeID() == 2 && m_pWorkShip->IsLateenMast(0) == 1)) {
            UpdateShipTypeForMast(eShipMast);
        }
    }
}

// FUNCTION: DK4HD 0x1400a1350
void CDeckRemodelView::ChangeArmor2() {
    CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(static_cast<EDeckAddParts>(3));
    if (m_pWorkShip->HasEquip(3)) {
        m_pWorkShip->SetEquip(3, FALSE);
        pBtn->SetAddParts(ADDPARTS_NONE);
        m_apAddPartsBox[2]->SetVisible(TRUE);
    } else if (m_pWorkShip->HasEquip(2)) {
        m_pWorkShip->SetEquip(3, TRUE);
        pBtn->SetAddParts(static_cast<EAddParts>(3));
        m_apAddPartsBox[2]->SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x1400a1500
void CDeckRemodelView::ChangeCabin(EShipCabin eShipCabin) {
    ECabinKind eCabinKind = static_cast<ECabinKind>(m_pWorkShip->GetCabinKind(eShipCabin));
    if ((eCabinKind >= 7 && eCabinKind < 0x0B) || (eCabinKind >= 0x15 && eCabinKind < 0x17)) {
        ChangeHoldCabin(eShipCabin, eCabinKind);
    } else if (eCabinKind >= 0x0C && eCabinKind < 0x15) {
        ChangeTalentCabin(eShipCabin, eCabinKind);
    }
}

// FUNCTION: DK4HD 0x1400a15d0
void CDeckRemodelView::UpdateShipTypeForMast(EShipMast eShipMast) {
    int aeShipType[6][2] = {
        { 0x12, 0x13 },
        { 0x11, 0x12 },
        { 0x10, 0x11 },
        { 0x0B, 0x0C },
        { 0x0A, 0x0B },
        { 0x01, 0x02 },
    };
    int nCur = m_pWorkShip->IsLateenMast(eShipMast);
    int nOther = (nCur == 0) ? 1 : 0;
    for (int i = 0; i < 6; ++i) {
        if (aeShipType[i][nOther] == m_pWorkShip->GetShipTypeID()) {
            m_pWorkShip->SetShipType(aeShipType[i][nCur]);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400a17f0
void CDeckRemodelView::ChangeStaySail(EShipMast eShipMast) {
    int nType = m_pWorkShip->IsLateenMast(eShipMast);
    if (nType == 1) {
        BOOL bNew = !m_pWorkShip->HasSquareTop(eShipMast);
        m_pWorkShip->SetSquareTop(eShipMast, bNew);
        m_pDeckShipView->SetStaySailVisible(eShipMast, bNew);
        CDeckAddSailButton* pBtn = m_pDeckShipView->GetAddSailButton(eShipMast, FALSE);
        pBtn->OnMouseOver(TRUE);
    }
}

// FUNCTION: DK4HD 0x1400a1950
void CDeckRemodelView::ChangeTalentCabin(EShipCabin eShipCabin, ECabinKind eCabinKind) {
    ECabinKind aeTalentCabin[18] = {
        static_cast<ECabinKind>(0x0C),
        static_cast<ECabinKind>(0x0D),
        static_cast<ECabinKind>(0x0E),
        static_cast<ECabinKind>(0x0F),
        static_cast<ECabinKind>(0x10),
        static_cast<ECabinKind>(0x11),
        static_cast<ECabinKind>(0x12),
        static_cast<ECabinKind>(0x13),
        static_cast<ECabinKind>(0x14),
        static_cast<ECabinKind>(0x0C),
        static_cast<ECabinKind>(0x0D),
        static_cast<ECabinKind>(0x0E),
        static_cast<ECabinKind>(0x0F),
        static_cast<ECabinKind>(0x10),
        static_cast<ECabinKind>(0x11),
        static_cast<ECabinKind>(0x12),
        static_cast<ECabinKind>(0x13),
        static_cast<ECabinKind>(0x14),
    };
    ECabinKind eNew = eCabinKind;
    int nStart = eCabinKind - 0x0C;
    for (int i = 1; i < 9; ++i) {
        if (aeTalentCabin[nStart + i] == 0x0C) {
            eNew = static_cast<ECabinKind>(0x0C);
            break;
        } else if (m_pWorkShip->GetCabinCount(aeTalentCabin[nStart + i]) < 1) {
            if (g_Dk4Game.GetScenario() == 5 && aeTalentCabin[nStart + i] == 0x12) {
                continue;
            }
            eNew = aeTalentCabin[nStart + i];
            break;
        }
    }

    CDeckCabinButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetCabinButton(eShipCabin);
    pBtn->SetCabinKind(eNew);
    pBtn->OnMouseOver(TRUE);
    m_pWorkShip->SetCabinKind(eShipCabin, eNew);
}

// FUNCTION: DK4HD 0x1400a1c90
void CDeckRemodelView::ChangeTopSail(EShipMast eShipMast) {
    BOOL bNew = !m_pWorkShip->HasLateenTop(eShipMast);
    m_pWorkShip->SetLateenTop(eShipMast, bNew);
    m_pDeckShipView->SetTopSailVisible(eShipMast, bNew);
    CDeckAddSailButton* pBtn = m_pDeckShipView->GetAddSailButton(eShipMast, TRUE);
    pBtn->OnMouseOver(TRUE);
}

// FUNCTION: DK4HD 0x1400a1dc0
BOOL CDeckRemodelView::PayCost(CPerson* pPerson) {
    if (m_nCost > 0) {
        if (GetPlayerForce()->GetMoney() < static_cast<uint32_t>(m_nCost)) {
            ShowPersonMessageId(pPerson, 0x5C0, LongToString(m_nCost));
            return FALSE;
        }
        if (ShowYesNoPersonId(pPerson, 0x5C1, LongToString(m_nCost))) {
            GetPlayerForce()->SubMoney(static_cast<uint32_t>(m_nCost));
        } else {
            return FALSE;
        }
    } else if (m_nCost < 0) {
        ShowPersonMessage(pPerson, "\x8b\xe0\x89\xdd%s\x96\x87\x81" "A\x95\xd4\x8b\xe0\x82\xb7\x82\xe9\x82\xba",
                          LongToString(Abs(m_nCost)));
        GetPlayerForce()->AddMoney(Abs(m_nCost));
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400a1f90
BOOL CDeckRemodelView::Create(int eShip, int nPriority) {
    m_pOrigShip = GetShipByID(eShip);
    InitWorkShip();
    m_eFigureHeadItem = m_pOrigShip->GetFigureHeadItem();
    m_strShipName.Create(0x13);
    m_strShipName.Set(m_pOrigShip->GetName());

    CView::Create(0, NULL);

    m_pDeckShipView = new CDeckShipView();
    m_pDeckShipView->Create(m_pOrigShip, DECKSHIPMODE_REMODEL, nPriority, this);
    CreateBoxSprites(nPriority + 1);
    UpdateSingleCargoVisibility(m_pWorkShip->GetCabinCount(9) == 1);

    RECT rcDest;

    m_pMoneySprite = new CRemodelTextSurfaceSprite();
    m_pMoneySprite->LoadFromFile("DeckScrn.dk4", 0x27, 0, 0);
    rcDest = ScaleRect(MakeRectSize(m_aPos[2], m_aSize[2]), TRUE);
    m_pMoneySprite->Init(rcDest, nPriority + 5);
    DrawMoney();

    m_pPriceSprite = new CRemodelTextSurfaceSprite();
    m_pPriceSprite->LoadFromFile("DeckScrn.dk4", 0x27, 0, 0);
    rcDest = ScaleRect(MakeRectSize(m_aPos[9], m_aSize[9]), TRUE);
    m_pPriceSprite->Init(rcDest, nPriority + 5);
    DrawPrice();

    m_pDaySprite = new CRemodelTextSurfaceSprite();
    m_pDaySprite->LoadFromFile("DeckScrn.dk4", 0x28, 0, 0);
    rcDest = ScaleRect(MakeRectSize(m_aPos[0], m_aSize[0]), TRUE);
    m_pDaySprite->Init(rcDest, nPriority + 5);
    DrawDays();

    m_pNameSprite = new CRemodelTextSurfaceSprite();
    m_pNameSprite->LoadFromFile("DeckScrn.dk4", 0x29, 0, 0);
    rcDest = ScaleRect(MakeRectSize(m_aPos[5], m_aSize[5]), TRUE);
    m_pNameSprite->Init(rcDest, nPriority + 5);
    DrawShipName();

    m_pGunSprite = new CRemodelTextSurfaceSprite();
    m_pGunSprite->LoadFromFile("DeckScrn.dk4", 0x2A, 0, 0);
    rcDest = ScaleRect(MakeRectSize(m_aPos[7], m_aSize[7]), TRUE);
    m_pGunSprite->Init(rcDest, nPriority + 5);
    DrawGunType();

    const char* aszButtonName[4] = {
        "\x91" "D\x96\xbc\x95\xcf\x8dX",
        "\x91\xe5\x96" "C\x8dw\x93\xfc",
        "\x8c\x88\x92\xe8",
        "\x83L\x83\x83\x83\x93\x83Z\x83\x8b",
    };
    int anButtonGrpIndex[4] = { 0x23, 0x23, 0x35, 0x20 };
    RECT arcButton[4] = {
        ScaleRect(MakeRectSize(m_aPos[14], m_aSize[14]), TRUE),
        ScaleRect(MakeRectSize(m_aPos[12], m_aSize[12]), TRUE),
        ScaleRect(MakeRectSize(m_aPos[15], m_aSize[15]), TRUE),
        ScaleRect(MakeRectSize(m_aPos[13], m_aSize[13]), TRUE),
    };
    long alIdentify[4] = { 3, 4, 1, 2 };

    for (ERemodelButton eButton = REMODELBTN_NAME; eButton < NUM_REMODELBTN; ++eButton) {
        m_apButton[eButton] = new CStandardGraphicalButton();
        m_apButton[eButton]->Create(nPriority + 4, arcButton[eButton], alIdentify[eButton], m_pDeckShipView,
                                    "InfoBox.dk4", anButtonGrpIndex[eButton], aszButtonName[eButton], TRUE, NULL, 0);
        m_apButton[eButton]->Open();
    }

    if (m_pOrigShip == GetMainFlagShip()) {
        CPlayerFleetData* pFleet = GetMainPlayerFleet();
        for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
            m_aCabinBackup[eShipCabin].m_byPerson = PackPersonByte(pFleet->GetCabinPerson(eShipCabin));
            m_aCabinBackup[eShipCabin].m_byCabinKind = PackCabinKindByte(m_pWorkShip->GetCabinKind(eShipCabin));
        }
    }

    m_pDeckShipView->Open();
    return TRUE;
}

// FUNCTION: DK4HD 0x1400a4590
void CDeckRemodelView::CreateBoxSprites(int nPriority) {
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        switch (eShipCabin) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 14:
        case 15:
            continue;
        }
        CDeckCabinButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetCabinButton(eShipCabin);
        if (pBtn) {
            m_apCabinBox[eShipCabin] = new CCabinBoxSprite();
            m_apCabinBox[eShipCabin]->Create(pBtn->GetScreenPos(), nPriority);
        }
    }

    UpdateMastBoxes();

    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        CDeckAddSailButton* pBtn = m_pDeckShipView->GetAddSailButton(eShipMast, FALSE);
        if (pBtn) {
            m_apStaySailBox[eShipMast] = new CCabinBoxSprite();
            m_apStaySailBox[eShipMast]->Create(pBtn->GetScreenPos(), nPriority);
        }
        pBtn = m_pDeckShipView->GetAddSailButton(eShipMast, TRUE);
        if (pBtn) {
            m_apTopSailBox[eShipMast] = new CCabinBoxSprite();
            m_apTopSailBox[eShipMast]->Create(pBtn->GetScreenPos(), nPriority);
        }
        if (pBtn && !m_pWorkShip->IsLateenMast(eShipMast)) {
            SetStaySailBoxVisible(eShipMast, FALSE);
        }
    }

    for (EDeckAddParts eDeckAddParts = DECKADDPARTS_FIRST; eDeckAddParts < DECKADDPARTS_COUNT; ++eDeckAddParts) {
        CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(eDeckAddParts);
        if (pBtn) {
            m_apAddPartsBox[eDeckAddParts] = new CCabinBoxSprite();
            m_apAddPartsBox[eDeckAddParts]->Create(pBtn->GetScreenPos(), nPriority);
        }
    }

    if (!m_pWorkShip->HasEquip(2) || !CheckEventFlag(0x1E)) {
        SetArmor2BoxVisible(FALSE);
    }

    EItem aeItem[NUM_ITEM];
    CFigureHeadButton* pFigBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetFigureHeadButton();
    if (GetFigureHeadItemList(aeItem) > 0) {
        if (pFigBtn) {
            m_pFigureHeadBox = new CCabinBoxSprite();
            m_pFigureHeadBox->Create(pFigBtn->GetScreenPos(), nPriority);
        }
    } else if (pFigBtn) {
        pFigBtn->Close();
    }
}

// FUNCTION: DK4HD 0x1400a4db0
void CDeckRemodelView::Release() {
    if (m_pWorkShip) {
        delete m_pWorkShip;
        m_pWorkShip = NULL;
    }
    if (m_pMoneySprite) {
        m_pMoneySprite->Release();
        delete m_pMoneySprite;
        m_pMoneySprite = NULL;
    }
    if (m_pPriceSprite) {
        m_pPriceSprite->Release();
        delete m_pPriceSprite;
        m_pPriceSprite = NULL;
    }
    if (m_pDaySprite) {
        m_pDaySprite->Release();
        delete m_pDaySprite;
        m_pDaySprite = NULL;
    }
    if (m_pNameSprite) {
        m_pNameSprite->Release();
        delete m_pNameSprite;
        m_pNameSprite = NULL;
    }
    if (m_pGunSprite) {
        m_pGunSprite->Release();
        delete m_pGunSprite;
        m_pGunSprite = NULL;
    }
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (m_apCabinBox[eShipCabin]) {
            m_apCabinBox[eShipCabin]->Release();
            delete m_apCabinBox[eShipCabin];
            m_apCabinBox[eShipCabin] = NULL;
        }
    }
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (m_apTopSailBox[eShipMast]) {
            m_apTopSailBox[eShipMast]->Release();
            delete m_apTopSailBox[eShipMast];
            m_apTopSailBox[eShipMast] = NULL;
        }
        if (m_apStaySailBox[eShipMast]) {
            m_apStaySailBox[eShipMast]->Release();
            delete m_apStaySailBox[eShipMast];
            m_apStaySailBox[eShipMast] = NULL;
        }
    }
    for (EDeckAddParts eDeckAddParts = DECKADDPARTS_FIRST; eDeckAddParts < DECKADDPARTS_COUNT; ++eDeckAddParts) {
        if (m_apAddPartsBox[eDeckAddParts]) {
            m_apAddPartsBox[eDeckAddParts]->Release();
            delete m_apAddPartsBox[eDeckAddParts];
            m_apAddPartsBox[eDeckAddParts] = NULL;
        }
    }
    if (m_pFigureHeadBox) {
        m_pFigureHeadBox->Release();
        delete m_pFigureHeadBox;
        m_pFigureHeadBox = NULL;
    }
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x1400a5b80
void CDeckRemodelView::DoModal(int eShip, int nPriority) {
    if (Create(eShip, nPriority)) {
        Open();
        EndModal(-1, TRUE);
        SetModal(TRUE);
        while (g_Dk4Game.IsRunning() && CView::IsModal()) {
            g_ViewManager.PumpMessage();
        }
        Close();
    }
    Release();
}

// FUNCTION: DK4HD 0x1400a5c70
BOOL CDeckRemodelView::ConfirmRemodel() {
    CPerson* pPerson = static_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(g_Dk4Game.GetCurrentFacility()));
    if (m_eFigureHeadItem == 0x79) {
        if (!ShowYesNoPersonId(pPerson, 0x5EF)) {
            return FALSE;
        }
    }

    if (m_byDays == 0) {
        ApplyArmorDurability();
        return TRUE;
    }

    int nOrigCost = m_nCost;
    CPerson* pCarpenter = NULL;
    if (m_nCost > 0) {
        pCarpenter = GetMainPlayerFleet()->GetPostPersonPtr(static_cast<EPost>(0x0D));
        if (pCarpenter && pCarpenter->GetTotalLevel() >= 0x19) {
            int nRate = pCarpenter->GetTotalLevel() / 5;
            m_nCost -= (m_nCost * nRate) / 100;
            ShowPostMessageTable(0x0D, g_anRemodelDiscountMsgTable);
            ShowPersonMessageId(pPerson, 0x5D3, LongToString(nRate));
        } else {
            pCarpenter = NULL;
        }
    }

    if (PayCost(pPerson)) {
        ApplyArmorDurability();
        if (pCarpenter) {
            pCarpenter->AddPhysicalExp(50, TRUE);
            pCarpenter->AddMentalExp(20, TRUE);
        }
        ShowPersonMessageId(pPerson, 0x5D8, LongToString(m_byDays));
        g_Sound.PlaySe(0x27, 2, 1, 0.0f);
        for (int i = 0; i < m_byDays; ++i) {
            for (int j = 0; j < 0x30; ++j) {
                AdvanceWorld();
            }
        }
        return TRUE;
    }
    m_nCost = nOrigCost;
    return FALSE;
}

// FUNCTION: DK4HD 0x1400a5f80
void CDeckRemodelView::ApplyRemodel() {
    RedistributeOverflowCrew();
    int eOldFig = m_pOrigShip->GetFigureHeadItem();
    memcpy(m_pOrigShip, m_pWorkShip, sizeof(CShip));
    m_pOrigShip->SetName(reinterpret_cast<CString*>(&m_strShipName)->GetBuffer());
    RedistributeSupplies();

    if (eOldFig != m_eFigureHeadItem) {
        if (eOldFig != INVALID_ITEM) {
            GetItem(eOldFig)->ChangeOwner(ITEMOWNER_PLAYER, 6, 0);
        }
        if (m_eFigureHeadItem != INVALID_ITEM) {
            {
                SItemOwner sItemOwner = GetItem(m_eFigureHeadItem)->GetOwner();
                if (sItemOwner.m_eType == 3 && sItemOwner.m_nID != INVALID_SHIP) {
                    GetShipByID(sItemOwner.m_nID)->RemoveFigureHead();
                }
            }
            SItemOwner sItemOwner(static_cast<EShip>(m_pOrigShip->GetID()));
            GetItem(m_eFigureHeadItem)->ChangeOwner(sItemOwner, 6, 0);
        }
    }

    m_pOrigShip->CompactLoads();
    if (m_pOrigShip->GetCabinCount(10) > 5) {
        int nCount = 0;
        for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
            if (m_pOrigShip->GetCabinKind(eShipCabin) == 10) {
                if (nCount >= 5) {
                    m_pOrigShip->SetCabinKind(eShipCabin, 9);
                } else {
                    ++nCount;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400a6300
void CDeckRemodelView::DrawDays() {
    m_pDaySprite->ClearText();
    CSurfaceTextArea cWriter(m_pDaySprite->GetTextSprite());

    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
    POINT pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
    POINT size = ScalePoint(m_aSize[1], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    const char* pszText = g_RingStringBuffer.Format("%s\x93\xfa", LongToString(m_byDays));
    cWriter.DrawTextCenter(pszText, FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    m_pDaySprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400a6670
void CDeckRemodelView::DrawMoney() {
    m_pMoneySprite->ClearText();
    CSurfaceTextArea cWriter(m_pMoneySprite->GetTextSprite());

    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
    POINT pos = ScalePoint(m_aPos[3] - m_aPos[2], TRUE);
    cWriter.SetPos(pos);
    cWriter.DrawText("\x8f\x8a\x8e\x9d\x8b\xe0", FALSE, NULL);

    pos = ScalePoint(m_aPos[4] - m_aPos[2], TRUE);
    POINT size = ScalePoint(m_aSize[4], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextRight(LongToString(static_cast<int32_t>(GetPlayerForce()->GetMoney())), NULL);
    cWriter.InitArea();
    m_pMoneySprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400a6a40
void CDeckRemodelView::DrawGunType() {
    const SFixGun* pGun = GetFixGun(m_pWorkShip->GetGunType());
    m_pGunSprite->ClearText();
    CSurfaceTextArea cWriter(m_pGunSprite->GetTextSprite());

    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
    POINT pos = ScalePoint(m_aPos[8] - m_aPos[7], TRUE);
    cWriter.SetPos(pos);
    cWriter.DrawText(pGun->GetName(), FALSE, NULL);
    m_pGunSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400a6cf0
void CDeckRemodelView::DrawPrice() {
    m_pPriceSprite->ClearText();
    CSurfaceTextArea cWriter(m_pPriceSprite->GetTextSprite());

    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
    POINT pos = ScalePoint(m_aPos[11] - m_aPos[9], TRUE);
    cWriter.SetPos(pos);
    cWriter.DrawText((m_nCost >= 0) ? "\x94\xef\x97p" : "\x95\xd4\x8b\xe0", FALSE, NULL);

    pos = ScalePoint(m_aPos[10] - m_aPos[9], TRUE);
    POINT size = ScalePoint(m_aSize[10], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextRight(LongToString(Abs(m_nCost)), NULL);
    cWriter.InitArea();
    m_pPriceSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400a7110
void CDeckRemodelView::DrawShipName() {
    m_pNameSprite->ClearText();
    CSurfaceTextArea cWriter(m_pNameSprite->GetTextSprite());

    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
    POINT pos = ScalePoint(m_aPos[6] - m_aPos[5], TRUE);
    cWriter.SetPos(pos);
    cWriter.DrawText(reinterpret_cast<CString*>(&m_strShipName)->GetBuffer(), FALSE, NULL);
    m_pNameSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400a73a0
void CDeckRemodelView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 0x58 && nId < 0x5B) {
        EShipMast eShipMast = static_cast<EShipMast>(nId - 0x58);
        ChangeTopSail(eShipMast);
    } else if (nId >= 0x5C && nId < 0x5F) {
        EShipMast eShipMast = static_cast<EShipMast>(nId - 0x5C);
        ChangeStaySail(eShipMast);
    } else if (nId >= 0x60 && nId < 0x64) {
        EDeckAddParts eParts = static_cast<EDeckAddParts>(nId - 0x60);
        switch (eParts) {
        case 0:
            ChangeAddPartsFront();
            break;
        case 1:
            ChangeAddPartsBack();
            break;
        case 2:
            ChangeArmor1();
            break;
        case 3:
            ChangeArmor2();
            break;
        }
        CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(eParts);
        pBtn->OnMouseOver(TRUE);
    } else if (nId >= 0x37 && nId < 0x3A) {
        EShipMast eShipMast = static_cast<EShipMast>(nId - 0x37);
        ChangeMastSail(eShipMast);
        CDeckCabinButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetCabinButton(eShipMast);
        pBtn->OnMouseOver(TRUE);
    } else if (nId == 0x57) {
        ChangeFigureHead();
    } else if (nId >= 0x3A && nId < 0x56) {
        EShipCabin eShipCabin = static_cast<EShipCabin>(nId - 0x37);
        ChangeCabin(eShipCabin);
    } else if (nId == 1) {
        if (ConfirmRemodel()) {
            ApplyRemodel();
            if (m_pOrigShip == GetMainFlagShip()) {
                RestoreFlagshipCabins();
            }
            EndModal(1, TRUE);
        }
        return;
    } else if (nId == 2) {
        EndModal(2, TRUE);
        return;
    } else if (nId == 3) {
        InputShipNameString(&m_strShipName, 0x191);
        DrawShipName();
        return;
    } else if (nId == 4) {
        CSelectGunTypeView cView;
        EGunType eGun = cView.Select(m_pWorkShip, 0x191);
        if (eGun != INVALID_GUNTYPE) {
            m_pWorkShip->SetGunType(eGun);
        }
        DrawGunType();
    }

    UpdatePrice();
    UpdateDays();
}

// FUNCTION: DK4HD 0x1400a86e0
void CDeckRemodelView::InitWorkShip() {
    if (m_pWorkShip) {
        delete m_pWorkShip;
        m_pWorkShip = NULL;
    }
    m_pWorkShip = new CShip();
    memcpy(m_pWorkShip, m_pOrigShip, sizeof(CShip));
}

// FUNCTION: DK4HD 0x1400a8810
BOOL CDeckRemodelView::CanInstallCabin(EShipCabin eShipCabin, ECabinKind eCabinKind) {
    int nCount = m_pWorkShip->GetCabinCount(eCabinKind);
    switch (eCabinKind) {
    case 7:
        return nCount < 4;
    case 8:
        if (nCount < 4) {
            if ((m_pWorkShip->GetGrade() == 0 && eShipCabin != 0x10) ||
                (m_pWorkShip->GetGrade() == 1 && eShipCabin < 0x12) ||
                (m_pWorkShip->GetGrade() == 2 && eShipCabin < 0x19)) {
                return TRUE;
            }
        }
        return FALSE;
    case 10:
        return nCount < 5;
    case 9:
    case 0x15:
    case 0x16:
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400a89e0
BOOL CDeckRemodelView::CanRemoveCabin(ECabinKind eCabinKind) {
    int nCount = m_pWorkShip->GetCabinCount(eCabinKind);
    switch (eCabinKind) {
    case 10:
        if (nCount <= m_pWorkShip->GetLoadCount()) {
            return FALSE;
        }
        break;
    case 9:
        if (nCount <= 1) {
            return FALSE;
        }
        break;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400a9020
void CDeckRemodelView::UpdateSingleCargoVisibility(BOOL bSingleCargo) {
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
        if (m_apCabinBox[eShipCabin]) {
            if (bSingleCargo) {
                if (m_pWorkShip->GetCabinKind(eShipCabin) == 9) {
                    m_apCabinBox[eShipCabin]->SetVisible(FALSE);
                    CDeckCabinButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetCabinButton(eShipCabin);
                    pBtn->Close();
                }
            } else {
                if (!m_apCabinBox[eShipCabin]->IsDrawable()) {
                    m_apCabinBox[eShipCabin]->SetVisible(TRUE);
                    CDeckCabinButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetCabinButton(eShipCabin);
                    pBtn->Open();
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400a9280
void CDeckRemodelView::RedistributeOverflowCrew() {
    int nAddCrew = m_pWorkShip->GetCrew() - m_pWorkShip->GetMaxCrew();
    if (nAddCrew > 0) {
        CFleet* pFleet = GetMainFleet();
        m_pWorkShip->SetCrew(m_pWorkShip->GetMaxCrew());
        for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; IncFleetShip(eFleetShip)) {
            CShip* pShip = pFleet->GetShip(eFleetShip);
            if (pShip && pShip != m_pOrigShip) {
                AddOverflowCrewToShip(pShip, &nAddCrew);
                if (nAddCrew <= 0) {
                    return;
                }
            }
        }
        for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; IncShip(eShip)) {
            CShip* pShip = GetShipByID(eShip);
            if (pShip && pShip->IsValid() && pShip->GetTownID() == pFleet->GetTownID()) {
                AddOverflowCrewToShip(pShip, &nAddCrew);
                if (nAddCrew <= 0) {
                    return;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400a94f0
void CDeckRemodelView::RedistributeSupplies() {
    CFleet* pFleet = GetMainFleet();
    EFleetShip eFleetShip;
    int nFood = 0;
    int nWater = 0;
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; IncFleetShip(eFleetShip)) {
        CShip* pShip = pFleet->GetShip(eFleetShip);
        if (pShip) {
            nFood += pShip->GetSupply(0);
            nWater += pShip->GetSupply(1);
        }
    }
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; IncFleetShip(eFleetShip)) {
        CShip* pShip = pFleet->GetShip(eFleetShip);
        if (pShip) {
            pShip->SetSupply(0, 0);
            pShip->SetSupply(1, 0);
        }
    }
    pFleet->SetSupplies(nFood, nWater, TRUE);
}

// FUNCTION: DK4HD 0x1400a9670
void CDeckRemodelView::UpdateMastBoxes() {
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (m_pWorkShip->HasMast(eShipMast)) {
            int nType = m_pWorkShip->IsLateenMast(eShipMast);
            if (nType == 0) {
                if (eShipMast == 0) {
                    m_apCabinBox[eShipMast]->SetVisible(TRUE);
                } else {
                    EShipMast ePrev = static_cast<EShipMast>(eShipMast - 1);
                    if (!m_pWorkShip->HasMast(ePrev)) {
                        m_apCabinBox[eShipMast]->SetVisible(TRUE);
                    } else if (m_pWorkShip->IsLateenMast(ePrev) == 1) {
                        m_apCabinBox[eShipMast]->SetVisible(TRUE);
                    } else {
                        m_apCabinBox[eShipMast]->SetVisible(FALSE);
                    }
                }
            } else {
                if (eShipMast == 2) {
                    m_apCabinBox[eShipMast]->SetVisible(TRUE);
                } else {
                    EShipMast eNext = static_cast<EShipMast>(eShipMast + 1);
                    if (!m_pWorkShip->HasMast(eNext)) {
                        m_apCabinBox[eShipMast]->SetVisible(TRUE);
                    } else if (m_pWorkShip->IsLateenMast(eNext) == 0) {
                        m_apCabinBox[eShipMast]->SetVisible(TRUE);
                    } else {
                        m_apCabinBox[eShipMast]->SetVisible(FALSE);
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400a9ac0
void CDeckRemodelView::UpdateDays() {
    m_byDays = 0;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (m_pWorkShip->HasMast(eShipMast)) {
            if (m_pWorkShip->IsLateenMast(eShipMast) != m_pOrigShip->IsLateenMast(eShipMast) ||
                m_pWorkShip->HasLateenTop(eShipMast) != m_pOrigShip->HasLateenTop(eShipMast) ||
                m_pWorkShip->HasSquareTop(eShipMast) != m_pOrigShip->HasSquareTop(eShipMast)) {
                m_byDays = 2;
                break;
            }
        }
    }

    for (EAddParts eAddParts = ADDPARTS_MIN; eAddParts < NUM_ADDPARTS; ++eAddParts) {
        if (m_pWorkShip->HasEquip(eAddParts) && !m_pOrigShip->HasEquip(eAddParts)) {
            ++m_byDays;
        }
    }

    BOOL bHoldChanged = FALSE;
    BOOL bTalentChanged = FALSE;
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        int eWork = m_pWorkShip->GetCabinKind(eShipCabin);
        int eOrig = m_pOrigShip->GetCabinKind(eShipCabin);
        if (eWork != eOrig) {
            if (!bHoldChanged && eWork >= 7 && eWork < 0x0C) {
                bHoldChanged = TRUE;
                m_byDays += 2;
            } else if (!bTalentChanged && eWork >= 0x0C && eWork < 0x15) {
                bTalentChanged = TRUE;
                m_byDays += 2;
            }
        }
    }

    if (m_pWorkShip->GetGunType() != m_pOrigShip->GetGunType()) {
        ++m_byDays;
    }

    DrawDays();
}

// FUNCTION: DK4HD 0x1400a9f30
void CDeckRemodelView::UpdatePrice() {
    CTown* pTown = GetCurrentTown();
    if (!pTown) {
        return;
    }

    m_nCost = 0;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (m_pWorkShip->HasMast(eShipMast)) {
            if (m_pWorkShip->IsLateenMast(eShipMast) != m_pOrigShip->IsLateenMast(eShipMast)) {
                m_nCost += 2000;
            }
            if (m_pWorkShip->HasLateenTop(eShipMast) && !m_pOrigShip->HasLateenTop(eShipMast)) {
                m_nCost += 1000;
            }
            if (m_pWorkShip->HasSquareTop(eShipMast) && !m_pOrigShip->HasSquareTop(eShipMast)) {
                m_nCost += 1000;
            }
        }
    }

    int nRank = 0;
    int nCommerce = pTown->GetDevelop(static_cast<ETownDevelop>(0));
    if (nCommerce >= 7000) {
        nRank = 1;
    }
    if (nCommerce < 4000) {
        nRank = 2;
    }

    uint32_t aulAddPartsPrice[3] = { 1000, 800, 1200 };
    for (EAddParts eAddParts = ADDPARTS_MIN; eAddParts < NUM_ADDPARTS; ++eAddParts) {
        if (m_pWorkShip->HasEquip(eAddParts) && !m_pOrigShip->HasEquip(eAddParts)) {
            m_nCost += aulAddPartsPrice[nRank];
        }
    }

    int eWorkGun = m_pWorkShip->GetGunType();
    int nWorkRooms = m_pWorkShip->GetCabinCount(8);
    int eOrigGun = m_pOrigShip->GetGunType();
    int nOrigRooms = m_pOrigShip->GetCabinCount(8);
    if (eWorkGun != eOrigGun || nWorkRooms != nOrigRooms) {
        int nWorkPrice = GetGunPrice(eWorkGun, nWorkRooms, FALSE);
        int nOrigPrice = GetGunPrice(eOrigGun, nOrigRooms, FALSE);
        if (eWorkGun == eOrigGun) {
            if (nWorkRooms > nOrigRooms) {
                m_nCost += nWorkPrice - nOrigPrice;
            } else {
                m_nCost += (nWorkPrice - nOrigPrice) / 2;
            }
        } else {
            m_nCost += nWorkPrice - (nOrigPrice / 2);
        }
    }

    if (m_nCost > 0) {
        uint32_t ulPrice = static_cast<uint32_t>(m_nCost);
        pTown->ApplyStatePriceRate(&ulPrice);
        m_nCost = static_cast<int>(ulPrice);
    }

    DrawPrice();
}

// FUNCTION: DK4HD 0x1400aa530
void CDeckRemodelView::SetArmor2BoxVisible(BOOL bVisible) {
    m_apAddPartsBox[3]->SetVisible(bVisible);
    CDeckAddPartsButton* pBtn = static_cast<CDeckShipView*>(m_pDeckShipView)->GetAddPartsButton(static_cast<EDeckAddParts>(3));
    if (bVisible) {
        pBtn->Open();
    } else {
        pBtn->Close();
    }
}

// FUNCTION: DK4HD 0x1400aa690
void CDeckRemodelView::SetStaySailBoxVisible(EShipMast eShipMast, BOOL bVisible) {
    m_apStaySailBox[eShipMast]->SetVisible(bVisible);
    CDeckAddSailButton* pBtn = m_pDeckShipView->GetAddSailButton(eShipMast, FALSE);
    if (bVisible) {
        pBtn->Open();
    } else {
        pBtn->Close();
    }
}

// ============================================================================
// Free entry point
// ============================================================================

// FUNCTION: DK4HD 0x1400a8c90
void OpenShipRemodelView(int eShip) {
    g_DisplayManager.PushSpriteScreen(NULL);
    CDeckRemodelView cView;
    cView.DoModal(eShip, 1);
    g_DisplayManager.PopSpriteScreen();
}

#pragma warning(pop)
