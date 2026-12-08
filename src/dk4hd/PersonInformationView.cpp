#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x14429d010
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "PersonInformationView.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"
#include "Base/File.h"
#include "Message.h"
#include "Sound.h"
#include "ViewManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

#define ZERO_CPOINT (*reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })))

// ============================================================================
// External declarations (avoiding Person.h / Fleet.h / World.h / Balloon.h collisions)
// ============================================================================

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};
extern CRingStringBuffer g_RingStringBuffer;
#define g_RingStrBuf g_RingStringBuffer
char* LongToString(int32_t nValue);
DWORD MakeColor(BYTE r, BYTE g, BYTE b, BYTE a);
RECT MakeRectLTRB(int l, int t, int r, int b);

#define PIV_BALLOON() (GetBalloon())
#define PIV_FOCUS_MARKER() (GetFocusMarker())
#define PIV_SELECT_MARKER() (GetSelectMarker())

enum ESkill {
    SKILL_MIN = 0,
    NUM_SKILL = 10,
};

enum EAbility {
    ABILITY_BODY = 0,
    NUM_ABILITY = 6,
};

enum EPersonEquip {
    PERSONEQUIP_MIN = 0,
    NUM_PERSONEQUIP = 5,
};

enum EFleet {
    FLEET_MIN = 0,
    NUM_FLEET = 0x45,
};

enum EShipCabin {
    SHIPCABIN_MIN = 0,
    NUM_SHIPCABIN = 0x1F,
    INVALID_SHIPCABIN = 0x20,
};

enum EShipMast {
    SHIPMAST_MIN = 0,
    NUM_SHIPMAST = 3,
};

enum ESupply {
    SUPPLY_0 = 0,
    SUPPLY_NUM = 2,
};

enum EPost {
    POST_MIN = 0,
    POST_NUM = 0x10,
    INVALID_POST = 0x11,
};

enum EWeather {
    WEATHER_0 = 0,
    WEATHER_NONE = 0x1B,
};

enum EPersonFlag {
    PERSONFLAG_0 = 0,
};

enum EFleetFlag {
    FLEETFLAG_0 = 0,
};

enum EMemberFlag {
    MEMBERFLAG_0 = 0,
};

static const POINT c_ptColorKey = { 0, 0 };

// FUNCTION: DK4HD 0x1401d9ed0
inline BOOL CDisplayManager::Is3D() { return TRUE; }

class CAngle {
public:
    void Set(int nAngle); // 0x1400786e0
    uint8_t m_nAngle;
};

class CSaveDataFile : public CFile {
public:
    UINT_PTR ReadByte(uint8_t* pDst, DWORD dwVersion = 0);           // 0x1400e9ca0
    UINT_PTR WriteByte(const uint8_t* pSrc, DWORD dwVersion = 0);    // 0x1400e9d70
    BOOL ReadDword(uint32_t* pVal, uint32_t dwVer = 0);              // 0x1400c1ee0
    BOOL WriteDword(const uint32_t* pVal, uint32_t dwVer = 0);       // 0x1400c1fb0

    template<typename T>
    BOOL Read(T* pDst, DWORD dwVersion = 0) {
        if (dwVersion <= m_dwVersion) {
            DWORD dwResultSize;
            BOOL bRet = (BOOL)CFile::Read(pDst, sizeof(T), &dwResultSize);
            m_dwDataSize += dwResultSize;
            m_dwChecksum += *pDst;
            return bRet;
        }
        return TRUE;
    }

    template<typename T>
    BOOL Write(const T* pSrc, DWORD dwVersion = 0) {
        if (dwVersion <= m_dwVersion) {
            DWORD dwResultSize;
            BOOL bRet = (BOOL)CFile::Write(pSrc, sizeof(T), &dwResultSize);
            m_dwDataSize += dwResultSize;
            m_dwChecksum += *pSrc;
            return bRet;
        }
        return TRUE;
    }

    DWORD m_dwDataSize; // +0x10
    DWORD m_dwChecksum; // +0x14
    uint8_t pad18[0x10];
    DWORD m_dwVersion;  // +0x28
};
static_assert(offsetof(CSaveDataFile, m_dwDataSize) == 0x10, "CSaveDataFile::m_dwDataSize");
static_assert(offsetof(CSaveDataFile, m_dwChecksum) == 0x14, "CSaveDataFile::m_dwChecksum");
static_assert(offsetof(CSaveDataFile, m_dwVersion) == 0x28, "CSaveDataFile::m_dwVersion");

// Explicit instantiations for int (0x1401dc440 / 0x1401dc510) and char (0x1401e06d0 / 0x1401e07a0)
template BOOL CSaveDataFile::Read<int>(int*, DWORD);
template BOOL CSaveDataFile::Write<int>(const int*, DWORD);
template BOOL CSaveDataFile::Read<char>(char*, DWORD);
template BOOL CSaveDataFile::Write<char>(const char*, DWORD);

struct SCabinKind {
    const char* GetName() const;  // 0x14009bcb0 (DeckPersonnel.cpp)
    int GetPrice() const;         // 0x14009bcf0 (DeckPersonnel.cpp)
    int GetSkill() const;         // 0x14009bea0 (DeckPersonnel.cpp)
};

struct SGameSeed;
enum ESex;
class CPerson {
public:
    virtual int GetObjectType() const;           // +0x00
    virtual int GetObjectID() const;             // +0x08
    virtual const char* GetName() const;         // +0x10
    virtual int GetNameLength() const;           // +0x18
    virtual BOOL IsValid() const;                // +0x20
    virtual void Init(SGameSeed* pInfo);         // +0x28
    virtual int Save(CSaveDataFile* pFile) const;// +0x30, 0x1401cb4f0
    virtual int Load(CSaveDataFile* pFile);      // +0x38, 0x1401cafe0
    virtual const char* GetFirstName() const;    // +0x40
    virtual const char* GetFamilyName() const;   // +0x48
    virtual const char* GetMiddleName() const;   // +0x50
    virtual int GetZodiac() const;               // +0x58
    virtual BOOL IsPlayer() const;               // +0x60

    void AddExp(uint32_t dwPhysicalExp, uint32_t dwMentalExp, BOOL bShowEffect); // 0x1401c8070
    int GetAbility(EAbility eAbility) const;                                // 0x1401c8930
    EItem GetEquipItemID(EPersonEquip eSlot) const;                         // 0x1401c8be0
    EPerson GetID() const;                                                  // 0x1401c9010
    int GetTotalLevel() const;                                              // 0x1401c92a0
    const char* GetRoleName(BOOL bDetailed) const;                          // 0x1401c9a60
    int GetSkill(ESkill eSkill) const;                                      // 0x1401c9fd0
    int GetSkillRaw(ESkill eSkill, BOOL bIncludeItem) const;                // 0x1401c9dc0
    int GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const;              // 0x1401ca2c0
    BOOL IsInPlayerMainFleet() const;                                       // 0x1401ca500
    BOOL IsPlayerForce() const;                                             // 0x1401ca620
    BOOL IsQualifiedForCabin(ECabinKind eCabin) const;                          // 0x1401ca820
    EPersonEquip FindEquippedItem(EItem eItem) const;                       // 0x1401cbaf0
    int GetHP() const;                                                      // 0x1401c8ff0
    int GetMaxHP() const;                                                   // 0x14008c810
    const char* GetConditionName() const;                                   // 0x1401c98e0
    const char* GetMoodName() const;                                        // 0x1401c93f0
    const char* GetFirstAndMiddleName() const;                              // 0x1401c8df0
    ESex GetSex() const;                                                    // 0x1401c9f10
    CSurface* CreateFaceSurface() const;                                    // 0x1401cb210

    uint8_t m_aPersonPad[0x28]; // total size 0x30
};
static_assert(sizeof(CPerson) == 0x30, "CPerson size");

class CShip {
public:
    virtual ~CShip();
    virtual BOOL IsValid() const;
    virtual const char* GetName() const;
    virtual int GetShipTypeID() const;
    virtual int GetPrice() const;
    virtual uint8_t GetMastFlags(int nMast) const;
    virtual uint16_t GetEquipFlags() const;
    virtual ECabinKind GetCabinKind(EShipCabin eCabin) const; // +0x38
    virtual int GetGunType() const;
    virtual int GetFigureHead() const;                    // +0x48
    virtual int GetDurability() const;
    virtual int GetCrew() const;                          // +0x58

    int GetCaptainID() const; // 0x14022fb30
    int GetSupply(int eSupply) const; // 0x1400a82c0
    void SetSupply(int eSupply, int nVal); // 0x1400aa7b0
};

extern int fn_1400f0ed0(void* a1);       // 0x1400f0ed0

class CFleetShip {
public:
    int IsValid() const;                    // 0x1400f8890 (Fleet.cpp)
    CShip* GetShip() const;                   // 0x1400f4830 (Fleet.cpp)
    class CShipObject* GetShipObject() const; // 0x1400f48b0 (Fleet.cpp): the mobile ship if any, else the ship

    uint8_t pad[0x10];
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size");

enum EFleetShip;
class CFleet {
public:
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int IsSpecialFleet() const;                         // 0x1400f9480 (Fleet.cpp)
    virtual ~CFleet();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual BOOL IsValid() const; // +0x20

    int GetFlagshipId() const;                  // 0x1400beb20
    int GetLeaderPersonId() const;              // 0x1400be480
    CShip* GetShip(EFleetShip eShip);    // 0x1400a7f00
    CShip* GetFlagShip();                       // 0x14009bc20

    // FUNCTION: DK4HD 0x1401dd930
    CFleetShip* GetShipSlot(EFleetShip eShip) {
        return &m_aShip[eShip];
    }

    uint8_t    pad08[0x10];
    CFleetShip m_aShip[5]; // +0x18
};

class CPlayerFleetData;

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet();   // 0x140084870
    CFleet* GetPlayerFleetRaw();          // 0x14009bd40
};

class CWorldData {
public:
    int GetTime() const; // 0x14009bc70
};

class CDk4Game {
public:
    int GetScenario() const;        // 0x14002ff40
    BOOL IsSpecialScenario() const; // 0x140070590
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};

extern CConfig g_Config;                    // 0x144296780
extern CDk4Game g_Dk4Game;                  // 0x1442988f0

// 0x1406888b0 (exact original PE .data table)
static const char* g_apszWeatherName[0x1A] = {
    "\x89\xf3\x8c\x8c\x95" "a",
    "\x91" "l\x94\xad\x90\xb6",
    "\x97\x92",
    "\x90\x81\x90\xe1",
    "\x89" "J",
    "\x90\xe1",
    "\x97\x8b",
    "\x96\xb6",
    "\x83" "I\x81[\x83\x8d\x83\x89",
    "\x91\xe5\x83" "C\x83" "J",
    "\x89\xbb\x82\xaf\x8b\x9b",
    "\x8c~",
    "\x83" "C\x83\x8b\x83" "J",
    "\x83" "Z\x83" "C\x83\x8c\x81[\x83\x93",
    "\x90" "l\x8b\x9b",
    "\x93\xe4\x82\xcc\x96" "A",
    "\x97\xb3\x8a\xaa",
    "\x91\xe5\x89" "Q\x92\xaa",
    "\x88\xc3\x8f\xca",
    "\x97\xac\x95" "X",
    "\x94\xbd\x97\x90",
    "\x8d\xac\x97\x90",
    "\x90\x85\x98" "R\x82\xea",
    "\x93`\x90\xf5\x95" "a",
    "\x93\xe2",
    "\x83" "T\x83\x81",
};

// 0x14055ef00 (exact original PE .rdata table)
static const int g_anSupplyOutMsgTable[10] = {
    659, 660, 661, 662, 663, 664, 665, 666, 667, 0,
};

CPerson* GetPerson(int nId);                                      // 0x14002fdc0
CItem* GetItem(int nItemID);                                      // 0x14006fe40
CBalloon* GetBalloon();                                           // 0x14002f9a0
CIndicateMarker* GetSelectMarker();                               // 0x14007d5a0
CIndicateMarker* GetFocusMarker();                                // 0x140092870
BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRc, DWORD dwColor); // 0x140034dc0
BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
POINT ScalePoint(POINT pt, BOOL bScale);                          // 0x14002efa0
RECT ScaleRect(RECT rc, BOOL bScale);                             // 0x14002f050
RECT MakeRectWH(int x, int y, int w, int h);                      // 0x140036210
SIZE MakeSize(int cx, int cy);                                    // 0x1400360c0
POINT operator/(const SIZE& a, int n);                            // 0x140033f30
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
BOOL CheckEventFlag(int nFlag);                                   // 0x14009bb80
CPerson* GetPlayerPersonLocal();                                  // 0x14009bde0
int GetPlayerPersonIDLocal();                                     // 0x14009be20
int ShowItemInfo(int eItem, const POINT* pPos, int nPriority);    // 0x1400b45b0
CFleet* GetFleet(int nId);                                        // 0x1400bbb60
int GetPlayerForceIdHelper();                                     // 0x1400c6090
BOOL CheckUnequipCabinQualify(EPerson ePerson, EPersonEquip eSlot); // 0x140115c70
void SortItems(EItem* paItems, int nCount);                       // 0x140121450
int GetCrtRandMod(int nMod);                                      // 0x140140ab0
const char* GetAbilityName(EAbility eAbility);                    // 0x1401c8980
EAbility GetSkillAbility(ESkill eSkill, int nSlot);               // 0x1401ca080
const char* GetSkillName(ESkill eSkill);                          // 0x1401ca360
SCabinKind* GetCabinKind(int eCabin);                             // 0x140069140
int GetPostCabin(int ePost);                                      // 0x140069180
int GetCabinPost(int eCabin);                                     // 0x140069320
const char* GetSupplyName(int eSupply);                           // 0x140230530
int GetMaxCabinsFromGrade(int eGrade);                            // 0x14023ef10
CFleetElement* GetFleetElement();                                 // 0x1402a7c30
CItemElement* GetItemElement();                                   // 0x1402a7e30
CWorldData* GetWorldData();                                       // 0x1402a8d50
int GetZodiacFromDate(int nMonth, int nDay);                      // 0x1402aef00
CSurface* CreateZodiacSurface(int nZodiac);                       // 0x1402aef90

// ============================================================================
// Enum increment helpers & template getters (COMDATs)
// ============================================================================

// FUNCTION: DK4HD 0x1401cee90
static ECabinKind& operator++(ECabinKind& e) {
    e = (ECabinKind)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401ceec0
static EItem& operator++(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401ceef0
static EPersonEquip& operator++(EPersonEquip& e) {
    e = (EPersonEquip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401cef20
static ESkill& operator++(ESkill& e) {
    e = (ESkill)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401df0e0
static EFleet& operator++(EFleet& e) {
    e = (EFleet)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401df110
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401df140
static EPerson& operator++(EPerson& e) {
    e = (EPerson)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401df170
static EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401df1a0
static EShipMast& operator++(EShipMast& e) {
    e = (EShipMast)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401df1d0
static ESupply& operator++(ESupply& e) {
    e = (ESupply)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401e0b30
static EItem& IncItemPlayer(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// Packed enum/storage helpers matching 16B COMDATs in original TU
template<typename E, typename S>
struct TPackedEnum {
    E Get() const { return (E)m_val; }
    S m_val;
};

template<typename E, typename S>
S PackEnum(const E& eVal) {
    return (S)eVal;
}

template<typename E, typename S>
E UnpackEnum(const S* p) {
    return (E)*p;
}

// Bitmask template matching CBitFlag<T, Storage>
template<typename T, typename S>
struct TBitFlag {
    static S MakeBit(T eBit) {
        return (S)(1 << eBit);
    }
    int Test(T eBit) const {
        return (int)(m_bits & MakeBit(eBit));
    }
    void Set(T eBit, BOOL bVal) {
        if (bVal) {
            m_bits |= MakeBit(eBit);
        } else {
            m_bits &= ~MakeBit(eBit);
        }
    }
    int Toggle(T eBit) {
        m_bits ^= MakeBit(eBit);
        return (int)(m_bits & MakeBit(eBit));
    }

    S m_bits;
};

// The byte-sized enum conversions have typed call sites in this translation unit.
template uint8_t PackEnum<EPerson, uint8_t>(const EPerson&);
template ECabinKind UnpackEnum<ECabinKind, uint8_t>(const uint8_t*);
template uint8_t PackEnum<ECabinKind, uint8_t>(const ECabinKind&);
template EWeather UnpackEnum<EWeather, uint8_t>(const uint8_t*);
template uint8_t PackEnum<EWeather, uint8_t>(const EWeather&);
template EPerson UnpackEnum<EPerson, uint8_t>(const uint8_t*);
template uint8_t PackEnum<ESeaArea, uint8_t>(const ESeaArea&);
template ESeaArea UnpackEnum<ESeaArea, uint8_t>(const uint8_t*);

// ============================================================================
// Part 1: PersonInformationView
// ============================================================================

// Forward declarations of local static helpers
static int GetCharaOffsetX(EPerson ePerson);
static int GetEquippableItems(EPersonEquip eEquip, EItem* paOut, EPerson eSelf);
static CPlayerFleetData* GetPlayerFleetLocal();
static BOOL IsItemForEquipSlot(EItem eItem, EPersonEquip eSlot);
static void SetHexagonVertex(SSimpleVertex* pVert, DWORD dwColor, const POINT* pCenter, const POINT* pTarget, int nVal);
static int GetPersonRoleSortOrder(EPerson ePerson);
static int GetPersonSortValue(EPerson ePerson, int nSortType);

// FUNCTION: DK4HD 0x1401cc640
CHexagonSprite::CHexagonSprite()
    : CSolidSprite()
{
}

// FUNCTION: DK4HD 0x1401ce970
CHexagonSprite::~CHexagonSprite()
{
}

// FUNCTION: DK4HD 0x1401d7650
BOOL CHexagonSprite::DrawSolid(CRenderTarget* pTgt)
{
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
        pTgt->SetClipRect(&rcDest);
        BOOL bRet = DrawBody(pTgt);
        pTgt->SetClipRect(NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401d77a0
BOOL CHexagonSprite::DrawBody(CRenderTarget* pTgt)
{
    BOOL bRet = pTgt->DrawPrimitive(5, 0, &m_aVerts[0], 8);
    return bRet;
}

// FUNCTION: DK4HD 0x1401dbc90
static void SetHexagonVertex(SSimpleVertex* pVert, DWORD dwColor, const POINT* pCenter, const POINT* pTarget, int nVal)
{
    if (pTarget) {
        pVert->x = (float)((pCenter->x * (100 - nVal) + pTarget->x * nVal) / 100);
        pVert->y = (float)((pCenter->y * (100 - nVal) + pTarget->y * nVal) / 100);
    } else {
        pVert->x = (float)pCenter->x;
        pVert->y = (float)pCenter->y;
    }
    pVert->z = 1.0f;
    pVert->color = dwColor;
    pVert->u = 0.0f;
    pVert->v = 0.0f;
}

// FUNCTION: DK4HD 0x1401d9790
void CHexagonSprite::SetPerson(CPerson* pPerson)
{
    EAbility aeHexagonAbility[6] = {
        (EAbility)0, (EAbility)4, (EAbility)3,
        (EAbility)5, (EAbility)2, (EAbility)1
    };
    RECT rc = ScaleRect(MakeRectWH(1439, 102, 208, 188), TRUE);
    POINT ptCenter = GetRectTopLeft(rc) + (GetRectSize(rc) / 2);
    SIZE size;
    size.cx = GetRectWidth(rc) * 16 / 83;
    size.cy = GetRectHeight(rc) / 2;

    POINT aptAbility[6] = {
        { rc.left + size.cx, rc.top },
        { rc.right - size.cx, rc.top },
        { rc.right, rc.top + size.cy },
        { rc.right - size.cx, rc.bottom },
        { rc.left + size.cx, rc.bottom },
        { rc.left, rc.top + size.cy }
    };

    if (g_DisplayManager.Is3D()) {
        DWORD aiAbilityColor[6] = {
            MakeColor(0xFF, 0x00, 0xFF, 0xB0),
            MakeColor(0xFF, 0x00, 0x00, 0xB0),
            MakeColor(0xFF, 0xFF, 0x00, 0xB0),
            MakeColor(0x00, 0xFF, 0x00, 0xB0),
            MakeColor(0x00, 0xFF, 0xFF, 0xB0),
            MakeColor(0x00, 0x00, 0xFF, 0xB0)
        };

        SetHexagonVertex(&m_aVerts[0], MakeColor(0xFF, 0xFF, 0xFF, 0xFF), &ptCenter, NULL, 0);
        for (int i = 0; i < 6; ++i) {
            SetHexagonVertex(&m_aVerts[i + 1], aiAbilityColor[i], &ptCenter, &aptAbility[i], pPerson->GetAbility(aeHexagonAbility[i]));
        }
    } else {
        SetHexagonVertex(&m_aVerts[0], MakeColor(0xFF, 0xFF, 0x00, 0xD0), &ptCenter, NULL, 0);
        for (int i = 0; i < 6; ++i) {
            SetHexagonVertex(&m_aVerts[i + 1], MakeColor(0xFF, 0xFF, 0x00, 0xD0), &ptCenter, &aptAbility[i], pPerson->GetAbility(aeHexagonAbility[i]));
        }
    }
    m_aVerts[7] = m_aVerts[1];
}

// FUNCTION: DK4HD 0x1401d9e30
void CHexagonSprite::Attach(int nPriority)
{
    m_rcBound.left = 0;
    m_rcBound.top = 0;
    m_rcBound.right = g_Config.m_nScreenWidth;
    m_rcBound.bottom = g_Config.m_nScreenHeight;
    CSprite::Attach((DWORD)nPriority);
}

// FUNCTION: DK4HD 0x1401dc250
void CHexagonSprite::Detach()
{
    CSprite::Detach();
}

// CItemButton::CItemButton (0x1401cc6a0) is compiler-generated default ctor

// FUNCTION: DK4HD 0x1401db0d0
void CItemButton::OnMouseOver(BOOL bOver)
{
    CButton::OnMouseOver(bOver);
    if (bOver) {
        EPersonEquip eEquip = (EPersonEquip)(GetId() - 0x2D);
        const char* pszText = "\x91\x95\x94\xf5\x83""A\x83""C\x83""e\x83\x80";
        switch (eEquip) {
        case 0:
            pszText = "\x91\x95\x94\xf5\x95\x90\x8a\xed";
            break;
        case 1:
            pszText = "\x91\x95\x94\xf5\x96h\x8b\xef";
            break;
        }
        DWORD dwColor = 0;
        CPersonInformationView* pParent = dynamic_cast<CPersonInformationView*>(GetParent());
        if (pParent) {
            CPerson* pPerson = GetPerson(pParent->GetPersonID());
            if (pPerson) {
                EItem eItem = pPerson->GetEquipItemID(eEquip);
                if (eItem != (EItem)0xE8) {
                    SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
                    if (sItemOwner.m_eType == 2) {
                        pszText = GetItem(eItem)->GetName();
                        if (!GetItemElement()->CanPersonEquip(eItem, (EPerson)sItemOwner.m_nID)) {
                            dwColor = 0xFF;
                        }
                    }
                }
            }
        }
        PIV_BALLOON()->Show(pszText, GetScreenPos(), 0, dwColor, -4, NULL);
    } else {
        PIV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x1401cc830
CItemEquipView::CItemEquipView(EPerson ePerson)
    : CItemInformationView(TRUE)
{
    m_ePerson = ePerson;
}

// FUNCTION: DK4HD 0x1401d7840
void CItemEquipView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    (void)pParam;
    EItem eItem = GetCurItemID();
    CItem* pItem = GetCurItem();
    BOOL bChanged = FALSE;

    switch (nId) {
    case 0:
        if (g_Dk4Game.GetScenario() == 0) {
            ShowPersonMessageId(GetPerson(0x57), (int)eItem + 0xEA7);
        } else {
            ShowPersonMessageId(GetPerson(0x58), (int)eItem + 0xEA7);
        }
        bChanged = TRUE;
        break;
    case 2:
        switch (pItem->GetKind()) {
        case 2:
        case 3:
        case 4:
            pItem->ChangeOwner(m_ePerson, 6, FALSE);
            bChanged = TRUE;
            break;
        }
        break;
    case 3: {
        SItemOwner sItemOwner = pItem->GetOwner();
        switch (sItemOwner.m_eType) {
        case 2:
            if (CheckUnequipCabinQualify((EPerson)sItemOwner.m_nID, GetPerson(sItemOwner.m_nID)->FindEquippedItem(eItem))) {
                pItem->ChangeOwner((EItemOwnerType)0, 6, FALSE);
                bChanged = TRUE;
            }
            break;
        }
        break;
    }
    default:
        EndModal(nId, TRUE);
        break;
    }

    if (bChanged) {
        ChangePage();
    }
}

// FUNCTION: DK4HD 0x1401cca50
CPersonInfoButton::CPersonInfoButton(CSelectCharaSprite* pOwner)
    : CPushButton()
{
    m_pOwner = pOwner;
}

// FUNCTION: DK4HD 0x1401db420
void CPersonInfoButton::OnMouseOver(BOOL bOver)
{
    CButton::OnMouseOver(bOver);
    if (m_pOwner) {
        if (bOver) {
            const char* pszText = m_pOwner->GetBalloonText((int)(GetId() - 6));
            if (pszText) {
                PIV_BALLOON()->Show(pszText, GetScreenPos(), 0, 0, -4, NULL);
            }
        } else {
            PIV_BALLOON()->Hide();
        }
    }
}

// FUNCTION: DK4HD 0x1401ce900
CSkillView::CSkillView()
    : CRectView()
{
}

// FUNCTION: DK4HD 0x1401db6b0
void CSkillView::OnMouseOver(BOOL bOver)
{
    if (bOver) {
        ESkill eSkill = (ESkill)(GetId() - 0x22);
        EAbility eAbility0 = GetSkillAbility(eSkill, 0);
        EAbility eAbility1 = GetSkillAbility(eSkill, 1);
        const char* pszText = g_RingStrBuf.Format("\x81u%s\x81\x95%s\x81v",
            GetAbilityName(eAbility0), GetAbilityName(eAbility1));
        CPoint posBalloon = GetScreenPos();
        PIV_BALLOON()->Show(pszText, posBalloon, 0, 0, -4, NULL);
    } else {
        PIV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x1401ce6e0
CSkillValView::CSkillValView()
    : CSurfaceSpriteView()
{
    m_pszName = NULL;
    m_nVal = 0;
}

// FUNCTION: DK4HD 0x1401d3ae0
BOOL CSkillValView::Create(const char* pszName, int nVal, const POINT& ptPos,
                           intptr_t nId, int nPriority, CView* pParent)
{
    m_pszName = pszName;
    m_nVal = nVal;
    BOOL bRet = LoadFromFile("InfoBox2.dk4", 5, 0, 0);
    POINT size = ScalePoint(POINT{ 28, 42 }, TRUE);
    RECT rcArea = MakeRectWH(ptPos.x - size.x / 2, ptPos.y, size.x, size.y);
    if (bRet) {
        CSurfaceBase_SetColorKeyPoint(this, &c_ptColorKey, -1);
        bRet = CModelFlatSpriteView::Create(nPriority, rcArea, nId, pParent);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1401daea0
BOOL CSkillValView::OnFocus(BOOL bFocus)
{
    OnMouseOver(bFocus);
    if (bFocus) {
        PIV_FOCUS_MARKER()->ShowType(GetScreenRect(), 0, static_cast<CView*>(this), 0x259);
    } else {
        PIV_FOCUS_MARKER()->Release();
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401db590
void CSkillValView::OnMouseOver(BOOL bOver)
{
    if (bOver) {
        const char* pszText = g_RingStrBuf.Format("%s\n%s", m_pszName, LongToString(m_nVal));
        PIV_BALLOON()->Show(pszText, GetScreenPos(), 3, 0, -4, NULL);
    } else {
        PIV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x1401ccc00
CPersonInformationView::CPersonInformationView(BOOL bEnableEquip)
    : CView()
    , m_aPos{
        { 44, 15 }, { 330, 180 }, { 1438, 101 }, { 1355, 69 },
        { 1640, 71 }, { 1669, 169 }, { 1638, 278 }, { 1350, 278 },
        { 1318, 169 }, { 786, 247 }, { 872, 247 }, { 958, 247 },
        { 1044, 247 }, { 1132, 247 }, { 962, 136 }, { 962, 195 },
        { 1159, 127 }, { 1159, 187 }, { 1668, 491 }, { 392, 69 },
        { 450, 138 }, { 538, 196 }, { 673, 196 }, { 446, 190 },
        { 465, 255 }, { 618, 255 }, { 354, 339 }, { 480, 343 },
        { 592, 341 }, { 600, 346 }, { 87, 69 }, { 52, 36 },
        { 464, 331 }, { 966, 331 }, { 1474, 331 }, { 464, 385 },
        { 464, 437 }, { 464, 491 }
    }
    , m_aSize{
        { 1832, 564 }, { 112, 112 }, { 210, 190 }, { 96, 32 },
        { 96, 32 }, { 96, 32 }, { 96, 32 }, { 96, 32 },
        { 98, 32 }, { 76, 76 }, { 76, 76 }, { 76, 76 },
        { 76, 76 }, { 76, 76 }, { 170, 32 }, { 170, 32 },
        { 52, 52 }, { 52, 52 }, { 168, 64 }, { 836, 32 },
        { 312, 31 }, { 62, 23 }, { 62, 23 }, { 54, 32 },
        { 96, 32 }, { 58, 32 }, { 100, 32 }, { 70, 24 },
        { 220, 30 }, { 28, 42 }, { 230, 294 }, { 300, 362 },
        { 374, 48 }, { 374, 48 }, { 374, 48 }, { 374, 48 },
        { 374, 48 }, { 374, 48 }
    }
{
    m_pFrameSprite = NULL;
    m_pChara = NULL;
    m_bEnableEquip = bEnableEquip;
    m_pBgSprite = NULL;
    m_pTextSprite = NULL;
    m_pHexSprite = NULL;
    m_pBarRawSurf = NULL;
    m_pBarTotalSurf = NULL;
    m_ePerson = (EPerson)0xEC;
    m_pCloseBtn = NULL;

    for (ESkill eSkill = (ESkill)0; eSkill < NUM_SKILL; ++eSkill) {
        m_apSkillView[eSkill] = NULL;
    }
    for (EPersonEquip eEquip = (EPersonEquip)0; eEquip < NUM_PERSONEQUIP; ++eEquip) {
        m_apItemBtn[eEquip] = NULL;
    }
    for (int i = 0; i < 18; ++i) {
        m_apSkillValView[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1401cea90
CPersonInformationView::~CPersonInformationView()
{
}

// FUNCTION: DK4HD 0x1401d8ad0
static int GetCharaOffsetX(EPerson ePerson)
{
    switch (ePerson) {
    case 1:
    case 14:
    case 15:
    case 17:
    case 22:
        return -8;
    case 7:
    case 21:
        return 8;
    case 11:
    case 12:
    case 20:
        return 4;
    case 23:
        return 16;
    case 19:
    case 24:
        return -16;
    case 36:
        return -4;
    case 30:
        if (!GetItem(0x14)->IsOwnedByPlayer()) {
            return -8;
        }
        break;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401cfc10
void CPersonInformationView::ChangePerson(EPerson ePerson)
{
    m_ePerson = ePerson;
    if (m_apSkillValView[5]) {
        if (GetPerson(m_ePerson)->IsPlayer()) {
            m_apSkillValView[5]->Open();
        } else {
            m_apSkillValView[5]->Close();
        }
    }

    if (m_pChara) {
        m_pChara->Destroy();
        delete m_pChara;
        m_pChara = NULL;
    }

    POINT pos = m_ptBase + ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
    int nCharaId = PersonIDToCharaID(m_ePerson);
    m_pChara = new CCharacter();
    if (ePerson == (EPerson)0x42) {
        nCharaId = 0x35;
    }
    m_pChara->Create(nCharaId, m_pTextSprite->GetPriority() + 1);
    if (nCharaId < 0x27) {
        pos.x += GetCharaOffsetX(m_ePerson);
        m_pChara->SetAction(0xC);
    }
    m_pChara->ShowAt(pos);
}

// FUNCTION: DK4HD 0x1401d3d30
void CPersonInformationView::CreateSkillVal(int nSkillIdx, const char* pszName, int nVal,
                                            int* pnSkillValIndex, int nPriority)
{
    CPoint pos = m_apSkillView[nSkillIdx]->GetScreenPos();
    pos += m_ptBase;
    pos.x += ScalePoint(m_aPos[28] - m_aPos[32], TRUE).x;
    pos.x += ScalePoint(m_aSize[28], TRUE).x * nVal / 500;
    pos.y += ScalePoint(m_aPos[29] - m_aPos[32], TRUE).y;

    m_apSkillValView[*pnSkillValIndex] = new CSkillValView();
    m_apSkillValView[*pnSkillValIndex]->Create(pszName, nVal, pos, *pnSkillValIndex + 0x33, nPriority, this);
    m_apSkillValView[*pnSkillValIndex]->Open();
    ++(*pnSkillValIndex);
}

// FUNCTION: DK4HD 0x1401d0080
BOOL CPersonInformationView::Create(EPerson ePerson, int nPriority)
{
    m_ePerson = ePerson;
    BOOL bRet = CView::Create(0, NULL);
    if (bRet) {
        m_pBgSprite = new CSurfaceSprite();
        m_ptBase = ScalePoint(m_aPos[0], TRUE);
        POINT size = ScalePoint(m_aSize[0], TRUE);
        m_pBgSprite->LoadFromFile("InfoBox2.dk4", 1, 0, 0);
        m_pBgSprite->Attach(MakeRectSize(m_ptBase, size), nPriority, NULL);

        m_pTextSprite = new CSurfaceSprite();
        m_pTextSprite->Create((const CSize*)&size);
        CSurface_FillRectColor(m_pTextSprite, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pTextSprite, &c_ptColorKey, -1);
        m_pTextSprite->Attach(MakeRectSize(m_ptBase, size), nPriority, NULL);

        m_pHexSprite = new CHexagonSprite();
        m_pHexSprite->Attach(nPriority);

        POINT pos = m_ptBase + ScalePoint(m_aPos[2] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[2], TRUE);
        RECT rc = MakeRectSize(pos, size);
        m_pFrameSprite = new CSurfaceSprite();
        m_pFrameSprite->LoadFromFile("InfoBox2.dk4", 0x3D, 0, 0);
        m_pFrameSprite->Attach(rc, nPriority, NULL);

        m_pBarRawSurf = new CSurface();
        m_pBarRawSurf->LoadFromFile("InfoBox2.dk4", 3, 0, 0);
        CSurfaceBase_SetColorKeyPoint(m_pBarRawSurf, &c_ptColorKey, -1);

        m_pBarTotalSurf = new CSurface();
        m_pBarTotalSurf->LoadFromFile("InfoBox2.dk4", 4, 0, 0);
        CSurfaceBase_SetColorKeyPoint(m_pBarTotalSurf, &c_ptColorKey, -1);

        int posX[3] = {
            ScalePoint(m_aPos[32] - m_aPos[0], TRUE).x,
            ScalePoint(m_aPos[33] - m_aPos[0], TRUE).x,
            ScalePoint(m_aPos[34] - m_aPos[0], TRUE).x
        };
        int posY[4] = {
            ScalePoint(m_aPos[32] - m_aPos[0], TRUE).y,
            ScalePoint(m_aPos[35] - m_aPos[0], TRUE).y,
            ScalePoint(m_aPos[36] - m_aPos[0], TRUE).y,
            ScalePoint(m_aPos[37] - m_aPos[0], TRUE).y
        };

        {
            POINT size = ScalePoint(m_aSize[32], TRUE);
            POINT dist = ScalePoint(m_aPos[35] - m_aPos[32], TRUE);
            (void)dist;
            for (ESkill eSkill = (ESkill)0; eSkill < NUM_SKILL; ++eSkill) {
                RECT rc = MakeRectWH(posX[eSkill % 3], posY[eSkill / 3], size.x, size.y);
                m_apSkillView[eSkill] = new CSkillView();
                m_apSkillView[eSkill]->Create(rc, eSkill + 0x22, this);
                m_apSkillView[eSkill]->Open();
            }
        }

        ChangePerson(m_ePerson);

        CPerson* pPerson = GetPerson(m_ePerson);
        if (pPerson->IsPlayerForce()) {
            int nSkillValIndex = 0;
            for (ECabinKind eCabinKind = (ECabinKind)0; eCabinKind < (ECabinKind)0x17; ++eCabinKind) {
                SCabinKind* pCabin = GetCabinKind(eCabinKind);
                int nSkill = pCabin->GetSkill();
                if (nSkill != 0xB) {
                    CreateSkillVal(nSkill, pCabin->GetName(), pCabin->GetPrice(), &nSkillValIndex, nPriority);
                }
            }
            CreateSkillVal(1, "\x8a\xcd\x92\xb7", 0x50, &nSkillValIndex, nPriority);
            CreateSkillVal(1, "\x92n\x95\xfb\x92\xf1\x93\xc2", 0x96, &nSkillValIndex, nPriority);

            for (EPersonEquip eEquip = (EPersonEquip)0; eEquip < NUM_PERSONEQUIP; ++eEquip) {
                POINT pos = m_ptBase + ScalePoint(m_aPos[eEquip + 9] - m_aPos[0], TRUE);
                POINT size = ScalePoint(m_aSize[eEquip + 9], TRUE);
                RECT rc = MakeRectSize(pos, size);
                m_apItemBtn[eEquip] = new CItemButton;
                m_apItemBtn[eEquip]->Create(rc, eEquip + 0x2D, this);
                m_apItemBtn[eEquip]->Open();
            }
        }

        m_pCloseBtn = new CStandardGraphicalButton();
        {
            POINT pos = m_ptBase + ScalePoint(m_aPos[18] - m_aPos[0], TRUE);
            POINT size = ScalePoint(m_aSize[18], TRUE);
            RECT rc = MakeRectSize(pos, size);
            m_pCloseBtn->Create(nPriority, rc, 1, this, "InfoBox.dk4", 0x3B, "\x95\xc2\x82\xb6\x82\xe9", 1, NULL, 0);
            m_pCloseBtn->Open();
        }

        DrawContents();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1401d40e0
void CPersonInformationView::Release()
{
    if (m_pBgSprite) {
        m_pBgSprite->Release();
        m_pBgSprite->Detach();
        delete m_pBgSprite;
        m_pBgSprite = NULL;
    }
    if (m_pTextSprite) {
        m_pTextSprite->Release();
        m_pTextSprite->Detach();
        delete m_pTextSprite;
        m_pTextSprite = NULL;
    }
    if (m_pFrameSprite) {
        m_pFrameSprite->Release();
        m_pFrameSprite->Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    if (m_pHexSprite) {
        m_pHexSprite->Detach();
        delete m_pHexSprite;
        m_pHexSprite = NULL;
    }
    if (m_pChara) {
        m_pChara->Destroy();
        delete m_pChara;
        m_pChara = NULL;
    }
    if (m_pBarRawSurf) {
        m_pBarRawSurf->Release();
        delete m_pBarRawSurf;
        m_pBarRawSurf = NULL;
    }
    if (m_pBarTotalSurf) {
        m_pBarTotalSurf->Release();
        delete m_pBarTotalSurf;
        m_pBarTotalSurf = NULL;
    }
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x1401d4ec0
void CPersonInformationView::DrawContents()
{
    CSurface_FillRectColor(m_pTextSprite, NULL, 0xFF00FF);
    CPerson* pPerson = GetPerson(m_ePerson);
    POINT pos;
    POINT size;
    RECT rc;
    const char* pszText;
    CSurfaceTextArea cWriter(m_pTextSprite);

    cWriter.SetFontSize(&(const CSize&)ScalePoint(POINT{ 16, 32 }, TRUE));
    cWriter.SetTextColor(0xFFEAEAEA);

    pos = ScalePoint(m_aPos[23] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[23], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.SetPos(pos);
    cWriter.DrawTextCenter("HP", FALSE, ZERO_CPOINT, NULL);

    pos = ScalePoint(m_aPos[24] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[24], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.SetPos(pos);
    cWriter.DrawTextCenter("\x83\x8c\x83x\x83\x8b", FALSE, ZERO_CPOINT, NULL);

    const char* szBufHexagon[6] = {
        "\x91\xcc\x97\xcd",
        "\x90\xb8\x90_",
        "\x92m\x97\xcd",
        "\x89^\x90\xa8",
        "\x96\xa3\x97\xcd",
        "\x95q\x8f\xb7"
    };
    for (int i = 0; i < 6; ++i) {
        pos = ScalePoint(m_aPos[i + 3] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[i + 3], TRUE);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        cWriter.DrawTextCenter(szBufHexagon[i], FALSE, ZERO_CPOINT, NULL);
    }

    const char* szBufSkill[10] = {
        "\x90\xb6\x96\xbd\x97\xcd",
        "\x93\x9d\x97\xa6\x97\xcd",
        "\x91\x80\x91""D\x8fp",
        "\x91\xaa\x97\xca\x8fp",
        "\x89\xef\x8cv\x8fp",
        "\x8c\x95\x93\xac\x8fp",
        "\x96\xbd\x92\x86\x97\xa6",
        "\x90\xe0\x93\xbe\x97\xcd",
        "\x96""d\x97\xaa\x8fp",
        "\x8a\xcf\x8e@\x97\xcd"
    };
    for (ESkill eSkill = (ESkill)0; eSkill < NUM_SKILL; ++eSkill) {
        pos = m_apSkillView[eSkill]->GetScreenPos() + ScalePoint(m_aPos[26] - m_aPos[32], TRUE);
        size = ScalePoint(m_aSize[26], TRUE);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        cWriter.DrawTextCenter(szBufSkill[eSkill], FALSE, ZERO_CPOINT, NULL);
    }

    pos = ScalePoint(m_aPos[30] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[30], TRUE);
    rc = MakeRectSize(pos, size);
    CSurface* pFaceSurf = pPerson->CreateFaceSurface();
    m_pTextSprite->CopyFrom(pFaceSurf, &rc, NULL);
    if (pFaceSurf) {
        pFaceSurf->Release();
        delete pFaceSurf;
        pFaceSurf = NULL;
    }

    pos = ScalePoint(m_aPos[31] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[31], TRUE);
    rc = MakeRectSize(pos, size);
    m_pTextSprite->LoadG1TEx("FirstGrp.dk4", 0x17, &rc, NULL, 0, 0);

    pos = ScalePoint(m_aPos[19] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[19], TRUE);
    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    const char* pszLastName = pPerson->GetFamilyName();
    if (pszLastName) {
        pszText = g_RingStrBuf.Format("%s\x81""E%s", pPerson->GetFirstAndMiddleName(), pszLastName);
        cWriter.DrawTextCenter(pszText, FALSE, ZERO_CPOINT, NULL);
    } else {
        cWriter.DrawTextCenter(pPerson->GetFirstAndMiddleName(), FALSE, ZERO_CPOINT, NULL);
    }

    pos = ScalePoint(m_aPos[20] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[20], TRUE);
    cWriter.SetFontSize(&(const CSize&)ScalePoint(POINT{ 13, 26 }, TRUE));
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextCenter(pPerson->GetRoleName(TRUE), FALSE, ZERO_CPOINT, NULL);

    pos = ScalePoint(m_aPos[21] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[21], TRUE);
    cWriter.SetFontSize(&(const CSize&)ScalePoint(POINT{ 14, 28 }, TRUE));
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    pszText = g_RingStrBuf.Format("%s", LongToString(pPerson->GetHP()));
    cWriter.DrawTextCenter(pszText, FALSE, ZERO_CPOINT, NULL);

    pos = ScalePoint(m_aPos[22] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[22], TRUE);
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    pszText = g_RingStrBuf.Format("%s", LongToString(pPerson->GetMaxHP()));
    cWriter.DrawTextCenter(pszText, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint(m_aPos[14] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[14], TRUE);
    cWriter.SetFontSize(&(const CSize&)ScalePoint(POINT{ 16, 32 }, TRUE));
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawText(pPerson->GetConditionName(), FALSE, NULL);

    pos = ScalePoint(m_aPos[15] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[15], TRUE);
    cWriter.SetPos(pos);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawText(pPerson->GetMoodName(), FALSE, NULL);

    pos = ScalePoint(m_aPos[25] - m_aPos[0], TRUE);
    cWriter.SetPos(pos);
    cWriter.Printf("%s", LongToString(pPerson->GetTotalLevel()));

    cWriter.SetFontSize(&(const CSize&)ScalePoint(POINT{ 12, 24 }, TRUE));
    for (ESkill eSkill = (ESkill)0; eSkill < NUM_SKILL; ++eSkill) {
        pos = m_apSkillView[eSkill]->GetScreenPos() + ScalePoint(m_aPos[27] - m_aPos[32], TRUE);
        size = ScalePoint(m_aSize[27], TRUE);
        cWriter.SetPos(pos);
        cWriter.SetRect(MakeRectSize(pos, size));
        pszText = g_RingStrBuf.Format("%s", LongToString(pPerson->GetSkill(eSkill)));
        cWriter.DrawTextCenter(pszText, FALSE, ZERO_CPOINT, NULL);

        pos = m_apSkillView[eSkill]->GetScreenPos() + ScalePoint(m_aPos[28] - m_aPos[32], TRUE);
        size = ScalePoint(m_aSize[28], TRUE);

        int nW = pPerson->GetSkill(eSkill) * size.x / 500;
        RECT rcDest = MakeRectSize(pos, *(const POINT*)&MakeSize(nW, size.y));
        RECT rcSrc = MakeRectLTRB(0, 0, nW, size.y);
        m_pTextSprite->CopyFrom(m_pBarTotalSurf, &rcDest, &rcSrc);

        nW = pPerson->GetSkillRaw(eSkill, TRUE) * size.x / 500;
        rcDest = MakeRectSize(pos, *(const POINT*)&MakeSize(nW, size.y));
        rcSrc = MakeRectLTRB(0, 0, nW, size.y);
        m_pTextSprite->CopyFrom(m_pBarRawSurf, &rcDest, &rcSrc);
    }

    for (EPersonEquip eEquip = (EPersonEquip)0; eEquip < NUM_PERSONEQUIP; ++eEquip) {
        EItem eItem = pPerson->GetEquipItemID(eEquip);
        if (eItem != (EItem)0xE8) {
            pos = ScalePoint(m_aPos[eEquip + 9] - m_aPos[0], TRUE);
            size = ScalePoint(m_aSize[eEquip + 9], TRUE);
            rc = MakeRectSize(pos, size);
            CSurface* pItemSurf = GetItem(eItem)->CreateSurface32();
            m_pTextSprite->CopyFrom(pItemSurf, &rc, NULL);
            if (pItemSurf) {
                pItemSurf->Release();
                delete pItemSurf;
                pItemSurf = NULL;
            }
        }
    }

    CSurface* pZodiacSurf = CreateZodiacSurface(pPerson->GetZodiac());
    pos = ScalePoint(m_aPos[16] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[16], TRUE);
    rc = MakeRectSize(pos, size);
    m_pTextSprite->CopyFrom(pZodiacSurf, &rc, NULL);
    if (pZodiacSurf) {
        pZodiacSurf->Release();
        delete pZodiacSurf;
        pZodiacSurf = NULL;
    }

    int nSex = static_cast<int>(pPerson->GetSex());
    if (pPerson->GetID() == (EPerson)0xB && !CheckEventFlag(9)) {
        nSex = 0;
    }
    CSurface* pSexSurf = new CSurface();
    pSexSurf->LoadFromFile("IconJP.dk4", nSex + 0xF, 0, 0);
    pos = ScalePoint(m_aPos[17] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[17], TRUE);
    rc = MakeRectSize(pos, size);
    m_pTextSprite->CopyFrom(pSexSurf, &rc, NULL);
    if (pSexSurf) {
        pSexSurf->Release();
        delete pSexSurf;
        pSexSurf = NULL;
    }

    m_pTextSprite->Invalidate();
    m_pHexSprite->SetPerson(pPerson);
}

// FUNCTION: DK4HD 0x1401d9f30
static BOOL IsItemForEquipSlot(EItem eItem, EPersonEquip eSlot)
{
    switch (GetItem(eItem)->GetKind()) {
    case 2:
        return eSlot == 0;
    case 3:
        return eSlot == 1;
    case 4:
        return (eSlot >= 2 && eSlot < 5);
    default:
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x1401d8cc0
static int GetEquippableItems(EPersonEquip eEquip, EItem* paOut, EPerson eSelf)
{
    int nTotal = 0;
    for (EItem eItem = (EItem)0; eItem < (EItem)0xE7; ++eItem) {
        if (IsItemForEquipSlot(eItem, eEquip)) {
            SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
            if (sItemOwner.m_eType == 0) {
                paOut[nTotal++] = eItem;
            }
        }
    }
    for (EItem eItem = (EItem)0; eItem < (EItem)0xE7; ++eItem) {
        SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
        if (sItemOwner.m_eType == 2 && IsItemForEquipSlot(eItem, eEquip)) {
            EPerson eOwner = (EPerson)sItemOwner.m_nID;
            if (eOwner != eSelf && GetPerson(eOwner)->IsInPlayerMainFleet()) {
                paOut[nTotal++] = eItem;
            }
        }
    }
    DeleteDeliverItem(paOut, &nTotal);
    SortItems(paOut, nTotal);
    return nTotal;
}

// FUNCTION: DK4HD 0x1401d7b90
void CPersonInformationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    (void)pParam;
    if (nId >= 0x2D && nId < 0x32) {
        if (!m_bEnableEquip) {
            return;
        }
        CPerson* pPerson = GetPerson(m_ePerson);
        int nPriority = m_pTextSprite->GetPriority() + 2;
        EPersonEquip eEquip = (EPersonEquip)(nId - 0x2D);
        EItem eItem = pPerson->GetEquipItemID(eEquip);
        BOOL bChanged = FALSE;
        if (eItem != (EItem)0xE8) {
            ShowItemInfo(eItem, NULL, nPriority);
            bChanged = TRUE;
        } else {
            EItem aeItem[0xE7];
            int nCount = GetEquippableItems(eEquip, aeItem, pPerson->GetID());
            if (nCount > 0) {
                int eItemTag = 7;
                eItem = SelectItem(aeItem, nCount, &eItemTag, 0, nPriority, FALSE);
                if (eItem != (EItem)0xE8) {
                    SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
                    BOOL bCanEquip = TRUE;
                    if (sItemOwner.m_eType == 2) {
                        if (!CheckUnequipCabinQualify((EPerson)sItemOwner.m_nID, GetPerson(sItemOwner.m_nID)->FindEquippedItem(eItem))) {
                            bCanEquip = FALSE;
                        }
                    }
                    if (bCanEquip) {
                        DoItemInformation(eItem, NULL, nPriority);
                        if (ShowYesNoNarrationId(0x15F)) {
                            GetItem(eItem)->ChangeOwner(pPerson->GetID(), 6, FALSE);
                            bChanged = TRUE;
                        }
                    }
                }
            } else {
                ShowNarrationMessageId(0x15E);
            }
        }
        if (bChanged) {
            DrawContents();
            m_pTextSprite->Invalidate();
        }
    } else if (nId == 1) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x1401d94f0
void CPersonInformationView::Hide()
{
    m_pChara->SetVisible(FALSE);
    for (int i = 0; i < 10; ++i) {
        if (m_apSkillView[i]) {
            m_apSkillView[i]->Close();
        }
    }
    for (int i = 0; i < 5; ++i) {
        if (m_apItemBtn[i]) {
            m_apItemBtn[i]->Close();
        }
    }
    for (int i = 0; i < 18; ++i) {
        if (m_apSkillValView[i]) {
            m_apSkillValView[i]->Close();
        }
    }
    m_pBgSprite->SetVisible(FALSE);
    m_pTextSprite->SetVisible(FALSE);
    m_pHexSprite->SetVisible(FALSE);
    m_pFrameSprite->SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x1401dbdc0
void CPersonInformationView::Show()
{
    m_pChara->SetVisible(TRUE);
    for (int i = 0; i < 10; ++i) {
        if (m_apSkillView[i]) {
            m_apSkillView[i]->Open();
        }
    }
    for (int i = 0; i < 5; ++i) {
        if (m_apItemBtn[i]) {
            m_apItemBtn[i]->Open();
        }
    }
    for (int i = 0; i < 18; ++i) {
        if (m_apSkillValView[i]) {
            m_apSkillValView[i]->Open();
        }
    }
    m_pBgSprite->SetVisible(TRUE);
    m_pTextSprite->SetVisible(TRUE);
    m_pHexSprite->SetVisible(TRUE);
    m_pFrameSprite->SetVisible(TRUE);
}

// FUNCTION: DK4HD 0x1401cd940
CPersonSortView::CPersonSortView()
    : CSurfaceSpriteView()
    , m_aPos{
        { 669, 231 }, { 816, 250 }, { 772, 351 }, { 952, 351 },
        { 772, 419 }, { 952, 419 }, { 772, 487 }, { 952, 487 },
        { 772, 556 }, { 952, 556 }, { 772, 624 }, { 952, 624 },
        { 772, 692 }, { 952, 692 }, { 865, 814 }
    }
    , m_aSize{
        { 570, 708 }, { 276, 32 }, { 174, 66 }, { 174, 66 },
        { 174, 66 }, { 174, 66 }, { 174, 66 }, { 174, 66 },
        { 174, 66 }, { 174, 66 }, { 174, 66 }, { 174, 66 },
        { 174, 66 }, { 174, 66 }, { 174, 66 }
    }
{
    for (int i = 0; i < 13; ++i) {
        m_apBtn[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1401ceaf0
CPersonSortView::~CPersonSortView()
{
}

// FUNCTION: DK4HD 0x1401d9460
const char* CPersonSortView::GetSortName(int nIdx)
{
    if (nIdx == 0) {
        return "\x92S\x93\x96";
    } else if (nIdx == 1) {
        return "\x83\x8c\x83x\x83\x8b";
    } else if (nIdx >= 2 && nIdx < 12) {
        return GetSkillName((ESkill)(nIdx - 2));
    } else {
        return "\x83L\x83\x83\x83\x93\x83Z\x83\x8b";
    }
}

// FUNCTION: DK4HD 0x1401d1820
BOOL CPersonSortView::Create(int nPriority)
{
    POINT pos = ScalePoint(m_aPos[0], TRUE);
    POINT size = ScalePoint(m_aSize[0], TRUE);
    if (CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), -1, NULL)) {
        LoadG1TEx("InfoBox2.dk4", 0x3F, NULL, NULL, 0, 0);
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(&(const CSize&)ScalePoint(POINT{ 16, 32 }, TRUE));
        cWriter.SetTextColor(0xFFB0E2F5);
        pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[1], TRUE);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.DrawTextCenter("\x83\\\x81[\x83g", FALSE, ZERO_CPOINT, NULL);
        cWriter.InitArea();

        for (int i = 0; i < 13; ++i) {
            pos = ScalePoint(m_aPos[i + 2] - m_aPos[0], TRUE);
            size = ScalePoint(m_aSize[i + 2], TRUE);
            m_apBtn[i] = new CStandardGraphicalButton();
            int nGfxIdx = (i == 12) ? 0x65 : 0x1D;
            m_apBtn[i]->Create(nPriority, MakeRectSize(pos, size), i, this, "InfoBox.dk4", nGfxIdx, GetSortName(i), 1, NULL, 0);
            m_apBtn[i]->Open();
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401d4790
void CPersonSortView::Release()
{
    CView::Release();
    DestroyChildren();
}

// FUNCTION: DK4HD 0x1401d8f20
CView* CPersonSortView::GetFirstFocusView()
{
    CView* pChild = GetChild(12);
    if (pChild) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x1401d8c10
CView* CPersonSortView::GetCancelView()
{
    CView* pChild = GetChild(12);
    if (pChild) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x1401d7ff0
void CPersonSortView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    (void)pParam;
    if (nId >= 0 && nId < 12) {
        g_Sound.PlaySe(0xF, 2, 1, 0.0f);
        EndModal(nId, TRUE);
    } else if (nId == 12) {
        g_Sound.PlaySe(0x10, 2, 1, 0.0f);
        EndModal(12, TRUE);
    }
}

// FUNCTION: DK4HD 0x1401cdfe0
CSelectCharaSprite::CSelectCharaSprite(int nSortType)
    : CSurfaceSprite()
    , m_aPos{
        { 591, 470 }, { 591, 578 }, { 631, 487 }, { 656, 582 },
        { 720, 494 }, { 656, 494 }, { 634, 792 }, { 779, 792 },
        { 1123, 792 }, { 957, 792 }
    }
    , m_aSize{
        { 709, 410 }, { 709, 410 }, { 112, 96 }, { 66, 94 },
        { 66, 94 }, { 66, 94 }, { 140, 46 }, { 140, 46 },
        { 140, 46 }, { 140, 46 }
    }
    , m_pePerson(NULL)
    , m_nPersonNum(0)
    , m_nSortType(nSortType)
    , m_nCurIndex(0)
    , m_CharaMgr()
{
    m_pCursorSprite = NULL;
    m_pSelectBtn = NULL;
    m_pInfoBtn = NULL;
    m_pSortBtn = NULL;
    m_pCancelBtn = NULL;
    m_pCloseBtn = NULL;
    m_pOkBtn = NULL;
    m_bSelectMode = TRUE;
    for (int i = 0; i < 27; ++i) {
        m_apBtn[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1401cec40
CSelectCharaSprite::~CSelectCharaSprite()
{
}

// FUNCTION: DK4HD 0x1401cf840
void CSelectCharaSprite::ChangeMode()
{
    g_ViewManager.ReleaseHover();
    MoveScroll();
    m_bSelectMode = m_bSelectMode ? FALSE : TRUE;
    m_pCursorSprite->SetVisible(FALSE);
    if (m_bSelectMode) {
        m_pSelectBtn->Close();
        m_pInfoBtn->Open();
        m_pCancelBtn->Open();
        m_pCloseBtn->Close();
        m_pOkBtn->Close();
    } else {
        m_pSelectBtn->Open();
        m_pInfoBtn->Close();
        m_pCloseBtn->Open();
        m_pCancelBtn->Close();
        m_pOkBtn->Open();
    }
}

// FUNCTION: DK4HD 0x1401d1fb0
void CSelectCharaSprite::Create(int nPriority, CView* pParent)
{
    POINT pos;
    POINT size;
    RECT rc;
    int i = 0;

    m_CharaMgr.Create(m_nPersonNum);
    for (i = 0; i < m_nPersonNum; ++i) {
        m_CharaMgr.CreateAt(i, PersonIDToCharaID(m_pePerson[i]), nPriority + 1);
    }

    m_ptPos0 = ScalePoint(m_aPos[0], TRUE);
    m_ptPos1 = ScalePoint(m_aPos[1], TRUE);
    m_ptCur = m_bSelectMode ? m_ptPos0 : m_ptPos1;

    size = ScalePoint(m_aSize[0], TRUE);
    LoadFromFile("InfoBox2.dk4", 2, 0, 0);
    Attach(MakeRectSize(m_ptCur, size), nPriority, NULL);

    pos = m_ptCur + ScalePoint(m_aPos[5] - m_aPos[0], TRUE);
    POINT dist = ScalePoint(*(const POINT*)&MakeSize(m_aPos[4].x - m_aPos[5].x, m_aPos[3].y - m_aPos[5].y), TRUE);
    size = ScalePoint(m_aSize[5], TRUE);
    for (i = 0; i < m_nPersonNum; ++i) {
        rc = MakeRectWH(pos.x + dist.x * (i % 9), pos.y + dist.y * (i / 9), size.x, size.y);
        m_apBtn[i] = new CPersonInfoButton(this);
        m_apBtn[i]->Create(rc, i + 6, pParent);
        m_apBtn[i]->Open();
    }

    m_pCursorSprite = new CSurfaceSprite();
    m_pCursorSprite->LoadFromFile("InfoBox2.dk4", 0x3E, 0, 0);
    m_pCursorSprite->Attach(m_apBtn[0]->GetScreenRect(), nPriority, NULL);
    m_pCursorSprite->SetVisible(FALSE);
    RECT rc_marker = m_apBtn[0]->GetScreenRect();
    PIV_SELECT_MARKER()->ShowType(rc_marker, 3, NULL, 0x259);

    pos = m_ptCur + ScalePoint(m_aPos[6] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[6], TRUE);
    rc = MakeRectSize(pos, size);
    m_pSelectBtn = new CStandardGraphicalButton();
    m_pSelectBtn->Create(nPriority, rc, 5, pParent, "InfoBox.dk4", 0x11, "\x91I\x91\xf0", 1, NULL, 0);

    m_pInfoBtn = new CStandardGraphicalButton();
    m_pInfoBtn->Create(nPriority, rc, 5, pParent, "InfoBox.dk4", 0x11, "\x8f\xee\x95\xf1", 1, NULL, 0);
    if (m_bSelectMode) {
        m_pInfoBtn->Open();
    } else {
        m_pSelectBtn->Open();
    }

    pos = m_ptCur + ScalePoint(m_aPos[7] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[7], TRUE);
    rc = MakeRectSize(pos, size);
    m_pSortBtn = new CStandardGraphicalButton();
    m_pSortBtn->Create(nPriority, rc, 4, pParent, "InfoBox.dk4", 0x11, "\x83\\\x81[\x83g", 1, NULL, 0);
    m_pSortBtn->Open();

    pos = m_ptCur + ScalePoint(m_aPos[9] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[9], TRUE);
    rc = MakeRectSize(pos, size);
    m_pOkBtn = new CStandardGraphicalButton();
    m_pOkBtn->Create(nPriority, rc, 2, pParent, "InfoBox.dk4", 0x14, "\x8c\x88\x92\xe8", 1, NULL, 0);
    if (!m_bSelectMode) {
        m_pOkBtn->Open();
    }

    pos = m_ptCur + ScalePoint(m_aPos[8] - m_aPos[0], TRUE);
    size = ScalePoint(m_aSize[8], TRUE);
    rc = MakeRectSize(pos, size);
    m_pCancelBtn = new CStandardGraphicalButton();
    m_pCancelBtn->Create(nPriority, rc, 3, pParent, "InfoBox.dk4", 0x11, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, NULL, 0);

    m_pCloseBtn = new CStandardGraphicalButton();
    m_pCloseBtn->Create(nPriority, rc, 3, pParent, "InfoBox.dk4", 0x11, "\x95\xc2\x82\xb6\x82\xe9", 1, NULL, 0);
    if (m_bSelectMode) {
        m_pCancelBtn->Open();
    } else {
        m_pCloseBtn->Open();
    }
}

// FUNCTION: DK4HD 0x1401d4820
void CSelectCharaSprite::Release()
{
    m_CharaMgr.Destroy();
    GetSelectMarker()->Release();
    if (m_pCursorSprite) {
        m_pCursorSprite->Release();
        m_pCursorSprite->Detach();
        delete m_pCursorSprite;
        m_pCursorSprite = NULL;
    }
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x1401d90b0
const char* CSelectCharaSprite::GetBalloonText(int nIdx)
{
    if (m_bSelectMode) {
        CPerson* pPerson = GetPerson(m_pePerson[nIdx]);
        if (m_nSortType == 0) {
            const char* pszRole = pPerson->GetRoleName(TRUE);
            if (lstrlenA(pszRole) > 0) {
                return g_RingStrBuf.Format("%s\n%s", pPerson->GetName(), pszRole);
            }
            return pPerson->GetName();
        } else if (m_nSortType == 1) {
            return g_RingStrBuf.Format("%s\n\x83\x8c\x83x\x83\x8b %s", pPerson->GetName(), LongToString(pPerson->GetTotalLevel()));
        } else if (m_nSortType >= 2 && m_nSortType < 12) {
            ESkill eSkill = (ESkill)(m_nSortType - 2);
            return g_RingStrBuf.Format("%s\n%s %s", pPerson->GetName(), GetSkillName(eSkill), LongToString(pPerson->GetSkill(eSkill)));
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401da050
void CSelectCharaSprite::MoveScroll()
{
    POINT ptMove = ScalePoint(*(const POINT*)&MakeSize(0, m_bSelectMode ? 12 : -12), TRUE);
    g_ViewManager.SetLocked(TRUE);
    while (m_bSelectMode ? (GetPos().y < m_ptPos1.y) : (GetPos().y > m_ptPos0.y)) {
        SetPos(GetPos() + ptMove);
        m_pCursorSprite->SetPos(m_pCursorSprite->GetPos() + ptMove);
        CRect rc = m_pCursorSprite->CModelFlatSprite::GetRect();
        PIV_SELECT_MARKER()->ShowType(rc, 3, NULL, 0x259);
        for (int i = 0; i < m_nPersonNum; ++i) {
            m_apBtn[i]->Move(m_apBtn[i]->GetPos() + ptMove);
        }
        m_pSortBtn->Move(m_pSortBtn->GetPos() + ptMove);
        m_pCancelBtn->Move(m_pCancelBtn->GetPos() + ptMove);
        m_pOkBtn->Move(m_pOkBtn->GetPos() + ptMove);
        m_pInfoBtn->Move(m_pInfoBtn->GetPos() + ptMove);
        m_pSelectBtn->Move(m_pSelectBtn->GetPos() + ptMove);
        m_pCloseBtn->Move(m_pCloseBtn->GetPos() + ptMove);
        PositionCharas();
        g_ViewManager.PumpMessage();
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x1401db850
void CSelectCharaSprite::PositionCharas()
{
    CCharacter* pChara = NULL;
    for (int i = 0; i < m_nPersonNum; ++i) {
        pChara = m_CharaMgr.GetCharacterByPerson(m_pePerson[i]);
        if (pChara) {
            CPoint pos = m_apBtn[i]->GetScreenPos();
            POINT posChara = ScalePoint(m_aPos[2] - m_aPos[5], TRUE);
            pos += posChara;
            pChara->ShowAt(pos);
        }
    }
}

// FUNCTION: DK4HD 0x1401d9330
static CPlayerFleetData* GetPlayerFleetLocal()
{
    return GetFleetElement()->GetPlayerFleet();
}

// Forward declaration for GetCabinByPerson
class CPlayerFleetData;

namespace {
// Reconstructed name for the zero-extended byte load in the person information view.
// FUNCTION: DK4HD 0x1401dc070
uint32_t ReadPersonInfoByte(const uint8_t* value) {
    return *value;
}

// A word-storage instantiation gives each reader its own COMDAT. The labels describe their code groups.
// FUNCTION: DK4HD 0x1401dc090
template<typename Word>
uint32_t ReadPersonInfoWord(const Word* value) {
    return *value;
}
template uint32_t ReadPersonInfoWord<uint16_t>(const uint16_t*);
}

// FUNCTION: DK4HD 0x1401dc0b0
void CSelectCharaSprite::SortPersons()
{
    for (int i = 0; i < m_nPersonNum - 1; ++i) {
        for (int j = i; j < m_nPersonNum; ++j) {
            if (GetPersonSortValue(m_pePerson[i], m_nSortType) < GetPersonSortValue(m_pePerson[j], m_nSortType)) {
                EPerson eTmp = m_pePerson[i];
                m_pePerson[i] = m_pePerson[j];
                m_pePerson[j] = eTmp;
            }
        }
    }
    PositionCharas();
}

// FUNCTION: DK4HD 0x1401ce540
CSelectPersonView::CSelectPersonView(int nSortType, BOOL bEnableEquip)
    : CPersonInformationView(bEnableEquip)
    , CSelectCharaSprite(nSortType)
{
    m_bCanSwitchMode = FALSE;
}

// FUNCTION: DK4HD 0x1401ced10
CSelectPersonView::~CSelectPersonView()
{
}

// FUNCTION: DK4HD 0x1401d3830
BOOL CSelectPersonView::Create(EPerson* pePerson, int nPersonNum, BOOL bCanSwitch, int nPriority)
{
    nPersonNum = Clamp<int>(1, nPersonNum, 27);
    m_bCanSwitchMode = bCanSwitch;
    m_pePerson = pePerson;
    m_nPersonNum = nPersonNum;
    m_bSelectMode = bCanSwitch;

    BOOL bRet = CPersonInformationView::Create(m_pePerson[0], nPriority);
    if (bRet) {
        CPersonInformationView::m_pCloseBtn->Close();
        CSelectCharaSprite::Create(nPriority, this);
        if (!m_bCanSwitchMode) {
            m_pInfoBtn->Close();
            m_pSelectBtn->Close();
            m_pOkBtn->Close();
        }
        SortPersons();
        ChangePerson(m_pePerson[0]);
        DrawContents();
        if (m_bCanSwitchMode) {
            Hide();
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1401d49a0
void CSelectPersonView::Release()
{
    CSelectCharaSprite::Release();
    DestroyChildren();
    CPersonInformationView::Release();
}

// FUNCTION: DK4HD 0x1401d8fd0
CView* CSelectPersonView::GetDefaultFocusView()
{
    CView* pView = GetLastFocusView();
    if (pView) {
        return pView;
    }
    pView = GetChild(6);
    if (pView && pView->IsActive() && pView->CanFocus()) {
        return pView;
    }
    return GetFirstFocusView();
}

// FUNCTION: DK4HD 0x1401d9370
int CSelectPersonView::FindCurPersonIndex()
{
    for (int i = 0; i < m_nPersonNum; ++i) {
        if (m_pePerson[i] == m_ePerson) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x1401d8130
void CSelectPersonView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    if (nId >= 6 && nId < 33) {
        int nPrev = m_nCurIndex;
        m_nCurIndex = (int)(nId - 6);
        if (m_bSelectMode) {
            m_ePerson = m_pePerson[m_nCurIndex];
            EndModal(2, TRUE);
        } else if (m_nCurIndex != nPrev) {
            m_pCursorSprite->SetPos(m_apBtn[m_nCurIndex]->GetScreenPos());
            CRect rc = m_pCursorSprite->CModelFlatSprite::GetRect();
            PIV_SELECT_MARKER()->ShowType(rc, 3, NULL, 0x259);
            ChangePerson(m_pePerson[m_nCurIndex]);
            DrawContents();
        }
    } else if (nId >= 0x2D && nId < 0x32) {
        GetSelectMarker()->Release();
        CPersonInformationView::OnNotify(pSender, nId, pParam);
        CRect rc = m_pCursorSprite->CModelFlatSprite::GetRect();
        PIV_SELECT_MARKER()->ShowType(rc, 3, NULL, 0x259);
    } else if (nId == 5) {
        if (m_bCanSwitchMode) {
            if (!m_bSelectMode) {
                Hide();
            }
            ChangeMode();
            if (!m_bSelectMode) {
                Show();
            }
        }
    } else if (nId == 4) {
        GetSelectMarker()->Release();
        CPersonSortView* pSortView = new CPersonSortView();
        pSortView->Create(0x1F5);
        pSortView->Open();
        int nResult = (int)pSortView->Modal(-1);
        pSortView->Close();
        if (pSortView) {
            pSortView->Release();
            pSortView->Detach();
            delete pSortView;
            pSortView = NULL;
        }
        if (nResult != -1 && nResult < 12) {
            m_nSortType = nResult;
            SortPersons();
            m_nCurIndex = FindCurPersonIndex();
            m_pCursorSprite->SetPos(m_apBtn[m_nCurIndex]->GetScreenPos());
        }
        CRect rcMarker = m_pCursorSprite->CModelFlatSprite::GetRect();
        PIV_SELECT_MARKER()->ShowType(rcMarker, 3, NULL, 0x259);
    } else if (nId == 2 || nId == 3) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x1401dbbb0
EPerson CSelectPersonView::Select()
{
    Open();
    EndModal(-1, TRUE);
    SetModal(TRUE);
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && CView::IsModal()) {
        g_ViewManager.PumpMessage();
    }
    Close();
    if (GetModalResult() == 2) {
        return m_ePerson;
    }
    return (EPerson)0xEC;
}

// FUNCTION: DK4HD 0x1401d4a30
void DoItemEquip(EPerson ePerson, EItem eItem, const POINT* pPos, int nPriority)
{
    CItemEquipView* pView = new CItemEquipView(ePerson);
    if (pView->Create(&eItem, 1, 0, nPriority, pPos, -1, NULL)) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
    }
    pView->Release();
    delete pView;
}

// FUNCTION: DK4HD 0x1401d4c80
void DoPersonInformation(EPerson* pePerson, int nPersonNum, int nSortType, BOOL bEnableEquip, int nPriority)
{
    if (nPersonNum == 0) {
        return;
    }
    CSelectPersonView cView(nSortType, bEnableEquip);
    if (cView.Create(pePerson, nPersonNum, FALSE, nPriority)) {
        cView.Select();
    }
    cView.Release();
}

// FUNCTION: DK4HD 0x1401d4db0
void DoPersonInformation(EPerson ePerson, BOOL bEnableEquip, int nPriority)
{
    CPersonInformationView cView(bEnableEquip);
    if (cView.Create(ePerson, nPriority)) {
        cView.Open();
        cView.Modal(-1);
        cView.Close();
    }
    cView.Release();
}

// FUNCTION: DK4HD 0x1401dba40
EPerson SelectPerson(EPerson* pePerson, int nPersonNum, int nSortType, BOOL bEnableEquip, int nPriority)
{
    if (nPersonNum == 0) {
        return (EPerson)0xEC;
    }
    EPerson eResult = (EPerson)0xEC;
    CSelectPersonView cView(nSortType, bEnableEquip);
    if (cView.Create(pePerson, nPersonNum, TRUE, nPriority)) {
        eResult = cView.Select();
    }
    cView.Release();
    return eResult;
}

// ============================================================================
// Part 2: PlayerFleetData
// ============================================================================

struct SCompanion {
    // FUNCTION: DK4HD 0x1401e02e0
    void Set(EPerson ePerson, ECabinKind eCabin) {
        m_ePerson = ePerson;
        m_eCabin = eCabin;
    }

    EPerson m_ePerson; // +0x00
    ECabinKind  m_eCabin;  // +0x04
};

struct SPresetSlot {
    uint8_t m_nPerson; // +0x00
    uint8_t m_nCabin;  // +0x01
};

struct SSupplyConsumeData {
    CShip* m_pShip;       // +0x00
    CShip* m_pCrew;       // +0x08
    int         m_anHave[2];   // +0x10
    int         m_anUse[2];    // +0x18
};
static_assert(sizeof(SSupplyConsumeData) == 0x20, "SSupplyConsumeData size");

static BOOL IsPersonInArray(EPerson ePerson, const EPerson* paPerson, int nCount);
static CFleet* GetPlayerFleetObj();
static CPlayerFleetData* GetPlayerFleetDataObj();
static EFleet GetPlayerFleetIDObj();
static BOOL IsBadWeather();

struct SGameSeed;

class CPlayerFleetData {
public:
    virtual ~CPlayerFleetData();
    virtual void V08();
    virtual const char* GetName() const;             // 0x1401ddbd0
    virtual int GetNameLength() const;               // 0x1401ddc40
    virtual void V20();
    virtual void Init(SGameSeed* pInfo);             // 0x1401df200
    virtual BOOL Save(CSaveDataFile* pFile) const;   // 0x1401dfeb0
    virtual BOOL Load(CSaveDataFile* pFile);         // 0x1401df740

    void AddExpToLookouts(uint32_t dwPhysicalExp, uint32_t dwMentalExp);           // 0x1401dc5e0
    void AddExpToPost(EPost ePost, uint32_t dwPhysicalExp, uint32_t dwMentalExp);  // 0x1401dc6a0
    BOOL AddExpToFirstPost(EPost ePost, uint32_t dwPhysicalExp, uint32_t dwMentalExp); // 0x1401dc7d0
    void ConsumeSupply(int* panShortage);                                     // 0x1401dc8a0
    BOOL GetCabinInfo(EShipCabin eCabin, EPerson* pePerson, ECabinKind* peKind);  // 0x1401dd410
    SCabinKind* GetPersonCabinKindPtr(EPerson ePerson);                       // 0x1401dd4c0
    ECabinKind GetPersonCabinKind(EPerson ePerson);                               // 0x1401dd530
    EPerson GetFirstCabinPerson(ECabinKind eKind);                                // 0x1401dd5c0
    int GetCabinPersons(ECabinKind eKind, EPerson* paOut);                        // 0x1401dd690
    EPerson GetCabinPerson(EShipCabin eCabin);                                // 0x1401dd7a0
    EShipCabin FindEmptyCabin(ECabinKind eKind);                                  // 0x1401dd7f0
    EWeather GetWeather();                                                    // 0x1401dd960
    const char* GetWeatherName(const char* pszDefault);                       // 0x1401dd9f0
    int GetWeatherTime() const;                                                // 0x1401dda40
    int GetLastLogTime() const;                                                // 0x1401dda60
    ESeaArea GetSeaArea();                                                    // 0x1401dda80
    int GetSeaAreaTime() const;                                                // 0x1401ddad0
    int GetMastSkillSum(ESkill eSkill);                                       // 0x1401ddaf0
    int CollectMemberPairs(uint8_t nFlags, SCompanion* paOut);        // 0x1401ddc50
    int CollectMemberPersons(uint8_t nFlags, EPerson* paOut);               // 0x1401dddb0
    int CollectMembers(uint8_t nFlags, EPerson* paPerson, ECabinKind* paCabin); // 0x1401dde70
    CShip* GetFlagShip();                                                // 0x1401de770
    int GetFlagshipId();                                                      // 0x1401de7b0
    EPost GetPersonPost(EPerson ePerson);                                     // 0x1401de7f0
    CPerson* GetPostPersonPtr(EPost ePost);                                   // 0x1401de860
    int GetPostAbility(EPost ePost, EAbility eAbility);                       // 0x1401de8d0
    CPerson* GetPostSpeakerPtr(EPost ePost);                                  // 0x1401de960
    EPerson GetPostPerson(EPost ePost);                                       // 0x1401de9d0
    EPerson GetPostSpeaker(EPost ePost);                                      // 0x1401deab0
    int GetPostSkill(EPost ePost, ESkill eSkill, int nDefault);               // 0x1401dedd0
    CPerson* GetPostPersonPtr2(EPost ePost);                                  // 0x1401dee70
    EPerson GetRandomPostPerson(EPost ePost);                                 // 0x1401deee0
    CAngle* GetSailAngle();                                                   // 0x1401defc0
    EShipCabin FindPersonCabin(EPerson ePerson);                              // 0x1401defe0
    uint32_t GetSeaAreaElapsedPeriods();                                      // 0x1401df080
    BOOL HasPreset(int nSlot);                                                // 0x1401df3d0
    BOOL TestFlag(EFleetFlag eFlag);                                          // 0x1401df490
    BOOL IsPersonInCabinKind(EPerson ePerson, ECabinKind eKind);                  // 0x1401df500
    BOOL CanAssignCabin(EShipCabin eCabin, EPerson ePerson);                  // 0x1401df660
    void LoadPreset(int nSlot);                                               // 0x1401df960
    void ResetCabins();                                                       // 0x1401dfc60
    void ClearCabin(EShipCabin eCabin);                                       // 0x1401dfd20
    void ResetWeather();                                                      // 0x1401dfd50
    void ResetSeaAreaTime();                                                   // 0x1401dfdc0
    BOOL ToggleFlag(EFleetFlag eFlag);                                        // 0x1401dfde0
    void SavePreset(int nSlot);                                               // 0x1401e00d0
    void SetCabinPerson(EShipCabin eCabin, EPerson ePerson);                  // 0x1401e0280
    void SetFlag(EFleetFlag eFlag, BOOL bVal);                                // 0x1401e0320
    void SetWeather(EWeather eWeather);                                       // 0x1401e0420
    void UpdateLastLogTime();                                                  // 0x1401e0490
    void SetSeaArea(ESeaArea eArea);                                          // 0x1401e04e0
    void UpdateSeaAreaTime();                                                  // 0x1401e0550
    void SetSailAngle(const CAngle& cAngle);                                  // 0x1401e05a0

    TBitFlag<EFleetFlag, uint8_t> m_cFlags;            // +0x08
    CAngle                        m_cSailAngle;        // +0x09
    uint8_t                       m_anCabinPerson[31]; // +0x0A..+0x28
    uint8_t                       m_nSeaArea;          // +0x29
    uint8_t                       pad2A[2];
    int                           m_nSeaAreaTime;       // +0x2C
    uint8_t                       m_nWeather;          // +0x30
    uint8_t                       pad31[3];
    int                           m_nWeatherTime;       // +0x34
    SPresetSlot                   m_aPresets[4][31];   // +0x38..+0x12F
    int                           m_nLastLogTime;       // +0x130
};
static_assert(offsetof(CPlayerFleetData, m_cFlags) == 0x08, "m_cFlags");
static_assert(offsetof(CPlayerFleetData, m_anCabinPerson) == 0x0A, "m_anCabinPerson");
static_assert(offsetof(CPlayerFleetData, m_nSeaArea) == 0x29, "m_nSeaArea");
static_assert(offsetof(CPlayerFleetData, m_nSeaAreaTime) == 0x2C, "m_nSeaAreaTime");
static_assert(offsetof(CPlayerFleetData, m_nWeather) == 0x30, "m_nWeather");
static_assert(offsetof(CPlayerFleetData, m_nWeatherTime) == 0x34, "m_nWeatherTime");
static_assert(offsetof(CPlayerFleetData, m_aPresets) == 0x38, "m_aPresets");
static_assert(offsetof(CPlayerFleetData, m_nLastLogTime) == 0x130, "m_nLastLogTime");

// Force COMDAT instantiations for TBitFlag methods
template uint8_t TBitFlag<EFleetFlag, uint8_t>::MakeBit(EFleetFlag);
template int TBitFlag<EFleetFlag, uint8_t>::Test(EFleetFlag) const;
template int TBitFlag<EFleetFlag, uint8_t>::Toggle(EFleetFlag);
template void TBitFlag<EFleetFlag, uint8_t>::Set(EFleetFlag, BOOL);
template uint8_t TBitFlag<EMemberFlag, uint8_t>::MakeBit(EMemberFlag);
template int TBitFlag<EMemberFlag, uint8_t>::Test(EMemberFlag) const;

// Sort helpers that need CPlayerFleetData::GetPersonCabinKind
// FUNCTION: DK4HD 0x1401dc290
static int GetPersonRoleSortOrder(EPerson ePerson)
{
    if (ePerson == (EPerson)GetPlayerPersonIDLocal()) {
        return 1000;
    }
    CPerson* pPerson = GetPerson(ePerson);
    if (pPerson->IsPlayerForce()) {
        if (pPerson->IsInPlayerMainFleet()) {
            ECabinKind eCabin = GetPlayerFleetLocal()->GetPersonCabinKind(ePerson);
            if (eCabin != INVALID_CABINKIND) {
                int ePost = GetCabinPost(eCabin);
                if (ePost != INVALID_POST) {
                    return (16 - ePost) + 40;
                } else {
                    return 30;
                }
            } else {
                return 20;
            }
        } else {
            return 10;
        }
    } else {
        return 0;
    }
}

// FUNCTION: DK4HD 0x1401dc380
static int GetPersonSortValue(EPerson ePerson, int nSortType)
{
    switch (nSortType) {
    case 0:
        return GetPersonRoleSortOrder(ePerson);
    case 1:
        return GetPerson(ePerson)->GetTotalLevel();
    default:
        if (nSortType >= 2 && nSortType < 12) {
            return GetPerson(ePerson)->GetSkill((ESkill)(nSortType - 2));
        }
        return 0;
    }
}

// FUNCTION: DK4HD 0x1401dc5e0
void CPlayerFleetData::AddExpToLookouts(uint32_t dwPhysicalExp, uint32_t dwMentalExp)
{
    static const EShipCabin aeLookoutCabin[3] = { (EShipCabin)4, (EShipCabin)5, (EShipCabin)6 };
    const int nCount = 3;
    for (int i = 0; i < nCount; ++i) {
        EPerson ePerson = GetCabinPerson(aeLookoutCabin[i]);
        if (ePerson != (EPerson)0xEC) {
            GetPerson(ePerson)->AddExp(dwPhysicalExp, dwMentalExp, TRUE);
        }
    }
}

// FUNCTION: DK4HD 0x1401dc6a0
void CPlayerFleetData::AddExpToPost(EPost ePost, uint32_t dwPhysicalExp, uint32_t dwMentalExp)
{
    EPerson aePerson[31];
    int nCount = GetCabinPersons((ECabinKind)GetPostCabin(ePost), aePerson);
    for (int i = 0; i < nCount; ++i) {
        GetPerson(aePerson[i])->AddExp(dwPhysicalExp, dwMentalExp, TRUE);
    }
}

// FUNCTION: DK4HD 0x1401dc7d0
BOOL CPlayerFleetData::AddExpToFirstPost(EPost ePost, uint32_t dwPhysicalExp, uint32_t dwMentalExp)
{
    CPerson* pPerson = GetPostPersonPtr(ePost);
    if (pPerson) {
        pPerson->AddExp(dwPhysicalExp, dwMentalExp, TRUE);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401dc8a0
void CPlayerFleetData::ConsumeSupply(int* panShortage)
{
    CFleet* pFleet = GetPlayerFleetObj();
    int nShipCount = 0;
    SSupplyConsumeData asSupplyData[5];
    BOOL bHasSpecialShip = FALSE;

    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CFleetShip* pSlot = pFleet->GetShipSlot(eFleetShip);
        if (pSlot->IsValid()) {
            asSupplyData[nShipCount].m_pShip = reinterpret_cast<CShip*>(pSlot->GetShip());
            asSupplyData[nShipCount].m_pCrew = reinterpret_cast<CShip*>(pSlot->GetShipObject());
            if (asSupplyData[nShipCount].m_pShip) {
                if (asSupplyData[nShipCount].m_pShip->GetFigureHead() == 1) {
                    bHasSpecialShip = TRUE;
                }
            }
            ++nShipCount;
        }
    }

    BOOL abExistSupply[2];
    for (ESupply eSupply = (ESupply)0; eSupply < SUPPLY_NUM; ++eSupply) {
        abExistSupply[eSupply] = FALSE;
    }

    for (int i = 0; i < nShipCount; ++i) {
        CShip* pShip = asSupplyData[i].m_pShip;
        CShip* pCrew = asSupplyData[i].m_pCrew;
        if (pShip && pCrew) {
            int nWater = pShip->GetSupply(0);
            int nFood = pShip->GetSupply(1);
            if (nWater > 0) {
                abExistSupply[0] = TRUE;
            }
            if (nFood > 0) {
                abExistSupply[1] = TRUE;
            }
            asSupplyData[i].m_anHave[0] = nWater;
            if (GetWeather() == (EWeather)1) {
                nFood = nFood * 95 / 100;
            }
            asSupplyData[i].m_anHave[1] = nFood;

            int nSkillA = GetPostSkill((EPost)12, (ESkill)6, 0);
            int nSkillB = GetPostSkill((EPost)14, (ESkill)0, 0);
            BOOL bBadWeather = IsBadWeather();

            for (ESupply eShipSupply = (ESupply)0; eShipSupply < SUPPLY_NUM; ++eShipSupply) {
                int nDiv = 10;
                if (GetCrtRandMod(500) < nSkillA) {
                    nDiv += 2;
                }
                if (eShipSupply == (ESupply)1) {
                    if (GetCrtRandMod(500) < nSkillB) {
                        nDiv += 8;
                    }
                    if (bHasSpecialShip) {
                        nDiv += 2;
                    }
                } else if (eShipSupply == (ESupply)0) {
                    if (bBadWeather) {
                        nDiv += 10;
                    }
                }
                int nUse10 = pCrew->GetCrew() * 10 / nDiv;
                if (GetCrtRandMod(10) < nUse10 % 10) {
                    nUse10 += 10;
                }
                asSupplyData[i].m_anUse[eShipSupply] = nUse10 / 10;
            }
        }
    }

    for (ESupply eSupply = (ESupply)0; eSupply < SUPPLY_NUM; ++eSupply) {
        int nShortage = 0;
        for (int i = 0; i < nShipCount; ++i) {
            if (asSupplyData[i].m_anHave[eSupply] < asSupplyData[i].m_anUse[eSupply]) {
                nShortage += asSupplyData[i].m_anUse[eSupply] - asSupplyData[i].m_anHave[eSupply];
                asSupplyData[i].m_anHave[eSupply] = 0;
            } else {
                asSupplyData[i].m_anHave[eSupply] -= asSupplyData[i].m_anUse[eSupply];
            }
        }
        if (nShortage > 0) {
            for (int i = 0; i < nShipCount; ++i) {
                if (asSupplyData[i].m_anHave[eSupply] < nShortage) {
                    nShortage -= asSupplyData[i].m_anHave[eSupply];
                    asSupplyData[i].m_anHave[eSupply] = 0;
                } else {
                    asSupplyData[i].m_anHave[eSupply] -= nShortage;
                    break;
                }
            }
        }
        panShortage[eSupply] = nShortage;
    }

    BOOL abExistSupply2[2];
    for (ESupply eSupply = (ESupply)0; eSupply < SUPPLY_NUM; ++eSupply) {
        abExistSupply2[eSupply] = FALSE;
    }
    for (int i = 0; i < nShipCount; ++i) {
        CShip* pShip = asSupplyData[i].m_pShip;
        for (ESupply eSupply = (ESupply)0; eSupply < SUPPLY_NUM; ++eSupply) {
            pShip->SetSupply(static_cast<int>(eSupply), asSupplyData[i].m_anHave[eSupply]);
            if (asSupplyData[i].m_anHave[eSupply] != 0) {
                abExistSupply2[eSupply] = TRUE;
            }
        }
    }
    for (ESupply eSupply = (ESupply)0; eSupply < SUPPLY_NUM; ++eSupply) {
        if (abExistSupply[eSupply] && abExistSupply2[eSupply] <= 0) {
            ShowPostMessageTable(1, g_anSupplyOutMsgTable, GetSupplyName(eSupply));
        }
    }
}

// FUNCTION: DK4HD 0x1401dd410
BOOL CPlayerFleetData::GetCabinInfo(EShipCabin eCabin, EPerson* pePerson, ECabinKind* peKind)
{
    CShip* pShip = GetFlagShip();
    if (pShip) {
        *peKind = pShip->GetCabinKind(eCabin);
        *pePerson = GetCabinPerson(eCabin);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401dd4c0
SCabinKind* CPlayerFleetData::GetPersonCabinKindPtr(EPerson ePerson)
{
    ECabinKind eCabin = GetPersonCabinKind(ePerson);
    if (eCabin != INVALID_CABINKIND) {
        return GetCabinKind(eCabin);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401dd530
ECabinKind CPlayerFleetData::GetPersonCabinKind(EPerson ePerson)
{
    EShipCabin eSlot = FindPersonCabin(ePerson);
    if (eSlot != INVALID_SHIPCABIN) {
        CShip* pShip = GetFlagShip();
        if (pShip) {
            return pShip->GetCabinKind(eSlot);
        }
    }
    return INVALID_CABINKIND;
}

// FUNCTION: DK4HD 0x1401dd5c0
EPerson CPlayerFleetData::GetFirstCabinPerson(ECabinKind eKind)
{
    EPerson aePersonBuf[31];
    int nCount = GetCabinPersons(eKind, aePersonBuf);
    if (nCount > 0) {
        return aePersonBuf[0];
    }
    return (EPerson)0xEC;
}

// FUNCTION: DK4HD 0x1401dd690
int CPlayerFleetData::GetCabinPersons(ECabinKind eKind, EPerson* paOut)
{
    int nCount = 0;
    CShip* pShip = GetFlagShip();
    if (pShip) {
        for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
            if (pShip->GetCabinKind(eShipCabin) == eKind) {
                EPerson ePerson = GetCabinPerson(eShipCabin);
                if (ePerson != (EPerson)0xEC) {
                    paOut[nCount++] = ePerson;
                }
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401dd7a0
EPerson CPlayerFleetData::GetCabinPerson(EShipCabin eCabin)
{
    return UnpackEnum<EPerson, uint8_t>(&m_anCabinPerson[eCabin]);
}

// FUNCTION: DK4HD 0x1401dd7f0
EShipCabin CPlayerFleetData::FindEmptyCabin(ECabinKind eKind)
{
    if (eKind != INVALID_CABINKIND) {
        CShip* pShip = GetFlagShip();
        if (pShip) {
            for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
                if (pShip->GetCabinKind(eShipCabin) == eKind) {
                    if (GetCabinPerson(eShipCabin) == (EPerson)0xEC) {
                        return eShipCabin;
                    }
                }
            }
        }
    }
    return INVALID_SHIPCABIN;
}

// FUNCTION: DK4HD 0x1401dd960
EWeather CPlayerFleetData::GetWeather()
{
    return UnpackEnum<EWeather, uint8_t>(&m_nWeather);
}

// FUNCTION: DK4HD 0x1401dd9b0
const char* GetWeatherNameStatic(EWeather eWeather, const char* pszDefault)
{
    if (eWeather >= 0 && eWeather < (EWeather)0x1A) {
        return g_apszWeatherName[eWeather];
    }
    return pszDefault;
}

// FUNCTION: DK4HD 0x1401dd9f0
const char* CPlayerFleetData::GetWeatherName(const char* pszDefault)
{
    return GetWeatherNameStatic(GetWeather(), pszDefault);
}

// FUNCTION: DK4HD 0x1401dda80
ESeaArea CPlayerFleetData::GetSeaArea()
{
    return UnpackEnum<ESeaArea, uint8_t>(&m_nSeaArea);
}

// FUNCTION: DK4HD 0x1401ddaf0
int CPlayerFleetData::GetMastSkillSum(ESkill eSkill)
{
    int nSum = 0;
    for (EShipMast eShipMast = (EShipMast)0; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        EPerson ePerson = GetCabinPerson((EShipCabin)GetMaxCabinsFromGrade(eShipMast));
        if (ePerson != (EPerson)0xEC) {
            nSum += GetPerson(ePerson)->GetSkillWithCabin(eSkill, (ECabinKind)0);
        }
    }
    return nSum;
}

// FUNCTION: DK4HD 0x1401ddbd0
const char* CPlayerFleetData::GetName() const
{
    CPerson* pPlayer = GetPlayerPersonLocal();
    return g_RingStrBuf.Format("%s\x8a\xcd\x91\xe0", pPlayer->GetFirstName());
}

// FUNCTION: DK4HD 0x1401dda40
int CPlayerFleetData::GetWeatherTime() const { return m_nWeatherTime; }
// FUNCTION: DK4HD 0x1401dda60
int CPlayerFleetData::GetLastLogTime() const { return m_nLastLogTime; }
// FUNCTION: DK4HD 0x1401ddad0
int CPlayerFleetData::GetSeaAreaTime() const { return m_nSeaAreaTime; }
// FUNCTION: DK4HD 0x1401ddc40
int CPlayerFleetData::GetNameLength() const { return 20; }
// FUNCTION: DK4HD 0x1401defc0
CAngle* CPlayerFleetData::GetSailAngle() { return &m_cSailAngle; }
// FUNCTION: DK4HD 0x1401dfd20
void CPlayerFleetData::ClearCabin(EShipCabin eCabin) { m_anCabinPerson[eCabin] = 0xEC; }
// FUNCTION: DK4HD 0x1401dfdc0
void CPlayerFleetData::ResetSeaAreaTime() { m_nSeaAreaTime = -1; }
// FUNCTION: DK4HD 0x1401e05a0
void CPlayerFleetData::SetSailAngle(const CAngle& cAngle) { m_cSailAngle = cAngle; }

namespace {
// Reconstructed name for the zero-extended byte load in the player fleet data contribution.
// FUNCTION: DK4HD 0x1401e05d0
uint32_t ReadPlayerFleetDataByte(const uint8_t* value) {
    return *value;
}

// First and second refer to the original code addresses. The unwind records occur in reverse order.
// FUNCTION: DK4HD 0x1401e0610
template<typename Word>
uint32_t ReadPlayerFleetDataSecondWord(const Word* value) {
    return *value;
}
template uint32_t ReadPlayerFleetDataSecondWord<uint16_t>(const uint16_t*);

// FUNCTION: DK4HD 0x1401e05f0
template<typename Word>
uint32_t ReadPlayerFleetDataFirstWord(const Word* value) {
    return *value;
}
template uint32_t ReadPlayerFleetDataFirstWord<uint16_t>(const uint16_t*);
}

// FUNCTION: DK4HD 0x1401ddc50
int CPlayerFleetData::CollectMemberPairs(uint8_t nFlags, SCompanion* paOut)
{
    EPerson aePerson[0xEB];
    ECabinKind aeCabinKind[0xEB];
    int nCount = CollectMembers(nFlags, aePerson, aeCabinKind);
    for (int i = 0; i < nCount; ++i) {
        paOut[i].Set(aePerson[i], aeCabinKind[i]);
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401dddb0
int CPlayerFleetData::CollectMemberPersons(uint8_t nFlags, EPerson* paOut)
{
    ECabinKind aeCabinKind[0xEB];
    return CollectMembers(nFlags, paOut, aeCabinKind);
}

// FUNCTION: DK4HD 0x1401dde70
int CPlayerFleetData::CollectMembers(uint8_t nFlags, EPerson* paPerson, ECabinKind* paCabin)
{
    BOOL bPlayerFree = (((TBitFlag<EMemberFlag, uint8_t>*)&nFlags)->Test((EMemberFlag)1) > 0);
    BOOL bPlayerBusy = (((TBitFlag<EMemberFlag, uint8_t>*)&nFlags)->Test((EMemberFlag)0) > 0);
    BOOL bCabinMembers = (((TBitFlag<EMemberFlag, uint8_t>*)&nFlags)->Test((EMemberFlag)2) > 0);
    BOOL bFreeMembers = (((TBitFlag<EMemberFlag, uint8_t>*)&nFlags)->Test((EMemberFlag)3) > 0);
    BOOL bCaptains = (((TBitFlag<EMemberFlag, uint8_t>*)&nFlags)->Test((EMemberFlag)4) > 0);

    BOOL abPersonFlag[0xEB];
    for (EPerson ePerson = (EPerson)0; ePerson < (EPerson)0xEB; ++ePerson) {
        abPersonFlag[ePerson] = GetPerson(ePerson)->IsValid();
    }

    int nCount = 0;
    EPerson ePlayer = (EPerson)GetPlayerPersonIDLocal();
    if (bPlayerBusy || bPlayerFree) {
        ECabinKind ePlayerCabin = GetPersonCabinKind(ePlayer);
        if ((bPlayerBusy && ePlayerCabin != INVALID_CABINKIND) || (bPlayerFree && ePlayerCabin == INVALID_CABINKIND)) {
            paPerson[nCount] = ePlayer;
            paCabin[nCount] = ePlayerCabin;
            ++nCount;
        }
    }
    abPersonFlag[ePlayer] = FALSE;

    for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        EPerson ePerson = (EPerson)0xEC;
        ECabinKind eCabinKind = INVALID_CABINKIND;
        GetCabinInfo(eShipCabin, &ePerson, &eCabinKind);
        if (ePerson != (EPerson)0xEC && ePerson != ePlayer) {
            if (bCabinMembers) {
                paPerson[nCount] = ePerson;
                paCabin[nCount] = eCabinKind;
                ++nCount;
            }
            abPersonFlag[ePerson] = FALSE;
        }
    }

    CFleet* pFleet = GetPlayerFleetObj();
    for (EFleetShip eFleetShip = (EFleetShip)1; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = pFleet->GetShip(static_cast<EFleetShip>(eFleetShip));
        if (pShip) {
            EPerson eCaptain = (EPerson)pShip->GetCaptainID();
            if (GetPerson(eCaptain)->IsPlayerForce()) {
                if (bCaptains) {
                    paPerson[nCount] = eCaptain;
                    paCabin[nCount] = (ECabinKind)5;
                    ++nCount;
                }
                abPersonFlag[eCaptain] = FALSE;
            }
        }
    }

    if (bFreeMembers) {
        for (EFleet eFleet = (EFleet)0; eFleet < NUM_FLEET; ++eFleet) {
            if (eFleet == GetPlayerFleetIDObj()) {
                continue;
            }
            CFleet* pOther = GetFleet(eFleet);
            if (pOther->IsValid() && pOther->GetForceID() == GetPlayerForceIdHelper()) {
                EPerson eLeader = (EPerson)pOther->GetLeaderPersonId();
                if (eLeader != (EPerson)0xEC) {
                    abPersonFlag[eLeader] = FALSE;
                }
            }
        }

        CFleet* pSpecial = GetFleet(0x44);
        EPerson eSpecLeader = (EPerson)pSpecial->GetLeaderPersonId();
        if (eSpecLeader != (EPerson)0xEC && pSpecial->IsSpecialFleet()) {
            abPersonFlag[eSpecLeader] = FALSE;
        }

        for (EPerson ePerson = (EPerson)0; ePerson < (EPerson)0xEB; ++ePerson) {
            CPerson* pPerson = GetPerson(ePerson);
            if (abPersonFlag[ePerson] && pPerson->IsPlayerForce()) {
                paPerson[nCount] = ePerson;
                paCabin[nCount] = INVALID_CABINKIND;
                ++nCount;
                abPersonFlag[ePerson] = FALSE;
            }
        }
    }

    return nCount;
}

// FUNCTION: DK4HD 0x1401de6b0
static CFleet* GetPlayerFleetObj()
{
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1401de6f0
static CPlayerFleetData* GetPlayerFleetDataObj()
{
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401de730
static EFleet GetPlayerFleetIDObj()
{
    return static_cast<EFleet>(GetFleetElement()->GetPlayerFleetID());
}

// FUNCTION: DK4HD 0x1401de770
CShip* CPlayerFleetData::GetFlagShip()
{
    return GetPlayerFleetObj()->GetFlagShip();
}

// FUNCTION: DK4HD 0x1401de7b0
int CPlayerFleetData::GetFlagshipId()
{
    return GetPlayerFleetObj()->GetFlagshipId();
}

// FUNCTION: DK4HD 0x1401de7f0
EPost CPlayerFleetData::GetPersonPost(EPerson ePerson)
{
    ECabinKind eCabin = GetPersonCabinKind(ePerson);
    if (eCabin != INVALID_CABINKIND) {
        return (EPost)GetCabinPost(eCabin);
    }
    return INVALID_POST;
}

// FUNCTION: DK4HD 0x1401de860
CPerson* CPlayerFleetData::GetPostPersonPtr(EPost ePost)
{
    EPerson ePerson = GetPostPerson(ePost);
    if (ePerson != (EPerson)0xEC) {
        return GetPerson(ePerson);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401de8d0
int CPlayerFleetData::GetPostAbility(EPost ePost, EAbility eAbility)
{
    ECabinKind eCabin = (ECabinKind)GetPostCabin(ePost);
    EPerson ePerson = GetFirstCabinPerson(eCabin);
    if (ePerson != (EPerson)0xEC) {
        return GetPerson(ePerson)->GetAbility(eAbility);
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401de960
CPerson* CPlayerFleetData::GetPostSpeakerPtr(EPost ePost)
{
    EPerson ePerson = GetPostSpeaker(ePost);
    if (ePerson != (EPerson)0xEC) {
        return GetPerson(ePerson);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401de9d0
EPerson CPlayerFleetData::GetPostPerson(EPost ePost)
{
    EPerson aePersonBuf[31];
    int nCount = GetCabinPersons((ECabinKind)GetPostCabin(ePost), aePersonBuf);
    if (nCount > 0) {
        return aePersonBuf[0];
    }
    return (EPerson)0xEC;
}

// FUNCTION: DK4HD 0x1401deab0
EPerson CPlayerFleetData::GetPostSpeaker(EPost ePost)
{
    EPerson ePlayer = (EPerson)GetPlayerPersonIDLocal();
    EPerson aePersonBuf[31];
    int nCount = GetCabinPersons((ECabinKind)GetPostCabin(ePost), aePersonBuf);
    if (nCount > 0) {
        BOOL bHasPlayer = FALSE;
        for (int i = 0; i < nCount; ++i) {
            if (aePersonBuf[i] == ePlayer) {
                bHasPlayer = TRUE;
            } else {
                return aePersonBuf[i];
            }
        }
        if (bHasPlayer) {
            if (ePost == POST_MIN) {
                return ePlayer;
            } else {
                return (EPerson)fn_1400f0ed0(GetPlayerFleetObj());
            }
        }
    }

    if (ePost != POST_MIN) {
        BOOL bWrapped = (ePost > POST_MIN);
        ePost = (EPost)((int)ePost + 1);
        for (;;) {
            if (ePost >= POST_NUM) {
                if (bWrapped) {
                    ePost = POST_MIN;
                    bWrapped = FALSE;
                } else {
                    break;
                }
            }
            if (ePost != POST_MIN) {
                nCount = GetCabinPersons((ECabinKind)GetPostCabin(ePost), aePersonBuf);
                for (int i = 0; i < nCount; ++i) {
                    if (aePersonBuf[i] != ePlayer && aePersonBuf[i] != (EPerson)0x1B) {
                        return aePersonBuf[i];
                    }
                }
            }
            ePost = (EPost)((int)ePost + 1);
        }
    }
    return (EPerson)fn_1400f0ed0(GetPlayerFleetObj());
}

// FUNCTION: DK4HD 0x1401dedd0
int CPlayerFleetData::GetPostSkill(EPost ePost, ESkill eSkill, int nDefault)
{
    ECabinKind eCabin = (ECabinKind)GetPostCabin(ePost);
    EPerson ePerson = GetFirstCabinPerson(eCabin);
    if (ePerson != (EPerson)0xEC) {
        return GetPerson(ePerson)->GetSkillWithCabin(eSkill, eCabin);
    }
    return nDefault;
}

// FUNCTION: DK4HD 0x1401dee70
CPerson* CPlayerFleetData::GetPostPersonPtr2(EPost ePost)
{
    EPerson ePerson = GetPostPerson(ePost);
    if (ePerson != (EPerson)0xEC) {
        return GetPerson(ePerson);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401deee0
EPerson CPlayerFleetData::GetRandomPostPerson(EPost ePost)
{
    EPerson aePersonBuf[31];
    int nCount = GetCabinPersons((ECabinKind)GetPostCabin(ePost), aePersonBuf);
    if (nCount > 0) {
        return aePersonBuf[GetCrtRandMod(nCount)];
    }
    return (EPerson)0xEC;
}

// FUNCTION: DK4HD 0x1401defe0
EShipCabin CPlayerFleetData::FindPersonCabin(EPerson ePerson)
{
    for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if ((EPerson)m_anCabinPerson[eShipCabin] == ePerson) {
            return eShipCabin;
        }
    }
    return INVALID_SHIPCABIN;
}

// FUNCTION: DK4HD 0x1401df080
uint32_t CPlayerFleetData::GetSeaAreaElapsedPeriods()
{
    return (uint32_t)(GetWorldData()->GetTime() - m_nSeaAreaTime) / 48;
}

// FUNCTION: DK4HD 0x1401df200
void CPlayerFleetData::Init(SGameSeed* pInfo)
{
    (void)pInfo;
    m_cFlags.m_bits = 0;
    m_cSailAngle.Set(0);
    for (int i = 0; i < 31; ++i) {
        m_anCabinPerson[i] = PackEnum<EPerson, uint8_t>((EPerson)0xEC);
    }
    m_nSeaAreaTime = -1;
    m_nSeaArea = 0xB;
    m_nWeather = 0x1B;
    m_nWeatherTime = 0;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 31; ++j) {
            m_aPresets[i][j].m_nPerson = PackEnum<EPerson, uint8_t>((EPerson)0xEC);
            m_aPresets[i][j].m_nCabin = PackEnum<ECabinKind, uint8_t>(INVALID_CABINKIND);
        }
    }
    m_nLastLogTime = 0;
    SetFlag(FLEETFLAG_0, TRUE);
    ResetCabins();
}

// FUNCTION: DK4HD 0x1401df3d0
BOOL CPlayerFleetData::HasPreset(int nSlot)
{
    for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (UnpackEnum<EPerson, uint8_t>(&m_aPresets[nSlot][eShipCabin].m_nPerson) != (EPerson)0xEC) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401df490
BOOL CPlayerFleetData::TestFlag(EFleetFlag eFlag)
{
    return m_cFlags.Test(eFlag) > 0;
}

// FUNCTION: DK4HD 0x1401df500
BOOL CPlayerFleetData::IsPersonInCabinKind(EPerson ePerson, ECabinKind eKind)
{
    CShip* pShip = GetFlagShip();
    if (pShip) {
        for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
            if (GetCabinPerson(eShipCabin) == ePerson) {
                if (pShip->GetCabinKind(eShipCabin) == eKind) {
                    return TRUE;
                }
                return FALSE;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401df5e0
static BOOL IsPersonInArray(EPerson ePerson, const EPerson* paPerson, int nCount)
{
    for (int i = 0; i < nCount; ++i) {
        if (paPerson[i] == ePerson) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401df660
BOOL CPlayerFleetData::CanAssignCabin(EShipCabin eCabin, EPerson ePerson)
{
    if (eCabin == (EShipCabin)14 && ePerson != (EPerson)GetPlayerPersonIDLocal()) {
        return FALSE;
    }
    EPerson eNowPerson;
    ECabinKind eCabinKind;
    if (GetCabinInfo(eCabin, &eNowPerson, &eCabinKind)) {
        if (eCabinKind != INVALID_CABINKIND) {
            CPerson* pPerson = GetPerson(ePerson);
            if (pPerson) {
                return pPerson->IsQualifiedForCabin(eCabinKind);
            }
            return FALSE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401df740
BOOL CPlayerFleetData::Load(CSaveDataFile* pFile)
{
    pFile->ReadByte(&m_cFlags.m_bits);
    pFile->ReadByte(&m_cSailAngle.m_nAngle);
    for (int i = 0; i < 31; ++i) {
        pFile->ReadByte(&m_anCabinPerson[i]);
    }
    pFile->ReadByte(&m_nSeaArea);
    pFile->Read<int>(&m_nSeaAreaTime);
    pFile->ReadByte(&m_nWeather);
    pFile->Read<int>(&m_nWeatherTime);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 31; ++j) {
            pFile->ReadByte(&m_aPresets[i][j].m_nPerson);
            pFile->ReadByte(&m_aPresets[i][j].m_nCabin);
        }
    }
    pFile->Read<int>(&m_nLastLogTime);
    return TRUE;
}

// FUNCTION: DK4HD 0x1401df960
void CPlayerFleetData::LoadPreset(int nSlot)
{
    ResetCabins();
    m_anCabinPerson[14] = PackEnum<EPerson, uint8_t>((EPerson)0xEC);

    EPerson aePerson[0xEB];
    int nCount = CollectMemberPersons(0xF, aePerson);
    for (int i = 0; i < 31; ++i) {
        EPerson ePerson = UnpackEnum<EPerson, uint8_t>(&m_aPresets[nSlot][i].m_nPerson);
        if (ePerson != (EPerson)0xEC && IsPersonInArray(ePerson, aePerson, nCount)) {
            ECabinKind eCabinKind = UnpackEnum<ECabinKind, uint8_t>(&m_aPresets[nSlot][i].m_nCabin);
            EShipCabin eSlot = FindEmptyCabin(eCabinKind);
            if (eSlot != INVALID_SHIPCABIN && CanAssignCabin(eSlot, ePerson)) {
                m_anCabinPerson[eSlot] = PackEnum<EPerson, uint8_t>(ePerson);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401dfc60
void CPlayerFleetData::ResetCabins()
{
    for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        m_anCabinPerson[eShipCabin] = PackEnum<EPerson, uint8_t>((EPerson)0xEC);
    }
    m_anCabinPerson[14] = PackEnum<EPerson, uint8_t>((EPerson)GetPlayerPersonIDLocal());
}

// FUNCTION: DK4HD 0x1401dfd50
void CPlayerFleetData::ResetWeather()
{
    m_nWeather = PackEnum<EWeather, uint8_t>(WEATHER_NONE);
    m_nWeatherTime = GetWorldData()->GetTime();
}

// FUNCTION: DK4HD 0x1401dfde0
BOOL CPlayerFleetData::ToggleFlag(EFleetFlag eFlag)
{
    return m_cFlags.Toggle(eFlag);
}

// FUNCTION: DK4HD 0x1401dfeb0
BOOL CPlayerFleetData::Save(CSaveDataFile* pFile) const
{
    pFile->WriteByte(&m_cFlags.m_bits);
    pFile->WriteByte(&m_cSailAngle.m_nAngle);
    for (int i = 0; i < 31; ++i) {
        pFile->WriteByte(&m_anCabinPerson[i]);
    }
    pFile->WriteByte(&m_nSeaArea);
    pFile->Write<int>(&m_nSeaAreaTime);
    pFile->WriteByte(&m_nWeather);
    pFile->Write<int>(&m_nWeatherTime);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 31; ++j) {
            pFile->WriteByte(&m_aPresets[i][j].m_nPerson);
            pFile->WriteByte(&m_aPresets[i][j].m_nCabin);
        }
    }
    pFile->Write<int>(&m_nLastLogTime);
    return TRUE;
}

// FUNCTION: DK4HD 0x1401e00d0
void CPlayerFleetData::SavePreset(int nSlot)
{
    CShip* pShip = GetFlagShip();
    for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (UnpackEnum<EPerson, uint8_t>(&m_anCabinPerson[eShipCabin]) != (EPerson)0xEC) {
            m_aPresets[nSlot][eShipCabin].m_nPerson = m_anCabinPerson[eShipCabin];
            m_aPresets[nSlot][eShipCabin].m_nCabin = PackEnum<ECabinKind, uint8_t>(pShip->GetCabinKind(eShipCabin));
        } else {
            m_aPresets[nSlot][eShipCabin].m_nPerson = PackEnum<EPerson, uint8_t>((EPerson)0xEC);
            m_aPresets[nSlot][eShipCabin].m_nCabin = PackEnum<ECabinKind, uint8_t>(INVALID_CABINKIND);
        }
    }
}

// FUNCTION: DK4HD 0x1401e0280
void CPlayerFleetData::SetCabinPerson(EShipCabin eCabin, EPerson ePerson)
{
    m_anCabinPerson[eCabin] = PackEnum<EPerson, uint8_t>(ePerson);
}

// FUNCTION: DK4HD 0x1401e0320
void CPlayerFleetData::SetFlag(EFleetFlag eFlag, BOOL bVal)
{
    m_cFlags.Set(eFlag, bVal);
}

// FUNCTION: DK4HD 0x1401e0420
void CPlayerFleetData::SetWeather(EWeather eWeather)
{
    m_nWeather = PackEnum<EWeather, uint8_t>(eWeather);
    m_nWeatherTime = GetWorldData()->GetTime();
}

// FUNCTION: DK4HD 0x1401e0490
void CPlayerFleetData::UpdateLastLogTime()
{
    m_nLastLogTime = GetWorldData()->GetTime();
}

// FUNCTION: DK4HD 0x1401e04e0
void CPlayerFleetData::SetSeaArea(ESeaArea eArea)
{
    m_nSeaArea = PackEnum<ESeaArea, uint8_t>(eArea);
    m_nSeaAreaTime = GetWorldData()->GetTime();
}

// FUNCTION: DK4HD 0x1401e0550
void CPlayerFleetData::UpdateSeaAreaTime()
{
    m_nSeaAreaTime = GetWorldData()->GetTime();
}

// FUNCTION: DK4HD 0x1401e0670
static BOOL IsBadWeather()
{
    switch (GetPlayerFleetDataObj()->GetWeather()) {
    case 2:
    case 3:
    case 4:
    case 5:
        return TRUE;
    default:
        return FALSE;
    }
}

// ============================================================================
// Part 3: PlayerPerson
// ============================================================================

class CPlayerPerson : public CPerson {
public:
    virtual int GetObjectID() const;              // 0x1401e0990
    virtual int Save(CSaveDataFile* pFile) const; // 0x1401e0e30
    virtual int Load(CSaveDataFile* pFile);       // 0x1401e0bc0
    virtual int GetZodiac() const;                // 0x1401e0ae0

    int GetBirthDay() const;                                  // 0x1401e0870
    int GetBirthMonth() const;                                // 0x1401e0890
    EItem GetBaseProofItem() const;                           // 0x1401e08b0
    int GetSex() const;                                       // 0x1401e0910
    int CountProofItems() const;                              // 0x1401e09d0
    BOOL HasProofItem(int nIndex) const;                      // 0x1401e0b60
    void SetFamilyName(const char* pszName);                  // 0x1401e1050
    void SetFirstName(const char* pszName);                   // 0x1401e10c0
    void SetForceName(const char* pszName);                   // 0x1401e1130
    void SetSex(int nSex);                                    // 0x1401e11a0
    void SetMiddleName(const char* pszName);                  // 0x1401e1270

    char                             m_szFirstName[17];   // +0x30..+0x40
    char                             m_szFamilyName[17];  // +0x41..+0x51
    char                             m_szMiddleName[17]; // +0x52..+0x62
    uint8_t                          m_nBirthMonth;      // +0x63
    uint8_t                          m_nBirthDay;        // +0x64
    char                             m_szForceName[19];   // +0x65..+0x77
    TBitFlag<EPersonFlag, uint32_t>  m_cPersonFlags;     // +0x78
    uint8_t                          m_byWaterRate;           // +0x7C
    uint8_t                          m_byTreasureMapItem;           // +0x7D
};
static_assert(offsetof(CPlayerPerson, m_szFirstName) == 0x30, "m_szFirstName");
static_assert(offsetof(CPlayerPerson, m_szFamilyName) == 0x41, "m_szFamilyName");
static_assert(offsetof(CPlayerPerson, m_szMiddleName) == 0x52, "m_szMiddleName");
static_assert(offsetof(CPlayerPerson, m_nBirthMonth) == 0x63, "m_nBirthMonth");
static_assert(offsetof(CPlayerPerson, m_nBirthDay) == 0x64, "m_nBirthDay");
static_assert(offsetof(CPlayerPerson, m_szForceName) == 0x65, "m_szForceName");
static_assert(offsetof(CPlayerPerson, m_cPersonFlags) == 0x78, "m_cPersonFlags");
static_assert(offsetof(CPlayerPerson, m_byWaterRate) == 0x7C, "m_byWaterRate");
static_assert(offsetof(CPlayerPerson, m_byTreasureMapItem) == 0x7D, "m_byTreasureMapItem");

// Force COMDAT instantiations for uint32_t TBitFlag
template uint32_t TBitFlag<EPersonFlag, uint32_t>::MakeBit(EPersonFlag);
template int TBitFlag<EPersonFlag, uint32_t>::Test(EPersonFlag) const;
template void TBitFlag<EPersonFlag, uint32_t>::Set(EPersonFlag, BOOL);

// FUNCTION: DK4HD 0x1401e0870
int CPlayerPerson::GetBirthDay() const { return m_nBirthDay; }
// FUNCTION: DK4HD 0x1401e0890
int CPlayerPerson::GetBirthMonth() const { return m_nBirthMonth; }

// FUNCTION: DK4HD 0x1401e08b0
EItem CPlayerPerson::GetBaseProofItem() const
{
    if (g_Dk4Game.IsSpecialScenario()) {
        return (EItem)0xC0;
    } else {
        return (EItem)0x94;
    }
}

// FUNCTION: DK4HD 0x1401e0910
int CPlayerPerson::GetSex() const
{
    if (m_cPersonFlags.Test((EPersonFlag)1)) {
        return 1;
    }
    if (m_cPersonFlags.Test((EPersonFlag)0)) {
        return 0;
    }
    return 2;
}

// FUNCTION: DK4HD 0x1401e0990
int CPlayerPerson::GetObjectID() const
{
    return GetPlayerPersonIDLocal();
}

// FUNCTION: DK4HD 0x1401e09d0
int CPlayerPerson::CountProofItems() const
{
    int nCount = 0;
    EItem eBase = GetBaseProofItem();
    for (EItem eItem = eBase; eItem < (EItem)((int)eBase + 7); IncItemPlayer(eItem)) {
        if (GetItem(eItem)->IsOwnedByPlayer()) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401e0ae0
int CPlayerPerson::GetZodiac() const
{
    return GetZodiacFromDate(m_nBirthMonth, m_nBirthDay);
}

// FUNCTION: DK4HD 0x1401e0b60
BOOL CPlayerPerson::HasProofItem(int nIndex) const
{
    return GetItem((int)GetBaseProofItem() + nIndex)->IsOwnedByPlayer();
}

// FUNCTION: DK4HD 0x1401e0bc0
int CPlayerPerson::Load(CSaveDataFile* pFile)
{
    CPerson::Load(pFile);
    for (int i = 0; i <= 16; ++i) {
        pFile->Read<char>(&m_szFirstName[i]);
    }
    for (int i = 0; i <= 16; ++i) {
        pFile->Read<char>(&m_szFamilyName[i]);
    }
    for (int i = 0; i <= 16; ++i) {
        pFile->Read<char>(&m_szMiddleName[i]);
    }
    pFile->ReadByte(&m_nBirthMonth);
    pFile->ReadByte(&m_nBirthDay);
    for (int i = 0; i <= 18; ++i) {
        pFile->Read<char>(&m_szForceName[i]);
    }
    pFile->ReadDword(&m_cPersonFlags.m_bits);
    pFile->ReadByte(&m_byWaterRate);
    pFile->ReadByte(&m_byTreasureMapItem);
    return 1;
}

// FUNCTION: DK4HD 0x1401e0e30
int CPlayerPerson::Save(CSaveDataFile* pFile) const
{
    CPerson::Save(pFile);
    for (int i = 0; i <= 16; ++i) {
        pFile->Write<char>(&m_szFirstName[i]);
    }
    for (int i = 0; i <= 16; ++i) {
        pFile->Write<char>(&m_szFamilyName[i]);
    }
    for (int i = 0; i <= 16; ++i) {
        pFile->Write<char>(&m_szMiddleName[i]);
    }
    pFile->WriteByte(&m_nBirthMonth);
    pFile->WriteByte(&m_nBirthDay);
    for (int i = 0; i <= 18; ++i) {
        pFile->Write<char>(&m_szForceName[i]);
    }
    pFile->WriteDword(&m_cPersonFlags.m_bits);
    pFile->WriteByte(&m_byWaterRate);
    pFile->WriteByte(&m_byTreasureMapItem);
    return 1;
}

// FUNCTION: DK4HD 0x1401e1050
void CPlayerPerson::SetFamilyName(const char* pszName)
{
    if (lstrlenA(pszName) <= 16) {
        lstrcpyA(m_szFamilyName, pszName);
    }
}

// FUNCTION: DK4HD 0x1401e10c0
void CPlayerPerson::SetFirstName(const char* pszName)
{
    if (lstrlenA(pszName) <= 16) {
        lstrcpyA(m_szFirstName, pszName);
    }
}

// FUNCTION: DK4HD 0x1401e1130
void CPlayerPerson::SetForceName(const char* pszName)
{
    if (lstrlenA(pszName) <= 18) {
        lstrcpyA(m_szForceName, pszName);
    }
}

// FUNCTION: DK4HD 0x1401e11a0
void CPlayerPerson::SetSex(int nSex)
{
    m_cPersonFlags.Set((EPersonFlag)0, FALSE);
    m_cPersonFlags.Set((EPersonFlag)1, FALSE);
    switch (nSex) {
    case 0:
        m_cPersonFlags.Set((EPersonFlag)0, TRUE);
        break;
    case 1:
        m_cPersonFlags.Set((EPersonFlag)1, TRUE);
        break;
    }
}

// FUNCTION: DK4HD 0x1401e1270
void CPlayerPerson::SetMiddleName(const char* pszName)
{
    if (lstrlenA(pszName) <= 16) {
        lstrcpyA(m_szMiddleName, pszName);
    }
}

#pragma warning(pop)
