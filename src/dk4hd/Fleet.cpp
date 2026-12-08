#include "Base/UiLayout.h"


#include "Fleet.h"
int MaxInt(int a, int b);  // 0x14008d870 (inline, MenuBase.cpp)

// ==========================================================================
// Shared internal types, stub classes, globals, and prototypes for Fleet.cpp
// ==========================================================================

class CScene {
public:
    virtual ~CScene();
};

class COceanScene : public CScene {
public:
    uint8_t m_pad08[0x80];
    uint8_t m_MapData[0x10];
};
static_assert(offsetof(COceanScene, m_MapData) == 0x88, "COceanScene::m_MapData offset");

struct SSceneDesc {
    SSceneDesc(const SSceneDesc& rSrc);
    virtual ~SSceneDesc();
    int GetSceneType() const; // 0x140093ef0 (DeckCharaAnime.cpp)
    int GetSubType() const;   // 0x140092f50 (DeckCharaAnime.cpp)
    int GetOceanMode() const; // 0x1400f3550
    int32_t m_eScene;
    int32_t m_nSubType;
    int32_t m_nParam0;
    int32_t m_nParam1;
    int32_t m_nParam2;
    int32_t m_nParam3;
    int32_t m_bFromEvent;
    int32_t m_pad24;
};
static_assert(sizeof(SSceneDesc) == 0x28, "SSceneDesc size must be 0x28");

struct SGameSeed {
    SGameSeed(int nScenario);
    virtual ~SGameSeed();
    uint8_t m_data[0x70];
};
static_assert(sizeof(SGameSeed) == 0x78, "SGameSeed size must be 0x78");

struct SCalendar {
    SCalendar(unsigned int nTick);
    virtual ~SCalendar();
    int IsEvery2Hours() const;   // 0x1400f85b0
    int IsEvery3Days() const;    // 0x1400f8620
    int IsDayStart() const;      // 0x1400f87e0
    int IsMonthEnd() const;      // 0x1400f8a10
    int IsHalfYearStart() const; // 0x1400f8ce0

    int      m_nYear;        // +0x08
    int      m_nMonth;       // +0x0C (0..11)
    int      m_nDay;         // +0x10
    int      m_nTick;        // +0x14 (0..47, 48 ticks a day)
    uint32_t m_dwTotalTicks; // +0x18
    int      m_nMonthPhase;  // +0x1C (0 first tick of the month, 2 last tick, 1 otherwise)
    uint8_t  m_pad20[0x08];  // +0x20
};
static_assert(sizeof(SCalendar) == 0x28, "SCalendar size must be 0x28");

struct SLocus {
    uint8_t m_byAngle;   // +0x00
    uint8_t m_pad01[3];
    SPoint  m_Pos;       // +0x04..+0x0B
};
static_assert(sizeof(SLocus) == 0x0C, "SLocus size must be 0x0C");

struct SShipLoad {
    uint8_t m_byTradingItem; // +0x00
    uint8_t m_byRank;        // +0x01
    uint8_t m_byTown;        // +0x02
    uint8_t m_pad03;         // +0x03
    int32_t m_nPrice;        // +0x04

    void Clear();                             // 0x1400fce60
    int GetTradingItem() const;               // 0x1400f5010
    int GetRank()  const;                     // 0x1400f4f80
    int IsValid() const;                      // 0x1400f89b0
    void Set(int a2, int a3, int a4, int a5); // 0x1400fe8b0
};
static_assert(sizeof(SShipLoad) == 0x08, "SShipLoad size must be 0x08");

struct SMessageSet {
    int32_t m_anId[9];
    int32_t m_nPad;
};
static_assert(sizeof(SMessageSet) == 0x28, "SMessageSet size must be 0x28");

class CShipBase {
public:
    virtual void vfn_00();
    virtual int vfn_08();
    virtual int vfn_10();
    virtual int GetShipTypeID() const;
    virtual int GetPrice() const;
    virtual int vfn_28();
    virtual int vfn_30();
    virtual int vfn_38();
    virtual int vfn_40();
    virtual int GetFigureHead() const;
    virtual int GetDurability() const;
    virtual int GetCrew() const;
    virtual int vfn_60();
    virtual int vfn_68();
    virtual int vfn_70();
    virtual int vfn_78();
    virtual int vfn_80();
    virtual int vfn_88();
    int GetCabinCount(int) const;
    int GetMainLateenSpeed() const;
    int GetMainSquareSpeed() const;
    int GetMastCount() const;
    int GetMaxCrew() const;
    int GetMaxDurability() const;
    int GetMinCrew() const;
    int GetSubLateenSpeed() const;
    int GetSubSquareSpeed() const;
};

class CSaveDataFile {
public:
    unsigned long long ReadByte(unsigned char *, unsigned long);
    int ReadDword(unsigned int *, unsigned int);
    unsigned long long ReadDword(unsigned int *, unsigned long);
    unsigned long long WriteByte(unsigned char const *, unsigned long);
    int WriteDword(unsigned int const *, unsigned int);
    unsigned long long WriteDword(unsigned int const *, unsigned long);
    uint8_t m_pad00[0x30];
};

// ==========================================================================
// Canonical cross-TU declarations (verified against build/x64/*.obj)
// ==========================================================================

class CForceFailure;
class CLocator;
class CShipType;
class CTradingItem;
enum EAbility;
enum ECabinKind;
enum ECondition;
enum EFleet;
enum EFleetFlag;
enum EFleetShip;
enum EForce;
enum EForceKind;
enum EForcePolicy;
enum EForceRelation;
enum EInfoLevel;
enum EMobileFleet;
enum EMobileShip;
enum EMood;
enum ECharacterType;
enum EPerson;
enum EPost;
enum ESeaArea;
enum EShipCabin;
enum EShipType;
enum ESkill;
enum ESpecialProduct;
enum ETown;
enum ETownDevelop;
enum ETownFashion;
enum ETradingItem;
enum ETradingItemKind;
enum EWeather;
enum EZodiac;
struct FixFleet;
struct SMenuOption;
struct STownFashion {
    uint8_t goods;    // +0x00
    uint8_t progress; // +0x01

    int IsValid() const;                // 0x1400f9780
    enum ETradingItem GetGoods() const; // 0x1400f4fd0
};
class CTradingItem {
public:
    enum ETradingItemKind GetKind() const; // 0x1400f5050

    uint8_t m_pad00[0x14]; // +0x00..+0x13 (vtable +0x00)
    uint8_t m_byCategory;  // +0x14
};

struct SClimateStream { SClimateStream(); CAngle m_cAngle; int m_nPower; };
class CClimate {
public:
    struct SClimateStream GetWind(const struct tagPOINT&, int) const;
};
class CDk4Game {
public:
    int GetCurSceneSubType() const;
    int GetCurSceneType() const;
    int GetScenario() const;
    class CScene * GetCurScene() const;
    void SetEndMode(int);
    SSceneDesc GetCurSceneDesc() const; // 0x1400f4760
    int IsInSeaBattle() const;          // 0x1400f8700
    int IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)

    uint8_t    m_abPad00[0x08]; // +0x00
    SSceneDesc m_curDesc;       // +0x08
};
class CForce : public CSaveObject {
public:
    enum EForceKind GetKind() const; // 0x1400f2c00
    void AddMoney(int);
    void Dissolve();
    class CTown * GetHomeTown() const;
    enum ETown GetHomeTownID() const;
    enum EForce GetID() const;
    class CPerson * GetLeader() const;
    enum EPerson GetLeaderID() const;
    unsigned int GetMoney() const;
    enum EForce GetOverlord() const;
    enum EForcePolicy GetPolicy() const;
    enum EForceRelation GetRelation(enum EForce) const;
    int GetTotalSeaPower() const;
    int IsPlayerForce() const;
    int IsPlayerOverlord() const;
    int IsPlayerVassal() const;
    void SubMoney(unsigned int);

    uint8_t m_pad08[1]; // +0x08 (m_byLeader)
    uint8_t m_byKind;   // +0x09
};
static_assert(offsetof(CForce, m_byKind) == 0x09, "CForce::m_byKind");
class CForceFailure {
public:
    void Set(enum EForce, int, enum ETown, int);
};
class CItem {
public:
    int IsDiscovered() const;
};
class CMobileShip {
public:
    virtual ~CMobileShip();                             // slot  0 (+0x00)
    virtual int IsValid() const;                        // slot  1 (+0x08)
    virtual const char* GetName() const;                // slot  2 (+0x10)
    virtual int GetShipTypeID() const;                  // slot  3 (+0x18)
    virtual int GetPrice() const;                       // slot  4 (+0x20)
    virtual uint8_t GetMastFlags(int nMast) const;      // slot  5 (+0x28)
    virtual uint16_t GetEquipFlags() const;             // slot  6 (+0x30)
    virtual int GetCabinKind(int nCabin) const;         // slot  7 (+0x38)
    virtual int GetGunType() const;                     // slot  8 (+0x40)
    virtual int GetFigureHead() const;                  // slot  9 (+0x48)
    virtual int GetDurability() const;                  // slot 10 (+0x50)
    virtual int GetCrew() const;                        // slot 11 (+0x58)
    virtual int GetV12() const;                         // slot 12 (+0x60)
    virtual int GetV13() const;                         // slot 13 (+0x68)
    virtual void SetDurability(int nDur);               // slot 14 (+0x70)
    virtual void ClearShip();                           // slot 15 (+0x78)
    virtual void SetCrew(int nCrew);                    // slot 16 (+0x80)
    virtual int GetShipID() const;                      // slot 17 (+0x88)
    int Attach(enum EFleet, int);
    int Commit();
    void Invalidate();
    int IsActive() const;
    void RestoreStats();
    int GetMode() const; // 0x1400f49e0

    uint8_t m_pad08[0x22]; // +0x08..+0x29 (+0x00 is the vtable)
    uint8_t m_byMode;      // +0x2A
};
class CMobileShipElement {
public:
    enum EMobileShip GetEmptyMobileShip(enum EMobileFleet);
    class CMobileShip * GetMobileShip(enum EMobileShip);
    void SetAllLocus(enum EMobileFleet, struct SLocus const &);
};
class COceanMapData {
public:
    int IsLandPos(struct tagPOINT const &);
};
class CPerson : public CSaveObject {
public:
    virtual const char* GetFirstName() const;  // slot  8 (+0x40)
    virtual const char* GetFamilyName() const; // slot  9 (+0x48)
    virtual const char* GetMiddleName() const; // slot 10 (+0x50)
    virtual enum EZodiac GetZodiac() const;    // slot 11 (+0x58)
    virtual int IsPlayer() const;              // slot 12 (+0x60)
    void AddMentalExp(unsigned int, int);
    void AddExp(unsigned int, unsigned int, int);
    void AddHP(int);
    void AddPhysicalExp(unsigned int, int);
    int GetAbility(enum EAbility) const;
    enum ECondition GetCondition() const;
    enum EForce GetForce() const;
    int GetHP() const;
    int GetMaxHP() const;
    enum EPerson GetID() const;
    enum EMood GetMood() const;
    enum ECharacterType GetCharacterType() const;
    int GetSkill(enum ESkill) const;
    int GetSkillWithCabin(enum ESkill, enum ECabinKind) const;
    int GetTotalLevel() const;
    int IsPlayerForce() const;
    void SetCondition(enum ECondition);
    void SetForce(enum EForce);
    void SetHP(int);
    void SetInfoLevel(enum EInfoLevel, int);
    void SetMood(enum EMood);
};
class CPlayerPerson {
public:
    int GetWaterRate() const; // 0x1400f53f0

    uint8_t m_pad00[0x7C];
    uint8_t m_byWaterRate; // +0x7C
};
class CRingStringBuffer {
public:
    char * Format(char const *, ...);
};
class CRouteNavigator {
public:
    int AdvanceLocator();
    class CLocator * GetCurLocator() const;
    virtual ~CRouteNavigator();             // slot 0 (+0x00)
    virtual int IsFinished() const;         // slot 1 (+0x08)
    virtual enum ETown GetDestTown() const; // slot 2 (+0x10)
    class CLocator * GetNextLocatorObj() const;
    void Reset();                            // 0x1400fccb0
    int IsRouteFinished() const;             // 0x1400f94f0
    enum ETown GetRouteDestTown() const;     // 0x1400f43b0
    uint8_t m_byRoute;        // +0x08
    uint8_t m_byCurLocator;   // +0x09
    uint8_t m_byNextLocator;  // +0x0A
};
class CShip {
public:
    virtual ~CShip();                                   // slot  0 (+0x00)
    virtual int IsValid() const;                        // slot  1 (+0x08)
    virtual const char* GetName() const;                // slot  2 (+0x10)
    virtual int GetShipTypeID() const;                  // slot  3 (+0x18)
    virtual int GetPrice() const;                       // slot  4 (+0x20)
    virtual uint8_t GetMastFlags(int nMast) const;      // slot  5 (+0x28)
    virtual uint16_t GetEquipFlags() const;             // slot  6 (+0x30)
    virtual int GetCabinKind(int nCabin) const;         // slot  7 (+0x38)
    virtual int GetGunType() const;                     // slot  8 (+0x40)
    virtual int GetFigureHead() const;                  // slot  9 (+0x48)
    virtual int GetDurability() const;                  // slot 10 (+0x50)
    virtual int GetCrew() const;                        // slot 11 (+0x58)
    virtual int GetV12() const;                         // slot 12 (+0x60)
    virtual int GetV13() const;                         // slot 13 (+0x68)
    virtual void SetDurability(int nDur);               // slot 14 (+0x70)
    virtual void ClearShip();                           // slot 15 (+0x78)
    virtual void SetCrew(int nCrew);                    // slot 16 (+0x80)
    virtual int GetShipID() const;                      // slot 17 (+0x88)
    int BuildCopy(int, int);
    class CPerson * GetCaptain() const;
    int GetID() const;
    int GetSupply(int) const;
    void SetLoad(int, struct SShipLoad const *);
    void SetLoadValues(int, int, int, int, int);
    void SetSupply(int, int);
    void SetCaptainId(int);
    struct SShipLoad * GetLoad(int); // 0x1400f2fc0
    void ClearLoad(int);             // 0x1400fce10

    uint8_t   m_pad08[0x4C]; // +0x08..+0x53 (+0x00 is the vtable)
    uint8_t   m_byTown;      // +0x54
    uint8_t   m_pad55[3];    // +0x55..+0x57
    SShipLoad m_asLoad[5]; // +0x58..+0x7F
};
class CShipElement {
public:
    class CShip * FindFreeShip();
    class CShip * GetShip(int);
};
class CShipObject {
public:
    void SubCrew(int);       // 0x1400fec20
    void SubDurability(int); // 0x1400fec70
    void AddCrew(int);
    void AddDurability(int);
    class CShip * GetShip() const;
};
class CSound {
public:
    void PlaySe(int, int, int, float);
};
class CTown {
public:
    void AddBought(enum ESpecialProduct, int);
    void AddInvest(enum ETownDevelop, enum EForce, unsigned int);
    void AdjustMarketPricesBuy(enum ETradingItemKind, unsigned int, unsigned int);
    void AdjustMarketPricesSell(enum ETradingItemKind, unsigned int, unsigned int);
    unsigned int CanContract(enum EForce) const;
    unsigned int CanIncreaseShare(enum EForce, int) const;
    unsigned int ChangeShare(enum EForce, int, int, int);
    enum ETownFashion FindFashion(enum ETradingItem) const;
    enum ESpecialProduct FindSpecialProduct(enum ETradingItem) const;
    int GetBought(enum ESpecialProduct) const;
    int GetBuyPrice(enum ESpecialProduct) const;
    int GetCultureID() const;
    int GetDevelop(enum ETownDevelop) const;
    enum EForce GetExclusiveForce() const;
    struct STownFashion * GetFashion(enum ETownFashion);
    int GetFixBaseStock(enum ESpecialProduct) const;
    enum ETown GetID() const;
    int GetInvestMinimum(enum ETownDevelop) const;
    int GetMarketPrice(enum ETradingItemKind) const;
    int GetPlayerShare() const;
    int GetPurchaseQuota(enum ESpecialProduct, enum EForce) const;
    int GetRegionalSellPrice(enum ETradingItem, int) const;
    enum ESeaArea GetSeaArea() const;
    int GetSellPrice(enum ETradingItem, int) const;
    int GetShare(enum EForce) const;
    int GetShareForces(enum EForce *) const;
    int GetShipTypes(enum EShipType *, int) const;
    enum ETradingItem GetSpecialProductItem(enum ESpecialProduct, int) const;
    int GetSpecialProductRank(enum ESpecialProduct) const;
    int IsAtPos(struct SPoint const *) const;
    unsigned int IsFriendlyToForce(enum EForce) const;
    unsigned int IsHostileToAnyHolder(enum EForce) const;
    unsigned int OnSellFashionItems(enum EForce, int const *, int);
    void SetDiscovered(int);
    void SubStock(enum ESpecialProduct, int);
};
class CTownElement {
public:
    int GetConnectContractTowns(enum ETown *, enum ETown, enum EForce, enum ESeaArea);
    int GetConnectShareTowns(enum ETown *, enum ETown, enum EForce, enum ESeaArea);
    int GetConnectTownsInSeaArea(enum ETown *, enum ETown, enum ESeaArea);
    int GetFashionTowns(enum ETown *, enum ETown, enum EForce, enum ETradingItem, enum ESeaArea);
    int GetSellItemTowns(enum ETown *, enum ETown, enum EForce, enum ETradingItem, enum ESeaArea);
    int GetShareTownCount(enum EForce, enum ESeaArea);
    int GetShareTowns(enum ETown *, enum ETown, enum EForce, enum ESeaArea);
};
class CWorldData {
public:
    int GetMonth() const;
    struct SClimateStream GetWind_1400f5410(const struct tagPOINT&) const;
    int GetTime() const;

    uint8_t m_pad00[0x1E];     // +0x00..+0x1D
    uint8_t m_byPlayerSeaArea; // +0x1E
};

extern class CDk4Game g_Dk4Game;                  // 0x1442988f0
extern class CSound g_Sound;                      // 0x14429f990
extern class CRingStringBuffer g_RingStringBuffer;// 0x14429fac0

extern struct tagPOINT operator*(const struct tagPOINT&, int);
extern struct tagPOINT operator-(const struct tagPOINT&, const struct tagPOINT&);
extern struct tagPOINT operator+(const struct tagPOINT&, const struct tagPOINT&);
extern struct tagPOINT operator/(const struct tagSIZE&, int);
extern struct tagPOINT LerpPoint(const struct tagPOINT&, const struct tagPOINT&, int, int);
extern struct SPoint2D WrapCrustPos(const struct SPoint2D&);
extern struct SPoint2D GetCrustDelta(const struct SPoint2D&, const struct SPoint2D&);
extern class CAngle VectorToAngleExact(const struct SPoint2D&);
template <typename T> T Clamp(T, T, T);
extern template int Clamp<int>(int, int, int);
extern int ClampInt(int, int, int);
extern void CrustPosToLatLon(struct SPoint2D const &, int *, int *);
extern int DeckMinInt(int, int);
extern int DivideCrew(int, int);
extern void ExecAutoSeaBattle(class CFleet *, class CFleet *);
extern void ExecAutoTownBattle(class CFleet *, class CTown *, enum EForce);
extern int GetCabinPost(int);
extern int GetCabinTitleMsgId(int);
extern int GetCrtRandMod(int);
extern int GetDistanceRank(struct SPoint2D const &, struct SPoint2D const &, int *);
extern class CDk4Game * GetDk4Game();
extern struct FixFleet const * GetFixFleet(int);
extern class CFleet * GetFleet(int);
extern class CFleetElement * GetFleetElement();
extern class CForceFailure * GetForceFailure(int);
extern class CItem * GetItem(int);
extern int GetLocatorDistanceRank(class CLocator const *, class CLocator const *, int *);
extern int GetMaxInt(int, int);
extern class CMobileShip * GetMobileShip(int);
extern class CMobileShipElement * GetMobileShipElement();
extern class CPerson * GetPerson(int);
extern int GetPlayerForceIdHelper();
extern enum ETown GetRandomTown(enum ESeaArea);
extern class CShipElement * GetShipElement();
extern class CShipType * GetShipType(int);
extern class CTownElement * GetTownElement();
extern class CTradingItem * GetTradingItem(int);
extern class CWorldData * GetWorldData();
extern unsigned int IntSqrtScaled(unsigned int, unsigned int);
extern char * LongToString(int);
extern unsigned int MakeShipObjectID(int, int);
extern unsigned int MaxUint32(unsigned int, unsigned int);
extern void ShowHeroMessageId(int, ...);
extern void ShowHeroMessageTable(int const *, ...);
extern void ShowNarrationMessageId(int, ...);
extern void ShowPersonMessageId(class CPerson *, int, ...);
extern void ShowPersonMessageTable(class CPerson *, int const *, ...);
extern void ShowPostMessageTable(int, int const *, ...);
extern int ShowStringMenu(char const * *, int, struct SMenuOption const *);
extern int ShowYesNoNarrationId(int, ...);
extern int ShowYesNoPersonTable(class CPerson *, int const *, ...);
extern int fn_1401aeb90(class COceanScene *);


static const uint8_t g_rdata_14055ea18[0x28] = { 0x99, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x9A, 0x01, 0x00, 0x00, 0x9B, 0x01, 0x00, 0x00, 0x9C, 0x01, 0x00, 0x00, 0x9D, 0x01, 0x00, 0x00, 0x9E, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ea40[0x28] = { 0x9F, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xA0, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xA1, 0x01, 0x00, 0x00, 0xA2, 0x01, 0x00, 0x00, 0xA3, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ea68[0x28] = { 0xA4, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xA5, 0x01, 0x00, 0x00, 0xA6, 0x01, 0x00, 0x00, 0xA7, 0x01, 0x00, 0x00, 0xA8, 0x01, 0x00, 0x00, 0xA9, 0x01, 0x00, 0x00, 0xAA, 0x01, 0x00, 0x00, 0xAB, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ea90[0x28] = { 0xAC, 0x01, 0x00, 0x00, 0xAD, 0x01, 0x00, 0x00, 0xAE, 0x01, 0x00, 0x00, 0xAF, 0x01, 0x00, 0x00, 0xB0, 0x01, 0x00, 0x00, 0xB1, 0x01, 0x00, 0x00, 0xB2, 0x01, 0x00, 0x00, 0xB3, 0x01, 0x00, 0x00, 0xB4, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eab8[0x28] = { 0xB5, 0x01, 0x00, 0x00, 0xB6, 0x01, 0x00, 0x00, 0xB7, 0x01, 0x00, 0x00, 0xB8, 0x01, 0x00, 0x00, 0xB9, 0x01, 0x00, 0x00, 0xBA, 0x01, 0x00, 0x00, 0xBB, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xBC, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eae0[0x28] = { 0xBD, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xBE, 0x01, 0x00, 0x00, 0xBF, 0x01, 0x00, 0x00, 0xC0, 0x01, 0x00, 0x00, 0xC1, 0x01, 0x00, 0x00, 0xC2, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eb08[0x28] = { 0xC3, 0x01, 0x00, 0x00, 0xC4, 0x01, 0x00, 0x00, 0xC5, 0x01, 0x00, 0x00, 0xC6, 0x01, 0x00, 0x00, 0xC7, 0x01, 0x00, 0x00, 0xC8, 0x01, 0x00, 0x00, 0xC9, 0x01, 0x00, 0x00, 0xCA, 0x01, 0x00, 0x00, 0xCB, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
extern const int g_anMsg_14055eb30[10] = { 460, 461, 462, 463, -1, 464, 465, -1, 466, 0 };
static const uint8_t g_rdata_14055eb58[0x28] = { 0xD3, 0x01, 0x00, 0x00, 0xD4, 0x01, 0x00, 0x00, 0xD5, 0x01, 0x00, 0x00, 0xD6, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xD7, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xD8, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eb80[0x28] = { 0xD9, 0x01, 0x00, 0x00, 0xDA, 0x01, 0x00, 0x00, 0xDB, 0x01, 0x00, 0x00, 0xDC, 0x01, 0x00, 0x00, 0xDD, 0x01, 0x00, 0x00, 0xDE, 0x01, 0x00, 0x00, 0xDF, 0x01, 0x00, 0x00, 0xE0, 0x01, 0x00, 0x00, 0xE1, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eba8[0x28] = { 0xE2, 0x01, 0x00, 0x00, 0xE3, 0x01, 0x00, 0x00, 0xE4, 0x01, 0x00, 0x00, 0xE5, 0x01, 0x00, 0x00, 0xE6, 0x01, 0x00, 0x00, 0xE7, 0x01, 0x00, 0x00, 0xE8, 0x01, 0x00, 0x00, 0xE9, 0x01, 0x00, 0x00, 0xEA, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ebd0[0x28] = { 0xEB, 0x01, 0x00, 0x00, 0xEC, 0x01, 0x00, 0x00, 0xED, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xEE, 0x01, 0x00, 0x00, 0xEF, 0x01, 0x00, 0x00, 0xF0, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xF1, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ebf8[0x28] = { 0xF2, 0x01, 0x00, 0x00, 0xF3, 0x01, 0x00, 0x00, 0xF4, 0x01, 0x00, 0x00, 0xF5, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xF6, 0x01, 0x00, 0x00, 0xF7, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ec20[0x28] = { 0xF9, 0x01, 0x00, 0x00, 0xFA, 0x01, 0x00, 0x00, 0xFB, 0x01, 0x00, 0x00, 0xFC, 0x01, 0x00, 0x00, 0xFD, 0x01, 0x00, 0x00, 0xFE, 0x01, 0x00, 0x00, 0xFF, 0x01, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const int g_rdata_14055ec48[8] = { 513, 514, 515, 516, 517, 518, 519, 0 };
static const uint8_t g_rdata_14055ec68[0x28] = { 0x08, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x09, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x0A, 0x02, 0x00, 0x00, 0x0B, 0x02, 0x00, 0x00, 0x0C, 0x02, 0x00, 0x00, 0x0D, 0x02, 0x00, 0x00, 0x0E, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ec90[0x28] = { 0x0F, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x10, 0x02, 0x00, 0x00, 0x11, 0x02, 0x00, 0x00, 0x12, 0x02, 0x00, 0x00, 0x13, 0x02, 0x00, 0x00, 0x14, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x15, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ecb8[0x28] = { 0x16, 0x02, 0x00, 0x00, 0x17, 0x02, 0x00, 0x00, 0x18, 0x02, 0x00, 0x00, 0x19, 0x02, 0x00, 0x00, 0x1A, 0x02, 0x00, 0x00, 0x1B, 0x02, 0x00, 0x00, 0x1C, 0x02, 0x00, 0x00, 0x1D, 0x02, 0x00, 0x00, 0x1E, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
extern const int g_anMsg_14055ece0[10] = { 543, -1, 544, 545, 546, 547, 548, 549, 550, 0 };
static const uint8_t g_rdata_14055ed08[0x28] = { 0x28, 0x02, 0x00, 0x00, 0x29, 0x02, 0x00, 0x00, 0x2A, 0x02, 0x00, 0x00, 0x2B, 0x02, 0x00, 0x00, 0x2C, 0x02, 0x00, 0x00, 0x2D, 0x02, 0x00, 0x00, 0x2E, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x2F, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ed30[0x28] = { 0x31, 0x02, 0x00, 0x00, 0x32, 0x02, 0x00, 0x00, 0x33, 0x02, 0x00, 0x00, 0x34, 0x02, 0x00, 0x00, 0x35, 0x02, 0x00, 0x00, 0x36, 0x02, 0x00, 0x00, 0x37, 0x02, 0x00, 0x00, 0x38, 0x02, 0x00, 0x00, 0x39, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ed58[0x28] = { 0x3A, 0x02, 0x00, 0x00, 0x3B, 0x02, 0x00, 0x00, 0x3C, 0x02, 0x00, 0x00, 0x3D, 0x02, 0x00, 0x00, 0x3E, 0x02, 0x00, 0x00, 0x3F, 0x02, 0x00, 0x00, 0x40, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x41, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ed80[0x28] = { 0x43, 0x02, 0x00, 0x00, 0x44, 0x02, 0x00, 0x00, 0x45, 0x02, 0x00, 0x00, 0x46, 0x02, 0x00, 0x00, 0x47, 0x02, 0x00, 0x00, 0x48, 0x02, 0x00, 0x00, 0x49, 0x02, 0x00, 0x00, 0x4A, 0x02, 0x00, 0x00, 0x4B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eda8[0x28] = { 0x4C, 0x02, 0x00, 0x00, 0x4D, 0x02, 0x00, 0x00, 0x4E, 0x02, 0x00, 0x00, 0x4F, 0x02, 0x00, 0x00, 0x50, 0x02, 0x00, 0x00, 0x51, 0x02, 0x00, 0x00, 0x52, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x53, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const int g_rdata_14055edd0[8] = { 596, 597, 598, 599, 600, 601, 602, 0 };
static const int g_rdata_14055edf0[8] = { 605, 606, 607, 608, 609, 610, 611, 0 };
static const uint8_t g_rdata_14055ee10[0x28] = { 0x64, 0x02, 0x00, 0x00, 0x65, 0x02, 0x00, 0x00, 0x66, 0x02, 0x00, 0x00, 0x67, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x68, 0x02, 0x00, 0x00, 0x69, 0x02, 0x00, 0x00, 0x6A, 0x02, 0x00, 0x00, 0x6B, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ee38[0x28] = { 0x6C, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x6D, 0x02, 0x00, 0x00, 0x6E, 0x02, 0x00, 0x00, 0x6F, 0x02, 0x00, 0x00, 0x70, 0x02, 0x00, 0x00, 0x71, 0x02, 0x00, 0x00, 0x72, 0x02, 0x00, 0x00, 0x73, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ee60[0x28] = { 0x75, 0x02, 0x00, 0x00, 0x76, 0x02, 0x00, 0x00, 0x77, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x78, 0x02, 0x00, 0x00, 0x79, 0x02, 0x00, 0x00, 0x7A, 0x02, 0x00, 0x00, 0x7B, 0x02, 0x00, 0x00, 0x7C, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055ee88[0x28] = { 0x7D, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x7E, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F, 0x02, 0x00, 0x00, 0x80, 0x02, 0x00, 0x00, 0x81, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x82, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eeb0[0x28] = { 0x83, 0x02, 0x00, 0x00, 0x84, 0x02, 0x00, 0x00, 0x85, 0x02, 0x00, 0x00, 0x86, 0x02, 0x00, 0x00, 0x87, 0x02, 0x00, 0x00, 0x88, 0x02, 0x00, 0x00, 0x89, 0x02, 0x00, 0x00, 0x8A, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_14055eed8[0x28] = { 0x8B, 0x02, 0x00, 0x00, 0x8C, 0x02, 0x00, 0x00, 0x8D, 0x02, 0x00, 0x00, 0x8E, 0x02, 0x00, 0x00, 0x8F, 0x02, 0x00, 0x00, 0x90, 0x02, 0x00, 0x00, 0x91, 0x02, 0x00, 0x00, 0x92, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140560c58[0x28] = { 0xFC, 0x09, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFD, 0x09, 0x00, 0x00, 0xFE, 0x09, 0x00, 0x00, 0xFF, 0x09, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140560c80[0x28] = { 0x01, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x02, 0x0A, 0x00, 0x00, 0x03, 0x0A, 0x00, 0x00, 0x04, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x05, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140561018[0x28] = { 0x89, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x8A, 0x0A, 0x00, 0x00, 0x8B, 0x0A, 0x00, 0x00, 0x8C, 0x0A, 0x00, 0x00, 0x8D, 0x0A, 0x00, 0x00, 0x8E, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x8F, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140561040[0x28] = { 0x90, 0x0A, 0x00, 0x00, 0x91, 0x0A, 0x00, 0x00, 0x92, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x93, 0x0A, 0x00, 0x00, 0x94, 0x0A, 0x00, 0x00, 0x95, 0x0A, 0x00, 0x00, 0x96, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140561068[0x28] = { 0x97, 0x0A, 0x00, 0x00, 0x98, 0x0A, 0x00, 0x00, 0x99, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x9A, 0x0A, 0x00, 0x00, 0x9B, 0x0A, 0x00, 0x00, 0x9C, 0x0A, 0x00, 0x00, 0x9D, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140561090[0x28] = { 0x9E, 0x0A, 0x00, 0x00, 0x9F, 0x0A, 0x00, 0x00, 0xA0, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xA1, 0x0A, 0x00, 0x00, 0xA2, 0x0A, 0x00, 0x00, 0xA3, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xA4, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

// External callees
extern class CForce* GetForce(int);
extern class CForce* GetPlayerForce();
extern class CPerson* GetPlayerPersonLocal();
extern int GetPlayerPersonIDLocal();
extern class CShip* GetShipByID(int);
extern class CTown* GetTownByID(int);
extern const char* GetWeatherNameStatic(enum EWeather, const char*);

// Internal Fleet.cpp functions
SPoint2D fn_1400ea690(const SPoint2D* pPt, int n);
void fn_1400ea7e0(void* a1); // 60B uses=['void']
void fn_1400ea830(void* a1, int a2); // 32B uses=['void']
void fn_1400ea860(void* a1, int a2); // 90B uses=['void']
void fn_1400ea8d0(void* a1, int a2); // 32B uses=['void']
void fn_1400ea930(void* a1); // 254B uses=['void']
void fn_1400eaa70(void* a1, int a2); // 435B uses=['void']
void fn_1400eae80(void* a1); // 195B uses=['void']
uint8_t fn_1400eaf80(const int& a1);
void fn_1400eafa0(void* a1, void* a2); // 506B uses=['void']
int fn_1400eb220(void* a1, int a2, int a3, int a4); // 311B uses=['i32', 'void']
void fn_1400ebe80(void* a1, int a2, int a3, int a4); // 310B uses=['void']
void fn_1400ec010(void* a1, int a2, void* a3, int a4, int a5); // 513B uses=['void']
void fn_1400ec2a0(int a1, void* a2, int a3); // 577B uses=['void']
int fn_1400ec580(void* a1, void* a2); // 264B uses=['i32']
void fn_1400ec6d0(void* a1); // 315B uses=[]
void fn_1400ed120(void* a1, int a2, int a3); // 81B uses=['void']
void fn_1400ed7a0(void* a1, int a2); // 67B uses=['void']
void fn_1400ed800(void* a1, int a2); // 67B uses=['void']
void fn_1400ed860(void* a1, int a2); // 373B uses=['void']
void fn_1400eda40(void* a1); // 230B uses=['void']
void fn_1400edb60(void* a1); // 230B uses=['void']
void fn_1400edc80(void* a1, int a2, int a3, int a4, int a5, int a6); // 1412B uses=[]
void fn_1400ee490(void* a1, int a2); // 210B uses=['void']
int fn_1400ee5a0(void* a1, int a2, int a3); // 350B uses=['void']
void fn_1400eef30(void* a1); // 72B uses=['void']
void fn_1400ef030(void* a1); // 128B uses=['void']
int fn_1400ef3f0(void* a1, int a2); // 126B uses=[]
int fn_1400ef490(void* a1, int a2); // 255B uses=[]
void fn_1400ef610(void* a1, void* a2, int a3); // 401B uses=['void']
void fn_1400ef8f0(void* a1, int a2); // 58B uses=['void']
void fn_1400ef940(void* a1, int a2); // 67B uses=['void']
void fn_1400ef9a0(void* a1); // 26B uses=['void']
void fn_1400efa60(void* a1); // 17B uses=['void']
void fn_1400efa80(void* a1, int a2); // 267B uses=[]
void fn_1400efbd0(void* a1, int a2); // 1337B uses=[]
uint8_t fn_1400f0260(const int& a1);
uint8_t fn_1400f0280(const int& a1);
void fn_1400f02a0(void* a1); // 223B uses=[]
int fn_1400f03c0(const uint8_t& a1);
uint8_t fn_1400f03e0(const int& a1);
uint8_t fn_1400f0400(const int& a1);
uint8_t fn_1400f0420(const int& a1);
uint8_t fn_1400f0440(int a1); // 54B uses=['i8']
void fn_1400f0490(int a1, void* a2, int a3); // 1296B uses=['void']
int fn_1400f0af0(const uint8_t& a1);
int fn_1400f0ca0(void* a1, int a2); // 153B uses=[]
int fn_1400f0d60(void* a1); // 158B uses=['i32']
int fn_1400f0e30(void* a1); // 51B uses=['i32']
void* fn_1400f0e70(void* a1); // 73B uses=['i64']
int fn_1400f0ed0(void* a1); // 122B uses=['i32']
int fn_1400f0f70(void* a1); // 75B uses=['i32']
int fn_1400f1090(void* a1); // 84B uses=['i32']
int fn_1400f1270(void* a1); // 1276B uses=['i32']
int fn_1400f1aa0(int a1, int a2, int a3); // 236B uses=['i32']
void* fn_1400f1bd0(void* a1); // 63B uses=['i64']
int fn_1400f1ca0(void* a1, void* a2, void* a3, void* a4); // 168B uses=[]
int fn_1400f1d80(void* a1, int a2); // 72B uses=['i32']
int fn_1400f1f80(void* a1); // 225B uses=[]
int fn_1400f20a0(void* a1, void* a2); // 77B uses=['void']
void* fn_1400f2140(void* a1); // 77B uses=['i64']
void* fn_1400f21a0(void* a1, int a2); // 34B uses=['i64']
int fn_1400f21d0(void* a1, void* a2, int a3); // 251B uses=['i32']
int fn_1400f2650(void* a1, void* a2, int a3); // 230B uses=[]
int fn_1400f27d0(void* a1, int a2, void* a3); // 222B uses=[]
int fn_1400f28f0(void* a1); // 102B uses=['i32']
int fn_1400f2a90(void* a1, int a2); // 197B uses=[]
void* fn_1400f2c50(void* a1); // 306B uses=['void']
int fn_1400f2ec0(void* a1); // 76B uses=['i32']
int fn_1400f2f70(void* a1); // 54B uses=[]
int fn_1400f2ff0(void* a1); // 17B uses=['i32', 'void']
void fn_1400f3010(void* a1, void* a2, void* a3); // 84B uses=['void']
int fn_1400f31e0(void* a1); // 145B uses=[]
void* fn_1400f3490(void* a1); // 94B uses=['i64', 'void']
int fn_1400f3570(void* a1); // 54B uses=['i32']
int fn_1400f35c0(void* a1); // 145B uses=['i32']
void* fn_1400f3d30(); // 40B uses=['i64']
void* fn_1400f3d70(); // 40B uses=['i64', 'void']
int fn_1400f3db0(int a1); // 11B uses=['void']
int fn_1400f3dc0(); // 40B uses=['i32']
int fn_1400f3e50(void* a1, int a2); // 63B uses=['i32']
int fn_1400f3ea0(int a1, int a2); // 60B uses=['i32']
int fn_1400f3f50(int a1); // 35B uses=['i32']
int fn_1400f4050(void* a1, void* a2); // 79B uses=['void']
int fn_1400f43f0(void* a1, void* a2); // 194B uses=['i32']
int fn_1400f47d0(void* a1, int a2); // 72B uses=['void']
int fn_1400f4930(void* a1); // 130B uses=['i32']
int fn_1400f4a30(void* a1, void* a2, void* a3); // 232B uses=[]
int fn_1400f4de0(void* a1); // 60B uses=['i32']
int fn_1400f4e30(void* a1); // 107B uses=[]
int fn_1400f4ec0(void* a1); // 53B uses=['i32']
int fn_1400f4f10(void* a1); // 33B uses=['void']
void* fn_1400f4f40(void* a1); // 19B uses=['i64', 'void']
void* fn_1400f4f60(void* a1); // 19B uses=['i64']
int fn_1400f53a0(void* a1); // 53B uses=['i32']
int fn_1400f5480(void* a1); // 25B uses=['i32']
void fn_1400f54a0(void* a1, int a2); // 284B uses=['void']
void fn_1400f60d0(); // 493B uses=['void']
void fn_1400f6340(void* a1, int a2); // 1603B uses=['void']
int& fn_1400f6b20(int& a1);
int& fn_1400f6b50(int& a1);
int& fn_1400f6b80(int& a1);
int& fn_1400f6bb0(int& a1);
int& fn_1400f6be0(int& a1);
int& fn_1400f6c10(int& a1);
int& fn_1400f6c40(int& a1);
int& fn_1400f6c70(int& a1);
int& fn_1400f6ca0(int& a1);
int& fn_1400f6cd0(int& a1);
int& fn_1400f6d00(int& a1);
int& fn_1400f6d30(int& a1);
void fn_1400f6d60(void* a1); // 2590B uses=['void']
void fn_1400f7a10(void* a1); // 170B uses=['void']
void fn_1400f7af0(void* a1); // 278B uses=['void']
void fn_1400f7c50(void* a1); // 326B uses=['void']
void fn_1400f7df0(void* a1); // 61B uses=['void']
void fn_1400f8000(void* a1); // 139B uses=['void']
void fn_1400f80b0(void* a1, void* a2); // 51B uses=['void']
int fn_1400f80f0(void* a1, int a2, int a3, int a4); // 970B uses=['i32', 'void']
int fn_1400f8780(void* a1); // 66B uses=['i32']
int fn_1400f8840(void* a1, int a2); // 61B uses=['i32']
int fn_1400f8950(void* a1); // 71B uses=['i32', 'void']
int fn_1400f8a70(void* a1, int a2, int a3); // 181B uses=[]
int fn_1400f8b60(void* a1); // 71B uses=['void']
int fn_1400f8c90(int a1); // 60B uses=['i32']
int fn_1400f8ef0(void* a1); // 69B uses=['i32']
int fn_1400f8f50(void* a1, int a2); // 81B uses=['void']
int fn_1400f8fc0(void* a1); // 71B uses=['i32']
int fn_1400f9020(void* a1); // 54B uses=['i32']
int fn_1400f9140(void* a1); // 69B uses=['i32']
int fn_1400f91a0(void* a1); // 90B uses=['i32']
int fn_1400f9350(void* a1); // 86B uses=['i32']
int fn_1400f93c0(void* a1); // 73B uses=['i32']
int fn_1400f9530(void* a1); // 166B uses=['i32']
int fn_1400f9600(int a1); // 189B uses=['i32']
int fn_1400f96f0(void* a1); // 107B uses=['i32']
int fn_1400f9c10(void* a1, void* a2); // 192B uses=['void']
int fn_1400f9d00(const uint8_t& a1);
uint8_t fn_1400f9d20(const int& a1);
int fn_1400f9d40(void* a1, int a2); // 248B uses=['void']
void fn_1400f9e80(void* a1); // 167B uses=['void']
int fn_1400f9f50(const uint8_t& a1);
uint8_t fn_1400f9f70(const int& a1);
int fn_1400f9f90(const uint8_t& a1);
uint8_t fn_1400f9fb0(const int& a1);
void fn_1400f9fd0(void* a1); // 1332B uses=['void']
void fn_1400fa660(void* a1); // 360B uses=['void']
int fn_1400fa830(void* a1); // 48B uses=['i32']
uint8_t fn_1400fa870(const int& a1);
uint8_t fn_1400fa890(const int& a1);
void fn_1400fa8b0(void* a1); // 4192B uses=['void']
void fn_1400fbd30(void* a1, int a2); // 280B uses=['void']
void fn_1400fbe90(void* a1, void* a2, int a3, int a4); // 736B uses=['void']
void fn_1400fc450(void* a1, int a2); // 146B uses=[]
int fn_1400fc510(void* a1); // 358B uses=['i32']
void fn_1400fc6d0(void* a1); // 1125B uses=['void']
void fn_1400fcc50(void* a1); // 66B uses=['void']
void fn_1400fccd0(void* a1); // 43B uses=['void']
void fn_1400fcd10(void* a1); // 196B uses=['void']
void fn_1400fcee0(void* a1); // 54B uses=['void']
void fn_1400fdab0(void* a1); // 83B uses=['void']
int fn_1400fdf50(const void* a1, void* a2); // 192B uses=['void']
uint8_t fn_1400fe040(const int& a1);
uint8_t fn_1400fe060(int a1); // 54B uses=['i8']
uint8_t fn_1400fe0b0(const int& a1);
void fn_1400fe0d0(void* a1); // 112B uses=['void']
void fn_1400fe160(void* a1, int a2); // 58B uses=['void']
void fn_1400fe1e0(void* a1, void* a2); // 63B uses=['void']
void fn_1400fe230(void* a1, int a2); // 69B uses=['void']
void fn_1400fe290(void* a1, int a2, int a3); // 118B uses=['void']
void fn_1400fe330(void* a1, int a2); // 728B uses=['void']
void fn_1400fe6c0(void* a1, int a2, int a3, int a4, int a5, int a6); // 395B uses=['void']
void fn_1400fe940(void* a1, int a2); // 25B uses=['void']
void fn_1400fe960(void* a1, int a2); // 58B uses=['void']
void fn_1400fe9b0(void* a1, int a2, int a3); // 161B uses=['void']
void fn_1400fea80(void* a1, int a2); // 143B uses=['void']
void fn_1400feb40(void* a1, int a2); // 58B uses=['void']
void fn_1400feb90(void* a1, int a2); // 58B uses=['void']
int fn_1400febe0(const uint8_t& a1);
uint8_t fn_1400fec00(const int& a1);
void fn_1400fecc0(void* a1, int a2); // 165B uses=[]
int fn_1400ff190(void* a1); // 16B uses=[]
int fn_1400ff1b0(void* a1); // 16B uses=[]
void fn_1400ff1d0(void* a1, int a2); // 64B uses=['void']
int fn_1400ff220(const uint8_t& a1);
uint8_t fn_1400ff240(const int& a1);
int fn_1400ff260(const uint8_t& a1);
uint8_t fn_1400ff280(const int& a1);
int fn_1400ff2a0(const uint8_t& a1);
uint8_t fn_1400ff2c0(const int& a1);
int fn_1400ff2e0(const uint8_t& a1);
int fn_140101370(const uint8_t& a1);
void fn_140101390(void* a1, int a2); // 202B uses=['void']
void fn_140101490(void* a1); // 808B uses=[]
int fn_140101890(void* a1, int a2); // 88B uses=['void']
void fn_140101900(void* a1, int a2); // 183B uses=['void']
void fn_1401019f0(void* a1, int a2, int a3); // 323B uses=['void']
int fn_140101b90(void* a1); // 107B uses=['i32']
int fn_140101c20(void* a1); // 96B uses=['i32']
int fn_140101ca0(void* a1); // 109B uses=['i32']
int fn_140101d30(); // 99B uses=['i32']

// Additional .rdata message sets
static const uint8_t g_rdata_140560f28[0x28] = { 0x60, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x61, 0x0A, 0x00, 0x00, 0x62, 0x0A, 0x00, 0x00, 0x63, 0x0A, 0x00, 0x00, 0x64, 0x0A, 0x00, 0x00, 0x65, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x66, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_140560f78[0x28] = { 0x6B, 0x0A, 0x00, 0x00, 0x6C, 0x0A, 0x00, 0x00, 0x6D, 0x0A, 0x00, 0x00, 0x6E, 0x0A, 0x00, 0x00, 0x6F, 0x0A, 0x00, 0x00, 0x70, 0x0A, 0x00, 0x00, 0x71, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x72, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t g_rdata_1405610b8[0x28] = { 0xA5, 0x0A, 0x00, 0x00, 0xA6, 0x0A, 0x00, 0x00, 0xA7, 0x0A, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xA8, 0x0A, 0x00, 0x00, 0xA9, 0x0A, 0x00, 0x00, 0xAA, 0x0A, 0x00, 0x00, 0xAB, 0x0A, 0x00, 0x00, 0xAC, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const SMessageSet g_rdata_14055e9f0 = { { 83, 84, 85, 86, 87, 88, -1, 89, -1 }, 0 };
static const SMessageSet g_rdata_140560d48 = { { 2593, -1, 2594, 2595, 2596, 2597, 2598, -1, 2599 }, 0 };
static const SMessageSet g_rdata_140560d70 = { { 2600, -1, -1, -1, 2601, 2602, 2603, -1, 2604 }, 0 };
static const SMessageSet g_rdata_140560d98 = { { 2605, -1, 2606, -1, 2607, 2608, 2609, -1, -1 }, 0 };
static const SMessageSet g_rdata_1405610e0 = { { 2733, 2734, 2735, 2736, 2737, 2738, -1, 2739, -1 }, 0 };
static const SMessageSet g_rdata_140561108 = { { 2740, 2741, 2742, 2743, 2744, 2745, -1, 2746, -1 }, 0 };
static const SMessageSet g_rdata_140561130 = { { 2747, 2748, 2749, 2750, 2751, 2752, -1, 2753, -1 }, 0 };

// Refined external prototypes (exact ABI / return widths)
inline int Abs(int nVal) {
    return (nVal > 0) ? nVal : -nVal;
}

// Refined internal prototypes
int fn_1400eac90(void* a1, int a2);
uint64_t fn_1400eb3b0(void* a1, int a2);
uint64_t fn_1400eb8e0(void* a1, int a2, int a3, int a4);
uint64_t fn_1400ebbb0(void* a1, int a2, int a3);
void fn_1400ebe20(void* a1);
int fn_1400ec860(void* a1);
int fn_1400ece90(void* a1);
int fn_1400ee760(void* a1);
void fn_1400eef90(void* a1);
int fn_1400f18b0(void* a1, int a2);
int fn_1400f19b0(void* a1, int a2);
void* fn_1400f1c20(void* a1, int a2);
int fn_1400f1de0(void* a1);
int fn_1400f1ed0(void* a1);
int fn_1400f2970(void* a1, int a2, int a3);
int fn_1400f2dd0(int a1);
int fn_1400f3110(void* a1);
int fn_1400f3390(void* a1, int a2);
int fn_1400f3680(void* a1, int a2, void* a3);
int fn_1400f3c60(void* a1);
void* fn_1400f3f80(int a1);
int fn_1400f40c0(int a1);
int fn_1400f4220(int a1);
int fn_1400f44f0(void* a1, void* a2, void* a3, void* a4, void* a5);
int fn_1400f50a0(void* a1);
int fn_1400f5220(int a1);
int fn_1400f5240(void* a1);
int fn_1400f5610(int a1, void* a2);
void fn_1400f7e40(void* a1);
int fn_1400f8bc0(void* a1, int a2);
int fn_1400f8d50(const SPoint& a1, const CAngle& a2);
int fn_1400f8e20(void* a1);
int fn_1400f9070(void* a1);
int fn_1400fcf30(void* a1, int a2, int a3);
int fn_1400fd5d0(void* a1, int a2, int a3);
int fn_1400fd750(void* a1, int a2);
void fn_1400fe1b0(void* a1, const SPoint& a2);

// ==========================================================================
// Internal helper structs and static data tables
// ==========================================================================
struct CObject64 {
    virtual int v0();
    virtual int v1();
    virtual const char* v2();
    virtual int v3();
    virtual uint64_t IsValid();
};

struct CAngleExt {
    uint8_t GetByte() const;
};
// One period's account of a local fleet: SLocalFleet (Fleet.h) holds the last period's at +0x00 and the current
// one's at +0x0C (FleetInformationView.cpp reads the current expense +0x0C, income +0x10 and investment +0x14).
struct SLocalHalf {
    int32_t m_nExpense; // +0x00
    int32_t m_nIncome;  // +0x04
    int32_t m_nInvest;  // +0x08
};
static_assert(sizeof(SLocalHalf) == 0x0C, "SLocalHalf size");

// GLOBAL: DK4HD 0x14054e680
static const int s_anSeaEventOdds[2][20] = {
    { 30, 65, 153, 158, 159, 165, 166, 168, 171, 172, 173, 174, 178, 181, 185, 191, 194, 196, 198, 200 },
    { 20, 50, 139, 144, 145, 151, 152, 154, 157, 158, 159, 160, 164, 167, 171, 191, 194, 196, 198, 200 },
};

// GLOBAL: DK4HD 0x140684c90
static const char* s_aszOrderName[10] = {
    "\x8dU\x8c\x82",
    "\x88\xcf\x94""C",
    "\x8c_\x96\xf1",
    "\x8a\xf1\x8d`",
    "\x8f\xa3\x89\xfa",
    "\x8dU\x8c\x82",
    "\x94s\x91\x96",
    "\x93\xa6\x96S",
    "\x9cp\x9cj",
    "\x8a""C\x91\xaf",
};

struct SCompanion {
    int32_t m_nPerson;
    int32_t m_nCabin;
};
static_assert(sizeof(SCompanion) == 8, "SCompanion size");

struct SExpParam {
    int32_t m_nNum0;
    int32_t m_nDen0;
    int32_t m_nSub0;
    int32_t m_nNum1;
    int32_t m_nDen1;
    int32_t m_nSub1;
};
static_assert(sizeof(SExpParam) == 0x18, "SExpParam size");

// GLOBAL: DK4HD 0x140684ed0
static SExpParam g_aExpTable_140684ed0[17] = {
    { 1, 1, 0, 4, 1, 1 },
    { 1, 1, 1, 3, 1, 2 },
    { 0, 1, 0, 7, 2, 0 },
    { 0, 1, 0, 3, 1, 1 },
    { 0, 1, 0, 5, 1, 4 },
    { 4, 1, 3, 1, 1, 1 },
    { 3, 1, 2, 2, 1, 1 },
    { 2, 1, 0, 2, 1, 0 },
    { 2, 1, 1, 1, 1, 0 },
    { 3, 2, 0, 3, 2, 1 },
    { 1, 1, 1, 3, 1, 1 },
    { 1, 1, 1, 3, 1, 1 },
    { 3, 1, 2, 2, 1, 2 },
    { 2, 1, 2, 1, 1, 1 },
    { 4, 1, 3, 1, 1, 1 },
    { 7, 1, 3, 0, 1, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

// GLOBAL: DK4HD 0x14054e770
static const int g_abForceFlag_14054e770[26] = {
    1, 1, 1, 1, 1, 0, 0, 1,
    0, 1, 0, 0, 0, 1, 0, 1,
    1, 1, 0, 1, 1, 1, 1, 1,
    0, 0
};

// The world data's fleet record (dk4_types.h / WorldData.h): the fields Fleet.cpp reads
struct FixFleet {
    uint8_t commander; // +0x00 PersonID
    uint8_t ships[5];  // +0x01 ShipID (0xD0 = empty)
};

// ==========================================================================
// Part 1: 0x1400ea470..0x1400efbd0 (62 annotated + 1 synthesized deleting dtor)
// ==========================================================================
// FUNCTION: DK4HD 0x1400ea470
CFleetShip::CFleetShip(const CFleetShip& rSrc) {
    m_byShip = rSrc.m_byShip;
    m_byMobileShip = rSrc.m_byMobileShip;
}

// FUNCTION: DK4HD 0x1400ea4d0
CFleetShip::CFleetShip() {
    m_byShip = 0xD0;
    m_byMobileShip = 0x15;
}

// FUNCTION: DK4HD 0x1400ea510
CFleetShip::~CFleetShip() {
}

// FUNCTION: DK4HD 0x1400ea530
CFleetShip& CFleetShip::operator=(const CFleetShip& rSrc) {
    m_byShip = rSrc.m_byShip;
    m_byMobileShip = rSrc.m_byMobileShip;
    return *this;
}

// FUNCTION: DK4HD 0x1400ea580
CCrustPos& CCrustPos::operator=(const SPoint& pt) {
    x = pt.x;
    y = pt.y;
    return *this;
}

// FUNCTION: DK4HD 0x1400ea5c0
SWorldPos& SWorldPos::operator=(const CCrustPos& pos) {
    x = pos.x * 0x80;
    y = pos.y * 0x80;
    return *this;
}

// FUNCTION: DK4HD 0x1400ea610
CCrustPos::operator tagPOINT() const {
    tagPOINT pos;
    pos.x = x;
    pos.y = y;
    return pos;
}

// FUNCTION: DK4HD 0x1400ea690
SPoint2D fn_1400ea690(const SPoint2D* pPt, int n) {
    SPoint2D pt;
    pt.x = pPt->x - n;
    pt.y = pPt->y - n;
    return pt;
}

// FUNCTION: DK4HD 0x1400ea710
CAngle CAngle::operator-(int nAngle) const {
    return CAngle((int)m_byAngle - nAngle);
}

// FUNCTION: DK4HD 0x1400ea7e0
void fn_1400ea7e0(void* a1) {
    fn_1400fe290((uint8_t*)a1 + 0x80, 0, 0);
}

// FUNCTION: DK4HD 0x1400ea830
void fn_1400ea830(void* a1, int a2) {
    ((SLocalFleet*)a1)->m_nVal0C += a2;
}

// FUNCTION: DK4HD 0x1400ea860
void fn_1400ea860(void* a1, int a2) {
    ((CFleet*)a1)->m_byFatigue = fn_1400f0260((ClampInt((static_cast<int>(0)), (static_cast<int>((int)((CFleet*)a1)->m_byFatigue + a2)), (static_cast<int>(100)))));
}

// FUNCTION: DK4HD 0x1400ea8d0
void fn_1400ea8d0(void* a1, int a2) {
    ((SLocalFleet*)a1)->m_nVal14 += a2;
}

// FUNCTION: DK4HD 0x1400ea900
void SLocalFleet::AddMoney(int a2) {
    m_nVal10 += a2;
}

// FUNCTION: DK4HD 0x1400ea930
void fn_1400ea930(void* a1) {
    if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 4 && ((CFleet*)a1)->GetTownID() == 0x62 && !fn_1400f9020(a1)) {
        if ((reinterpret_cast<const CTown*>(GetTownByID(((CFleet*)a1)->GetDestTown()))->IsAtPos((reinterpret_cast<struct SPoint const *>(&((CFleet*)a1)->GetPos()))))) {
            fn_1400fe1b0(a1, ((CLocator*)((uint8_t*)GetTownByID(((CFleet*)a1)->GetDestTown()) + 8))->GetHarbourPos());
            fn_1400eaa70(a1, ((CFleet*)a1)->GetDestTown());
        }
    }
}

// FUNCTION: DK4HD 0x1400eaa70
void fn_1400eaa70(void* a1, int a2) {
    if (((CFleet*)a1)->IsPlayerFleet()) {
        void* pTown = GetTownByID(a2);
        if (pTown) {
            (reinterpret_cast<CTown*>(pTown)->SetDiscovered((static_cast<int>(1))));
            fn_1400feb40(((void*)((GetWorldData()))), (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea()))));
            void* pOldTown = GetTownByID((reinterpret_cast<const CFleet*>(a1)->GetLastTown()));
            if ((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea()))) != (static_cast<int>((reinterpret_cast<const CTown*>(pOldTown)->GetSeaArea())))) {
                fn_1400fe0d0(((void*)((GetFleetElement()))));
            }
        }
        for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            fn_1400fe230(((void*)((GetFleet((static_cast<int>(eFleet)))))), 0);
        }
    } else if (!((CFleet*)a1)->IsPlayerForce() && fn_1400f8ef0(a1)) {
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pMobileShip = ((CFleet*)a1)->GetMobileShip(eFleetShip);
            if (pMobileShip) {
                (reinterpret_cast<CMobileShip*>(pMobileShip)->RestoreStats());
            }
        }
    }
    fn_1400fe290((uint8_t*)a1 + 0x80, 3, 0);
    ((CFleet*)a1)->m_byTown = fn_1400ff240(a2);
}

// FUNCTION: DK4HD 0x1400eac90
int fn_1400eac90(void* a1, int a2) {
    if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) != 6) {
        void* pTown = GetTownByID(a2);
        int eForce = ((CFleet*)a1)->GetForceID();
        if (eForce != 0x1A) {
            int eHolder = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetExclusiveForce())));
            if (eHolder != 0x1A) {
                if ((static_cast<int>((reinterpret_cast<const CForce*>(GetForce(eForce))->GetRelation((static_cast<enum EForce>(eHolder)))))) == 2) {
                    (ExecAutoTownBattle((reinterpret_cast<class CFleet *>(a1)), (reinterpret_cast<class CTown *>(GetTownByID(a2))), (static_cast<enum EForce>(eHolder))));
                }
            }
        } else if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 9) {
            if ((reinterpret_cast<const CTown*>(pTown)->GetPlayerShare()) > 0) {
                int aeShareForce[3];
                int nCount = (reinterpret_cast<const CTown*>(pTown)->GetShareForces((reinterpret_cast<enum EForce *>(aeShareForce))));
                if (nCount == 1) {
                    if ((reinterpret_cast<const CTown*>(pTown)->GetDevelop((static_cast<enum ETownDevelop>(1)))) / 100 + 200 <= (GetCrtRandMod((static_cast<int>(300))))) {
                        (ExecAutoTownBattle((reinterpret_cast<class CFleet *>(a1)), (reinterpret_cast<class CTown *>(pTown)), (static_cast<enum EForce>(0x1A))));
                    }
                }
            }
        }
    }
    return ((CFleet*)a1)->IsValid();
}

// FUNCTION: DK4HD 0x1400eae80
void fn_1400eae80(void* a1) {
    if (((CFleet*)a1)->GetTownID() != 0x62) {
        if (((CFleet*)a1)->GetDestTown() != 0x62 && ((CFleet*)a1)->GetTownID() != ((CFleet*)a1)->GetDestTown()) {
            if (!((CFleet*)a1)->IsPlayerForce() || fn_1400f9070(a1)) {
                fn_1400eef90(a1);
                fn_1400fe9b0(a1, (reinterpret_cast<const CFleet*>(a1)->GetLastTown()), ((CFleet*)a1)->GetDestTown());
            }
        }
    } else {
        fn_1400ee760(a1);
    }
}

// FUNCTION: DK4HD 0x1400eaf80
uint8_t fn_1400eaf80(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400eafa0
void fn_1400eafa0(void* a1, void* a2) {
    int aeShip[5];
    if (((CFleet*)a1)->GetShipIDs(aeShip, 0, 1) <= 4) {
        void* pShip = ((void*)((reinterpret_cast<CShipElement*>(((void*)((GetShipElement()))))->FindFreeShip())));
        if (pShip) {
            int eTown = (reinterpret_cast<const CFleet*>(a1)->GetLastTown());
            if (eTown >= 0 && eTown < 0x61) {
                int aeShip2[207];
                int nNum = (reinterpret_cast<const CTown*>(GetTownByID(eTown))->GetShipTypes((reinterpret_cast<enum EShipType *>(aeShip2)), (static_cast<int>(4))));
                if (nNum > 0) {
                    CShipBase* pBaseShip = (CShipBase*)GetShipByID(aeShip2[(GetCrtRandMod((static_cast<int>(nNum))))]);
                    int nProfit = fn_1400f4ec0(a2);
                    if (nProfit > 0) {
                        if ((uint32_t)pBaseShip->GetPrice() < (uint32_t)nProfit) {
                            if ((GetCrtRandMod((static_cast<int>(500)))) < (reinterpret_cast<const CPerson*>(((CFleet*)a1)->GetLeaderPerson())->GetSkill((static_cast<enum ESkill>(3))))) {
                                (reinterpret_cast<CShip*>(pShip)->BuildCopy((static_cast<int>((reinterpret_cast<const CShip*>(pBaseShip)->GetID()))), (static_cast<int>(0x62))));
                                ((CFleet*)a1)->AddShip((reinterpret_cast<const CShip*>(pShip)->GetID()), 6);
                                fn_1400ea830(a2, pBaseShip->GetPrice());
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400eb220
int fn_1400eb220(void* a1, int a2, int a3, int a4) {
    void* pFleet = ((void*)((reinterpret_cast<CFleetElement*>(a1)->Get((static_cast<int>(a3))))));
    if (((CFleet*)pFleet)->GetTownID() != 0x62 && a4 != 5) {
        fn_1400eef90(pFleet);
    }
    if (!((CFleet*)pFleet)->CompactShips()) {
        return 0;
    }
    if (a3 == ((CFleetElement*)a1)->m_aMobileFleet[a2].GetFleetID()) {
        fn_1400fe960(&((CFleetElement*)a1)->m_aMobileFleet[a2], a4);
        return 1;
    } else {
        if (((CFleetElement*)a1)->m_aMobileFleet[a2].IsValid()) {
            fn_140101900(a1, a2);
        }
        fn_1400fe330(&((CFleetElement*)a1)->m_aMobileFleet[a2], a3);
        fn_1400fe960(&((CFleetElement*)a1)->m_aMobileFleet[a2], a4);
        return fn_1400f9d40(pFleet, a2);
    }
}

// FUNCTION: DK4HD 0x1400eb3b0
uint64_t fn_1400eb3b0(void* a1, int a2) {
    CFleet* pFleet = (CFleet*)((void*)((GetFleet((static_cast<int>(a2))))));
    if (!pFleet->IsValid()) {
        fn_1400ea7e0(pFleet);
    }
    int bHasMain = 0;
    int eSlot = 5;
    int bFound = 0;
    int eMobileFleet;
    for (eMobileFleet = 1; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
        if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].IsValid()) {
            if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetFleetID() == a2) {
                if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide() != 5) {
                    return 1;
                }
                bFound = 1;
                eSlot = eMobileFleet;
            } else {
                if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide() == 2) {
                    bHasMain = 1;
                }
            }
        } else {
            if (eSlot == 5) {
                eSlot = eMobileFleet;
            }
        }
    }
    int nKind;
    if (!bHasMain) {
        nKind = 2;
    } else {
        void* pForce = pFleet->GetForce();
        if (pForce) {
            if ((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetRelation((static_cast<enum EForce>((GetPlayerForceIdHelper()))))))) == 2) {
                nKind = 3;
            } else {
                nKind = 1;
            }
        } else {
            nKind = 3;
        }
    }
    if (bFound) {
        fn_1400eb220(a1, eSlot, a2, nKind);
        return 1;
    }
    if (eSlot == 5) {
        for (eMobileFleet = 1; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
            if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide() == 5) {
                fn_140101900(a1, eMobileFleet);
                eSlot = eMobileFleet;
            }
        }
    }
    if (eSlot == 5) {
        for (eMobileFleet = 1; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
            if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide() == nKind) {
                fn_140101900(a1, eMobileFleet);
                eSlot = eMobileFleet;
            }
        }
    }
    if (eSlot == 5) {
        for (eMobileFleet = 1; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
            switch (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide()) {
            case 1:
            case 3:
                fn_140101900(a1, eMobileFleet);
                eSlot = eMobileFleet;
                break;
            }
        }
    }
    if (eSlot == 5) {
        return 0;
    }
    if (fn_1400eb220(a1, eSlot, a2, nKind)) {
        SLocus sLocus;
        sLocus.m_byAngle = (uint8_t)((const CAngle*)&((const CFleet*)((void*)((GetFleet((static_cast<int>(a2)))))))->GetCourse())->Get();
        sLocus.m_Pos = reinterpret_cast<const CCrustPos*>(&(((CLocator*)((uint8_t*)((void*)((GetFleet((static_cast<int>(a2)))))) + 8))->GetPos()))->GetWorldPos();
        (reinterpret_cast<CMobileShipElement*>(((void*)((GetMobileShipElement()))))->SetAllLocus((static_cast<enum EMobileFleet>(eSlot)), (*reinterpret_cast<struct SLocus const*>(&sLocus))));
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400eb8e0
uint64_t fn_1400eb8e0(void* a1, int a2, int a3, int a4) {
    int eMobileFleet = fn_1400f3390(a1, a2);
    if (eMobileFleet != 5) {
        fn_1400eb220(a1, eMobileFleet, a2, a3);
        return 1;
    }
    for (eMobileFleet = 1; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
        if (!((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].IsValid()
            || (a4 && ((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide() == 5)) {
            if (!a4 && eMobileFleet == 3) {
                switch ((reinterpret_cast<const CFleet*>(((void*)((GetFleet((static_cast<int>(a2)))))))->GetOrder())) {
                case 0:
                case 7:
                case 8:
                    break;
                default:
                    continue;
                }
            }
            if (fn_1400eb220(a1, eMobileFleet, a2, a3)) {
                SLocus sLocus;
                sLocus.m_byAngle = (uint8_t)((const CAngle*)&((const CFleet*)((void*)((GetFleet((static_cast<int>(a2)))))))->GetCourse())->Get();
                sLocus.m_Pos = reinterpret_cast<const CCrustPos*>(&(((CLocator*)((uint8_t*)((void*)((GetFleet((static_cast<int>(a2)))))) + 8))->GetPos()))->GetWorldPos();
                (reinterpret_cast<CMobileShipElement*>(((void*)((GetMobileShipElement()))))->SetAllLocus((static_cast<enum EMobileFleet>(eMobileFleet)), (*reinterpret_cast<struct SLocus const*>(&sLocus))));
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400ebbb0
uint64_t fn_1400ebbb0(void* a1, int a2, int a3) {
    uint32_t bFound = 0;
    for (int eMobileFleet = 1; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
        if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].IsValid()) {
            if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetFleetID() == a2) {
                bFound = 1;
                fn_1400eb220(a1, eMobileFleet, a2, a3);
            } else {
                fn_140101900(a1, eMobileFleet);
            }
        }
    }
    if (!bFound) {
        if (fn_1400eb220(a1, 1, a2, a3)) {
            SLocus sLocus;
            sLocus.m_byAngle = (uint8_t)((const CAngle*)&((const CFleet*)((void*)((GetFleet((static_cast<int>(a2)))))))->GetCourse())->Get();
            sLocus.m_Pos = reinterpret_cast<const CCrustPos*>(&(((CLocator*)((uint8_t*)((void*)((GetFleet((static_cast<int>(a2)))))) + 8))->GetPos()))->GetWorldPos();
            (reinterpret_cast<CMobileShipElement*>(((void*)((GetMobileShipElement()))))->SetAllLocus((static_cast<enum EMobileFleet>(1)), (*reinterpret_cast<struct SLocus const*>(&sLocus))));
            return 1;
        }
    }
    return bFound;
}

// FUNCTION: DK4HD 0x1400ebe20
void fn_1400ebe20(void* a1) {
    *(SLocalHalf*)&((SLocalFleet*)a1)->m_nVal00 = *(SLocalHalf*)&((SLocalFleet*)a1)->m_nVal0C;
    fn_1400fccd0(&((SLocalFleet*)a1)->m_nVal0C);
}

// FUNCTION: DK4HD 0x1400ebe80
void fn_1400ebe80(void* a1, int a2, int a3, int a4) {
    int nVal = a3;
    if (a4 == 0x1b) {
        switch ((static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetCondition())))) {
        case 0:
            nVal += 2;
            break;
        case 1:
        case 2:
            nVal++;
            break;
        }
    }
    if ((static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetCondition()))) == 5) {
        nVal--;
    }
    switch (a2) {
    case 0x10:
    case 0x18:
        nVal++;
        break;
    case 0x0c:
        nVal += 2;
        break;
    case 2:
        {
            int nRandMax = 5 - ((reinterpret_cast<const CPerson*>(a1)->GetSkill((static_cast<enum ESkill>(0)))) - (reinterpret_cast<const CPerson*>(a1)->GetHP())) / 100;
            if (nRandMax > 1) {
                nVal -= (GetCrtRandMod((static_cast<int>(nRandMax))));
            }
        }
        break;
    }
    (reinterpret_cast<CPerson*>(a1)->AddHP((static_cast<int>(nVal))));
}

static int s_anMoodTable1[6][10] = {
    { 4, 3, 2, 1, 7, 7, 7, 7, 7, 7 },
    { 3, 7, 7, 7, 7, 7, 7, 7, 7, 2 },
    { 3, 7, 7, 7, 7, 7, 7, 7, 7, 0 },
    { 4, 7, 7, 7, 7, 7, 7, 7, 7, 2 },
    { 3, 3, 7, 7, 7, 7, 7, 7, 7, 3 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

static int s_anMoodTable2[5][10] = {
    { 4, 7, 3, 1, 7, 7, 7, 7, 7, 7 },
    { 4, 7, 7, 3, 7, 7, 7, 7, 0, 0 },
    { 4, 7, 3, 7, 7, 7, 7, 7, 0, 0 },
    { 4, 7, 7, 7, 7, 7, 7, 7, 7, 1 },
    { 7, 7, 7, 7, 7, 7, 7, 7, 3, 1 },
};

static const char* s_apszCrewMenu[2] = {
    "\x90\x85\x95\x76\x95\xd2\x90\xac",
    "\x91\x44\x82\xf0\x8e\xcc\x82\xc4\x82\xe9",
};

// FUNCTION: DK4HD 0x1400ec010
void fn_1400ec010(void* a1, int a2, void* a3, int a4, int a5) {
    int nMood = (static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetMood())));
    if (a2 != 0x10 && a2 != 0x0c) {
        const int nNum = 10;
        if (nMood != 5) {
            int nRand = (GetCrtRandMod((static_cast<int>(nNum))));
            int nNext = s_anMoodTable1[nMood][nRand];
            if (nNext != 7) {
                (reinterpret_cast<CPerson*>(a1)->SetMood((static_cast<enum EMood>(nNext))));
            }
            return;
        }
    }
    if (nMood == 5) {
        if ((GetCrtRandMod((static_cast<int>(500)))) < a4 / 2 + (reinterpret_cast<const CPerson*>(a1)->GetAbility((static_cast<enum EAbility>(4)))) * 2) {
            (reinterpret_cast<CPerson*>(a1)->SetMood((static_cast<enum EMood>(3))));
            if (a3) {
                (reinterpret_cast<CPerson*>(a3)->AddExp((static_cast<unsigned int>(10)), (static_cast<unsigned int>(10)), (static_cast<int>(1))));
            }
            return;
        }
    }
    if ((static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetCondition()))) == 1 && (GetCrtRandMod((static_cast<int>(5)))) == 0
        && (reinterpret_cast<const CPerson*>(a1)->GetHP()) < reinterpret_cast<const CPerson*>(a1)->GetMaxHP() * 9 / 10
        && (a5 + a4) / 2 < (GetCrtRandMod((static_cast<int>(500))))) {
        (reinterpret_cast<CPerson*>(a1)->SetMood((static_cast<enum EMood>(4))));
        return;
    }
    if (a2 == 2 && (a5 + a4) / 2 < (GetCrtRandMod((static_cast<int>(500))))
        && (GetCrtRandMod((static_cast<int>(100)))) < (reinterpret_cast<const CPerson*>(a1)->GetTotalLevel())) {
        (reinterpret_cast<CPerson*>(a1)->SetMood((static_cast<enum EMood>(4))));
    }
}

// FUNCTION: DK4HD 0x1400ec2a0
void fn_1400ec2a0(int a1, void* a2, int a3) {
    switch (a1) {
    case 4:
        for (int i = 0; i < a3; i++) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            if ((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetMood()))) == 0 && (GetCrtRandMod((static_cast<int>(2)))) == 0) {
                (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(4))));
            }
        }
        break;
    case 0x0e:
        for (int i = 0; i < a3; i++) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            switch ((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetMood())))) {
            case 1:
                (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(0))));
                break;
            case 2:
                (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(1))));
                break;
            case 3:
                (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(2))));
                break;
            case 4:
                (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(3))));
                break;
            }
        }
        break;
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x1b:
        break;
    default:
        for (int i = 0; i < a3; i++) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            int nMood = (static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetMood())));
            if (nMood < 5) {
                const int nNum = 10;
                int nNext = s_anMoodTable2[nMood][(GetCrtRandMod((static_cast<int>(nNum))))];
                if (nNext != 7) {
                    (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(nNext))));
                }
            }
        }
        break;
    }
}

// FUNCTION: DK4HD 0x1400ec580
int fn_1400ec580(void* a1, void* a2) {
    int nRes = 3;
    int nForce1 = ((CFleet*)a1)->GetForceID();
    int nForce2 = ((CFleet*)a2)->GetForceID();
    if (nForce1 != 0x1a) {
        if (nForce2 != 0x1a) {
            void* pForce = GetForce(nForce1);
            if (nForce2 != nForce1 && (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetRelation((static_cast<enum EForce>(nForce2)))))) == 2) {
                nRes = 0;
            }
        } else {
            if (nForce1 == (GetPlayerForceIdHelper())) {
                if ((reinterpret_cast<const CFleet*>(a2)->GetOrder()) == 9) {
                    nRes = 1;
                } else if ((reinterpret_cast<const CFleet*>(a2)->GetOrder()) == 8 && !fn_1400f9350(a2)) {
                    nRes = 2;
                }
            }
        }
    } else {
        if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 9 && ((CFleet*)a2)->IsPlayerForce()) {
            nRes = 1;
        }
    }
    return nRes;
}

// FUNCTION: DK4HD 0x1400ec6d0
void fn_1400ec6d0(void* a1) {
    CFleetShip acFleetShip[5];
    if (fn_1400f21d0(a1, acFleetShip, 1) <= 0) {
        SGameSeed sGameSeed((reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetScenario()));
        ((CFleet*)a1)->Init(&sGameSeed);
    }
    if (!((CFleet*)a1)->IsValid()) {
        fn_1400ea7e0(a1);
    }
}

// FUNCTION: DK4HD 0x1400ec860
int fn_1400ec860(void* a1) {
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        CFleet* pFleet = (CFleet*)((void*)((reinterpret_cast<CFleetElement*>(a1)->Get((static_cast<int>(eFleet))))));
        if (pFleet && pFleet->IsValid() && pFleet->GetTownID() == 0x62) {
            if (!pFleet->IsPlayerFleet() && pFleet->IsPlayerForce()) {
                continue;
            }
            if (GetDk4Game()->IsInSeaBattle() && fn_1400f8ef0(pFleet)) {
                continue;
            }
            int bDestroy = 0;
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
                if (pShip && pShip->IsValid() && pShip->GetDurability() <= 0) {
                    if (pFleet->IsPlayerFleet()) {
                        CPerson* pCaptain = (CPerson*)((void*)((reinterpret_cast<const CShip*>(((void*)((reinterpret_cast<const CShipObject*>(pShip)->GetShip()))))->GetCaptain())));
                        if (fn_1400f8c90(eFleetShip) || pCaptain != 0 || pCaptain->IsPlayer()) {
                            (ShowNarrationMessageId((static_cast<int>(0x16c)), pShip->GetName()));
                        } else {
                            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCaptain)), (reinterpret_cast<int const *>(g_rdata_140561040)), pShip->GetName()));
                        }
                        if (pCaptain) {
                            (reinterpret_cast<CPerson*>(pCaptain)->AddExp((static_cast<unsigned int>(300)), (static_cast<unsigned int>(500)), (static_cast<int>(1))));
                        }
                    }
                    pFleet->RemoveShip(eFleetShip);
                }
            }
            if ((reinterpret_cast<const CFleet*>(pFleet)->GetFlagshipId()) == 0xd0) {
                fn_1400ece90(pFleet);
                if ((reinterpret_cast<const CFleet*>(pFleet)->GetFlagshipId()) == 0xd0) {
                    bDestroy = 1;
                }
            }
            if (!bDestroy) {
                int nShortShip = fn_1400f3c60(pFleet);
                while ((reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) && nShortShip != 6) {
                    if (pFleet->IsPlayerFleet()) {
                        CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShipObject((static_cast<enum EFleetShip>(nShortShip))))));
                        CPerson* pCaptain = (CPerson*)((void*)((reinterpret_cast<const CShip*>(((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShip((static_cast<enum EFleetShip>(nShortShip)))))))->GetCaptain())));
                        if (fn_1400f8c90(nShortShip) || (pCaptain != 0 && pCaptain->IsPlayer())) {
                            (ShowNarrationMessageId((static_cast<int>(0x16d)), pShip->GetName()));
                        } else {
                            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCaptain)), (reinterpret_cast<int const *>(g_rdata_140561068)), pShip->GetName()));
                        }
                        if (pFleet->GetCrew() > 0) {
                            while ((reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())) {
                                if ((ShowStringMenu((reinterpret_cast<char const * *>(s_apszCrewMenu)), (static_cast<int>(2)), (reinterpret_cast<struct SMenuOption const *>(0)))) == 0) {
                                    if (fn_1400fa830(pFleet)) {
                                        break;
                                    }
                                } else {
                                    CShip* pShip2 = (CShip*)((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShip((static_cast<enum EFleetShip>(nShortShip))))));
                                    CPerson* pPerson2 = (CPerson*)((void*)((reinterpret_cast<const CShip*>(pShip2)->GetCaptain())));
                                    if (pPerson2->IsPlayer()) {
                                        pPerson2 = (CPerson*)((void*)((reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(a1)->GetPlayerFleet()))))->GetPostSpeakerPtr((static_cast<enum EPost>(1))))));
                                    }
                                    if ((ShowYesNoPersonTable((reinterpret_cast<class CPerson *>(pPerson2)), (reinterpret_cast<int const *>(g_rdata_140561090)), pShip2->GetName()))) {
                                        pFleet->RemoveShip(nShortShip);
                                        break;
                                    }
                                }
                            }
                        } else {
                            bDestroy = 1;
                            break;
                        }
                    } else {
                        pFleet->RemoveShip(nShortShip);
                    }
                    nShortShip = fn_1400f3c60(pFleet);
                }
                if ((reinterpret_cast<const CFleet*>(pFleet)->GetFlagshipId()) == 0xd0) {
                    fn_1400ece90(pFleet);
                    if ((reinterpret_cast<const CFleet*>(pFleet)->GetFlagshipId()) == 0xd0) {
                        bDestroy = 1;
                    }
                }
            }
            if (bDestroy) {
                pFleet->Dissolve(0);
            }
        }
    }
    return (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying());
}

// FUNCTION: DK4HD 0x1400ece90
int fn_1400ece90(void* a1) {
    int nMaxCrew = 0;
    int nBest = 6;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip && nMaxCrew < pShip->GetDurability()) {
            nMaxCrew = pShip->GetDurability();
            nBest = eFleetShip;
        }
    }
    if (nBest != 6 && nBest != 0) {
        CFleetShip cTmpFleetShip(((CFleet*)a1)->m_aShip[0]);
        ((CFleet*)a1)->m_aShip[0] = ((CFleet*)a1)->m_aShip[nBest];
        ((CFleet*)a1)->m_aShip[nBest] = cTmpFleetShip;
        if (((CFleet*)a1)->IsPlayerFleet()) {
            CShip* pMainShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(a1)->GetFlagShip())));
            (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_1405610b8)), pMainShip->GetName()));
            (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->ResetCabins());
            (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->SetCabinPerson((static_cast<enum EShipCabin>(0x0e)), (static_cast<enum EPerson>(GetPlayerPersonIDLocal()))));
            (reinterpret_cast<CShip*>(pMainShip)->SetCaptainId((static_cast<int>(GetPlayerPersonIDLocal()))));
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400ed120
void fn_1400ed120(void* a1, int a2, int a3) {
    ((CFleet*)a1)->m_byOrder = fn_1400f0420(a2);
    ((CFleet*)a1)->m_byDestTown = fn_1400ff240(a3);
}

// FUNCTION: DK4HD 0x1400ed190
void CFleet::OnBattleEnd(int a2) {
    fn_1400ea930(this);
    if (IsPlayerForce()) {
        if (!a2) {
            int nTown = GetDestTown();
            if (!(reinterpret_cast<const CTown*>(GetTownByID(nTown))->IsAtPos((reinterpret_cast<struct SPoint const *>(&GetPos()))))) {
                nTown = 0x62;
                void* pNav = fn_1400f4f60(this);
                if (fn_1400f8950(pNav)) {
                    nTown = (static_cast<int>((reinterpret_cast<const CRouteNavigator*>(pNav)->CRouteNavigator::GetDestTown())));
                }
            }
            if (nTown == 0x62) {
                nTown = (GetLastTown());
            }
            if (nTown != 0x62) {
                int nArea = (static_cast<int>((reinterpret_cast<const CTown*>(GetTownByID(nTown))->GetSeaArea())));
                int aeConnectTown[8];
                int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectShareTowns((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(nTown)), (static_cast<enum EForce>(GetForceID())), (static_cast<enum ESeaArea>(nArea))));
                if (nCount <= 0) {
                    nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectShareTowns((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(nTown)), (static_cast<enum EForce>(GetForceID())), (static_cast<enum ESeaArea>(8))));
                }
                if (nCount <= 0) {
                    nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectTownsInSeaArea((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(nTown)), (static_cast<enum ESeaArea>(nArea))));
                }
                if (nCount <= 0) {
                    nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectTownsInSeaArea((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(nTown)), (static_cast<enum ESeaArea>(8))));
                }
                fn_1400ed120(this, 6, aeConnectTown[(GetCrtRandMod((static_cast<int>(nCount))))]);
            } else {
                fn_1400edb60(this);
            }
            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(GetLeaderPerson())), (reinterpret_cast<int const *>(g_rdata_140561018))));
        }
    } else {
        if (GetForceID() != 0x1a) {
            if (a2) {
                if ((GetOrder()) == 4) {
                    fn_1400eda40(this);
                }
            } else {
                fn_1400edb60(this);
            }
        } else {
            fn_1400ed7a0(this, 6);
        }
    }
}

// FUNCTION: DK4HD 0x1400ed560
void CFleet::OnTownBattleEnd(int a2, int a3) {
    fn_1400ea930(this);
    if (IsPlayerForce()) {
        if (a2) {
            if ((GetOrder()) == 5) {
                fn_1400ed120(this, 3, a3);
            }
        } else {
            int aeConnectTown[8];
            int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectShareTowns((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(a3)), (static_cast<enum EForce>(GetForceID())), (static_cast<enum ESeaArea>(8))));
            if (nCount <= 0) {
                nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectTownsInSeaArea((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(a3)), (static_cast<enum ESeaArea>(8))));
            }
            fn_1400ed120(this, 6, aeConnectTown[(GetCrtRandMod((static_cast<int>(nCount))))]);
            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(GetLeaderPerson())), (reinterpret_cast<int const *>(g_rdata_140561018))));
        }
    } else {
        if (GetForceID() != 0x1a) {
            if (a2) {
                fn_1400ed120(this, 3, a3);
            } else {
                fn_1400edb60(this);
            }
        } else {
            fn_1400ed860(this, a3);
        }
    }
}

// FUNCTION: DK4HD 0x1400ed7a0
void fn_1400ed7a0(void* a1, int a2) {
    fn_1400ed120(a1, a2, ((CFleet*)a1)->GetDestTown());
}

// FUNCTION: DK4HD 0x1400ed800
void fn_1400ed800(void* a1, int a2) {
    fn_1400ed120(a1, (reinterpret_cast<const CFleet*>(a1)->GetOrder()), a2);
}

// FUNCTION: DK4HD 0x1400ed860
void fn_1400ed860(void* a1, int a2) {
    int nArea = 8;
    int nOrder = (reinterpret_cast<const CFleet*>(a1)->GetOrder());
    if (nOrder == 7 || nOrder == 8) {
        nArea = (static_cast<int>((reinterpret_cast<const CTown*>(GetTownByID(a2))->GetSeaArea())));
    }
    int aeConnectTown[8];
    int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectTownsInSeaArea((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(a2)), (static_cast<enum ESeaArea>(8))));
    if (nCount > 0) {
        int nDest = aeConnectTown[(GetCrtRandMod((static_cast<int>(nCount))))];
        if (nArea != 8) {
            int nSameArea = 0;
            for (int i = 0; i < nCount; i++) {
                if ((static_cast<int>((reinterpret_cast<const CTown*>(GetTownByID(aeConnectTown[i]))->GetSeaArea()))) == nArea) {
                    aeConnectTown[nSameArea] = aeConnectTown[i];
                    nSameArea++;
                }
            }
            if (nSameArea > 0) {
                nDest = aeConnectTown[(GetCrtRandMod((static_cast<int>(nSameArea))))];
            }
        }
        fn_1400ed800(a1, nDest);
    }
}

// FUNCTION: DK4HD 0x1400eda40
void fn_1400eda40(void* a1) {
    int nTown = fn_1400f2ec0(a1);
    if (nTown != 0x62) {
        fn_1400ed120(a1, 3, nTown);
    } else {
        int aeConnectTown[8];
        int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectTownsInSeaArea((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>((reinterpret_cast<const CFleet*>(a1)->GetLastTown()))), (static_cast<enum ESeaArea>(8))));
        if (nCount > 0) {
            fn_1400ed120(a1, 3, aeConnectTown[(GetCrtRandMod((static_cast<int>(nCount))))]);
        }
    }
}

// FUNCTION: DK4HD 0x1400edb60
void fn_1400edb60(void* a1) {
    int nTown = fn_1400f2ec0(a1);
    if (nTown != 0x62) {
        fn_1400ed120(a1, 6, nTown);
    } else {
        int aeConnectTown[8];
        int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectTownsInSeaArea((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>((reinterpret_cast<const CFleet*>(a1)->GetLastTown()))), (static_cast<enum ESeaArea>(8))));
        if (nCount > 0) {
            fn_1400ed120(a1, 6, aeConnectTown[(GetCrtRandMod((static_cast<int>(nCount))))]);
        }
    }
}

// FUNCTION: DK4HD 0x1400edc80
void fn_1400edc80(void* a1, int a2, int a3, int a4, int a5, int a6) {
    if (a6 > 0) {
        a6 = (DeckMinInt((static_cast<int>(0x19)), (static_cast<int>(a6))));
        if (((CFleet*)a1)->IsPlayerForce()) {
            int nLoadCount = 0;
            SShipLoad asShipLoad[50];
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
                if (pShip) {
                    for (int eShipLoad = 0; eShipLoad < 5; fn_1400f6c40(eShipLoad)) {
                        SShipLoad sShipLoad = *(SShipLoad*)((CShip*)pShip)->GetLoad(eShipLoad);
                        if (sShipLoad.IsValid()) {
                            asShipLoad[nLoadCount] = sShipLoad;
                            nLoadCount++;
                        }
                    }
                }
            }
            SShipLoad sShipLoad = *(SShipLoad*)((CShip*)((CFleet*)a1)->m_aShip[0].GetShip())->GetLoad(0);
            for (int i = nLoadCount; i < 50; i++) {
                asShipLoad[i] = sShipLoad;
            }
            for (int i = 0; i < a6; i++) {
                asShipLoad[nLoadCount++].Set(a2, a3, a4, a5);
            }
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
                if (pShip) {
                    int nMaxLoad = fn_1400f0e30(pShip);
                    for (int eShipLoad = 0; eShipLoad < nMaxLoad; fn_1400f6c40(eShipLoad)) {
                        nLoadCount = (nLoadCount - 1 < 0) ? 0 : (nLoadCount - 1);
                        (reinterpret_cast<CShip*>(pShip)->SetLoad((static_cast<int>(eShipLoad)), (&asShipLoad[nLoadCount])));
                        if (nLoadCount == 0) {
                            return;
                        }
                    }
                }
            }
        } else {
            ((SShipLoad*)&((CFleet*)a1)->m_byCargoGoods)->Set(a2, a3, a4, a5);
            fn_1400fe940(&((CFleet*)a1)->m_byCargoGoods, a6);
        }
    } else if (a6 < 0) {
        a6 = (DeckMinInt((static_cast<int>(0x19)), (static_cast<int>(-a6))));
        if (((CFleet*)a1)->IsPlayerForce()) {
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
                if (pShip) {
                    for (int eShipLoad = 0; eShipLoad < 5; fn_1400f6c40(eShipLoad)) {
                        if (((SShipLoad*)((CShip*)pShip)->GetLoad(eShipLoad))->GetTradingItem() == a2) {
                            ((CShip*)pShip)->ClearLoad(eShipLoad);
                            a6--;
                            if (a6 <= 0) {
                                return;
                            }
                        }
                    }
                }
            }
        } else {
            if (((SShipLoad*)&((CFleet*)a1)->m_byCargoGoods)->GetTradingItem() == a2) {
                if (fn_1400f2ff0(&((CFleet*)a1)->m_byCargoGoods) <= a6) {
                    ((SShipLoad*)&((CFleet*)a1)->m_byCargoGoods)->Clear();
                } else if (a6 < fn_1400f2ff0(&((CFleet*)a1)->m_byCargoGoods)) {
                    fn_1400fe940(&((CFleet*)a1)->m_byCargoGoods, fn_1400f2ff0(&((CFleet*)a1)->m_byCargoGoods) - a6);
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400ee370
int CFleet::CompactShips() {
    int nDest = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        if (m_aShip[eFleetShip].IsValid()) {
            if (eFleetShip != nDest) {
                m_aShip[nDest] = m_aShip[eFleetShip];
                fn_1400ef9a0(&m_aShip[eFleetShip]);
            }
            nDest++;
        }
    }
    return nDest;
}

// FUNCTION: DK4HD 0x1400ee490
void fn_1400ee490(void* a1, int a2) {
    int aeConnectTown[8];
    int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectContractTowns((reinterpret_cast<enum ETown *>(aeConnectTown)), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(((CFleet*)a1)->GetForceID())), (static_cast<enum ESeaArea>(8))));
    if (nCount > 0) {
        fn_1400ed120(a1, 2, aeConnectTown[(GetCrtRandMod((static_cast<int>(nCount))))]);
    } else {
        fn_1400eda40(a1);
    }
}

// FUNCTION: DK4HD 0x1400ee5a0
int fn_1400ee5a0(void* a1, int a2, int a3) {
    void* pData = ((CFleet*)a1)->GetLocalFleet();
    if (pData) {
        fn_1400fcc50(pData);
    }
    ((CFleet*)a1)->m_byCommander = fn_1400fa890(a2);
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        fn_1400ef9a0(&((CFleet*)a1)->m_aShip[eFleetShip]);
    }
    ((CFleet*)a1)->m_byTown = fn_1400ff240(a3);
    void* pTown = GetTownByID(a3);
    if (pTown) {
        fn_1400fe1b0(a1, ((CLocator*)((uint8_t*)pTown + 8))->GetHarbourPos());
    }
    ((CFleet*)a1)->m_byFlags = 0;
    ((CFleet*)a1)->m_byFatigue = 0;
    fn_1400fea80(a1, 1);
    ((CFleet*)a1)->m_byOrder = 0x0b;
    ((CFleet*)a1)->m_byDestTown = fn_1400ff240(a3);
    fn_1400ea7e0(a1);
    return 1;
}

// FUNCTION: DK4HD 0x1400ee760
int fn_1400ee760(void* a1) {
    if (GetDk4Game()->IsInSeaBattle() && fn_1400f8ef0(a1)) {
        return 0;
    }
    CRouteNavigator* pNav = (CRouteNavigator*)fn_1400f4f40(a1);
    if (fn_1400f8950(pNav) && !pNav->IsRouteFinished()) {
        int nMove = fn_1400f1270(a1);
        tagPOINT posSrc = *reinterpret_cast<const CCrustPos*>(&(pNav->GetCurLocator()->GetHarbourPos()));
        tagPOINT posDest = *reinterpret_cast<const CCrustPos*>(&(pNav->GetNextLocatorObj()->GetHarbourPos()));
        tagPOINT pos = *reinterpret_cast<const CCrustPos*>(&(((CLocator*)((uint8_t*)a1 + 8))->GetPos()));
        while (nMove > 0) {
            int nSegDistSq = ((const SPoint2D&)operator-(*reinterpret_cast<const tagPOINT*>(&posDest), *reinterpret_cast<const tagPOINT*>(&posSrc))).LengthSq();
            int nSegDist = (static_cast<int>((IntSqrtScaled((static_cast<unsigned int>(nSegDistSq)), (static_cast<unsigned int>(1))))));
            int nCurDistSq = ((const SPoint2D&)operator-(*reinterpret_cast<const tagPOINT*>(&pos), *reinterpret_cast<const tagPOINT*>(&posSrc))).LengthSq();
            int nCurDist = (static_cast<int>((IntSqrtScaled((static_cast<unsigned int>(nCurDistSq)), (static_cast<unsigned int>(1))))));
            if (nSegDist <= nCurDist + nMove) {
                *(CCrustPos*)&((CFleet*)a1)->m_Pos = *(const SPoint*)&posDest;
                int bNext = (reinterpret_cast<CRouteNavigator*>(pNav)->AdvanceLocator());
                if (!bNext) {
                    int nArrTown = fn_1400f3570(a1);
                    if (((CFleet*)a1)->IsPlayerFleet()) {
                        fn_1400ff1d0(a1, nArrTown);
                    } else if (fn_1400eac90(a1, nArrTown)) {
                        fn_1400eaa70(a1, nArrTown);
                        if (!((CFleet*)a1)->IsPlayerForce() || fn_1400f9070(a1)) {
                            if (nArrTown == ((CFleet*)a1)->GetDestTown()) {
                                fn_1400fcee0(a1);
                                fn_1400fa660(a1);
                            } else if (pNav->GetDestTown() != ((CFleet*)a1)->GetDestTown()) {
                                fn_1400eef90(a1);
                                fn_1400fe9b0(a1, nArrTown, ((CFleet*)a1)->GetDestTown());
                            } else if ((reinterpret_cast<CTownNavigator*>(pNav)->AdvanceRoute())) {
                                fn_1400eef90(a1);
                            }
                        }
                    }
                    return 0;
                }
                nMove -= (GetMaxInt((static_cast<int>(1)), (static_cast<int>(nSegDist - nCurDist))));
                posSrc = posDest;
                posDest = *reinterpret_cast<const CCrustPos*>(&(pNav->GetNextLocatorObj()->GetHarbourPos()));
            } else {
                *(tagPOINT*)&pos = LerpPoint(*reinterpret_cast<const tagPOINT*>(&posSrc), *reinterpret_cast<const tagPOINT*>(&posDest), nMove + nCurDist, nSegDist);
                break;
            }
        }
        *(CCrustPos*)&((CFleet*)a1)->m_Pos = *(const SPoint*)&pos;
        return 1;
    } else if (!((CFleet*)a1)->IsPlayerFleet()) {
        if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 4 && (reinterpret_cast<const CTown*>(GetTownByID(((CFleet*)a1)->GetDestTown()))->IsAtPos((reinterpret_cast<struct SPoint const *>(&((CFleet*)a1)->GetPos()))))) {
            return 0;
        }
        int nNearTown = (reinterpret_cast<const CFleet*>(a1)->GetLastTown());
        fn_1400fe1b0(a1, ((CLocator*)((uint8_t*)GetTownByID(nNearTown) + 8))->GetHarbourPos());
        if (fn_1400eac90(a1, nNearTown)) {
            fn_1400eaa70(a1, nNearTown);
            if (nNearTown == ((CFleet*)a1)->GetDestTown()) {
                fn_1400fa660(a1);
            } else if (((CFleet*)a1)->GetDestTown() != 0x62 && (!((CFleet*)a1)->IsPlayerForce() || fn_1400f9070(a1))) {
                fn_1400eef90(a1);
                fn_1400fe9b0(a1, nNearTown, ((CFleet*)a1)->GetDestTown());
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400eef30
void fn_1400eef30(void* a1) {
    if (((CFleet*)a1)->IsPlayerFleet()) {
        fn_1400fa8b0(a1);
    } else {
        fn_1400f9fd0(a1);
    }
}

// FUNCTION: DK4HD 0x1400eef90
void fn_1400eef90(void* a1) {
    fn_1400fe290(&((CFleet*)a1)->m_byFlags, 3, 1);
    if (((CFleet*)a1)->IsPlayerFleet()) {
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->SetSeaArea((static_cast<enum ESeaArea>(fn_1400ff220(((CFleet*)a1)->m_byTown)))));
    }
}

// FUNCTION: DK4HD 0x1400ef030
void fn_1400ef030(void* a1) {
    if (((CFleetShip*)a1)->GetShip()) {
        ((CShip*)((CFleetShip*)a1)->GetShip())->ClearShip();
    }
    if (fn_1400f3490(a1)) {
        ((CMobileShip*)fn_1400f3490(a1))->ClearShip();
    }
}

// FUNCTION: DK4HD 0x1400ef0d0
int CFleet::Dissolve(int a2) {
    fn_140101890(((void*)((GetFleetElement()))), GetID());
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        RemoveShip(eFleetShip);
    }
    void* pForce = GetForce();
    int bKillForce = 0;
    if (IsPlayerForce()) {
        if (IsPlayerFleet()) {
            (reinterpret_cast<CDk4Game*>(&g_Dk4Game)->SetEndMode((static_cast<int>(0))));
        } else {
            void* pCmdr = GetLeaderPerson();
            if (pCmdr) {
                (reinterpret_cast<CPerson*>(pCmdr)->AddExp((static_cast<unsigned int>(100)), (static_cast<unsigned int>(500)), (static_cast<int>(1))));
                (reinterpret_cast<CPerson*>(pCmdr)->SetCondition((static_cast<enum ECondition>(4))));
                (reinterpret_cast<CPerson*>(pCmdr)->SetHP((static_cast<int>((MaxInt((static_cast<int>(1)), (static_cast<int>((reinterpret_cast<const CPerson*>(pCmdr)->GetHP()) / 2))))))));
            }
        }
    } else {
        if (!a2 && pForce && (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetLeaderID()))) == (GetLeaderPersonId())) {
            if (fn_1400fcf30(this, (GetLeaderPersonId()), 0x62)) {
                void* pLeader = ((void*)((reinterpret_cast<const CForce*>(pForce)->GetLeader())));
                (reinterpret_cast<CPerson*>(pLeader)->AddExp((static_cast<unsigned int>(100)), (static_cast<unsigned int>(600)), (static_cast<int>(1))));
                return 0;
            } else {
                bKillForce = 1;
            }
        }
    }
    fn_1400fe290(&m_byFlags, 4, 1);
    fn_1400f7e40(this);
    if (bKillForce && pForce) {
        (reinterpret_cast<CForce*>(pForce)->Dissolve());
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400ef370
void CFleet::RemoveShip(int a2) {
    fn_1400ef030(&m_aShip[a2]);
    fn_1400ef9a0(&m_aShip[a2]);
}

// FUNCTION: DK4HD 0x1400ef3f0
int fn_1400ef3f0(void* a1, int a2) {
    int nRes = 0;
    CShip* pShip = (CShip*)((CFleet*)a1)->m_aShip[a2].GetShip();
    if (pShip) {
        nRes = pShip->GetPrice();
    }
    ((CFleet*)a1)->RemoveShip(a2);
    return nRes;
}

// FUNCTION: DK4HD 0x1400ef490
int fn_1400ef490(void* a1, int a2) {
    int nTown = ((CFleet*)a1)->GetTownID();
    if (nTown == 0x62) {
        void* pForce = ((CFleet*)a1)->GetForce();
        if (pForce) {
            if (a2 == 0x62) {
                nTown = (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID())));
            } else {
                nTown = a2;
            }
        }
    }
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            fn_1400fe160(pShip, nTown);
            fn_1400ef9a0(&((CFleet*)a1)->m_aShip[eFleetShip]);
        }
    }
    ((CFleet*)a1)->m_byCommander = 0xec;
    fn_1400f7e40(a1);
    return 1;
}

// FUNCTION: DK4HD 0x1400ef5d0
int SPoint2D::LengthSq() const {
    return x * x + y * y;
}

// FUNCTION: DK4HD 0x1400ef610
void fn_1400ef610(void* a1, void* a2, int a3) {
    CPerson* pCmdr2 = (CPerson*)((CFleet*)a2)->GetLeaderPerson();
    CPerson* pCmdr1 = (CPerson*)((CFleet*)a1)->GetLeaderPerson();
    if (pCmdr2 && pCmdr1) {
        if (((CFleet*)a1)->IsPlayerForce()) {
            if (a3 == 2) {
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCmdr1)), (reinterpret_cast<int const *>(g_rdata_140560f28)), pCmdr2->GetFirstName()));
            } else if (a3 == 1) {
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCmdr1)), (reinterpret_cast<int const *>(g_rdata_140560f78)), pCmdr2->GetFirstName()));
            } else if (((CFleet*)a2)->GetForce()) {
                CForce* pForce = (CForce*)((CFleet*)a2)->GetForce();
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCmdr1)), (reinterpret_cast<int const *>(g_rdata_140560c58)), pForce->GetName()));
            }
        } else if (((CFleet*)a2)->IsPlayerForce()) {
            if (a3 == 1) {
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCmdr2)), (reinterpret_cast<int const *>(g_rdata_140560f78)), pCmdr1->GetFirstName()));
            } else if (((CFleet*)a1)->GetForce()) {
                CForce* pForce = (CForce*)((CFleet*)a1)->GetForce();
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCmdr2)), (reinterpret_cast<int const *>(g_rdata_140560c80)), pForce->GetName()));
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400ef810
int CFleet::AddShip(int a2, int a3) {
    if (a3 == 6) {
        a3 = fn_1400f5240(this);
    }
    if (a3 != 6 && !m_aShip[a3].IsValid()) {
        fn_1400ef940(&m_aShip[a3], a2);
        void* pShip = GetShipByID(a2);
        fn_1400fe160(pShip, 0x62);
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400ef8f0
void fn_1400ef8f0(void* a1, int a2) {
    ((CFleetShip*)a1)->m_byMobileShip = fn_1400f9f70(a2);
}

// FUNCTION: DK4HD 0x1400ef940
void fn_1400ef940(void* a1, int a2) {
    ((CFleetShip*)a1)->m_byShip = fn_1400fec00(a2);
    ((CFleetShip*)a1)->m_byMobileShip = 0x15;
}

// FUNCTION: DK4HD 0x1400ef9a0
void fn_1400ef9a0(void* a1) {
    ((CFleetShip*)a1)->m_byShip = 0xd0;
    ((CFleetShip*)a1)->m_byMobileShip = 0x15;
}

// FUNCTION: DK4HD 0x1400ef9c0
void CFleet::DetachShip(int a2, int a3) {
    void* pShip = m_aShip[a2].GetShip();
    fn_1400ef9a0(&m_aShip[a2]);
    if (pShip) {
        fn_1400fe160(pShip, a3);
    }
}

// FUNCTION: DK4HD 0x1400efa60
void fn_1400efa60(void* a1) {
    ((CFleetShip*)a1)->m_byMobileShip = 0x15;
}

// FUNCTION: DK4HD 0x1400efa80
void fn_1400efa80(void* a1, int a2) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            if (a2 == -100) {
                pShip->SetCrew(0);
            } else {
                int nCur = pShip->GetCrew();
                pShip->SetCrew(Clamp<int>(1, nCur + (reinterpret_cast<const CShipBase*>(pShip)->GetMaxCrew()) * a2 / 100, (reinterpret_cast<const CShipBase*>(pShip)->GetMaxCrew())));
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400efbd0
void fn_1400efbd0(void* a1, int a2) {
    int aeOtherForce[25];
    int nOtherCount = 0;
    int ePlayerForce = (GetPlayerForceIdHelper());
    for (int eForce = 0; eForce < 0x19; fn_1400f6b80(eForce)) {
        if (eForce != a2 && eForce != ePlayerForce) {
            CForce* pForce = (CForce*)GetForce(eForce);
            if (pForce->IsValid() && (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetOverlord()))) != ePlayerForce) {
                aeOtherForce[nOtherCount] = eForce;
                nOtherCount++;
            }
        }
    }
    if (nOtherCount > 1) {
        for (int i = 0; i < nOtherCount - 1; i++) {
            for (int j = i + 1; j < nOtherCount; j++) {
                if ((reinterpret_cast<const CForce*>(GetForce(aeOtherForce[i]))->GetTotalSeaPower()) < (reinterpret_cast<const CForce*>(GetForce(aeOtherForce[j]))->GetTotalSeaPower())) {
                    int nTmp = aeOtherForce[i];
                    aeOtherForce[i] = aeOtherForce[j];
                    aeOtherForce[j] = nTmp;
                }
            }
        }
    }
    void* pTargetForce = GetForce(a2);
    int eLeader = (static_cast<int>((reinterpret_cast<const CForce*>(pTargetForce)->GetLeaderID())));
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (((CFleetElement*)a1)->m_aFleet[eFleet].GetForceID() == a2) {
            int bMain = ((reinterpret_cast<const CFleet*>(&((CFleetElement*)a1)->m_aFleet[eFleet])->GetLeaderPersonId()) == eLeader) ? 1 : 0;
            if (((CFleetElement*)a1)->m_aFleet[eFleet].IsValid()) {
                fn_140101890(((void*)((GetFleetElement()))), eFleet);
                int nAct = fn_1400f1aa0(((CForce*)pTargetForce)->GetKind(), bMain, nOtherCount);
                switch (nAct) {
                case 0:
                    fn_1400fd750(&((CFleetElement*)a1)->m_aFleet[eFleet], bMain);
                    break;
                case 1:
                    if (nOtherCount > 0) {
                        int eDestForce = 0x1a;
                        do {
                            for (int i = 0; i < nOtherCount; i++) {
                                if ((GetCrtRandMod((static_cast<int>(2)))) == 0) {
                                    eDestForce = aeOtherForce[i];
                                    break;
                                }
                            }
                        } while (eDestForce == 0x1a);
                        fn_1400fd5d0(&((CFleetElement*)a1)->m_aFleet[eFleet], eDestForce, bMain);
                    } else {
                        ((CFleetElement*)a1)->m_aFleet[eFleet].Dissolve(1);
                    }
                    break;
                default:
                    ((CFleetElement*)a1)->m_aFleet[eFleet].Dissolve(1);
                    break;
                }
            } else {
                if (!(reinterpret_cast<const CFleet*>(&((CFleetElement*)a1)->m_aFleet[eFleet])->GetFlag((static_cast<int>(4))))) {
                    fn_1400fd750(&((CFleetElement*)a1)->m_aFleet[eFleet], bMain);
                }
            }
        }
    }
}

// ==========================================================================
// Part 2: 0x1400f0260..0x1400f60d0 (120 annotated functions)
// ==========================================================================
// FUNCTION: DK4HD 0x1400f0260
uint8_t fn_1400f0260(const int& a1)
{
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f0280
uint8_t fn_1400f0280(const int& a1)
{
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f02a0
void fn_1400f02a0(void* a1)
{
    if (((CFleet*)a1)->IsPlayerForce()) {
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
            if (pShip) {
                int nTotal = fn_1400f4de0(pShip);
                int nWater = nTotal * reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetWaterRate() / 100;
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(0)), (static_cast<int>(nWater))));
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(1)), (static_cast<int>(nTotal - nWater))));
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400f03c0
int fn_1400f03c0(const uint8_t& a1)
{
    return a1;
}

// FUNCTION: DK4HD 0x1400f03e0
uint8_t fn_1400f03e0(const int& a1)
{
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f0400
uint8_t fn_1400f0400(const int& a1)
{
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f0420
uint8_t fn_1400f0420(const int& a1)
{
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f0440
uint8_t fn_1400f0440(int a1)
{
    return (uint8_t)(1 << a1);
}

// FUNCTION: DK4HD 0x1400f0490
void fn_1400f0490(int a1, void* a2, int a3)
{
    int nVal0 = 0;
    int nVal1 = 0;
    switch (a1) {
    case 0:
    case 0x17:
        nVal0 = (a1 == 0) ? 50 : 80;
        for (int i = 0; i < a3; ++i) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            if ((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetCondition()))) == 5) {
                (reinterpret_cast<CPerson*>(pPerson)->AddPhysicalExp((static_cast<unsigned int>(nVal0)), (static_cast<int>(1))));
            }
        }
        break;
    case 1:
        {
            int anSupply[2];
            ((CFleet*)fn_1400f3d30())->GetSupplies(anSupply);
            if (anSupply[1] <= 0) {
                for (int i = 0; i < a3; ++i) {
                    void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
                    (reinterpret_cast<CPerson*>(pPerson)->AddPhysicalExp((static_cast<unsigned int>(50)), (static_cast<int>(1))));
                }
            }
        }
        break;
    case 2:
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(5)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(40))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(6)), (static_cast<unsigned int>(50)), (static_cast<unsigned int>(0))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(15)), (static_cast<unsigned int>(50)), (static_cast<unsigned int>(0))));
        break;
    case 3:
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(5)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(50))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(6)), (static_cast<unsigned int>(40)), (static_cast<unsigned int>(0))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(15)), (static_cast<unsigned int>(40)), (static_cast<unsigned int>(0))));
        break;
    case 7:
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(50)), (static_cast<unsigned int>(0))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(0)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(20))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(6)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(20))));
        break;
    case 9:
    case 10:
        nVal0 = 100;
        goto L_exp;
    case 11:
        nVal0 = 20;
        goto L_exp;
    case 13:
        nVal1 = 80;
        goto L_exp;
    case 14:
        nVal1 = 50;
        goto L_exp;
    case 15:
        nVal0 = 80;
        goto L_exp;
    case 25:
        nVal0 = 20;
    L_exp:
        for (int i = 0; i < a3; ++i) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            (reinterpret_cast<CPerson*>(pPerson)->AddExp((static_cast<unsigned int>(nVal0)), (static_cast<unsigned int>(nVal1)), (static_cast<int>(1))));
        }
        break;
    case 16:
        for (int i = 0; i < a3; ++i) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            if (((SCompanion*)a2)[i].m_nCabin == 0) {
                (reinterpret_cast<CPerson*>(pPerson)->AddPhysicalExp((static_cast<unsigned int>(100)), (static_cast<int>(1))));
            } else {
                (reinterpret_cast<CPerson*>(pPerson)->AddPhysicalExp((static_cast<unsigned int>(50)), (static_cast<int>(1))));
            }
        }
        break;
    case 17:
        for (int i = 0; i < a3; ++i) {
            void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a2)[i].m_nPerson))))));
            if (((SCompanion*)a2)[i].m_nCabin == 4) {
                (reinterpret_cast<CPerson*>(pPerson)->AddPhysicalExp((static_cast<unsigned int>(100)), (static_cast<int>(1))));
            } else {
                (reinterpret_cast<CPerson*>(pPerson)->AddPhysicalExp((static_cast<unsigned int>(50)), (static_cast<int>(1))));
            }
        }
        break;
    case 18:
    case 19:
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(5)), (static_cast<unsigned int>(50)), (static_cast<unsigned int>(0))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(6)), (static_cast<unsigned int>(50)), (static_cast<unsigned int>(0))));
        break;
    case 24:
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToPost((static_cast<enum EPost>(5)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(50))));
        break;
    }
}

// FUNCTION: DK4HD 0x1400f0af0
int fn_1400f0af0(const uint8_t& a1)
{
    return a1;
}

// FUNCTION: DK4HD 0x1400f0b10
CPerson* CFleet::GetLeaderPerson() const
{
    int nPerson = (GetLeaderPersonId());
    if (nPerson != 0xEC) {
        return GetPerson((static_cast<int>(nPerson)));
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f0b70
const char* CFleet::GetOrderName() const
{
    int nOrder = (GetOrder());
    if (nOrder >= 0 && nOrder < 10) {
        return s_aszOrderName[nOrder];
    }
    return "\x95s\x96\xbe";
}

// FUNCTION: DK4HD 0x1400f0be0
int CFleet::GetDestTown() const
{
    return fn_1400ff220(m_byDestTown);
}

// FUNCTION: DK4HD 0x1400f0c30
int CFleet::GetTownID()
{
    if (fn_1400f1d80(&m_byFlags, 3)) {
        return 0x62;
    } else {
        return fn_1400ff220(m_byTown);
    }
}

// FUNCTION: DK4HD 0x1400f0ca0
int fn_1400f0ca0(void* a1, int a2)
{
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nTotal += (reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount((static_cast<int>(a2))));
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f0d60
int fn_1400f0d60(void* a1)
{
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
        if (pShip) {
            nTotal += fn_1400f0e30(pShip);
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f0e30
int fn_1400f0e30(void* a1)
{
    return (reinterpret_cast<const CShipBase*>(a1)->GetCabinCount((static_cast<int>(10))));
}

// FUNCTION: DK4HD 0x1400f0e70
void* fn_1400f0e70(void* a1)
{
    int nPerson = fn_1400f0ed0(a1);
    if (nPerson != 0xEC) {
        return ((void*)((GetPerson((static_cast<int>(nPerson))))));
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f0ed0
int fn_1400f0ed0(void* a1)
{
    int nArea = 0x16;
    void* pForce = ((CFleet*)a1)->GetForce();
    if (pForce) {
        void* pTown = ((void*)((reinterpret_cast<const CForce*>(pForce)->GetHomeTown())));
        if (pTown) {
            nArea = (reinterpret_cast<const CTown*>(pTown)->GetCultureID());
        } else {
            return 0xA7;
        }
    }
    return (GetCabinTitleMsgId((static_cast<int>(nArea))));
}

// FUNCTION: DK4HD 0x1400f0f70
int fn_1400f0f70(void* a1)
{
    return (reinterpret_cast<const CTown*>(a1)->GetInvestMinimum((static_cast<enum ETownDevelop>(0)))) + (reinterpret_cast<const CTown*>(a1)->GetInvestMinimum((static_cast<enum ETownDevelop>(1))));
}

// FUNCTION: DK4HD 0x1400f0fd0
int CFleet::GetCrew()
{
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShipBase* pShip = (CShipBase*)((void*)((GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nTotal += pShip->GetCrew();
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f1090
int fn_1400f1090(void* a1)
{
    return (reinterpret_cast<const CShipBase*>(a1)->GetMaxDurability()) - ((CShipBase*)a1)->GetDurability();
}

// FUNCTION: DK4HD 0x1400f1100
CAngle CFleet::GetCourse() const
{
    void* pNav = fn_1400f4f60((void*)this);
    if (fn_1400f8950(pNav) && !((CRouteNavigator*)pNav)->IsRouteFinished()) {
        SPoint2D vector = GetCrustDelta(*reinterpret_cast<const SPoint2D*>(&(GetPos())), *reinterpret_cast<const SPoint2D*>(&(((CLocator*)((void*)((reinterpret_cast<const CRouteNavigator*>(pNav)->GetNextLocatorObj()))))->GetHarbourPos())));
        return VectorToAngleExact(*reinterpret_cast<const SPoint2D*>(&vector));
    }
    return CAngle(0);
}

// FUNCTION: DK4HD 0x1400f1270
int fn_1400f1270(void* a1)
{
    int nSpeed = 0;
    int nMSST = 0;
    int nSSST = 0;
    int nMDST = 0;
    int nSDST = 0;
    fn_1400f44f0(a1, &nMSST, &nSSST, &nMDST, &nSDST);
    int nSailTotal = nMSST + nSSST;
    int nOarTotal = nMDST + nSDST;
    void* pFlagship = fn_1400f1bd0(a1);
    if (((CFleet*)a1)->IsPlayerFleet()) {
        if (fn_1400f8d50(((CFleet*)a1)->GetPos(), ((CFleet*)a1)->GetCourse())) {
            nSpeed = nSailTotal / 40 + nOarTotal / 24;
        } else {
            nSpeed = nSailTotal / 8 + nOarTotal / 16;
        }
        int nSize = (reinterpret_cast<const CShipBase*>(pFlagship)->GetMastCount());
        int nSkill = 0;
        nSkill += (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetMastSkillSum((static_cast<enum ESkill>(2))));
        nSkill += (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(6)), (static_cast<enum ESkill>(2)), (static_cast<int>(0))));
        nSkill += (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(4)), (static_cast<enum ESkill>(3)), (static_cast<int>(0))));
        nSpeed = nSpeed * nSkill / 400 / (nSize + 2);
        if (fn_1400f91a0(a1)) {
            int nShipTotal = 0;
            int nSailor = fn_1400f43f0(a1, &nShipTotal);
            if (nShipTotal > 0 && nSailor > 0) {
                nSpeed += nSailor * 3 / nShipTotal;
            }
        }
        int nCur = ((CFleet*)a1)->GetCrew();
        int nMin = fn_1400f35c0(a1);
        if (nCur < nMin && nMin > 0) {
            nSpeed = nSpeed * (nMin + nCur) / nMin / 2;
        }
    } else {
        if (fn_1400f8d50(((CFleet*)a1)->GetPos(), ((CFleet*)a1)->GetCourse())) {
            nSpeed = nSailTotal / 50 + nOarTotal / 30;
        } else {
            nSpeed = nSailTotal / 10 + nOarTotal / 20;
        }
        void* pCmdr = ((CFleet*)a1)->GetLeaderPerson();
        if (pCmdr) {
            nSpeed = nSpeed * (reinterpret_cast<const CPerson*>(pCmdr)->GetSkillWithCabin((static_cast<enum ESkill>(2)), (static_cast<enum ECabinKind>(24)))) / 500;
        }
        if (fn_1400f91a0(a1)) {
            int nShipTotal = 0;
            int nSailor = fn_1400f43f0(a1, &nShipTotal);
            if (nShipTotal > 0 && nSailor > 0) {
                nSpeed += nSailor * 3 / nShipTotal;
            }
        }
    }
    nSpeed = (GetMaxInt((static_cast<int>(4)), (static_cast<int>(nSpeed))));
    return nSpeed;
}

// FUNCTION: DK4HD 0x1400f18b0
int fn_1400f18b0(void* a1)
{
    int nMax = 0;
    int nCur = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShipBase* pShip = (CShipBase*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nMax += (reinterpret_cast<const CShipBase*>(pShip)->GetMaxDurability());
            nCur += pShip->GetDurability();
        }
    }
    if (nMax > 0) {
        return nCur * 100 / nMax;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f19b0
int fn_1400f19b0(void* a1)
{
    for (int eFleet = 0x3F; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (!((CFleetElement*)a1)->m_aFleet[eFleet].IsValid()) {
            if (eFleet != 0x44 || !((CFleetElement*)a1)->m_aFleet[eFleet].IsSpecialFleet()) {
                return eFleet;
            }
        }
    }
    return 0x46;
}

// FUNCTION: DK4HD 0x1400f1aa0
int fn_1400f1aa0(int a1, int a2, int a3)
{
    int nResult = 2;
    switch (a1) {
    case 0:
        if ((GetCrtRandMod((static_cast<int>(5)))) == 0) {
            nResult = 0;
        } else if ((GetCrtRandMod((static_cast<int>(5)))) == 0 && a2 == 0 && a3 > 0) {
            nResult = 1;
        }
        break;
    case 2:
    case 3:
        if ((GetCrtRandMod((static_cast<int>(2)))) == 0) {
            nResult = 0;
        } else if ((GetCrtRandMod((static_cast<int>(5)))) == 0 && a2 == 0 && a3 > 0) {
            nResult = 1;
        }
        break;
    case 1:
        nResult = 0;
        break;
    }
    return nResult;
}

// FUNCTION: DK4HD 0x1400f1bd0
void* fn_1400f1bd0(void* a1)
{
    return ((CFleet*)a1)->m_aShip[0].GetShipObject();
}

// FUNCTION: DK4HD 0x1400f1c20
void* fn_1400f1c20(void* a1, int a2)
{
    int nFleet = ((SMobileFleet*)(((CFleetElement*)a1)->GetMobileFleet(a2)))->GetFleetID();
    if (nFleet != 0x46) {
        return ((void*)((reinterpret_cast<CFleetElement*>(a1)->Get((static_cast<int>(nFleet))))));
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f1ca0
int fn_1400f1ca0(void* a1, void* a2, void* a3, void* a4)
{
    typedef int (*FleetPred_t)(void*, void*);
    int nCount = 0;
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (((FleetPred_t)a3)(fn_1400f21a0(a1, eFleet), a4)) {
            ((int*)a2)[nCount] = eFleet;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f1d80
int fn_1400f1d80(void* a1, int a2)
{
    return *(const uint8_t*)a1 & fn_1400f0440(a2);
}

// FUNCTION: DK4HD 0x1400f1de0
int fn_1400f1de0(void* a1, int a2)
{
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (((CFleetElement*)a1)->m_aFleet[eFleet].IsValid() &&
            (reinterpret_cast<const CFleet*>(&((CFleetElement*)a1)->m_aFleet[eFleet])->GetLeaderPersonId()) == a2) {
            return eFleet;
        }
    }
    return 0x46;
}

// FUNCTION: DK4HD 0x1400f1ed0
int fn_1400f1ed0(void* a1, int a2)
{
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if ((reinterpret_cast<const CFleet*>(&((CFleetElement*)a1)->m_aFleet[eFleet])->GetLeaderPersonId()) == a2) {
            return eFleet;
        }
    }
    return 0x46;
}

// FUNCTION: DK4HD 0x1400f1f80
int fn_1400f1f80(void* a1)
{
    if (((CFleet*)a1)->IsPlayerFleet()) {
        return 1;
    }
    if (((CFleet*)a1)->IsPlayerForce()) {
        return 2;
    }
    if (((CFleet*)a1)->IsPlayerVassalForce()) {
        return 5;
    }
    if (fn_1400f93c0(a1)) {
        return 4;
    }
    void* pForce = ((CFleet*)a1)->GetForce();
    if (pForce) {
        switch ((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetRelation((static_cast<enum EForce>((GetPlayerForceIdHelper())))))))) {
        case 0:
            return 6;
        case 1:
            return 3;
        case 2:
            return 0;
        default:
            return 6;
        }
    } else {
        return 7;
    }
}

// FUNCTION: DK4HD 0x1400f20a0
int fn_1400f20a0(void* a1, void* a2)
{
    int nIndex = (int)((const CFleet*)a2 - ((const CFleetElement*)a1)->m_aFleet);
    return nIndex;
}

// FUNCTION: DK4HD 0x1400f2100
int SMobileFleet::GetFleetID() const
{
    return fn_1400f03c0(m_byFleet);
}

// FUNCTION: DK4HD 0x1400f2140
void* fn_1400f2140(void* a1)
{
    return (void*)(reinterpret_cast<CRingStringBuffer*>(&g_RingStringBuffer)->Format((reinterpret_cast<char const *>("\x91\xe6%s\x8a\xcd\x91\xe0")), ((void*)((LongToString((static_cast<int>(fn_1400f28f0(a1) + 1))))))));
}

// FUNCTION: DK4HD 0x1400f21a0
void* fn_1400f21a0(void* a1, int a2)
{
    return &((CFleetElement*)a1)->m_aFleet[a2];
}

// FUNCTION: DK4HD 0x1400f21d0
int fn_1400f21d0(void* a1, void* a2, int a3)
{
    int nCount = 0;
    for (int eIndex = 0; eIndex < 5; fn_1400f6b50(eIndex)) {
        if (a3 && fn_140101c20(&((CFleet*)a1)->m_aShip[eIndex])) {
            continue;
        }
        if (((CFleet*)a1)->m_aShip[eIndex].IsValid()) {
            ((CFleetShip*)a2)[nCount++] = ((CFleet*)a1)->m_aShip[eIndex];
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f2310
int CFleet::GetShipIDs(void* a2, int a3, int a4)
{
    int nCount = 0;
    for (int eIndex = a3 ? 1 : 0; eIndex < 5; fn_1400f6b50(eIndex)) {
        if (a4 && fn_140101c20(&m_aShip[eIndex])) {
            continue;
        }
        int nShip = (reinterpret_cast<const CFleetShip*>(&m_aShip[eIndex])->GetShipId());
        if (nShip != 0xD0) {
            ((int*)a2)[nCount] = nShip;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f2450
int CFleet::GetLoadList(void* a2)
{
    if (IsPlayerForce()) {
        int nCount = 0;
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pShip = m_aShip[eFleetShip].GetShip();
            if (pShip) {
                for (int eShipLoad = 0; eShipLoad < 5; fn_1400f6c40(eShipLoad)) {
                    if (((SShipLoad*)((CShip*)pShip)->GetLoad(eShipLoad))->IsValid()) {
                        ((SShipLoad*)a2)[nCount] = *(SShipLoad*)((CShip*)pShip)->GetLoad(eShipLoad);
                        nCount++;
                    }
                }
            }
        }
        return nCount;
    } else {
        if (((SShipLoad*)&m_byCargoGoods)->IsValid()) {
            int nCount = fn_1400f2ff0(&m_byCargoGoods);
            for (int i = 0; i < nCount; ++i) {
                ((SShipLoad*)a2)[i] = *(SShipLoad*)&m_byCargoGoods;
            }
            return nCount;
        } else {
            return 0;
        }
    }
}

// FUNCTION: DK4HD 0x1400f2650
int fn_1400f2650(void* a1, void* a2, int a3)
{
    int nCount = 0;
    for (int eIndex = 0; eIndex < 5; fn_1400f6b50(eIndex)) {
        if (a3 && fn_140101c20(&((CFleet*)a1)->m_aShip[eIndex])) {
            continue;
        }
        if (((CFleet*)a1)->m_aShip[eIndex].IsValid()) {
            ((int*)a2)[nCount] = fn_1400f4930(&((CFleet*)a1)->m_aShip[eIndex]);
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f2770
CForce* CFleet::GetForce() const
{
    int nForce = GetForceID();
    if (nForce != 0x1A) {
        return ::GetForce(nForce);
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f27d0
int fn_1400f27d0(void* a1, int a2, void* a3)
{
    int nCount = 0;
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (((CFleetElement*)a1)->m_aFleet[eFleet].IsValid() &&
            ((CFleetElement*)a1)->m_aFleet[eFleet].GetForceID() == a2) {
            ((int*)a3)[nCount] = eFleet;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f28f0
int fn_1400f28f0(void* a1)
{
    int nForce = ((CFleet*)a1)->GetForceID();
    if (nForce != 0x1A) {
        return fn_1400f2970(((void*)((GetFleetElement()))), ((CFleet*)a1)->GetID(), nForce);
    }
    return -1;
}

// FUNCTION: DK4HD 0x1400f2970
int fn_1400f2970(void* a1, int a2, int a3)
{
    int nCount = 0;
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (eFleet == a2) {
            return nCount;
        }
        if (((CFleetElement*)a1)->m_aFleet[eFleet].IsValid() &&
            ((CFleetElement*)a1)->m_aFleet[eFleet].GetForceID() == a3) {
            nCount++;
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x1400f2a90
int fn_1400f2a90(void* a1, int a2)
{
    int nCount = 0;
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (((CFleetElement*)a1)->m_aFleet[eFleet].IsValid() &&
            ((CFleetElement*)a1)->m_aFleet[eFleet].GetForceID() == a2) {
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f2b90
int CFleet::GetForceID() const
{
    int nPerson = (GetLeaderPersonId());
    if (nPerson != 0xEC) {
        return (static_cast<int>((reinterpret_cast<const CPerson*>(((void*)((GetPerson((static_cast<int>(nPerson)))))))->GetForce())));
    }
    return 0x1A;
}

// FUNCTION: DK4HD 0x1400f2c00
enum EForceKind CForce::GetKind() const
{
    return (enum EForceKind)fn_1400f0af0(m_byKind);
}

// FUNCTION: DK4HD 0x1400f2c50
void* fn_1400f2c50(void* a1)
{
    void* pForce = ((CFleet*)a1)->GetForce();
    if (pForce) {
        if ((reinterpret_cast<const CForce*>(pForce)->IsPlayerForce()) && ((CFleet*)a1)->GetLeaderPerson()) {
            return (void*)(reinterpret_cast<CRingStringBuffer*>(&g_RingStringBuffer)->Format((reinterpret_cast<char const *>("%s\x8a\xcd\x91\xe0")), ((CPerson*)((CFleet*)a1)->GetLeaderPerson())->GetFirstName()));
        } else {
            return (void*)(reinterpret_cast<CRingStringBuffer*>(&g_RingStringBuffer)->Format((reinterpret_cast<char const *>("%s%s")), ((CObject*)pForce)->GetName(), fn_1400f2140(a1)));
        }
    } else {
        if (((CFleet*)a1)->GetLeaderPerson()) {
            return (void*)(reinterpret_cast<CRingStringBuffer*>(&g_RingStringBuffer)->Format((reinterpret_cast<char const *>("\x8a""C\x91\xaf%s")), ((CPerson*)((CFleet*)a1)->GetLeaderPerson())->GetFirstName()));
        } else {
            return (void*)"\x8f\x8a\x91\xae\x95s\x96\xbe\x8a\xcd\x91\xe0";
        }
    }
}

// FUNCTION: DK4HD 0x1400f2dd0
int fn_1400f2dd0(int a1)
{
    const int* pTable = s_anSeaEventOdds[(a1 < 30) ? 0 : 1];
    int nRand = (GetCrtRandMod((static_cast<int>(200))));
    for (int eHappening = 0; eHappening < 20; fn_1400f6bb0(eHappening)) {
        if (nRand < pTable[eHappening]) {
            return eHappening;
        }
    }
    return 21;
}

// FUNCTION: DK4HD 0x1400f2ec0
int fn_1400f2ec0(void* a1)
{
    void* pForce = ((CFleet*)a1)->GetForce();
    if (pForce) {
        return (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID())));
    }
    return 0x62;
}

// FUNCTION: DK4HD 0x1400f2f20
int CFleet::GetID()
{
    return fn_1400f20a0(((void*)((GetFleetElement()))), this);
}

// FUNCTION: DK4HD 0x1400f2f70
int fn_1400f2f70(void* a1)
{
    return fn_1400f4050(((void*)((GetFleetElement()))), a1);
}

// FUNCTION: DK4HD 0x1400f2fc0
SShipLoad* CShip::GetLoad(int a2)
{
    return &m_asLoad[a2];
}

// FUNCTION: DK4HD 0x1400f2ff0
int fn_1400f2ff0(void* a1)
{
    return *((const uint8_t*)a1 + 8);
}

// FUNCTION: DK4HD 0x1400f3010
void fn_1400f3010(void* a1, void* a2, void* a3)
{
    (CrustPosToLatLon((*reinterpret_cast<struct SPoint2D const*>(&(((CLocator*)a1)->GetPos()))), (reinterpret_cast<int *>(a2)), (reinterpret_cast<int *>(a3))));
}

// FUNCTION: DK4HD 0x1400f3080
SPoint CCrustPos::GetWorldPos() const
{
    SPoint pos;
    pos.x = x * 0x80;
    pos.y = y * 0x80;
    return pos;
}

// FUNCTION: DK4HD 0x1400f3110
int fn_1400f3110(void* a1)
{
    for (int eMobileFleet = 0; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
        if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].IsValid() &&
            ((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetSide() == 2) {
            return eMobileFleet;
        }
    }
    return 5;
}

// FUNCTION: DK4HD 0x1400f31e0
int fn_1400f31e0(void* a1)
{
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nTotal += (reinterpret_cast<const CShipBase*>(pShip)->GetMaxCrew());
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f32a0
CMobileShip* CFleet::GetMobileShip(int a2)
{
    return (CMobileShip*)fn_1400f3490(&m_aShip[a2]);
}

// FUNCTION: DK4HD 0x1400f3300
int CFleet::GetShipID(int a2) const
{
    return (reinterpret_cast<const CFleetShip*>(&m_aShip[a2])->GetShipId());
}

// FUNCTION: DK4HD 0x1400f3360
SMobileFleet* CFleetElement::GetMobileFleet(int a2)
{
    return &m_aMobileFleet[a2];
}

// FUNCTION: DK4HD 0x1400f3390
int fn_1400f3390(void* a1, int a2)
{
    for (int eMobileFleet = 0; eMobileFleet < 4; fn_1400f6be0(eMobileFleet)) {
        if (((CFleetElement*)a1)->m_aMobileFleet[eMobileFleet].GetFleetID() == a2) {
            return eMobileFleet;
        }
    }
    return 5;
}

// FUNCTION: DK4HD 0x1400f3440
int SMobileFleet::GetSide() const
{
    return fn_1400f9d00(m_bySide);
}

// FUNCTION: DK4HD 0x1400f3490
void* fn_1400f3490(void* a1)
{
    if (((CFleetShip*)a1)->m_byMobileShip != 0x15) {
        return ((void*)((reinterpret_cast<CMobileShipElement*>(((void*)((GetMobileShipElement()))))->GetMobileShip((static_cast<enum EMobileShip>(fn_1400f9f50(((CFleetShip*)a1)->m_byMobileShip)))))));
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f3510
const char* CFleet::GetName() const
{
    return (const char*)fn_1400f2c50((void*)this);
}

// FUNCTION: DK4HD 0x1400f3550
int SSceneDesc::GetOceanMode() const
{
    return m_nParam0;
}

// FUNCTION: DK4HD 0x1400f3570
int fn_1400f3570(void* a1)
{
    return ((CRouteNavigator*)(fn_1400f4f60(a1)))->GetRouteDestTown();
}

// FUNCTION: DK4HD 0x1400f35c0
int fn_1400f35c0(void* a1)
{
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nTotal += (reinterpret_cast<const CShipBase*>(pShip)->GetMinCrew());
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f3680
int fn_1400f3680(void* a1, int a2, void* a3)
{
    int nForce = ((CFleet*)a1)->GetForceID();
    if (nForce == 0x1A) {
        return 0x62;
    }
    void* pCmdr = ((CFleet*)a1)->GetLeaderPerson();
    if (pCmdr == 0) {
        return 0x62;
    }
    void* pTown = GetTownByID(a2);
    if ((reinterpret_cast<const CPerson*>(pCmdr)->GetSkill((static_cast<enum ESkill>(4)))) >= 180) {
        int aeTown[97];
        int nCount = 0;
        for (int eTownFashion = 0; eTownFashion < 2; fn_1400f6d00(eTownFashion)) {
            void* pFashion = ((void*)((reinterpret_cast<CTown*>(pTown)->GetFashion((static_cast<enum ETownFashion>(eTownFashion))))));
            if (((STownFashion*)pFashion)->IsValid()) {
                int nItem = ((STownFashion*)pFashion)->GetGoods();
                if (((CFleet*)a1)->IsPlayerForce()) {
                    nCount += (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetSellItemTowns((reinterpret_cast<enum ETown *>(&aeTown[nCount])), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ETradingItem>(nItem)), (static_cast<enum ESeaArea>((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea())))))));
                } else {
                    nCount += (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetSellItemTowns((reinterpret_cast<enum ETown *>(&aeTown[nCount])), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ETradingItem>(nItem)), (static_cast<enum ESeaArea>(8))));
                }
            }
        }
        if (nCount > 0) {
            return aeTown[(GetCrtRandMod((static_cast<int>(nCount))))];
        }
    }
    if ((reinterpret_cast<const CPerson*>(pCmdr)->GetSkill((static_cast<enum ESkill>(4)))) >= 200) {
        int aeTown[97];
        int nCount = 0;
        for (int eSpecialProduct = 0; eSpecialProduct < 5; fn_1400f6cd0(eSpecialProduct)) {
            int nItem = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSpecialProductItem((static_cast<enum ESpecialProduct>(eSpecialProduct)), (static_cast<int>(1))))));
            if (nItem != 0x6A) {
                if (((CFleet*)a1)->IsPlayerForce()) {
                    nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetFashionTowns((reinterpret_cast<enum ETown *>(aeTown)), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ETradingItem>(nItem)), (static_cast<enum ESeaArea>((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea())))))));
                } else {
                    nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetFashionTowns((reinterpret_cast<enum ETown *>(aeTown)), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ETradingItem>(nItem)), (static_cast<enum ESeaArea>(8))));
                }
            }
            if (nCount > 0) {
                *(int*)a3 = nItem;
                return aeTown[(GetCrtRandMod((static_cast<int>(nCount))))];
            }
        }
    }
    int aeTown[97];
    int nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetConnectShareTowns((reinterpret_cast<enum ETown *>(aeTown)), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ESeaArea>((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea())))))));
    if (nCount <= 0) {
        nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetShareTowns((reinterpret_cast<enum ETown *>(aeTown)), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ESeaArea>((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea())))))));
        if (nCount <= 0) {
            nCount = (reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetShareTowns((reinterpret_cast<enum ETown *>(aeTown)), (static_cast<enum ETown>(a2)), (static_cast<enum EForce>(nForce)), (static_cast<enum ESeaArea>(8))));
        }
    }
    if (nCount > 0) {
        return aeTown[(GetCrtRandMod((static_cast<int>(nCount))))];
    }
    return 0x62;
}

// FUNCTION: DK4HD 0x1400f3c60
int fn_1400f3c60(void* a1)
{
    if (!fn_1400f8fc0(a1)) {
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            CShipBase* pShip = (CShipBase*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
            if (pShip && pShip->GetCrew() <= 0) {
                return eFleetShip;
            }
        }
    }
    return 6;
}

// FUNCTION: DK4HD 0x1400f3d30
void* fn_1400f3d30()
{
    return ((void*)((reinterpret_cast<CFleetElement*>(((void*)((GetFleetElement()))))->GetPlayerFleetRaw())));
}

// FUNCTION: DK4HD 0x1400f3d70
void* fn_1400f3d70()
{
    return ((void*)((reinterpret_cast<CFleetElement*>(((void*)((GetFleetElement()))))->GetPlayerFleet())));
}

// FUNCTION: DK4HD 0x1400f3db0
int fn_1400f3db0(int a1)
{
    return a1;
}

// FUNCTION: DK4HD 0x1400f3dc0
int fn_1400f3dc0()
{
    return GetFleetElement()->GetPlayerFleetID();
}

// FUNCTION: DK4HD 0x1400f3e00
int CFleetElement::GetPlayerFleetID() const
{
    return fn_1400f3db0((reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetScenario()));
}

// FUNCTION: DK4HD 0x1400f3e50
int fn_1400f3e50(void* a1, int a2)
{
    return (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(&((CFleetElement*)a1)->m_PlayerData)->GetPostPerson((static_cast<enum EPost>(a2))))));
}

// FUNCTION: DK4HD 0x1400f3ea0
int fn_1400f3ea0(int a1, int a2)
{
    return GetFleetElement()->GetPlayerDeckSkill(a1, a2);
}

// FUNCTION: DK4HD 0x1400f3ef0
int CFleetElement::GetPlayerDeckSkill(int a2, int a3)
{
    return (reinterpret_cast<CPlayerFleetData*>(&m_PlayerData)->GetPostSkill((static_cast<enum EPost>(a2)), (static_cast<enum ESkill>(a3)), (static_cast<int>(0))));
}

// FUNCTION: DK4HD 0x1400f3f50
int fn_1400f3f50(int a1)
{
    if (a1 >= 0x3F && a1 < 0x45) {
        return a1 - 0x3F;
    }
    return 7;
}

// FUNCTION: DK4HD 0x1400f3f80
void* fn_1400f3f80(int a1)
{
    return GetFleetElement()->GetLocalFleet(a1);
}

// FUNCTION: DK4HD 0x1400f3fc0
SLocalFleet* CFleet::GetLocalFleet()
{
    int nLocal = fn_1400f3f50(GetID());
    if (nLocal != 7) {
        return (SLocalFleet*)fn_1400f3f80(nLocal);
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f4020
SLocalFleet* CFleetElement::GetLocalFleet(int a2)
{
    return &m_aLocalFleet[a2];
}

// FUNCTION: DK4HD 0x1400f4050
int fn_1400f4050(void* a1, void* a2)
{
    int nIndex = (int)((const SLocalFleet*)a2 - ((const CFleetElement*)a1)->m_aLocalFleet);
    return nIndex;
}

// FUNCTION: DK4HD 0x1400f40c0
int fn_1400f40c0(int a1)
{
    int aeShip[107];
    int nCount = 0;
    for (int eShip = 0x64; eShip < 0xC2; fn_1400f6c10(eShip)) {
        if (((CShipBase*)GetShipByID(eShip))->GetShipTypeID() == a1) {
            aeShip[nCount] = eShip;
            nCount++;
        }
    }
    if (nCount > 0) {
        return aeShip[(GetCrtRandMod((static_cast<int>(nCount))))];
    }
    return 0xD0;
}

// FUNCTION: DK4HD 0x1400f4220
int fn_1400f4220(int a1)
{
    if (a1 != 0x62) {
        int nCulture = (static_cast<int>((reinterpret_cast<const CTown*>(GetTownByID(a1))->GetSeaArea())));
        for (int i = 0; i < 0x22; ++i) {
            int nType = (GetCrtRandMod((static_cast<int>(0x22))));
            if (fn_1400f8840(((void*)((GetShipType((static_cast<int>(nType)))))), nCulture)) {
                return fn_1400f5220(nType);
            }
        }
        int eShipType = (GetCrtRandMod((static_cast<int>(0x22))));
        int bWrap = (eShipType == 0) ? 0 : 1;
        while (eShipType < 0x22) {
            if (fn_1400f8840(((void*)((GetShipType((static_cast<int>(eShipType)))))), nCulture)) {
                return fn_1400f5220(eShipType);
            }
            fn_1400f6ca0(eShipType);
            if (eShipType >= 0x22 && bWrap) {
                bWrap = 0;
                eShipType = 0;
            }
        }
    }
    return fn_1400f5220((GetCrtRandMod((static_cast<int>(0x22)))));
}

// FUNCTION: DK4HD 0x1400f43b0
enum ETown CRouteNavigator::GetRouteDestTown() const
{
    return CRouteNavigator::GetDestTown();
}

// FUNCTION: DK4HD 0x1400f43f0
int fn_1400f43f0(void* a1, void* a2)
{
    int nShipTotal = 0;
    int nCount = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nShipTotal++;
            if ((reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount((static_cast<int>(11)))) > 0) {
                nCount++;
            }
        }
    }
    if (a2) {
        *(int*)a2 = nShipTotal;
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400f44f0
int fn_1400f44f0(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    *(int*)a2 = 0;
    *(int*)a3 = 0;
    *(int*)a4 = 0;
    *(int*)a5 = 0;
    int nWeightTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            int nWeight = (eFleetShip == 0) ? 2 : 1;
            *(int*)a2 += (reinterpret_cast<const CShipBase*>(pShip)->GetMainLateenSpeed()) * nWeight;
            *(int*)a3 += (reinterpret_cast<const CShipBase*>(pShip)->GetSubLateenSpeed()) * nWeight;
            *(int*)a4 += (reinterpret_cast<const CShipBase*>(pShip)->GetMainSquareSpeed()) * nWeight;
            *(int*)a5 += (reinterpret_cast<const CShipBase*>(pShip)->GetSubSquareSpeed()) * nWeight;
            nWeightTotal += nWeight;
        }
    }
    if (nWeightTotal > 0) {
        *(int*)a2 /= nWeightTotal;
        *(int*)a3 /= nWeightTotal;
        *(int*)a4 /= nWeightTotal;
        *(int*)a5 /= nWeightTotal;
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f4760
SSceneDesc CDk4Game::GetCurSceneDesc() const
{
    return m_curDesc;
}

// FUNCTION: DK4HD 0x1400f47d0
int fn_1400f47d0(void* a1, int a2)
{
    return *(const uint8_t*)a1 & fn_1400fe060(a2);
}

// FUNCTION: DK4HD 0x1400f4830
CShip* CFleetShip::GetShip() const
{
    if (m_byShip != 0xD0) {
        return reinterpret_cast<CShipElement*>(((void*)((GetShipElement()))))->GetShip((static_cast<int>(fn_1400febe0(m_byShip))));
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f48b0
CShipObject* CFleetShip::GetShipObject() const
{
    if (m_byMobileShip != 0x15) {
        return (CShipObject*)((void*)((reinterpret_cast<CMobileShipElement*>(((void*)((GetMobileShipElement()))))->GetMobileShip((static_cast<enum EMobileShip>(fn_1400f9f50(m_byMobileShip)))))));
    }
    return (CShipObject*)GetShip();
}

// FUNCTION: DK4HD 0x1400f4930
int fn_1400f4930(void* a1)
{
    if (((CFleetShip*)a1)->m_byMobileShip != 0x15) {
        return (static_cast<int>((MakeShipObjectID((static_cast<int>(1)), (static_cast<int>(fn_1400f9f50(((CFleetShip*)a1)->m_byMobileShip)))))));
    }
    if (((CFleetShip*)a1)->m_byShip != 0xD0) {
        return (static_cast<int>((MakeShipObjectID((static_cast<int>(0)), (static_cast<int>(fn_1400febe0(((CFleetShip*)a1)->m_byShip)))))));
    }
    return -1;
}

// FUNCTION: DK4HD 0x1400f49e0
int CMobileShip::GetMode() const
{
    return fn_1400f9f90(m_byMode);
}

// FUNCTION: DK4HD 0x1400f4a30
int fn_1400f4a30(void* a1, void* a2, void* a3)
{
    *(int*)a2 = 0;
    *(int*)a3 = 0;
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            *(int*)a2 += (reinterpret_cast<const CShip*>(pShip)->GetSupply((static_cast<int>(0))));
            *(int*)a3 += (reinterpret_cast<const CShip*>(pShip)->GetSupply((static_cast<int>(1))));
            nTotal += fn_1400f4de0(pShip);
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f4b60
int CFleet::GetSupplies(void* a2)
{
    for (int eShipSupply = 0; eShipSupply < 2; fn_1400f6c70(eShipSupply)) {
        ((int*)a2)[eShipSupply] = 0;
    }
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            for (int eShipSupply = 0; eShipSupply < 2; fn_1400f6c70(eShipSupply)) {
                ((int*)a2)[eShipSupply] += (reinterpret_cast<const CShip*>(pShip)->GetSupply((static_cast<int>(eShipSupply))));
            }
        }
    }
    for (int eShipSupply = 0; eShipSupply < 2; fn_1400f6c70(eShipSupply)) {
        if (((int*)a2)[eShipSupply] <= 0) {
            return eShipSupply;
        }
    }
    return 3;
}

// FUNCTION: DK4HD 0x1400f4d20
int CFleet::GetSupplyCapacity()
{
    int nTotal = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            nTotal += fn_1400f4de0(pShip);
        }
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400f4de0
int fn_1400f4de0(void* a1)
{
    int nVal = (reinterpret_cast<const CShipBase*>(a1)->GetCabinCount((static_cast<int>(9))));
    return nVal * 100;
}

// FUNCTION: DK4HD 0x1400f4e30
int fn_1400f4e30(void* a1)
{
    for (int i = 4; i >= 0; --i) {
        if (((CFleet*)a1)->m_aShip[i].IsValid()) {
            return i;
        }
    }
    return 6;
}

// FUNCTION: DK4HD 0x1400f4ec0
int fn_1400f4ec0(void* a1)
{
    return fn_1400f4f10((char*)a1 + 0x0C);
}

// FUNCTION: DK4HD 0x1400f4f10
int fn_1400f4f10(void* a1)
{
    return (int)(((const SLocalHalf*)a1)->m_nIncome - ((const SLocalHalf*)a1)->m_nExpense - ((const SLocalHalf*)a1)->m_nInvest);
}

// FUNCTION: DK4HD 0x1400f4f40
void* fn_1400f4f40(void* a1)
{
    return &((CFleet*)a1)->m_RouteNav;
}

// FUNCTION: DK4HD 0x1400f4f60
void* fn_1400f4f60(void* a1)
{
    return &((CFleet*)a1)->m_RouteNav;
}

// FUNCTION: DK4HD 0x1400f4f80
int SShipLoad::GetRank() const
{
    return fn_1400ff2a0(m_byRank);
}

// FUNCTION: DK4HD 0x1400f4fd0
enum ETradingItem STownFashion::GetGoods() const
{
    return (enum ETradingItem)fn_1400ff260(goods);
}

// FUNCTION: DK4HD 0x1400f5010
int SShipLoad::GetTradingItem() const
{
    return fn_1400ff260(m_byTradingItem);
}

// FUNCTION: DK4HD 0x1400f5050
enum ETradingItemKind CTradingItem::GetKind() const
{
    return (enum ETradingItemKind)fn_1400ff2e0(m_byCategory);
}

// FUNCTION: DK4HD 0x1400f50a0
int fn_1400f50a0(void* a1, int a2)
{
    if (((CFleet*)a1)->IsPlayerForce()) {
        int nCount = 0;
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
            if (pShip) {
                for (int eShipLoad = 0; eShipLoad < 5; fn_1400f6c40(eShipLoad)) {
                    if (((SShipLoad*)((CShip*)pShip)->GetLoad(eShipLoad))->GetTradingItem() == a2) {
                        nCount++;
                    }
                }
            }
        }
        return nCount;
    } else {
        if (((SShipLoad*)&((CFleet*)a1)->m_byCargoGoods)->GetTradingItem() == a2) {
            return fn_1400f2ff0(&((CFleet*)a1)->m_byCargoGoods);
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f5220
int fn_1400f5220(int a1)
{
    return a1 + 0x64;
}

// FUNCTION: DK4HD 0x1400f5240
int fn_1400f5240(void* a1)
{
    for (int eIndex = 0; eIndex < 5; fn_1400f6b50(eIndex)) {
        if (!((CFleet*)a1)->m_aShip[eIndex].IsValid()) {
            return eIndex;
        }
    }
    return 6;
}

// FUNCTION: DK4HD 0x1400f52e0
SPoint CFleet::GetLocatePos() const
{
    void* pShip = const_cast<CFleet*>(this)->GetMobileShip(0);
    if (pShip) {
        return ((CFleet*)pShip)->GetPos();
    } else {
        return m_Pos;
    }
}

// FUNCTION: DK4HD 0x1400f53a0
int fn_1400f53a0(void* a1)
{
    return fn_140101370(*((const uint8_t*)a1 + 0x14));
}

// FUNCTION: DK4HD 0x1400f53f0
int CPlayerPerson::GetWaterRate() const
{
    return m_byWaterRate;
}

// FUNCTION: DK4HD 0x1400f5410
SClimateStream CWorldData::GetWind_1400f5410(const tagPOINT& pt) const
{
    return reinterpret_cast<const CClimate*>((const char*)this + 0x10)->GetWind(pt, GetMonth());
}

// FUNCTION: DK4HD 0x1400f5480
int fn_1400f5480(void* a1)
{
    return *(const uint32_t*)((const char*)a1 + 0x10) / 0x4470;
}

// FUNCTION: DK4HD 0x1400f54a0
void fn_1400f54a0(void* a1, int a2)
{
    void* pFleet = fn_1400f3d30();
    (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(pFleet))), (static_cast<int>(0x227))));
    (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ed08))));
    fn_1400ea860(pFleet, 5);
    for (int i = 0; i < a2; ++i) {
        void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a1)[i].m_nPerson))))));
        (reinterpret_cast<CPerson*>(pPerson)->AddExp((static_cast<unsigned int>((GetCrtRandMod((static_cast<int>(10)))) + 10)), (static_cast<unsigned int>((GetCrtRandMod((static_cast<int>(10)))) + 10)), (static_cast<int>(1))));
        switch ((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetMood())))) {
        case 3:
            (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(4))));
            break;
        case 2:
            (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(3))));
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400f5610
int fn_1400f5610(int a1, void* a2)
{
    if (!(reinterpret_cast<const CWorldData*>(((void*)((GetWorldData()))))->GetTime())) {
        return 0;
    }
    int nArea = fn_1400f53a0(((void*)((GetWorldData()))));
    int nLongitude = 0;
    int nLatitude = 0;
    (CrustPosToLatLon((*reinterpret_cast<struct SPoint2D const*>(&(((CFleet*)fn_1400f3d30())->GetLocatePos()))), (reinterpret_cast<int *>(&nLongitude)), (reinterpret_cast<int *>(&nLatitude))));
    switch (a1) {
    case 0:
        *(int*)a2 = 0;
        if ((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetSeaAreaElapsedPeriods()))) < 15) {
            return 0;
        }
        goto L_case0_17;
    case 17:
        *(int*)a2 = 23;
    L_case0_17:
        if (fn_1400f8bc0(fn_1400f3d30(), 9)) {
            return 0;
        } else {
            if (*(int*)a2 == 0) {
                (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ea68))));
            } else {
                (ShowPostMessageTable((static_cast<int>(11)), (reinterpret_cast<int const *>(g_rdata_14055ec90))));
                (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(11)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(30))));
            }
            return 1;
        }
    case 1:
        if ((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetSeaAreaElapsedPeriods()))) >= 15) {
            *(int*)a2 = 1;
            (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ea90))));
            return 1;
        }
        return 0;
    case 2:
        if (nArea == 2 || nArea == 3) {
            *(int*)a2 = fn_1400f9600(nLatitude) ? 5 : 4;
            return 1;
        }
        return 0;
    case 3:
        if (nArea == 3 || nArea == 5) {
            *(int*)a2 = 6;
            return 1;
        }
        return 0;
    case 4:
        *(int*)a2 = ((uint32_t)Abs(nLatitude) >= 55) ? 3 : 2;
        if (nArea == 4) {
            (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055eab8))));
            (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(100))));
        }
        return 1;
    case 5:
        switch (nArea) {
        case 0:
        case 1:
        case 4:
            if ((uint32_t)Abs(nLatitude) >= 50) {
                *(int*)a2 = 8;
            } else {
                *(int*)a2 = 27;
            }
            break;
        case 2:
        case 3:
            *(int*)a2 = 7;
            break;
        default:
            *(int*)a2 = 27;
            break;
        }
        if (*(int*)a2 != 27) {
            if (*(int*)a2 == 8) {
                (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055eae0))));
            } else {
                (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055eb08))));
            }
            int nExp = (*(int*)a2 == 8) ? 150 : 10;
            (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(nExp))));
            return 1;
        }
        return 0;
    case 6:
        *(int*)a2 = ((uint32_t)Abs(nLatitude) >= 45) ? 9 : 10;
        (reinterpret_cast<CSound*>(&g_Sound)->PlaySe((static_cast<int>(30)), (static_cast<int>(2)), (static_cast<int>(1)), (static_cast<float>(0.0f))));
        (ShowPostMessageTable((static_cast<int>(7)), g_anMsg_14055eb30));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(300))));
        return 1;
    case 7:
        if ((reinterpret_cast<const CItem*>(((void*)((GetItem((static_cast<int>(0x75)))))))->IsDiscovered())) {
            return 0;
        }
        if (!fn_140101d30()) {
            return 0;
        }
        *(int*)a2 = 11;
        return 1;
    case 8:
        if (!fn_140101d30()) {
            return 0;
        }
        *(int*)a2 = 12;
        return 1;
    case 9:
        *(int*)a2 = 13;
        (ShowPostMessageTable((static_cast<int>(15)), (reinterpret_cast<int const *>(g_rdata_14055eb58))));
        return 1;
    case 10:
        *(int*)a2 = 14;
        (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055eb80))));
        (ShowPostMessageTable((static_cast<int>(15)), (reinterpret_cast<int const *>(g_rdata_14055eba8))));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(50))));
        return 1;
    case 11:
        *(int*)a2 = 15;
        (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055ebd0))));
        (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ebf8))));
        (ShowHeroMessageId((static_cast<int>(504))));
        (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ec20))));
        (ShowHeroMessageTable(g_rdata_14055ec48));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(200))));
        return 1;
    case 12:
        *(int*)a2 = 16;
        goto L_case12_13;
    case 13:
        *(int*)a2 = 17;
    L_case12_13:
        (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055ec68)), GetWeatherNameStatic((enum EWeather)(*(int*)a2), "")));
        (ShowHeroMessageTable(g_rdata_14055ec48));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(150))));
        return 1;
    case 14:
        *(int*)a2 = ((uint32_t)Abs(nLatitude) >= 55) ? 19 : 18;
        if ((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->TestFlag((static_cast<enum EFleetFlag>(1)))) && *(int*)a2 == 18) {
            return 0;
        }
        (ShowPostMessageTable((static_cast<int>(7)), (reinterpret_cast<int const *>(g_rdata_14055ec68)), GetWeatherNameStatic((enum EWeather)(*(int*)a2), "")));
        (ShowHeroMessageTable(g_rdata_14055ec48));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(100))));
        return 1;
    case 15:
        {
            int nDays = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetSeaAreaElapsedPeriods())));
            if (nDays >= 40) {
                *(int*)a2 = 21;
                return 1;
            }
            if (nDays >= 20 && (reinterpret_cast<const CFleet*>(fn_1400f3d30())->GetFatigue()) >= 50) {
                *(int*)a2 = 20;
                return 1;
            }
            return 0;
        }
    case 16:
        *(int*)a2 = 22;
        return 1;
    case 18:
        *(int*)a2 = 24;
        (ShowPostMessageTable((static_cast<int>(5)), (reinterpret_cast<int const *>(g_rdata_14055ecb8))));
        return 1;
    case 19:
        *(int*)a2 = 25;
        (reinterpret_cast<CSound*>(&g_Sound)->PlaySe((static_cast<int>(30)), (static_cast<int>(2)), (static_cast<int>(1)), (static_cast<float>(0.0f))));
        (ShowPostMessageTable((static_cast<int>(7)), g_anMsg_14055ece0));
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(7)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(30))));
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f60d0
void fn_1400f60d0()
{
    void* pFleet = fn_1400f3d30();
    CFleetShip acFleetShip[5];
    int nCount = fn_1400f21d0(pFleet, acFleetShip, 1);
    if (nCount > 0) {
        int nIdx = (GetCrtRandMod((static_cast<int>(nCount))));
        void* pShip = acFleetShip[nIdx].GetShipObject();
        if (nIdx == 0) {
            (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->AddExpToFirstPost((static_cast<enum EPost>(13)), (static_cast<unsigned int>(0)), (static_cast<unsigned int>(100))));
            (ShowPostMessageTable((static_cast<int>(13)), (reinterpret_cast<int const *>(g_rdata_14055ee60))));
        } else {
            void* pPerson = ((void*)((reinterpret_cast<const CShip*>(((void*)((reinterpret_cast<const CShipObject*>(pShip)->GetShip()))))->GetCaptain())));
            if (pPerson && (reinterpret_cast<const CPerson*>(pPerson)->IsPlayerForce())) {
                (reinterpret_cast<CPerson*>(pPerson)->AddMentalExp((static_cast<unsigned int>(100)), (static_cast<int>(1))));
            }
            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pPerson)), (reinterpret_cast<int const *>(g_rdata_14055ee88)), ((CObject*)pShip)->GetName()));
        }
        ((CShipObject*)pShip)->SubDurability((GetCrtRandMod((static_cast<int>(5)))) + 3);
    }
    fn_1400ea860(pFleet, 2);
}

// ==========================================================================
// Part 3: 0x1400f6340..0x1400fbe90 (80 annotated functions)
// ==========================================================================
// FUNCTION: DK4HD 0x1400f6340
void fn_1400f6340(void* a1, int a2) {
    (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(fn_1400f3d30()))), (static_cast<int>(0x230))));
    (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ed30))));
    const char* aszMenu[3] = {
        "\x92\xc1\x88\xb3\x82\xb7\x82\xe9",
        "\x89\xf9\x8f\x5f\x82\xb7\x82\xe9",
        "\x95\xfa\x92\x75\x82\xb7\x82\xe9",
    };
    int bLoop = 1;
    while (bLoop && (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())) {
        bLoop = 0;
        switch ((ShowStringMenu((reinterpret_cast<char const * *>(aszMenu)), (static_cast<int>(3)), (reinterpret_cast<struct SMenuOption const *>(0))))) {
        case 0: {
            void* pMate = ((void*)((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostPersonPtr((static_cast<enum EPost>(8))))));
            if (pMate != 0) {
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pMate)), (reinterpret_cast<int const *>(g_rdata_14055ed58))));
                (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(fn_1400f3d30()))), (static_cast<int>(0x242))));
                (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pMate)), (reinterpret_cast<int const *>(g_rdata_14055ed80))));
                void* pFleet = fn_1400f3d30();
                for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                    void* pShip = ((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
                    if (pShip != 0) {
                        ((CShipObject*)pShip)->SubCrew((GetCrtRandMod((static_cast<int>(2)))));
                    }
                }
                fn_1400ea860(pFleet, (GetCrtRandMod((static_cast<int>(3)))) + 1);
                (reinterpret_cast<CPerson*>(GetPlayerPersonLocal())->AddPhysicalExp((static_cast<unsigned int>(0x12c)), (static_cast<int>(1))));
                (reinterpret_cast<CPerson*>(pMate)->AddPhysicalExp((static_cast<unsigned int>(0x1f4)), (static_cast<int>(1))));
                for (int i = 0; i < a2; ++i) {
                    void* pPerson = ((void*)((GetPerson((static_cast<int>(((SCompanion*)a1)[i].m_nPerson))))));
                    (reinterpret_cast<CPerson*>(pPerson)->AddExp((static_cast<unsigned int>((GetCrtRandMod((static_cast<int>(10)))) + 10)), (static_cast<unsigned int>((GetCrtRandMod((static_cast<int>(10)))) + 10)), (static_cast<int>(1))));
                    switch ((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetMood())))) {
                    case 3:
                        (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(4))));
                        break;
                    case 2:
                        (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(3))));
                        break;
                    }
                }
            } else {
                (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055eda8))));
                bLoop = 1;
            }
            break;
        }
        case 1: {
            (ShowHeroMessageTable(g_rdata_14055edd0));
            int bShortage = 0;
            void* pFleet = fn_1400f3d30();
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                CShipBase* pShip = (CShipBase*)((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
                void* pLoad = ((void*)((reinterpret_cast<CFleet*>(pFleet)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
                if (pShip != 0 && pLoad != 0) {
                    int nCrew = pShip->GetCrew();
                    for (int eShipSupply = 0; eShipSupply < 2; fn_1400f6c70(eShipSupply)) {
                        int nRemain = (MaxInt((static_cast<int>(0)), (static_cast<int>((reinterpret_cast<const CShip*>(pLoad)->GetSupply((static_cast<int>(eShipSupply)))) - nCrew / 10))));
                        (reinterpret_cast<CShip*>(pLoad)->SetSupply((static_cast<int>(eShipSupply)), (static_cast<int>(nRemain))));
                        if (nRemain <= 0) {
                            bShortage = 1;
                        }
                    }
                }
            }
            if (bShortage) {
                (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(pFleet))), (static_cast<int>(0x25b))));
                (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(pFleet))), (static_cast<int>(0x25c))));
                (ShowHeroMessageTable(g_rdata_14055edf0));
                (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ee10))));
                (reinterpret_cast<CPerson*>(GetPlayerPersonLocal())->AddHP((static_cast<int>(-30 - (GetCrtRandMod((static_cast<int>(20))))))));
            } else {
                void* pMate = ((void*)((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostPersonPtr((static_cast<enum EPost>(0xc))))));
                if (pMate != 0) {
                    (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pMate)), (reinterpret_cast<int const *>(g_rdata_14055ee38))));
                    (reinterpret_cast<CPerson*>(pMate)->AddPhysicalExp((static_cast<unsigned int>(0xfa)), (static_cast<int>(1))));
                    fn_1400ea860(pFleet, -((GetCrtRandMod((static_cast<int>(3)))) + 1));
                }
                (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(pFleet))), (static_cast<int>(0x274))));
                (reinterpret_cast<CPerson*>(GetPlayerPersonLocal())->AddMentalExp((static_cast<unsigned int>(100)), (static_cast<int>(1))));
            }
            break;
        }
        case 2:
            (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(fn_1400f3d30()))), (static_cast<int>(0x25c))));
            (ShowHeroMessageTable(g_rdata_14055edf0));
            (ShowPostMessageTable((static_cast<int>(1)), (reinterpret_cast<int const *>(g_rdata_14055ee10))));
            (reinterpret_cast<CPerson*>(GetPlayerPersonLocal())->AddHP((static_cast<int>(-50 - (GetCrtRandMod((static_cast<int>(50))))))));
            (reinterpret_cast<CPerson*>(GetPlayerPersonLocal())->AddPhysicalExp((static_cast<unsigned int>(100)), (static_cast<int>(1))));
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400f6b20
int& fn_1400f6b20(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6b50
int& fn_1400f6b50(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6b80
int& fn_1400f6b80(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6bb0
int& fn_1400f6bb0(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6be0
int& fn_1400f6be0(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6c10
int& fn_1400f6c10(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6c40
int& fn_1400f6c40(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6c70
int& fn_1400f6c70(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6ca0
int& fn_1400f6ca0(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6cd0
int& fn_1400f6cd0(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6d00
int& fn_1400f6d00(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6d30
int& fn_1400f6d30(int& a1) {
    a1 = a1 + 1;
    return a1;
}

// FUNCTION: DK4HD 0x1400f6d60
void fn_1400f6d60(void* a1) {
    int eTown = ((CFleet*)a1)->GetDestTown();
    void* pTown = GetTownByID(eTown);
    int eForce = ((CFleet*)a1)->GetForceID();
    void* pForce = ((CFleet*)a1)->GetForce();
    void* pSub = ((CFleet*)a1)->GetLocalFleet();
    uint32_t ulSellTotal = 0;
    SShipLoad asShipLoad[25];
    int nLoadCount = ((CFleet*)a1)->GetLoadList(asShipLoad);
    if (nLoadCount > 0) {
        int eLowMarketItem = 0x6a;
        int anKindAmount[19];
        uint32_t ulKindPriceTotal[19];
        int anFashionSellAmount[2];
        for (int eTradingItemKind = 0; eTradingItemKind < 0x13; fn_1400f6d30(eTradingItemKind)) {
            anKindAmount[eTradingItemKind] = 0;
            ulKindPriceTotal[eTradingItemKind] = 0;
        }
        for (int eTownFashion = 0; eTownFashion < 2; fn_1400f6d00(eTownFashion)) {
            anFashionSellAmount[eTownFashion] = 0;
        }
        for (int i = 0; i < nLoadCount; ++i) {
            int eItem = asShipLoad[i].GetTradingItem();
            int nAmount = asShipLoad[i].GetRank();
            int eKind = GetTradingItem((static_cast<int>(eItem)))->GetKind();
            uint32_t ulPrice = (uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetRegionalSellPrice((static_cast<enum ETradingItem>(eItem)), (static_cast<int>(nAmount))));
            if ((reinterpret_cast<const CTown*>(pTown)->GetMarketPrice((static_cast<enum ETradingItemKind>(eKind)))) < 0x3c) {
                eLowMarketItem = eItem;
            }
            ++anKindAmount[eKind];
            ulKindPriceTotal[eKind] += ulPrice;
            ulSellTotal += ulPrice;
            int eFashion = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->FindFashion((static_cast<enum ETradingItem>(eItem))))));
            if (eFashion != 3) {
                ++anFashionSellAmount[eFashion];
            }
        }
        for (int eTradingItemKind = 0; eTradingItemKind < 0x13; fn_1400f6d30(eTradingItemKind)) {
            if (anKindAmount[eTradingItemKind] > 0) {
                (reinterpret_cast<CTown*>(pTown)->AdjustMarketPricesSell((static_cast<enum ETradingItemKind>(eTradingItemKind)), (static_cast<unsigned int>(anKindAmount[eTradingItemKind])), (static_cast<unsigned int>(ulKindPriceTotal[eTradingItemKind] / anKindAmount[eTradingItemKind]))));
            }
        }
        (reinterpret_cast<CTown*>(pTown)->OnSellFashionItems((static_cast<enum EForce>(eForce)), (reinterpret_cast<int const *>(anFashionSellAmount)), (static_cast<int>(fn_1400f0d60(a1)))));
        fn_1400fcd10(a1);
        if (pSub != 0) {
            ((SLocalFleet*)pSub)->AddMoney(ulSellTotal);
        } else if (pForce != 0) {
            (reinterpret_cast<CForce*>(pForce)->AddMoney((static_cast<int>(ulSellTotal))));
        }
    }
    if (pForce == 0) {
        fn_1400eda40(a1);
        return;
    }
    uint32_t ulBuyTotal = 0;
    uint32_t ulInvestTotal = 0;
    int ePurchaseTradingItem = 0x6a;
    int eDestTown = fn_1400f3680(a1, eTown, &ePurchaseTradingItem);
    if (eDestTown != 0x62) {
        fn_1400ed800(a1, eDestTown);
        void* pDestTown = GetTownByID(eDestTown);
        int eSelectedSp = 6;
        if (ePurchaseTradingItem != 0x6a) {
            eSelectedSp = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->FindSpecialProduct((static_cast<enum ETradingItem>(ePurchaseTradingItem))))));
        }
        if (eSelectedSp == 6) {
            int aeProfitSpecialProduct[5];
            int nProfitCount = 0;
            for (int eSpProduct = 0; eSpProduct < 5; fn_1400f6cd0(eSpProduct)) {
                int eItem = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSpecialProductItem((static_cast<enum ESpecialProduct>(eSpProduct)), (static_cast<int>(1))))));
                if (eItem != 0x6a) {
                    int nStock = (reinterpret_cast<const CTown*>(pTown)->GetSpecialProductRank((static_cast<enum ESpecialProduct>(eSpProduct))));
                    if ((uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetSellPrice((static_cast<enum ETradingItem>(eItem)), (static_cast<int>(nStock)))) < (uint32_t)(reinterpret_cast<const CTown*>(pDestTown)->GetRegionalSellPrice((static_cast<enum ETradingItem>(eItem)), (static_cast<int>(nStock))))) {
                        aeProfitSpecialProduct[nProfitCount] = eSpProduct;
                        ++nProfitCount;
                    }
                }
            }
            if (nProfitCount > 0) {
                eSelectedSp = aeProfitSpecialProduct[(GetCrtRandMod((static_cast<int>(nProfitCount))))];
            }
        }
        if (eSelectedSp != 6) {
            int eItem = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSpecialProductItem((static_cast<enum ESpecialProduct>(eSelectedSp)), (static_cast<int>(1))))));
            int nStock = (reinterpret_cast<const CTown*>(pTown)->GetSpecialProductRank((static_cast<enum ESpecialProduct>(eSelectedSp))));
            uint32_t ulUnitPrice = (uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetBuyPrice((static_cast<enum ESpecialProduct>(eSelectedSp))));
            ulUnitPrice = (uint32_t)(static_cast<int>((MaxUint32((static_cast<unsigned int>(1)), (static_cast<unsigned int>(ulUnitPrice))))));
            int nBuyAmount = (DeckMinInt((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetPurchaseQuota((static_cast<enum ESpecialProduct>(eSelectedSp)), (static_cast<enum EForce>((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetID()))))))))), (static_cast<int>(fn_1400f0d60(a1)))));
            if (pSub != 0) {
                nBuyAmount = (DeckMinInt((static_cast<int>(nBuyAmount)), (static_cast<int>(100000 / ulUnitPrice))));
            } else {
                nBuyAmount = (DeckMinInt((static_cast<int>(nBuyAmount)), (static_cast<int>((uint32_t)(reinterpret_cast<const CForce*>(pForce)->GetMoney()) * 4 / 5 / ulUnitPrice))));
            }
            if (nBuyAmount > 0) {
                (reinterpret_cast<CTown*>(pTown)->AdjustMarketPricesBuy((GetTradingItem((static_cast<int>(eItem)))->GetKind()), (static_cast<unsigned int>(nBuyAmount)), (static_cast<unsigned int>(ulUnitPrice))));
                ulBuyTotal = ulUnitPrice * nBuyAmount;
                void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
                if (pPerson != 0) {
                    ulBuyTotal = ulBuyTotal * (1000 - (reinterpret_cast<const CPerson*>(pPerson)->GetSkill((static_cast<enum ESkill>(4)))) + (GetCrtRandMod((static_cast<int>(100))))) / 1000;
                    (reinterpret_cast<CPerson*>(pPerson)->AddMentalExp((static_cast<unsigned int>(10)), (static_cast<int>(1))));
                }
                fn_1400fe6c0(a1, eItem, nStock, 0x62, 0, nBuyAmount);
                (reinterpret_cast<CTown*>(pTown)->SubStock((static_cast<enum ESpecialProduct>(eSelectedSp)), (static_cast<int>(nBuyAmount))));
                if (pSub != 0) {
                    (reinterpret_cast<CTown*>(pTown)->AddBought((static_cast<enum ESpecialProduct>(eSelectedSp)), (static_cast<int>(nBuyAmount))));
                    fn_1400ea830(pSub, ulBuyTotal);
                } else {
                    (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(ulBuyTotal))));
                }
            } else if (!((CFleet*)a1)->IsPlayerForce()) {
                if ((reinterpret_cast<const CTown*>(pTown)->GetFixBaseStock((static_cast<enum ESpecialProduct>(eSelectedSp)))) / 2 < (reinterpret_cast<const CTown*>(pTown)->GetBought((static_cast<enum ESpecialProduct>(eSelectedSp))))) {
                    (reinterpret_cast<CForceFailure*>(((void*)((GetForceFailure((static_cast<int>((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetSeaArea()))))))))))->Set((static_cast<enum EForce>((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetID()))))), (static_cast<int>(1)), (static_cast<enum ETown>((static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetID()))))), (static_cast<int>(eItem))));
                }
            }
            int bOwnShare = (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->CanIncreaseShare((static_cast<enum EForce>((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetID()))))), (static_cast<int>(1))))));
            int bInvest = 1;
            if (!bOwnShare) {
                if (((CFleet*)a1)->IsPlayerForce()) {
                    bInvest = 0;
                } else if (!(GetCrtRandMod((static_cast<int>(2))))
                    || (GetCrtRandMod((static_cast<int>(1000)))) < (reinterpret_cast<const CTown*>(pTown)->GetDevelop((static_cast<enum ETownDevelop>(0)))) / 10
                    || (GetCrtRandMod((static_cast<int>(1000)))) < (reinterpret_cast<const CTown*>(pTown)->GetDevelop((static_cast<enum ETownDevelop>(1)))) / 10) {
                    bInvest = 0;
                }
            }
            if (bInvest) {
                ulInvestTotal = fn_1400f80f0(
                    a1,
                    (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetID()))),
                    (GetMaxInt((static_cast<int>(0)), (static_cast<int>(ulSellTotal - ulBuyTotal)))),
                    bOwnShare);
            }
        }
    } else {
        fn_1400ee490(a1, (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->GetID()))));
    }
}

// FUNCTION: DK4HD 0x1400f7a10
void fn_1400f7a10(void* a1) {
    int eTown = ((CFleet*)fn_1400f3d30())->GetTownID();
    if (eTown == 0x62) {
        eTown = (reinterpret_cast<const CFleet*>(fn_1400f3d30())->GetLastTown());
    }
    fn_1400eef90(a1);
    if (eTown != 0x62 && eTown != (reinterpret_cast<const CFleet*>(a1)->GetLastTown())) {
        ((CFleet*)a1)->m_byDestTown = fn_1400ff240(eTown);
        fn_1400fe9b0(a1, (reinterpret_cast<const CFleet*>(a1)->GetLastTown()), eTown);
    }
}

// FUNCTION: DK4HD 0x1400f7af0
void fn_1400f7af0(void* a1) {
    int bFlag = 0;
    int eTown = ((CFleet*)a1)->GetDestTown();
    void* pTown = GetTownByID(eTown);
    int eForce = ((CFleet*)a1)->GetForceID();
    if (eForce != 0x1a) {
        int eParent = (static_cast<int>((reinterpret_cast<const CForce*>(GetForce(eForce))->GetOverlord())));
        if (eParent != 0x1a) {
            if ((reinterpret_cast<const CTown*>(pTown)->GetShare((static_cast<enum EForce>(eForce)))) <= 0
                && !(static_cast<int>((reinterpret_cast<const CTown*>(pTown)->IsFriendlyToForce((static_cast<enum EForce>(eParent))))))
                && (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->IsHostileToAnyHolder((static_cast<enum EForce>(eParent)))))) > 0) {
                bFlag = 1;
            }
        } else {
            if (!(static_cast<int>((reinterpret_cast<const CTown*>(pTown)->IsFriendlyToForce((static_cast<enum EForce>(eForce))))))
                && (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->IsHostileToAnyHolder((static_cast<enum EForce>(eForce)))))) > 0) {
                bFlag = 1;
            }
        }
    }
    if (bFlag) {
        (ExecAutoTownBattle((reinterpret_cast<class CFleet *>(a1)), (reinterpret_cast<class CTown *>(pTown)), (static_cast<enum EForce>(0x1a))));
    } else {
        fn_1400ed7a0(a1, 3);
    }
}

// FUNCTION: DK4HD 0x1400f7c50
void fn_1400f7c50(void* a1) {
    void* pTown = GetTownByID(((CFleet*)a1)->GetDestTown());
    void* pForce = ((CFleet*)a1)->GetForce();
    if (pForce != 0 && (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->CanContract((static_cast<enum EForce>(((CFleet*)a1)->GetForceID()))))))) {
        int nPrice = fn_1400f0f70(pTown);
        nPrice = (static_cast<int>((MaxUint32((static_cast<unsigned int>(1)), (static_cast<unsigned int>(nPrice))))));
        int nCount = (DeckMinInt((static_cast<int>((uint32_t)(reinterpret_cast<const CForce*>(pForce)->GetMoney()) / 10 / nPrice)), (static_cast<int>(5))));
        if (nCount > 0) {
            int nCost = nPrice * nCount;
            (reinterpret_cast<CTown*>(pTown)->ChangeShare((static_cast<enum EForce>((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetID()))))), (static_cast<int>(nCount)), (static_cast<int>(0)), (static_cast<int>(1))));
            void* pSub = ((CFleet*)a1)->GetLocalFleet();
            if (pSub != 0) {
                fn_1400ea8d0(pSub, nCost);
            } else {
                (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nCost))));
            }
        }
        fn_1400ed7a0(a1, 1);
    } else {
        fn_1400eda40(a1);
    }
}

// FUNCTION: DK4HD 0x1400f7df0
void fn_1400f7df0(void* a1) {
    if ((reinterpret_cast<const CFleet*>(a1)->GetFatigue()) <= 5) {
        fn_1400eef90(a1);
    }
}

// FUNCTION: DK4HD 0x1400f7e40
void fn_1400f7e40(void* a1) {
    fn_1400fe290((char*)a1 + 0x80, 0, 1);
}

// FUNCTION: DK4HD 0x1400f7e90
void CFleetElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < 0x45; ++i) {
        (&m_aFleet[i])->Init(pInfo);
    }
    (&m_PlayerData)->Init(pInfo);
    for (int i = 0; i < 6; ++i) {
        fn_1400f80b0(&m_aLocalFleet[i], pInfo);
    }
    for (int i = 0; i < 4; ++i) {
        fn_1400f8000(&m_aMobileFleet[i]);
    }
}

// FUNCTION: DK4HD 0x1400f8000
void fn_1400f8000(void* a1) {
    ((SMobileFleet*)a1)->m_byFleet = fn_1400f03e0(0x46);
    ((SMobileFleet*)a1)->m_bySide = fn_1400f9d20(5);
    ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(6);
    ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(4);
}

// FUNCTION: DK4HD 0x1400f80b0
void fn_1400f80b0(void* a1, void* a2) {
    (void)a2;
    fn_1400fcc50(a1);
}

// FUNCTION: DK4HD 0x1400f80f0
int fn_1400f80f0(void* a1, int a2, int a3, int a4) {
    int nRet = 0;
    void* pTown = GetTownByID(a2);
    int eForce = ((CFleet*)a1)->GetForceID();
    void* pForce = ((CFleet*)a1)->GetForce();
    void* pSub = ((CFleet*)a1)->GetLocalFleet();
    if (pSub != 0) {
        int nDev0 = (reinterpret_cast<const CTown*>(pTown)->GetDevelop((static_cast<enum ETownDevelop>(0))));
        int nDev1 = (reinterpret_cast<const CTown*>(pTown)->GetDevelop((static_cast<enum ETownDevelop>(1))));
        uint32_t dwCost0 = (uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetInvestMinimum((static_cast<enum ETownDevelop>(0))));
        uint32_t dwCost1 = (uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetInvestMinimum((static_cast<enum ETownDevelop>(1))));
        if (dwCost0 < (uint32_t)a3 && nDev0 <= nDev1) {
            (reinterpret_cast<CTown*>(pTown)->AddInvest((static_cast<enum ETownDevelop>(0)), (static_cast<enum EForce>(eForce)), (static_cast<unsigned int>(dwCost0))));
            if (a4) {
                (reinterpret_cast<CTown*>(pTown)->ChangeShare((static_cast<enum EForce>(eForce)), (static_cast<int>(1)), (static_cast<int>(0)), (static_cast<int>(1))));
            }
            fn_1400ea8d0(pSub, dwCost0);
            nRet = dwCost0;
        } else if (dwCost1 < (uint32_t)a3) {
            (reinterpret_cast<CTown*>(pTown)->AddInvest((static_cast<enum ETownDevelop>(1)), (static_cast<enum EForce>(eForce)), (static_cast<unsigned int>(dwCost1))));
            if (a4) {
                (reinterpret_cast<CTown*>(pTown)->ChangeShare((static_cast<enum EForce>(eForce)), (static_cast<int>(1)), (static_cast<int>(0)), (static_cast<int>(1))));
            }
            fn_1400ea8d0(pSub, dwCost1);
            nRet = dwCost1;
        }
    } else {
        int nLoop = 1;
        int bStopZero = 0;
        if (!(reinterpret_cast<const CForce*>(pForce)->IsPlayerForce())
            && (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetRelation((static_cast<enum EForce>((GetPlayerForceIdHelper()))))))) == 2
            && (reinterpret_cast<const CTown*>(pTown)->GetPlayerShare())) {
            nLoop = 2;
            void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
            if (pPerson != 0 && (reinterpret_cast<const CPerson*>(pPerson)->GetSkill((static_cast<enum ESkill>(4)))) >= 200) {
                nLoop = 3;
                if ((reinterpret_cast<CTownElement*>(((void*)((GetTownElement()))))->GetShareTownCount((static_cast<enum EForce>(eForce)), (static_cast<enum ESeaArea>(8)))) <= 2) {
                    nLoop = 10;
                    bStopZero = 1;
                }
            }
        }
        for (int i = 0; i < nLoop; ++i) {
            uint32_t dwCost0 = (uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetInvestMinimum((static_cast<enum ETownDevelop>(0))));
            uint32_t dwCost1 = (uint32_t)(reinterpret_cast<const CTown*>(pTown)->GetInvestMinimum((static_cast<enum ETownDevelop>(1))));
            if (dwCost0 < (uint32_t)(reinterpret_cast<const CForce*>(pForce)->GetMoney()) / 50) {
                (reinterpret_cast<CTown*>(pTown)->AddInvest((static_cast<enum ETownDevelop>(0)), (static_cast<enum EForce>(eForce)), (static_cast<unsigned int>(dwCost0))));
                if (a4) {
                    (reinterpret_cast<CTown*>(pTown)->ChangeShare((static_cast<enum EForce>(eForce)), (static_cast<int>(1)), (static_cast<int>(0)), (static_cast<int>(1))));
                }
                (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(dwCost0))));
                nRet = dwCost0;
            }
            if (fn_1400f5480(((void*)((GetWorldData())))) >= 2
                && dwCost1 < (uint32_t)(reinterpret_cast<const CForce*>(pForce)->GetMoney()) / 50) {
                (reinterpret_cast<CTown*>(pTown)->AddInvest((static_cast<enum ETownDevelop>(1)), (static_cast<enum EForce>(eForce)), (static_cast<unsigned int>(dwCost1))));
                if (a4) {
                    (reinterpret_cast<CTown*>(pTown)->ChangeShare((static_cast<enum EForce>(eForce)), (static_cast<int>(1)), (static_cast<int>(0)), (static_cast<int>(1))));
                }
                (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(dwCost1))));
                nRet = dwCost1;
            }
            if (bStopZero && (reinterpret_cast<const CTown*>(pTown)->GetPlayerShare()) <= 0) {
                break;
            }
        }
    }
    return nRet;
}

// FUNCTION: DK4HD 0x1400f85b0
int SCalendar::IsEvery2Hours() const {
    return (m_nTick % 4 == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8620
int SCalendar::IsEvery3Days() const {
    return (m_dwTotalTicks % 0x90 == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8690
int CRouteNavigator::IsFinished() const {
    return (m_byRoute != 0xc9 && m_byNextLocator == 7) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8700
int CDk4Game::IsInSeaBattle() const {
    return (!m_curDesc.GetSceneType() && m_curDesc.GetSubType() == 1) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8780
int fn_1400f8780(void* a1) {
    return (*(int*)((char*)a1 + 0x2c) == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f87e0
int SCalendar::IsDayStart() const {
    return (m_nTick == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8840
int fn_1400f8840(void* a1, int a2) {
    return fn_1400f47d0((char*)a1 + 0x48, a2);
}

// FUNCTION: DK4HD 0x1400f8890
int CFleetShip::IsValid() const {
    return (m_byShip != 0xd0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f88f0
int SMobileFleet::IsValid() const {
    return (fn_1400f03c0(m_byFleet) != 0x46) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8950
int fn_1400f8950(void* a1) {
    return (((CRouteNavigator*)a1)->m_byRoute != 0xc9) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f89b0
int SShipLoad::IsValid() const {
    return (m_byTradingItem != 0x6a) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8a10
int SCalendar::IsMonthEnd() const {
    return (m_nMonthPhase == 2) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8a70
int fn_1400f8a70(void* a1, int a2, int a3) {
    void* p1 = ((CFleetElement*)a1)->GetMobileFleet(a2);
    void* p2 = ((CFleetElement*)a1)->GetMobileFleet(a3);
    if (!((SMobileFleet*)p1)->IsValid() || !((SMobileFleet*)p2)->IsValid() || fn_1400f9140(p1) || fn_1400f9140(p2)) {
        return 0;
    }
    if (((SMobileFleet*)p1)->IsPlayerSide()) {
        return fn_1400f8b60(p2);
    } else {
        return ((SMobileFleet*)p2)->IsPlayerSide();
    }
}

// FUNCTION: DK4HD 0x1400f8b60
int fn_1400f8b60(void* a1) {
    switch (((SMobileFleet*)a1)->m_bySide) {
    case 2:
    case 3:
        return 1;
    default:
        return 0;
    }
}

// FUNCTION: DK4HD 0x1400f8bc0
int fn_1400f8bc0(void* a1, int a2) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        int nShip = ((CFleet*)a1)->GetShipID(eFleetShip);
        if (nShip != 0xd0) {
            CShipBase* pShip = (CShipBase*)GetShipByID(nShip);
            if (pShip->GetFigureHead() == a2) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f8c90
int fn_1400f8c90(int a1) {
    return (a1 == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8ce0
int SCalendar::IsHalfYearStart() const {
    return (m_nMonthPhase == 0 && m_nMonth % 6 == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8d50
int fn_1400f8d50(const SPoint& a1, const CAngle& a2) {
    SClimateStream sWind = reinterpret_cast<const CWorldData*>(((void*)((GetWorldData()))))->GetWind_1400f5410(*(const tagPOINT*)&a1);
    CAngle cAngleDiff = ((CAngle*)&sWind)->operator-((reinterpret_cast<const CAngle*>((void*)&a2)->Get()));
    return ((reinterpret_cast<const CAngle*>(&cAngleDiff)->Get()) >= 0x60 && (reinterpret_cast<const CAngle*>(&cAngleDiff)->Get()) <= 0xa0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8e20
int fn_1400f8e20(void* a1) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShipBase* pShip = (CShipBase*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip != 0) {
            if (pShip->GetDurability() < (reinterpret_cast<const CShipBase*>(pShip)->GetMaxDurability())) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400f8ef0
int fn_1400f8ef0(void* a1) {
    return fn_1400f8f50(((void*)((GetFleetElement()))), ((CFleet*)a1)->GetID());
}

// FUNCTION: DK4HD 0x1400f8f50
int fn_1400f8f50(void* a1, int a2) {
    return (fn_1400f3390(a1, a2) != 5) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f8fc0
int fn_1400f8fc0(void* a1) {
    return (((CFleet*)a1)->m_byCommander == 0xc5) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f9020
int fn_1400f9020(void* a1) {
    return fn_1400f8950(fn_1400f4f60(a1));
}

// FUNCTION: DK4HD 0x1400f9070
int fn_1400f9070(void* a1) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShipBase* pShip = (CShipBase*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip != 0) {
            if (pShip->GetCrew() < (reinterpret_cast<const CShipBase*>(pShip)->GetMinCrew())) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400f9140
int fn_1400f9140(void* a1) {
    return (((SMobileFleet*)a1)->m_bySide == 5) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f91a0
int fn_1400f91a0(void* a1) {
    return ((reinterpret_cast<const CFleet*>(a1)->GetFatigue()) < 0x32 || GetDk4Game()->IsInSeaBattle()) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f9210
int CFleet::IsPlayerVassalForce() const {
    void* pForce = GetForce();
    if (pForce != 0) {
        return (reinterpret_cast<const CForce*>(pForce)->IsPlayerVassal());
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f9270
int CFleet::IsPlayerFleet() {
    return (fn_1400f3dc0() == GetID()) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f92e0
int CFleet::IsPlayerForce() const {
    return (GetForceID() == (GetPlayerForceIdHelper())) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f9350
int fn_1400f9350(void* a1) {
    return (fn_1400f1d80((char*)a1 + 0x80, 1) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f93c0
int fn_1400f93c0(void* a1) {
    void* pForce = ((CFleet*)a1)->GetForce();
    if (pForce != 0) {
        return (reinterpret_cast<const CForce*>(pForce)->IsPlayerOverlord());
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400f9420
int SMobileFleet::IsPlayerSide() const {
    switch (m_bySide) {
    case 0:
    case 1:
        return 1;
    default:
        return 0;
    }
}

// FUNCTION: DK4HD 0x1400f9480
int CFleet::IsSpecialFleet() const {
    return (m_byCommander >= 0x27 && m_byCommander != 0xec) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f94f0
int CRouteNavigator::IsRouteFinished() const {
    return CRouteNavigator::IsFinished();
}

// FUNCTION: DK4HD 0x1400f9530
int fn_1400f9530(void* a1) {
    return (((CFleet*)a1)->IsValid()
        && (reinterpret_cast<const CFleet*>(a1)->GetOrder()) != 6
        && (((CFleet*)a1)->IsPlayerForce() || (reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 4 || (reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 9)
        && ((CFleet*)a1)->GetTownID() == 0x62
        && !fn_1400f8ef0(a1)) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f9600
int fn_1400f9600(int a1) {
    SPoint posCrust = ((CFleet*)fn_1400f3d30())->GetLocatePos();
    (void)posCrust;
    int nMonth = (reinterpret_cast<const CWorldData*>(((void*)((GetWorldData()))))->GetMonth());
    int nLat = (uint32_t)Abs(a1);
    return (nLat >= 0x46
        || (nLat >= 0x3c && (nMonth <= 2 || nMonth >= 0xa))
        || (nLat >= 0x2d && (nMonth <= 1 || nMonth >= 0xb))) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f96f0
int fn_1400f96f0(void* a1) {
    return (((CFleet*)a1)->IsValid()
        && !fn_1400f8ef0(a1)
        && (reinterpret_cast<const CFleet*>(a1)->GetOrder()) != 6) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f9780
int STownFashion::IsValid() const {
    return (goods != 0x6a) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400f97e0
int CFleet::Load(CSaveDataFile* pFile) {
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byCommander)), (static_cast<unsigned long>(0))));
    for (int i = 0; i < 5; ++i) {
        (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_aShip[i].m_byShip)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_aShip[i].m_byMobileShip)), (static_cast<unsigned long>(0))));
    }
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadDword((reinterpret_cast<unsigned int *>(&m_Pos.x)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadDword((reinterpret_cast<unsigned int *>(&m_Pos.y)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byTown)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byFatigue)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byOrder)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byDestTown)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byCargoGoods)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byUnk75)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byCargoLoads)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_byFlags)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CTownNavigator*>(&m_RouteNav)->Load((reinterpret_cast<class CSaveDataFile *>(pFile))));
    return 1;
}

// FUNCTION: DK4HD 0x1400f9a10
int CFleetElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < 0x45; ++i) {
        (&m_aFleet[i])->Load(pFile);
    }
    (&m_PlayerData)->Load(pFile);
    for (int i = 0; i < 6; ++i) {
        fn_1400f9c10(&m_aLocalFleet[i], pFile);
    }
    for (int i = 0; i < 4; ++i) {
        (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_aMobileFleet[i].m_byFleet)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_aMobileFleet[i].m_bySide)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_aMobileFleet[i].m_byUnk02)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->ReadByte((reinterpret_cast<unsigned char *>(&m_aMobileFleet[i].m_byUnk03)), (static_cast<unsigned long>(0))));
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400f9c10
int fn_1400f9c10(void* a1, void* a2) {
    (reinterpret_cast<CSaveDataFile*>(a2)->ReadDword((reinterpret_cast<unsigned int *>(&((SLocalFleet*)a1)->m_nVal00)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->ReadDword((reinterpret_cast<unsigned int *>(&((SLocalFleet*)a1)->m_nVal04)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->ReadDword((reinterpret_cast<unsigned int *>(&((SLocalFleet*)a1)->m_nVal08)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->ReadDword((reinterpret_cast<unsigned int *>(&((SLocalFleet*)a1)->m_nVal0C)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->ReadDword((reinterpret_cast<unsigned int *>(&((SLocalFleet*)a1)->m_nVal10)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->ReadDword((reinterpret_cast<unsigned int *>(&((SLocalFleet*)a1)->m_nVal14)), (static_cast<unsigned int>(0))));
    return 1;
}

// FUNCTION: DK4HD 0x1400f9d00
int fn_1400f9d00(const uint8_t& a1) {
    return (int)a1;
}

// FUNCTION: DK4HD 0x1400f9d20
uint8_t fn_1400f9d20(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f9d40
int fn_1400f9d40(void* a1, int a2) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        if (((CFleet*)a1)->m_aShip[eFleetShip].IsValid()) {
            int nMobShip = (static_cast<int>((reinterpret_cast<CMobileShipElement*>(((void*)((GetMobileShipElement()))))->GetEmptyMobileShip((static_cast<enum EMobileFleet>(a2))))));
            void* pMobShip = ((void*)((GetMobileShip((static_cast<int>(nMobShip))))));
            (reinterpret_cast<CMobileShip*>(pMobShip)->Attach((static_cast<enum EFleet>(((CFleet*)a1)->GetID())), (static_cast<int>(eFleetShip))));
            if (!((CFleet*)a1)->IsPlayerForce()) {
                (reinterpret_cast<CMobileShip*>(pMobShip)->RestoreStats());
            }
            fn_1400ef8f0(&((CFleet*)a1)->m_aShip[eFleetShip], nMobShip);
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400f9e80
void fn_1400f9e80(void* a1) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pMobShip = fn_1400f3490(&((CFleet*)a1)->m_aShip[eFleetShip]);
        if (pMobShip != 0) {
            (reinterpret_cast<CMobileShip*>(pMobShip)->Commit());
            (reinterpret_cast<CMobileShip*>(pMobShip)->Invalidate());
            fn_1400efa60(&((CFleet*)a1)->m_aShip[eFleetShip]);
        }
    }
}

// FUNCTION: DK4HD 0x1400f9f50
int fn_1400f9f50(const uint8_t& a1) {
    return (int)a1;
}

// FUNCTION: DK4HD 0x1400f9f70
uint8_t fn_1400f9f70(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f9f90
int fn_1400f9f90(const uint8_t& a1) {
    return (int)a1;
}

// FUNCTION: DK4HD 0x1400f9fb0
uint8_t fn_1400f9fb0(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400f9fd0
void fn_1400f9fd0(void* a1) {
    void* pSub = ((CFleet*)a1)->GetLocalFleet();
    int eTown = ((CFleet*)a1)->GetTownID();
    if (eTown != 0x62 && ((CFleet*)a1)->IsPlayerForce()) {
        uint32_t dwProfit = (uint32_t)fn_1400fc510(a1);
        if (dwProfit > 0 && pSub != 0) {
            fn_1400ea830(pSub, dwProfit);
        }
    }
    if (eTown == ((CFleet*)a1)->GetDestTown()) {
        if (((CFleet*)a1)->GetForceID() == 0x1a
            && ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 3 || (reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 2 || (reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 1)) {
            fn_1400ed7a0(a1, 8);
        }
        if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 5) {
            fn_1400f7af0(a1);
        } else {
            fn_1400ea860(a1, -2 - (GetCrtRandMod((static_cast<int>(5)))));
            if ((reinterpret_cast<const CFleet*>(a1)->GetFatigue()) >= 0x14 || (GetCrtRandMod((static_cast<int>(3)))) > 0) {
                if (pSub != 0) {
                    fn_1400ea830(pSub, 1);
                }
                void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
                if (pPerson != 0) {
                    (reinterpret_cast<CPerson*>(pPerson)->SetCondition((static_cast<enum ECondition>(0))));
                    (reinterpret_cast<CPerson*>(pPerson)->SetMood((static_cast<enum EMood>(3))));
                    (reinterpret_cast<CPerson*>(pPerson)->AddHP((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetSkill((static_cast<enum ESkill>(0)))) / 10))));
                }
                void* pForce = ((CFleet*)a1)->GetForce();
                void* pTown = GetTownByID(eTown);
                if (pForce != 0 && eTown != 0x62
                    && !(reinterpret_cast<const CForce*>(pForce)->IsPlayerForce())
                    && (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetRelation((static_cast<enum EForce>((GetPlayerForceIdHelper()))))))) == 2
                    && (reinterpret_cast<const CTown*>(pTown)->GetPlayerShare()) > 0
                    && fn_140101b90(a1)) {
                    fn_1400f80f0(a1, eTown, (reinterpret_cast<const CForce*>(pForce)->GetMoney()), (static_cast<int>((reinterpret_cast<const CTown*>(pTown)->CanIncreaseShare((static_cast<enum EForce>((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetID()))))), (static_cast<int>(0)))))));
                }
            } else {
                switch ((reinterpret_cast<const CFleet*>(a1)->GetOrder())) {
                case 0:
                    fn_1400f7a10(a1);
                    break;
                case 1:
                    fn_1400f6d60(a1);
                    break;
                case 4:
                    fn_1400f7df0(a1);
                    break;
                case 2:
                    fn_1400f7c50(a1);
                    break;
                case 3:
                    break;
                case 6:
                    fn_1400fdab0(a1);
                    break;
                case 7:
                case 8:
                case 9:
                    fn_1400ed860(a1, (reinterpret_cast<const CFleet*>(a1)->GetLastTown()));
                    break;
                default:
                    if (((CFleet*)a1)->GetForceID() != 0x1a) {
                        fn_1400ed7a0(a1, 3);
                    } else {
                        fn_1400ed7a0(a1, 8);
                    }
                    break;
                }
            }
        }
    } else {
        void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
        if (pPerson != 0) {
            if ((reinterpret_cast<const CPerson*>(pPerson)->GetSkill((static_cast<enum ESkill>(1)))) <= (GetCrtRandMod((static_cast<int>(500))))) {
                fn_1400ea860(a1, 1);
            }
            if (fn_1400f91a0(a1)) {
                int nShipTotal = 0;
                int nDamaged = fn_1400f43f0(a1, &nShipTotal);
                if (nShipTotal > 0 && nDamaged > 0) {
                    int nAdd = ((GetCrtRandMod((static_cast<int>(nDamaged * 0x23 / nShipTotal)))) + 5) / 10;
                    fn_1400ea860(a1, nAdd);
                }
            }
            (reinterpret_cast<CPerson*>(pPerson)->AddExp((static_cast<unsigned int>((GetCrtRandMod((static_cast<int>(5)))) + 5)), (static_cast<unsigned int>((GetCrtRandMod((static_cast<int>(5)))) + 10)), (static_cast<int>(1))));
            int nCost = (((CFleet*)a1)->GetCrew() + (GetCrtRandMod((static_cast<int>(4))))) / 5;
            if (pSub != 0) {
                fn_1400ea830(pSub, nCost);
            } else {
                void* pForce = ((CFleet*)a1)->GetForce();
                if (pForce != 0) {
                    (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nCost))));
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400fa660
void fn_1400fa660(void* a1) {
    switch (((CFleet*)a1)->m_byOrder) {
    case 1:
    case 2:
    case 3:
        if (((CFleet*)a1)->GetForceID() == 0x1a) {
            fn_1400ed7a0(a1, 8);
        } else {
            void* pForce = ((CFleet*)a1)->GetForce();
            if (!(static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetPolicy()))) && ((CFleet*)a1)->m_byOrder == 3) {
                fn_1400ed7a0(a1, 1);
            }
        }
        break;
    case 6:
        fn_1400fc6d0(a1);
        fn_1400fdab0(a1);
        return;
        break;
    case 4:
        if ((reinterpret_cast<const CFleet*>(a1)->GetFatigue()) < 0x46) {
            if (((CFleet*)a1)->IsPlayerForce()) {
                if (fn_1400f8e20(a1) && fn_1400f9070(a1)) {
                    fn_1400eef90(a1);
                }
            } else {
                fn_1400eef90(a1);
            }
        }
        break;
    case 0:
        fn_1400f7a10(a1);
        break;
    case 7:
    case 8:
    case 9:
        fn_1400ed860(a1, (reinterpret_cast<const CFleet*>(a1)->GetLastTown()));
        break;
    }
}

// FUNCTION: DK4HD 0x1400fa830
int fn_1400fa830(void* a1) {
    (void)a1;
    return (DivideCrew((static_cast<int>(0)), (static_cast<int>(0x191))));
}

// FUNCTION: DK4HD 0x1400fa870
uint8_t fn_1400fa870(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400fa890
uint8_t fn_1400fa890(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400fa8b0
void fn_1400fa8b0(void* a1) {
    if (((CFleet*)a1)->GetTownID() == 0x62) {
        int anSupplyShortage[2];
        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->ConsumeSupply((reinterpret_cast<int *>(anSupplyShortage))));
        int bFatigue = 0;
        int nDaysAtSea = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetSeaAreaElapsedPeriods())));
        if (fn_1400f8bc0(a1, 6)) {
            if ((GetCrtRandMod((static_cast<int>(10)))) < (GetCrtRandMod((static_cast<int>(nDaysAtSea))))) {
                bFatigue = 1;
            }
        } else {
            if ((GetCrtRandMod((static_cast<int>(10)))) < nDaysAtSea) {
                bFatigue = 1;
            }
        }
        if (bFatigue) {
            if ((GetCrtRandMod((static_cast<int>(500))))
                < (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(0)), (static_cast<enum ESkill>(1)), (static_cast<int>(0)))) / 2
                    + (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(1)), (static_cast<enum ESkill>(7)), (static_cast<int>(0)))) / 2) {
                bFatigue = 0;
            }
        }
        int nFatigueDelta = 0;
        if (bFatigue) {
            if ((GetCrtRandMod((static_cast<int>(500)))) < (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(10)), (static_cast<enum ESkill>(7)), (static_cast<int>(0))))) {
                ++nFatigueDelta;
            } else {
                nFatigueDelta += (GetCrtRandMod((static_cast<int>(2)))) + 1;
            }
        }
        if ((GetCrtRandMod((static_cast<int>(500))))
            < (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(11)), (static_cast<enum ESkill>(9)), (static_cast<int>(0)))) / 2
                + (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(12)), (static_cast<enum ESkill>(6)), (static_cast<int>(0)))) / 2) {
            --nFatigueDelta;
        }
        if (anSupplyShortage[0] > 0) {
            ++nFatigueDelta;
        }
        if (anSupplyShortage[1] > 0) {
            ++nFatigueDelta;
        }
        if (anSupplyShortage[0] > 0 && anSupplyShortage[1] > 0) {
            ++nFatigueDelta;
        }
        switch ((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather())))) {
        case 2:
        case 3:
        case 0xf:
        case 0x10:
        case 0x11:
            ++nFatigueDelta;
            break;
        case 0:
        case 0xd:
        case 0x17:
            nFatigueDelta += 2;
            break;
        case 0xe:
            --nFatigueDelta;
            break;
        }
        int nY = ((CFleet*)a1)->GetLocatePos().y;
        if (nY <= 0xad9 || nY >= 0x4346) {
            ++nFatigueDelta;
        }
        if (fn_1400f91a0(a1)) {
            int nShipTotal = 0;
            int nDamaged = fn_1400f43f0(a1, &nShipTotal);
            if (nShipTotal > 0 && nDamaged > 0) {
                int nAdd = ((GetCrtRandMod((static_cast<int>(nDamaged * 0x23 / nShipTotal)))) + 5) / 10;
                nFatigueDelta += nAdd;
            }
        }
        int aePerson[31];
        if ((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetCabinPersons((static_cast<enum ECabinKind>(0x10)), (reinterpret_cast<enum EPerson *>(aePerson)))) > 0) {
            nFatigueDelta -= (GetCrtRandMod((static_cast<int>(2))));
        }
        int nOldFatigue = (reinterpret_cast<const CFleet*>(a1)->GetFatigue());
        fn_1400ea860(a1, nFatigueDelta);
        if (nOldFatigue < 100 && (reinterpret_cast<const CFleet*>(a1)->GetFatigue()) >= 100) {
            int anSupply[2];
            ((CFleet*)a1)->GetSupplies(anSupply);
            if (anSupply[1] <= 0 && anSupply[0] <= 0) {
                (ShowPersonMessageId((reinterpret_cast<class CPerson *>(fn_1400f0e70(a1))), (static_cast<int>(0x29c))));
            }
        }
        if ((reinterpret_cast<const CFleet*>(a1)->GetFatigue()) >= 100) {
            int nRate = fn_1400f3ea0(11, 9) / 50 + 90;
            if (nRate < 100) {
                for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                    CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
                    if (pShip != 0) {
                        pShip->SetCrew(pShip->GetCrew() * nRate / 100);
                    }
                }
            }
        }
    } else {
        fn_1400ea860(a1, -((GetCrtRandMod((static_cast<int>(5)))) + 2));
    }

    if (((CFleet*)a1)->GetTownID() == 0x62) {
        int eState = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather())));
        if (eState != 0x1b) {
            uint32_t dwElapsed = (uint32_t)((reinterpret_cast<const CWorldData*>(((void*)((GetWorldData()))))->GetTime()) - (reinterpret_cast<const CPlayerFleetData*>(fn_1400f3d70())->GetWeatherTime()));
            int nDays = dwElapsed / 0x30;
            if (nDays > 0) {
                if (nDays > 10 && eState != 0 && eState != 1 && eState != 0x17 && eState != 0xb) {
                    (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->ResetWeather());
                }
                if (nDays >= 3 && (GetCrtRandMod((static_cast<int>(10)))) == 0
                    && eState != 0 && eState != 1 && eState != 0x17 && eState != 6 && eState != 0xb) {
                    (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->ResetWeather());
                }
                eState = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather())));
                if (eState == 1) {
                } else if (eState == 6 || eState == 4 || eState == 5) {
                    int nStormMode = 0;
                    if (eState == 6) {
                        if ((GetCrtRandMod((static_cast<int>(5)))) == 0) {
                            nStormMode = 1;
                        } else if ((GetCrtRandMod((static_cast<int>(10)))) == 0 && !fn_1400f8bc0(a1, 2)) {
                            nStormMode = 2;
                        }
                    } else {
                        if ((GetCrtRandMod((static_cast<int>(5)))) == 0 && !fn_1400f8bc0(a1, 2)) {
                            nStormMode = 2;
                        }
                    }
                    if (eState == 4 && nStormMode == 0) {
                        nStormMode = 1;
                    }
                    if (nStormMode != 0) {
                        int eNextState = eState;
                        int nLongitude = 0;
                        int nLatitude = 0;
                        fn_1400f3010((char*)a1 + 8, &nLongitude, &nLatitude);
                        int bCold = fn_1400f9600(nLatitude);
                        if (nStormMode == 1) {
                            eNextState = bCold ? 5 : 4;
                        } else {
                            eNextState = bCold ? 3 : 2;
                        }
                        if (eNextState != eState) {
                            if (eNextState == 3 || eNextState == 2) {
                                int eLookout = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostPerson((static_cast<enum EPost>(7))))));
                                if (eLookout != 0xec) {
                                    (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(((void*)((GetPerson((static_cast<int>(eLookout)))))))), (reinterpret_cast<int const *>((eNextState == 3) ? g_rdata_14055ea40 : g_rdata_14055ea18))));
                                }
                            }
                            (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->SetWeather((static_cast<enum EWeather>(eNextState))));
                        }
                    }
                }
            }
        }
    }

    if (((CFleet*)a1)->GetTownID() == 0x62) {
        int eCarpenter = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostPerson((static_cast<enum EPost>(0xd))))));
        if (eCarpenter != 0xec) {
            int nSkill = (reinterpret_cast<const CPerson*>(((void*)((GetPerson((static_cast<int>(eCarpenter)))))))->GetSkillWithCabin((static_cast<enum ESkill>(3)), (static_cast<enum ECabinKind>(0xd))));
            int nRepair = (GetCrtRandMod((static_cast<int>(nSkill + 150)))) / 100;
            int bRepaired = 0;
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
                if (pShip != 0) {
                    int nCurDur = pShip->GetDurability();
                    int nMaxDur = (reinterpret_cast<const CShipBase*>(pShip)->GetMaxDurability());
                    if (nCurDur < nMaxDur) {
                        pShip->SetDurability((DeckMinInt((static_cast<int>(nCurDur + nRepair)), (static_cast<int>(nMaxDur)))));
                        bRepaired = 1;
                    }
                }
            }
            if (bRepaired) {
                (reinterpret_cast<CPerson*>(((void*)((GetPerson((static_cast<int>(eCarpenter)))))))->AddExp((static_cast<unsigned int>(nRepair * 40)), (static_cast<unsigned int>(nRepair * 20 * nRepair)), (static_cast<int>(1))));
            }
        }
    }

    if (((CFleet*)a1)->GetTownID() == 0x62) {
        SCompanion asCompanion[235];
        int nCompanionCount = (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->CollectMemberPairs((static_cast<unsigned char>(0x1f)), asCompanion));
        if (nCompanionCount > 0) {
            int nStateMod = 0;
            switch ((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather())))) {
            case 2:
            case 3:
                nStateMod = -3;
                break;
            case 0:
            case 0x17:
                nStateMod = -2;
                break;
            }
            int eFleetState = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather())));
            void* pDoctor = ((void*)((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostPersonPtr((static_cast<enum EPost>(0xb))))));
            int nDocSkill = 0;
            if (pDoctor != 0) {
                nDocSkill = (reinterpret_cast<const CPerson*>(pDoctor)->GetSkillWithCabin((static_cast<enum ESkill>(9)), (static_cast<enum ECabinKind>(0xe))));
            }
            void* pOfficer = ((void*)((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostPersonPtr((static_cast<enum EPost>(0))))));
            int nOffSkill = 0;
            if (pOfficer != 0) {
                nOffSkill = (reinterpret_cast<const CPerson*>(pOfficer)->GetSkillWithCabin((static_cast<enum ESkill>(1)), (static_cast<enum ECabinKind>(5))));
            }
            int nMoraleSkill = (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetPostSkill((static_cast<enum EPost>(10)), (static_cast<enum ESkill>(7)), (static_cast<int>(0))));
            for (int i = 0; i < nCompanionCount; ++i) {
                void* pPerson = ((void*)((GetPerson((static_cast<int>(asCompanion[i].m_nPerson))))));
                int nRole = asCompanion[i].m_nCabin;
                fn_1400ebe80(pPerson, nRole, nStateMod, eFleetState);
                fn_1400fbe90(pPerson, pDoctor, nDocSkill, nRole);
                fn_1401019f0(pPerson, nRole, eFleetState);
                fn_1400fbd30(pPerson, nRole);
                fn_1400ec010(pPerson, nRole, pOfficer, nOffSkill, nMoraleSkill);
            }
        }
        if ((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather()))) == 0x1b) {
            int nRoll = (GetCrtRandMod((static_cast<int>(30))));
            if (nRoll == 0) {
                int eEvent = 0x15;
                int eNewFleetState;
                if (!GetDk4Game()->GetCurSceneDesc().GetSubType()
                    && !GetDk4Game()->GetCurSceneDesc().GetOceanMode()) {
                    eEvent = fn_1400f2dd0((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetSeaAreaElapsedPeriods()))));
                } else if ((GetCrtRandMod((static_cast<int>(3)))) == 0) {
                    eEvent = 2;
                }
                eNewFleetState = 0x1b;
                if (eEvent != 0x15 && fn_1400f5610(eEvent, &eNewFleetState)) {
                    switch (eNewFleetState) {
                    case 0x15:
                        fn_1400f54a0(asCompanion, nCompanionCount);
                        break;
                    case 0x14:
                        fn_1400f6340(asCompanion, nCompanionCount);
                        break;
                    case 0x16:
                        fn_1400f60d0();
                        break;
                    default:
                        fn_1400ec2a0(eNewFleetState, asCompanion, nCompanionCount);
                        (reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->SetWeather((static_cast<enum EWeather>(eNewFleetState))));
                        break;
                    }
                }
            }
        }
        fn_1400f0490((static_cast<int>((reinterpret_cast<CPlayerFleetData*>(fn_1400f3d70())->GetWeather()))), asCompanion, nCompanionCount);
    }
}

// FUNCTION: DK4HD 0x1400fbd30
void fn_1400fbd30(void* a1, int a2) {
    if (a2 == 0x10) {
        if ((GetCrtRandMod((static_cast<int>(4)))) == 0) {
            int nCur = (static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetMood())));
            int nNext = nCur;
            switch (nCur) {
            case 1:
                nNext = 0;
                break;
            case 2:
                nNext = 1;
                break;
            case 3:
                nNext = 2;
                break;
            case 4:
                nNext = 3;
                break;
            }
        }
    } else if (a2 == 0xc) {
        if ((GetCrtRandMod((static_cast<int>(4)))) == 0) {
            int nCur = (static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetMood())));
            int nNext = nCur;
            switch (nCur) {
            case 2:
                nNext = 1;
                break;
            case 3:
                nNext = 2;
                break;
            case 4:
                nNext = 3;
                break;
            case 5:
                nNext = 3;
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400fbe90
void fn_1400fbe90(void* a1, void* a2, int a3, int a4) {
    int nCur = (reinterpret_cast<const CPerson*>(a1)->GetHP());
    int nMax = reinterpret_cast<const CPerson*>(a1)->GetMaxHP();
    int bFlag = (a4 == 0x18 || a4 == 0xc) ? 1 : 0;
    switch ((static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetCondition())))) {
    case 1:
        if (nMax * 95 / 100 < nCur) {
            (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(0))));
        }
        break;
    case 2:
        if (nMax * 95 / 100 < nCur) {
            (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(0))));
        } else if (bFlag) {
            if ((GetCrtRandMod((static_cast<int>(500)))) < (nCur + a3) / 2) {
                (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(0))));
                if (a2 != 0) {
                    (reinterpret_cast<CPerson*>(a2)->AddExp((static_cast<unsigned int>(10)), (static_cast<unsigned int>(10)), (static_cast<int>(1))));
                }
            }
        }
        break;
    case 3:
        if (nMax * 7 / 10 < nCur) {
            (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(2))));
        } else if (bFlag) {
            if ((GetCrtRandMod((static_cast<int>(500)))) < (nCur + a3) / 3) {
                (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(2))));
                if (a2 != 0) {
                    (reinterpret_cast<CPerson*>(a2)->AddExp((static_cast<unsigned int>(100)), (static_cast<unsigned int>(50)), (static_cast<int>(1))));
                }
            }
        }
        break;
    case 4:
        if (nMax * 4 / 10 < nCur) {
            (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(3))));
        } else if (bFlag) {
            if ((GetCrtRandMod((static_cast<int>(500)))) < (nCur + a3) / 4) {
                (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(3))));
                if (a2 != 0) {
                    (reinterpret_cast<CPerson*>(a2)->AddExp((static_cast<unsigned int>(250)), (static_cast<unsigned int>(250)), (static_cast<int>(1))));
                }
            }
        }
        break;
    case 5:
        if (bFlag) {
            if ((GetCrtRandMod((static_cast<int>(500)))) < (nCur + a3) / 3) {
                (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(0))));
                if (a2 != 0) {
                    (reinterpret_cast<CPerson*>(a2)->AddExp((static_cast<unsigned int>(50)), (static_cast<unsigned int>(100)), (static_cast<int>(1))));
                }
            }
        }
        break;
    }
}

// ==========================================================================
// Part 4: 0x1400fc230..0x140101d30 (63 annotated functions)
// ==========================================================================
// FUNCTION: DK4HD 0x1400fc230
void CFleet::RemoveCargo(int a2) {
    if (IsPlayerForce()) {
        for (int eFleetShip = 0; a2 > 0 && eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pShip = m_aShip[eFleetShip].GetShip();
            if (pShip) {
                for (int eShipLoad = 0; a2 > 0 && eShipLoad < 5; fn_1400f6c40(eShipLoad)) {
                    ((CShip*)pShip)->ClearLoad(eShipLoad);
                    a2--;
                }
            }
        }
    } else if (((SShipLoad*)((uint8_t*)this + 0x74))->IsValid()) {
        if (fn_1400f2ff0((uint8_t*)this + 0x74) > 0) {
            SShipLoad asShipLoad[25];
            int nNum = (MaxInt((static_cast<int>(0)), (static_cast<int>(GetLoadList(asShipLoad) - a2))));
            if (nNum > 0) {
                fn_1400fe940((uint8_t*)this + 0x74, nNum);
            } else {
                ((SShipLoad*)((uint8_t*)this + 0x74))->Clear();
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400fc450
void fn_1400fc450(void* a1, int a2) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        void* pShip = ((void*)((reinterpret_cast<CFleet*>(a1)->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            (reinterpret_cast<CShipObject*>(pShip)->AddDurability((static_cast<int>((reinterpret_cast<const CShipBase*>(pShip)->GetMaxDurability()) * a2 / 100))));
        }
    }
}

// FUNCTION: DK4HD 0x1400fc510
int fn_1400fc510(void* a1) {
    int nCost = 0;
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShip* pShip = (CShip*)((void*)((reinterpret_cast<CFleet*>(a1)->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip) {
            if (fn_1400f1090(pShip) > 0) {
                nCost += fn_1400f1090(pShip) * 10;
                pShip->SetDurability((reinterpret_cast<const CShipBase*>(pShip)->GetMaxDurability()));
            }
            if (pShip->GetCrew() < (reinterpret_cast<const CShipBase*>(pShip)->GetMinCrew())) {
                int nCrew = ((reinterpret_cast<const CShipBase*>(pShip)->GetMinCrew()) + (reinterpret_cast<const CShipBase*>(pShip)->GetMaxCrew())) / 2;
                nCost += (nCrew - pShip->GetCrew()) * 20;
                pShip->SetCrew(nCrew);
            }
        }
    }
    return nCost;
}

// FUNCTION: DK4HD 0x1400fc6d0
void fn_1400fc6d0(void* a1) {
    void* pPlayer = ((CFleet*)a1)->GetLocalFleet();
    int eTown = ((CFleet*)a1)->GetTownID();
    void* pForce = ((CFleet*)a1)->GetForce();
    if (eTown != 0x62 && pForce != 0) {
        if ((reinterpret_cast<const CFleet*>(a1)->GetOrder()) == 6) {
            int nShipCount = ((CFleet*)a1)->CompactShips();
            if (nShipCount < 5) {
                int bBuy = 0;
                void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
                if (pPerson) {
                    bBuy = ((GetCrtRandMod((static_cast<int>(1000)))) + 250) < ((reinterpret_cast<const CPerson*>(pPerson)->GetSkill((static_cast<enum ESkill>(3)))) + (reinterpret_cast<const CPerson*>(pPerson)->GetSkill((static_cast<enum ESkill>(4)))));
                }
                if (bBuy) {
                    int eTargetShipType = 0x28;
                    if ((GetCrtRandMod((static_cast<int>(2)))) == 0) {
                        int nArea = (static_cast<int>((reinterpret_cast<const CTown*>(GetTownByID(eTown))->GetSeaArea())));
                        int nCount = 0;
                        int aeShipType[0x27];
                        for (int eShipType = 0; eShipType < 0x27; fn_1400f6ca0(eShipType)) {
                            if (fn_1400f8840(((void*)((GetShipType((static_cast<int>(eShipType)))))), nArea)) {
                                aeShipType[nCount] = eShipType;
                                nCount++;
                            }
                        }
                        if (nCount > 0) {
                            eTargetShipType = aeShipType[(GetCrtRandMod((static_cast<int>(nCount))))];
                        }
                    } else {
                        int aeShip[5];
                        int nCount = ((CFleet*)a1)->GetShipIDs(aeShip, 0, 1);
                        if (nCount > 0) {
                            eTargetShipType = ((CShip*)GetShipByID(aeShip[(GetCrtRandMod((static_cast<int>(nCount))))]))->GetShipTypeID();
                        }
                    }
                    if (eTargetShipType != 0x28) {
                        int eShip = ((CFleet*)a1)->IsPlayerForce() ? (eTargetShipType + 100) : fn_1400f40c0(eTargetShipType);
                        if (pPlayer != 0 && ((void*)((reinterpret_cast<CShipElement*>(((void*)((GetShipElement()))))->FindFreeShip()))) == 0) {
                            eShip = 0xd0;
                        }
                        if (eShip != 0xd0) {
                            int nPrice = ((CShip*)GetShipByID(eShip))->GetPrice();
                            int nMul = ((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetLeaderID()))) == (reinterpret_cast<const CFleet*>(a1)->GetLeaderPersonId())) ? 20 : 30;
                            if ((unsigned int)(nPrice * nMul) < (reinterpret_cast<const CForce*>(pForce)->GetMoney())) {
                                if (pPlayer != 0) {
                                    void* pNewShip = ((void*)((reinterpret_cast<CShipElement*>(((void*)((GetShipElement()))))->FindFreeShip())));
                                    if (pNewShip) {
                                        (reinterpret_cast<CShip*>(pNewShip)->BuildCopy((static_cast<int>(eShip)), (static_cast<int>(0x62))));
                                        eShip = (reinterpret_cast<const CShip*>(pNewShip)->GetID());
                                    }
                                    fn_1400ea830(pPlayer, nPrice);
                                } else {
                                    (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nPrice))));
                                }
                                fn_1400ef940(&((CFleet*)a1)->m_aShip[nShipCount], eShip);
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400fcc50
void fn_1400fcc50(void* a1) {
    fn_1400fccd0(&((SLocalFleet*)a1)->m_nVal00);
    fn_1400fccd0(&((SLocalFleet*)a1)->m_nVal0C);
}

// FUNCTION: DK4HD 0x1400fccb0
void CRouteNavigator::Reset() {
    m_byRoute = 0xc9;
}

// FUNCTION: DK4HD 0x1400fccd0
void fn_1400fccd0(void* a1) {
    ((SLocalHalf*)a1)->m_nExpense = 0;
    ((SLocalHalf*)a1)->m_nIncome = 0;
    ((SLocalHalf*)a1)->m_nInvest = 0;
}

// FUNCTION: DK4HD 0x1400fcd10
void fn_1400fcd10(void* a1) {
    if (((CFleet*)a1)->IsPlayerForce()) {
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
            if (pShip) {
                for (int eShipLoad = 0; eShipLoad < 5; fn_1400f6c40(eShipLoad)) {
                    ((CShip*)pShip)->ClearLoad(eShipLoad);
                }
            }
        }
    } else {
        ((SShipLoad*)((uint8_t*)a1 + 0x74))->Clear();
    }
}

// FUNCTION: DK4HD 0x1400fce10
void CShip::ClearLoad(int a2) {
    ((SShipLoad*)((uint8_t*)this + 0x58) + a2)->Clear();
}

// FUNCTION: DK4HD 0x1400fce60
void SShipLoad::Clear() {
    m_byTradingItem = 0x6a;
    m_byRank = fn_1400ff2c0(1);
    m_byTown = 0x62;
    m_nPrice = 0;
}

// FUNCTION: DK4HD 0x1400fcee0
void fn_1400fcee0(void* a1) {
    ((CRouteNavigator*)(fn_1400f4f40(a1)))->Reset();
}

// FUNCTION: DK4HD 0x1400fcf30
int fn_1400fcf30(void* a1, int a2, int a3) {
    ((CFleet*)a1)->m_byCommander = fn_1400fa890(a2);
    int eForce = ((CFleet*)a1)->GetForceID();
    if (eForce == 0x1a) {
        return 0;
    }
    void* pForce = GetForce(eForce);
    if ((static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID()))) == 0x62) {
        return 0;
    }
    int nShipCount = 0;
    int bDone = 0;
    const FixFleet* pSeed = GetFixFleet((static_cast<int>(((CFleet*)a1)->GetID())));
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        fn_1400ef9a0(&((CFleet*)a1)->m_aShip[eFleetShip]);
        int eShip = fn_1400febe0(pSeed->ships[eFleetShip]);
        if (eShip != 0xd0) {
            int nPrice = ((CShip*)GetShipByID(eShip))->GetPrice();
            if ((unsigned int)(nPrice + 1000) < (reinterpret_cast<const CForce*>(pForce)->GetMoney())) {
                fn_1400ef940(&((CFleet*)a1)->m_aShip[eFleetShip], eShip);
                (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nPrice))));
                bDone = 1;
                nShipCount++;
            }
        }
    }
    if (!bDone) {
        for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            CFleet* pOther = (CFleet*)((void*)((GetFleet((static_cast<int>(eFleet))))));
            if (pOther->GetID() != ((CFleet*)a1)->GetID() && pOther->IsValid() && pOther->GetForceID() == eForce) {
                for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                    ((CFleet*)a1)->m_aShip[eFleetShip] = pOther->m_aShip[eFleetShip];
                    fn_1400ef9a0(&pOther->m_aShip[eFleetShip]);
                }
                pOther->Dissolve(0);
                bDone = 1;
            }
        }
    }
    if (bDone) {
        if (nShipCount < 4) {
            int aeShip[207];
            int nCount = (reinterpret_cast<const CTown*>(((void*)((reinterpret_cast<const CForce*>(pForce)->GetHomeTown()))))->GetShipTypes((reinterpret_cast<enum EShipType *>(aeShip)), (static_cast<int>(4))));
            if (nCount > 0) {
                for (int eFleetShip = 0; eFleetShip < 4; fn_1400f6b50(eFleetShip)) {
                    if (!((CFleet*)a1)->m_aShip[eFleetShip].IsValid()) {
                        CShip* pShip = (CShip*)GetShipByID(aeShip[(GetCrtRandMod((static_cast<int>(nCount))))]);
                        int nPrice = pShip->GetPrice();
                        if ((unsigned int)(nPrice + 1000) < (reinterpret_cast<const CForce*>(pForce)->GetMoney())) {
                            fn_1400ef940(&((CFleet*)a1)->m_aShip[eFleetShip], (reinterpret_cast<const CShip*>(pShip)->GetID()));
                            (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nPrice))));
                        }
                    }
                }
            }
        }
        if (a3 == 0x62) {
            a3 = (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID())));
        }
        if (a3 != 0x62) {
            ((CFleet*)a1)->m_byTown = fn_1400ff240(a3);
            void* pTown = GetTownByID(a3);
            if (pTown) {
                fn_1400fe1b0(a1, ((CLocator*)((uint8_t*)pTown + 8))->GetHarbourPos());
            }
        }
        ((CFleet*)a1)->m_byFatigue = 0;
        fn_1400fea80(a1, 0);
        fn_1400edb60(a1);
        ((CFleet*)a1)->CompactShips();
        fn_1400ea7e0(a1);
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: DK4HD 0x1400fd5d0
int fn_1400fd5d0(void* a1, int a2, int a3) {
    void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
    if (pPerson) {
        SGameSeed sGameSeed((reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetScenario()));
        ((CFleet*)a1)->Init(&sGameSeed);
        (reinterpret_cast<CPerson*>(pPerson)->SetForce((static_cast<enum EForce>(a2))));
        fn_1400edb60(a1);
        (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pPerson)), (reinterpret_cast<int const *>(&g_rdata_140561130))));
        return 1;
    } else {
        fn_1400f7e40(a1);
        return 0;
    }
}

// FUNCTION: DK4HD 0x1400fd750
int fn_1400fd750(void* a1, int a2) {
    int eArea = fn_1400f2ec0(a1);
    void* pPerson = ((CFleet*)a1)->GetLeaderPerson();
    if (pPerson) {
        SGameSeed sGameSeed((reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetScenario()));
        ((CFleet*)a1)->Init(&sGameSeed);
        int bMsg = ((reinterpret_cast<const CFleet*>(a1)->GetFlag((static_cast<int>(0)))) == 0);
        (reinterpret_cast<CFleet*>(a1)->SetFlag((static_cast<int>(0)), (static_cast<int>(1))));
        (reinterpret_cast<CPerson*>(pPerson)->SetForce((static_cast<enum EForce>(0x1a))));
        int eTown = (reinterpret_cast<const CFleet*>(a1)->GetLastTown());
        if (eTown == 0x62) {
            eTown = ((CFleet*)a1)->GetTownID();
        }
        if (eTown == 0x62) {
            eTown = (static_cast<int>((GetRandomTown((static_cast<enum ESeaArea>(8))))));
        }
        if (eTown == 0x62) {
            eTown = (GetCrtRandMod((static_cast<int>(0x61))));
        }
        fn_1400ed120(a1, 9, eTown);
        int eShip = fn_1400f4220(eArea);
        for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            if (!((CFleet*)a1)->m_aShip[eFleetShip].IsValid()) {
                fn_1400ef940(&((CFleet*)a1)->m_aShip[eFleetShip], eShip);
                break;
            }
        }
        if (bMsg) {
            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pPerson)), (reinterpret_cast<int const *>(a2 ? &g_rdata_1405610e0 : &g_rdata_140561108))));
        }
        return 1;
    } else {
        fn_1400f7e40(a1);
        return 0;
    }
}

// FUNCTION: DK4HD 0x1400fdab0
void fn_1400fdab0(void* a1) {
    if (((CFleet*)a1)->GetForceID() != 0x1a) {
        fn_1400ed7a0(a1, 3);
    } else {
        fn_1400ed7a0(a1, 8);
    }
}

// FUNCTION: DK4HD 0x1400fdb20
int CFleet::Save(CSaveDataFile* pFile) const {
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byCommander)), (static_cast<unsigned long>(0))));
    for (int i = 0; i < 5; i++) {
        (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_aShip[i].m_byShip)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_aShip[i].m_byMobileShip)), (static_cast<unsigned long>(0))));
    }
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteDword((reinterpret_cast<unsigned int const *>(&m_Pos.x)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteDword((reinterpret_cast<unsigned int const *>(&m_Pos.y)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byTown)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byFatigue)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byOrder)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byDestTown)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byCargoGoods)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byUnk75)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byCargoLoads)), (static_cast<unsigned long>(0))));
    (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_byFlags)), (static_cast<unsigned long>(0))));
    m_RouteNav.Save(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1400fdd50
int CFleetElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < 0x45; i++) {
        (&m_aFleet[i])->Save(pFile);
    }
    (&m_PlayerData)->Save(pFile);
    for (int i = 0; i < 6; i++) {
        fn_1400fdf50(&m_aLocalFleet[i], pFile);
    }
    for (int i = 0; i < 4; i++) {
        (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_aMobileFleet[i].m_byFleet)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_aMobileFleet[i].m_bySide)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_aMobileFleet[i].m_byUnk02)), (static_cast<unsigned long>(0))));
        (reinterpret_cast<CSaveDataFile*>(pFile)->WriteByte((reinterpret_cast<unsigned char const *>(&m_aMobileFleet[i].m_byUnk03)), (static_cast<unsigned long>(0))));
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400fdf50
int fn_1400fdf50(const void* a1, void* a2) {
    (reinterpret_cast<CSaveDataFile*>(a2)->WriteDword((reinterpret_cast<unsigned int const *>(&((const SLocalFleet*)a1)->m_nVal00)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->WriteDword((reinterpret_cast<unsigned int const *>(&((const SLocalFleet*)a1)->m_nVal04)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->WriteDword((reinterpret_cast<unsigned int const *>(&((const SLocalFleet*)a1)->m_nVal08)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->WriteDword((reinterpret_cast<unsigned int const *>(&((const SLocalFleet*)a1)->m_nVal0C)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->WriteDword((reinterpret_cast<unsigned int const *>(&((const SLocalFleet*)a1)->m_nVal10)), (static_cast<unsigned int>(0))));
    (reinterpret_cast<CSaveDataFile*>(a2)->WriteDword((reinterpret_cast<unsigned int const *>(&((const SLocalFleet*)a1)->m_nVal14)), (static_cast<unsigned int>(0))));
    return 1;
}

// FUNCTION: DK4HD 0x1400fe040
uint8_t fn_1400fe040(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400fe060
uint8_t fn_1400fe060(int a1) {
    return (uint8_t)(1 << a1);
}

// FUNCTION: DK4HD 0x1400fe0b0
uint8_t fn_1400fe0b0(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400fe0d0
void fn_1400fe0d0(void* a1) {
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        fn_1400fea80(&((CFleetElement*)a1)->m_aFleet[eFleet], 0);
    }
}

// FUNCTION: DK4HD 0x1400fe160
void fn_1400fe160(void* a1, int a2) { // sets the ship's town
    ((CShip*)a1)->m_byTown = fn_1400ff240(a2);
}

// FUNCTION: DK4HD 0x1400fe1b0
void fn_1400fe1b0(void* a1, const SPoint& a2) {
    ((CFleet*)a1)->m_Pos = a2;
}

// FUNCTION: DK4HD 0x1400fe1e0
void fn_1400fe1e0(void* a1, void* a2) {
    *(SWorldPos*)((uint8_t*)a1 + 0x1c) = *(const CCrustPos*)a2;
}

// FUNCTION: DK4HD 0x1400fe230
void fn_1400fe230(void* a1, int a2) {
    fn_1400fe290(&((CFleet*)a1)->m_byFlags, 2, a2);
}

// FUNCTION: DK4HD 0x1400fe290
void fn_1400fe290(void* a1, int a2, int a3) {
    if (a3) {
        *(uint8_t*)a1 |= fn_1400f0440(a2);
    } else {
        *(uint8_t*)a1 &= ~fn_1400f0440(a2);
    }
}

// FUNCTION: DK4HD 0x1400fe330
void fn_1400fe330(void* a1, int a2) {
    ((SMobileFleet*)a1)->m_byFleet = fn_1400f03e0(a2);
    if (a2 == 0x46) {
        ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(6);
        ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(4);
    } else {
        switch ((static_cast<int>((reinterpret_cast<const CPerson*>(GetFleet((static_cast<int>(a2)))->GetLeaderPerson())->GetCharacterType())))) {
            case 0:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(0);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(2);
                break;
            case 1:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(0);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(1);
                break;
            case 2:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(3);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(1);
                break;
            case 3:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(3);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(2);
                break;
            case 4:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(1);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(2);
                break;
            case 5:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(3);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(0);
                break;
            case 6:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(0);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(1);
                break;
            default:
                ((SMobileFleet*)a1)->m_byUnk02 = fn_1400eaf80(3);
                ((SMobileFleet*)a1)->m_byUnk03 = fn_1400fe0b0(0);
                break;
        }
    }
}

// FUNCTION: DK4HD 0x1400fe6c0
void fn_1400fe6c0(void* a1, int a2, int a3, int a4, int a5, int a6) {
    if (((CFleet*)a1)->IsPlayerForce()) {
        for (int eFleetShip = 0; a6 > 0 && eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
            void* pShip = ((CFleet*)a1)->m_aShip[eFleetShip].GetShip();
            if (pShip) {
                int nMaxLoad = fn_1400f0e30(pShip);
                for (int eShipLoad = 0; a6 > 0 && eShipLoad < nMaxLoad; fn_1400f6c40(eShipLoad)) {
                    (reinterpret_cast<CShip*>(pShip)->SetLoadValues((static_cast<int>(eShipLoad)), (static_cast<int>(a2)), (static_cast<int>(a3)), (static_cast<int>(a4)), (static_cast<int>(a5))));
                    a6--;
                }
            }
        }
    } else {
        ((SShipLoad*)((uint8_t*)a1 + 0x74))->Set(a2, a3, a4, a5);
        fn_1400fe940((uint8_t*)a1 + 0x74, a6);
    }
}

// FUNCTION: DK4HD 0x1400fe8b0
void SShipLoad::Set(int a2, int a3, int a4, int a5) {
    m_byTradingItem = fn_1400ff280(a2);
    m_byRank = fn_1400ff2c0(a3);
    m_byTown = fn_1400ff240(a4);
    m_nPrice = a5;
}

// FUNCTION: DK4HD 0x1400fe940
void fn_1400fe940(void* a1, int a2) {
    *((uint8_t*)a1 + 8) = (uint8_t)a2; // a1 = the fleet cargo (+0x74): CFleet::m_byCargoLoads
}

// FUNCTION: DK4HD 0x1400fe960
void fn_1400fe960(void* a1, int a2) { // sets the mobile fleet's side
    ((SMobileFleet*)a1)->m_bySide = fn_1400f9d20(a2);
}

// FUNCTION: DK4HD 0x1400fe9b0
void fn_1400fe9b0(void* a1, int a2, int a3) {
    ((CFleet*)a1)->m_Pos = ((CLocator*)((uint8_t*)GetTownByID(a2) + 8))->GetHarbourPos();
    (reinterpret_cast<CTownNavigator*>(fn_1400f4f40(a1))->Search((static_cast<enum ETown>(a2)), (static_cast<enum ETown>(a3)), (static_cast<enum EForce>(((CFleet*)a1)->IsPlayerFleet() ? (GetPlayerForceIdHelper()) : 0x1a))));
}

// FUNCTION: DK4HD 0x1400fea80
void fn_1400fea80(void* a1, int a2) {
    fn_1400fe290(&((CFleet*)a1)->m_byFlags, 1, a2);
    if (a2) {
        void* pForce = ((CFleet*)a1)->GetForce();
        if (pForce) {
            void* pLeader = ((void*)((reinterpret_cast<const CForce*>(pForce)->GetLeader())));
            if (pLeader) {
                (reinterpret_cast<CPerson*>(pLeader)->SetInfoLevel((static_cast<enum EInfoLevel>(1)), (static_cast<int>(1))));
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400feb40
void fn_1400feb40(void* a1, int a2) { // sets the player's sea area
    ((CWorldData*)a1)->m_byPlayerSeaArea = fn_1400fe040(a2);
}

// FUNCTION: DK4HD 0x1400feb90
void fn_1400feb90(void* a1, int a2) { // sets the mobile ship's mode
    ((CMobileShip*)a1)->m_byMode = fn_1400f9fb0(a2);
}

// FUNCTION: DK4HD 0x1400febe0
int fn_1400febe0(const uint8_t& a1) {
    return a1;
}

// FUNCTION: DK4HD 0x1400fec00
uint8_t fn_1400fec00(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400fec20
void CShipObject::SubCrew(int a2) {
    AddCrew((static_cast<int>(-a2)));
}

// FUNCTION: DK4HD 0x1400fec70
void CShipObject::SubDurability(int a2) {
    AddDurability((static_cast<int>(-a2)));
}

// FUNCTION: DK4HD 0x1400fecc0
void fn_1400fecc0(void* a1, int a2) {
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        fn_1400ef9a0(&((CFleet*)a1)->m_aShip[eFleetShip]);
    }
    ((CFleet*)a1)->AddShip(a2 + 0xca, 0);
    if (!((CFleet*)a1)->IsValid()) {
        fn_1400ea7e0(a1);
    }
}

// FUNCTION: DK4HD 0x1400fed90
void CFleet::SetSupplies(int a2, int a3, int a4) {
    int nWaterRatio = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetWaterRate();
    for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
        CShip* pShip = (CShip*)((void*)((GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
        if (pShip && pShip->IsValid()) {
            if (a4) {
                a2 += (reinterpret_cast<const CShip*>(pShip)->GetSupply((static_cast<int>(0))));
                a3 += (reinterpret_cast<const CShip*>(pShip)->GetSupply((static_cast<int>(1))));
            }
            int nRooms = (reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount((static_cast<int>(9))));
            int nCap = nRooms * 100;
            int nWaterCap = nRooms * nWaterRatio;
            int nFoodCap = nCap - nWaterCap;
            if (a2 >= nWaterCap && a3 >= nFoodCap) {
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(0)), (static_cast<int>(nWaterCap))));
                a2 -= nWaterCap;
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(1)), (static_cast<int>(nFoodCap))));
                a3 -= nFoodCap;
            } else if (a3 >= nFoodCap) {
                int nRem = nCap - a2;
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(0)), (static_cast<int>(a2))));
                a2 = 0;
                if (a3 <= nRem) {
                    (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(1)), (static_cast<int>(a3))));
                    a3 = 0;
                    break;
                } else {
                    (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(1)), (static_cast<int>(nRem))));
                    a3 -= nRem;
                }
            } else if (a2 >= nWaterCap) {
                int nRem = nCap - a3;
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(1)), (static_cast<int>(a3))));
                a3 = 0;
                if (a2 <= nRem) {
                    (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(0)), (static_cast<int>(a2))));
                    a2 = 0;
                    break;
                } else {
                    (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(0)), (static_cast<int>(nRem))));
                    a2 -= nRem;
                }
            } else {
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(0)), (static_cast<int>(a2))));
                a2 = 0;
                (reinterpret_cast<CShip*>(pShip)->SetSupply((static_cast<int>(1)), (static_cast<int>(a3))));
                a3 = 0;
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400ff190
int fn_1400ff190(void* a1) {
    return *(uint16_t*)a1;
}

// FUNCTION: DK4HD 0x1400ff1b0
int fn_1400ff1b0(void* a1) {
    return *(uint16_t*)a1;
}

// FUNCTION: DK4HD 0x1400ff1d0
void fn_1400ff1d0(void* a1, int a2) {
    fn_1400eaa70(a1, a2);
    fn_1400eef90(a1);
}

// FUNCTION: DK4HD 0x1400ff220
int fn_1400ff220(const uint8_t& a1) {
    return a1;
}

// FUNCTION: DK4HD 0x1400ff240
uint8_t fn_1400ff240(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400ff260
int fn_1400ff260(const uint8_t& a1) {
    return a1;
}

// FUNCTION: DK4HD 0x1400ff280
uint8_t fn_1400ff280(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400ff2a0
int fn_1400ff2a0(const uint8_t& a1) {
    return a1;
}

// FUNCTION: DK4HD 0x1400ff2c0
uint8_t fn_1400ff2c0(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1400ff2e0
int fn_1400ff2e0(const uint8_t& a1) {
    return a1;
}

// FUNCTION: DK4HD 0x1400ff300
void CFleetElement::Update(const SCalendar& rCal) {
    int ePlayerFleet = GetPlayerFleetID();
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        if (eFleet != 0x3e && (&m_aFleet[eFleet])->IsValid()) {
            fn_1400eae80(&m_aFleet[eFleet]);
        }
    }
    for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
        CFleet* pFleet = &m_aFleet[eFleet];
        if (eFleet != ePlayerFleet && eFleet != 0x3e && fn_1400f9530(pFleet)) {
            for (int eTargetFleet = 0; eTargetFleet < 0x45; fn_1400f6b20(eTargetFleet)) {
                CFleet* pTargetFleet = &m_aFleet[eTargetFleet];
                if (eTargetFleet != eFleet && eTargetFleet != 0x3e && eTargetFleet != ePlayerFleet && fn_1400f96f0(pTargetFleet)) {
                    int nRelation = fn_1400ec580(pFleet, pTargetFleet);
                    if (nRelation != 3) {
                        if ((GetDistanceRank((*reinterpret_cast<struct SPoint2D const*>(&(pFleet->GetPos()))), (*reinterpret_cast<struct SPoint2D const*>(&(pTargetFleet->GetPos()))), (reinterpret_cast<int *>(0)))) <= 0) {
                            fn_1400ef610(pFleet, pTargetFleet, nRelation);
                            if (nRelation == 2) {
                                fn_1400fea80(pTargetFleet, 1);
                            } else {
                                (ExecAutoSeaBattle((reinterpret_cast<class CFleet *>(pFleet)), (reinterpret_cast<class CFleet *>(pTargetFleet))));
                                if (!fn_1400f9530(pFleet)) {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (rCal.IsDayStart()) {
        if (!(reinterpret_cast<const CDk4Game*>(((void*)((GetDk4Game()))))->GetCurSceneType()) && !(reinterpret_cast<const CDk4Game*>(((void*)((GetDk4Game()))))->GetCurSceneSubType())) {
            int nWeather = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->GetWeather())));
            if (nWeather == 2 || nWeather == 3) {
                int nRandMax = 0;
                int nDiv = 1;
                if ((reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->TestFlag((static_cast<enum EFleetFlag>(1))))) {
                    nRandMax = 5;
                    nDiv = 4;
                } else if ((reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->TestFlag((static_cast<enum EFleetFlag>(0))))) {
                    nRandMax = 2;
                } else {
                    nRandMax = 4;
                }
                for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                    void* pShip = ((void*)((reinterpret_cast<CFleet*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleetRaw()))))->GetShipObject((static_cast<enum EFleetShip>(eFleetShip))))));
                    if (pShip) {
                        ((CShipObject*)pShip)->SubDurability((GetCrtRandMod((static_cast<int>(nRandMax)))) / nDiv);
                    }
                }
            }
        }
    }
    if (rCal.IsEvery2Hours()) {
        if (!(reinterpret_cast<const CDk4Game*>(((void*)((GetDk4Game()))))->GetCurSceneType())) {
            for (int eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                CObject* pShip = (CObject*)(reinterpret_cast<CFleetElement*>(this)->GetPlayerFleetRaw())->GetMobileShip(eFleetShip);
                if (pShip && (reinterpret_cast<const CMobileShip*>(pShip)->IsActive()) && !((CMobileShip*)pShip)->GetMode()) {
                    ((CShipObject*)pShip)->SubDurability((GetCrtRandMod((static_cast<int>(3)))));
                    int bExtinguish = ((GetCrtRandMod((static_cast<int>(100)))) < 20);
                    void* pCaptain = ((void*)((reinterpret_cast<const CShip*>(((void*)((reinterpret_cast<const CShipObject*>(pShip)->GetShip()))))->GetCaptain())));
                    if (!bExtinguish) {
                        if (fn_1400f8c90(eFleetShip)) {
                            int ePerson = fn_1400f3e50(this, 0);
                            if (ePerson != 0xec) {
                                pCaptain = ((void*)((GetPerson((static_cast<int>(ePerson))))));
                            }
                        }
                        bExtinguish = ((GetCrtRandMod((static_cast<int>(500)))) < (reinterpret_cast<const CPerson*>(pCaptain)->GetSkill((static_cast<enum ESkill>(1)))));
                    }
                    if (bExtinguish) {
                        if (fn_1400f8c90(eFleetShip)) {
                            (ShowPostMessageTable((static_cast<int>(15)), (reinterpret_cast<int const *>(g_rdata_14055eeb0))));
                            (reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->AddExpToLookouts((static_cast<unsigned int>(20)), (static_cast<unsigned int>(0))));
                            (reinterpret_cast<CPerson*>(GetPlayerPersonLocal())->AddPhysicalExp((static_cast<unsigned int>(20)), (static_cast<int>(1))));
                        } else {
                            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pCaptain)), (reinterpret_cast<int const *>(g_rdata_14055eed8)), pShip->GetName()));
                            if ((reinterpret_cast<const CPerson*>(pCaptain)->IsPlayerForce())) {
                                (reinterpret_cast<CPerson*>(pCaptain)->AddPhysicalExp((static_cast<unsigned int>(20)), (static_cast<int>(1))));
                            }
                        }
                        fn_1400feb90(pShip, 8);
                    }
                }
            }
        }
    }
    if (rCal.IsDayStart()) {
        for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            if (eFleet != 0x3e && (&m_aFleet[eFleet])->IsValid()) {
                fn_1400eef30(&m_aFleet[eFleet]);
            }
        }
    }
    if (rCal.IsEvery3Days()) {
        if ((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleetRaw())->GetTownID() == 0x62 && !(reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->TestFlag((static_cast<enum EFleetFlag>(1))))) {
            int nDays = (static_cast<int>((reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->GetSeaAreaElapsedPeriods())));
            if (nDays > 0) {
                SCompanion asCompanion[235];
                int nCount = (reinterpret_cast<CPlayerFleetData*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleet()))))->CollectMemberPairs((static_cast<unsigned char>(15)), asCompanion));
                for (int i = 0; i < nCount; i++) {
                    SCompanion* pComp = &asCompanion[i];
                    int nCabin = (GetCabinPost((static_cast<int>(pComp->m_nCabin))));
                    if (nCabin != 0x11) {
                        SExpParam* pParam = &g_aExpTable_140684ed0[nCabin];
                        int nExp0 = 0;
                        int nExp1 = 0;
                        if (pParam->m_nNum0 > 0) {
                            nExp0 = nDays * pParam->m_nNum0 / pParam->m_nDen0 - pParam->m_nSub0;
                        }
                        if (pParam->m_nNum1 > 0) {
                            nExp1 = nDays * pParam->m_nNum1 / pParam->m_nDen1 - pParam->m_nSub1;
                        }
                        if (nExp0 > 0 || nExp1 > 0) {
                            (reinterpret_cast<CPerson*>(((void*)((GetPerson((static_cast<int>(pComp->m_nPerson)))))))->AddExp((static_cast<unsigned int>(nExp0)), (static_cast<unsigned int>(nExp1)), (static_cast<int>(1))));
                        }
                    } else {
                        int nExp0 = (GetCrtRandMod((static_cast<int>(nDays)))) / 2;
                        int nExp1 = (GetCrtRandMod((static_cast<int>(nDays)))) / 2;
                        if (nExp0 > 0 || nExp1 > 0) {
                            (reinterpret_cast<CPerson*>(((void*)((GetPerson((static_cast<int>(pComp->m_nPerson)))))))->AddExp((static_cast<unsigned int>(nExp0)), (static_cast<unsigned int>(nExp1)), (static_cast<int>(1))));
                        }
                    }
                }
                for (int eFleetShip = 1; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                    void* pShip = ((void*)((reinterpret_cast<CFleet*>(((void*)((reinterpret_cast<CFleetElement*>(this)->GetPlayerFleetRaw()))))->GetShip((static_cast<enum EFleetShip>(eFleetShip))))));
                    if (pShip) {
                        void* pCaptain = ((void*)((reinterpret_cast<const CShip*>(pShip)->GetCaptain())));
                        if ((reinterpret_cast<const CPerson*>(pCaptain)->IsPlayerForce())) {
                            (reinterpret_cast<CPerson*>(pCaptain)->AddExp((static_cast<unsigned int>(nDays * 2 - 1)), (static_cast<unsigned int>(nDays * 4 - 2)), (static_cast<int>(1))));
                        }
                    }
                }
            }
        }
    }
    if (rCal.IsHalfYearStart()) {
        for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            if (eFleet != 0x3e && (reinterpret_cast<const CFleet*>(&m_aFleet[eFleet])->GetFlag((static_cast<int>(0)))) && !(reinterpret_cast<const CFleet*>(&m_aFleet[eFleet])->GetFlag((static_cast<int>(4))))) {
                void* pPerson = m_aFleet[eFleet].GetLeaderPerson();
                if (pPerson && fn_1400f8780(pPerson) && (static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetID()))) < 0x4a && (static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetForce()))) == 0x1a && (GetCrtRandMod((static_cast<int>(3)))) == 0) {
                    (reinterpret_cast<CFleet*>(&m_aFleet[eFleet])->SetFlag((static_cast<int>(0)), (static_cast<int>(0))));
                }
            }
        }
    }
    if (rCal.IsMonthEnd()) {
        int bAsked = 0;
        int bShowReport = 0;
        for (int eFleet = 0x3f; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            CFleet* pFleet = (CFleet*)((void*)((reinterpret_cast<CFleetElement*>(this)->Get((static_cast<int>(eFleet))))));
            if (pFleet->IsValid()) {
                bShowReport = (ShowYesNoNarrationId((static_cast<int>(99))));
                bAsked = 1;
                break;
            }
        }
        if (!bAsked) {
            for (int eForce = 0; eForce < 0x19; fn_1400f6b80(eForce)) {
                void* pForce = GetForce(eForce);
                if (fn_140101ca0(pForce)) {
                    bShowReport = (ShowYesNoNarrationId((static_cast<int>(99))));
                    bAsked = 1;
                    break;
                }
            }
        }
        void* pPlayerForce = GetPlayerForce();
        int bBankrupt = 0;
        for (int eFleet = 0x3f; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            CFleet* pFleet = (CFleet*)((void*)((reinterpret_cast<CFleetElement*>(this)->Get((static_cast<int>(eFleet))))));
            if (pFleet->IsValid()) {
                void* pLocalFleet = GetLocalFleet(fn_1400f3f50(eFleet));
                if (pFleet->IsSpecialFleet()) {
                    SCalendar sCalendar(rCal.m_dwTotalTicks + 1);
                    if (sCalendar.IsHalfYearStart()) {
                        fn_1400eafa0(pFleet, pLocalFleet);
                    }
                }
                int nProfit = fn_1400f4ec0(pLocalFleet);
                if (bShowReport) {
                    void* pPerson = pFleet->GetLeaderPerson();
                    if (pPerson) {
                        if (nProfit >= 0) {
                            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pPerson)), (reinterpret_cast<int const *>(&g_rdata_140560d70)), ((void*)((LongToString((static_cast<int>(nProfit))))))));
                        } else if (nProfit < 0) {
                            (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(pPerson)), (reinterpret_cast<int const *>(&g_rdata_140560d48)), ((void*)((LongToString((static_cast<int>(-nProfit))))))));
                        }
                    }
                }
                fn_1400ebe20(pLocalFleet);
                if (nProfit >= 0 || (unsigned int)(-nProfit) <= (reinterpret_cast<const CForce*>(pPlayerForce)->GetMoney())) {
                    (reinterpret_cast<CForce*>(pPlayerForce)->AddMoney((static_cast<int>(nProfit))));
                } else {
                    nProfit += (reinterpret_cast<const CForce*>(pPlayerForce)->GetMoney());
                    (reinterpret_cast<CForce*>(pPlayerForce)->AddMoney((static_cast<int>(-(int)(reinterpret_cast<const CForce*>(pPlayerForce)->GetMoney())))));
                    fn_1400ea830(pLocalFleet, -nProfit);
                    bBankrupt = 1;
                }
            }
        }
        if (bShowReport && bBankrupt) {
            (ShowPostMessageTable((static_cast<int>(3)), (reinterpret_cast<int const *>(&g_rdata_140560d98))));
        }
        for (int eForce = 0; eForce < 0x19; fn_1400f6b80(eForce)) {
            void* pForce = GetForce(eForce);
            if (fn_140101ca0(pForce)) {
                int nTribute = (reinterpret_cast<const CForce*>(pForce)->GetMoney()) / 100;
                if (nTribute > 0) {
                    (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nTribute))));
                    (reinterpret_cast<CForce*>(pPlayerForce)->AddMoney((static_cast<int>(nTribute))));
                    if (bShowReport) {
                        (ShowPersonMessageTable((reinterpret_cast<class CPerson *>(((void*)((reinterpret_cast<const CForce*>(pForce)->GetLeader()))))), (reinterpret_cast<int const *>(&g_rdata_14055e9f0)), ((void*)((LongToString((static_cast<int>(nTribute))))))));
                    }
                }
            }
        }
    }
    if (rCal.IsHalfYearStart()) {
        for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            if (eFleet != 0x3e && (&m_aFleet[eFleet])->IsValid() && !fn_1400f8ef0(&m_aFleet[eFleet])) {
                if (!m_aFleet[eFleet].IsPlayerForce() || (eFleet == 0x44 && m_aFleet[eFleet].IsSpecialFleet())) {
                    m_aFleet[eFleet].CompactShips();
                    int aeFleetShip[5];
                    int nCount = m_aFleet[eFleet].GetShipIDs(aeFleetShip, 0, 0);
                    if (nCount > 1) {
                        int nBest = 0;
                        int nMaxDur = (reinterpret_cast<const CShipBase*>(((void*)((reinterpret_cast<CFleet*>(&m_aFleet[eFleet])->GetFlagShip()))))->GetMaxDurability());
                        for (int eFleetShip = 1; eFleetShip < nCount; fn_1400f6b50(eFleetShip)) {
                            if ((reinterpret_cast<const CShipBase*>(GetShipByID(aeFleetShip[eFleetShip]))->GetMaxDurability()) > nMaxDur) {
                                nBest = eFleetShip;
                                nMaxDur = (reinterpret_cast<const CShipBase*>(GetShipByID(aeFleetShip[eFleetShip]))->GetMaxDurability());
                            }
                        }
                        if (nBest != 0) {
                            int nTmp = aeFleetShip[0];
                            aeFleetShip[0] = aeFleetShip[nBest];
                            aeFleetShip[nBest] = nTmp;
                            if (m_aFleet[eFleet].IsPlayerForce()) {
                                m_aFleet[eFleet].DetachShip(0, 0x62);
                                m_aFleet[eFleet].DetachShip(nBest, 0x62);
                            } else {
                                m_aFleet[eFleet].RemoveShip(0);
                                m_aFleet[eFleet].RemoveShip(nBest);
                            }
                            m_aFleet[eFleet].AddShip(aeFleetShip[0], 0);
                            m_aFleet[eFleet].AddShip(aeFleetShip[nBest], nBest);
                        }
                    }
                }
            }
        }
    }
    if (rCal.IsHalfYearStart()) {
        for (int eFleet = 0; eFleet < 0x45; fn_1400f6b20(eFleet)) {
            if (eFleet != 0x3e && (reinterpret_cast<const CFleet*>(&m_aFleet[eFleet])->GetFlag((static_cast<int>(4))))) {
                CObject* pPerson = (CObject*)m_aFleet[eFleet].GetLeaderPerson();
                if (pPerson && (static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetID()))) >= 0x27 && (static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetForce()))) != 0x1a) {
                    int nSeedIdx = eFleet;
                    if ((reinterpret_cast<const CPerson*>(pPerson)->IsPlayerForce())) {
                        if (eFleet != 0x44) {
                            continue;
                        }
                        nSeedIdx = 0x22;
                    }
                    const FixFleet* pSeed = GetFixFleet((static_cast<int>(nSeedIdx)));
                    int eFleetShip;
                    int nTotalPrice = 0;
                    for (eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                        int eShip = fn_1400febe0(pSeed->ships[eFleetShip]);
                        if (eShip != 0xd0) {
                            nTotalPrice += ((CShip*)GetShipByID(eShip))->GetPrice();
                        }
                    }
                    void* pForce = 0;
                    if (!m_aFleet[eFleet].IsPlayerForce()) {
                        pForce = GetForce((static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetForce()))));
                        if ((reinterpret_cast<const CForce*>(pForce)->GetMoney()) > (unsigned int)(nTotalPrice * 5)) {
                            (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nTotalPrice))));
                            for (eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                                int eShip = fn_1400febe0(pSeed->ships[eFleetShip]);
                                if (eShip != 0xd0) {
                                    m_aFleet[eFleet].AddShip(eShip, 6);
                                }
                            }
                            (reinterpret_cast<CFleet*>(&m_aFleet[eFleet])->SetFlag((static_cast<int>(0)), (static_cast<int>(0))));
                            (reinterpret_cast<CFleet*>(&m_aFleet[eFleet])->SetFlag((static_cast<int>(4)), (static_cast<int>(0))));
                            fn_1400ed120(&m_aFleet[eFleet], 3, (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID()))));
                        }
                    } else {
                        nTotalPrice += 100000;
                        pForce = GetPlayerForce();
                        if ((reinterpret_cast<const CForce*>(pForce)->GetMoney()) > (unsigned int)(nTotalPrice * 2)) {
                            if ((ShowYesNoNarrationId((static_cast<int>(0x168)), ((void*)((LongToString((static_cast<int>(nTotalPrice)))))), pPerson->GetName()))) {
                                (reinterpret_cast<CForce*>(pForce)->SubMoney((static_cast<unsigned int>(nTotalPrice))));
                                int eHomeTown = (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID())));
                                fn_1400ee5a0(&m_aFleet[eFleet], (static_cast<int>((reinterpret_cast<const CPerson*>(pPerson)->GetID()))), eHomeTown);
                                for (eFleetShip = 0; eFleetShip < 5; fn_1400f6b50(eFleetShip)) {
                                    void* pNewShip = ((void*)((reinterpret_cast<CShipElement*>(((void*)((GetShipElement()))))->FindFreeShip())));
                                    if (pNewShip) {
                                        int eShip = fn_1400febe0(pSeed->ships[eFleetShip]);
                                        if (eShip != 0xd0) {
                                            (reinterpret_cast<CShip*>(pNewShip)->BuildCopy((static_cast<int>(eShip)), (static_cast<int>(0x62))));
                                            m_aFleet[eFleet].AddShip((reinterpret_cast<const CShip*>(pNewShip)->GetID()), 6);
                                        }
                                    }
                                }
                                fn_1400ed120(&m_aFleet[eFleet], 3, (static_cast<int>((reinterpret_cast<const CForce*>(pForce)->GetHomeTownID()))));
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140101370
int fn_140101370(const uint8_t& a1) {
    return a1;
}

// FUNCTION: DK4HD 0x140101390
void fn_140101390(void* a1, int a2) {
    SPoint posCrust = ((CLocator*)((uint8_t*)GetTownByID(a2) + 8))->GetHarbourPos();
    if (fn_1400f8ef0(a1)) {
        void* pShip = ((CFleet*)a1)->GetMobileShip(0);
        if (pShip) {
            fn_1400fe1e0(pShip, &posCrust);
        }
    }
    fn_1400fe1b0(a1, posCrust);
    if (((CFleet*)a1)->GetTownID() != 0x62) {
        fn_1400eef90(a1);
    }
    fn_1400eaa70(a1, a2);
}

// FUNCTION: DK4HD 0x140101490
void fn_140101490(void* a1) {
    int eTown = ((CFleet*)fn_1400f3d30())->GetTownID();
    if (eTown != 0x62) {
        fn_140101390(a1, eTown);
    } else if (GetLocatorDistanceRank(static_cast<CLocator*>((CFleet*)fn_1400f3d30()), static_cast<CLocator*>((CFleet*)a1), reinterpret_cast<int*>(0)) > 0) {
        CScene* pScene = (CScene*)((void*)((reinterpret_cast<const CDk4Game*>(((void*)((GetDk4Game()))))->GetCurScene())));
        COceanScene* pOceanScene = dynamic_cast<COceanScene*>(pScene);
        if (pOceanScene) {
            tagPOINT posPlayerFleet = reinterpret_cast<const CCrustPos*>(&(((CLocator*)((uint8_t*)fn_1400f3d30() + 8))->GetLocatePos()))->operator tagPOINT();
            const int nSide = 6;
            const int nMax = nSide * nSide;
            int nIdx = (GetCrtRandMod((static_cast<int>(nMax))));
            int bWrap = (nIdx != 0);
            SPoint2D posChipBase = fn_1400ea690((const SPoint2D*)&operator/(*reinterpret_cast<const tagSIZE*>(&posPlayerFleet), 16), 3);
            SPoint2D pos = WrapCrustPos(*reinterpret_cast<const SPoint2D*>(&posPlayerFleet));
            for (;;) {
                SPoint2D posChipAdd;
                posChipAdd.x = nIdx / nSide;
                posChipAdd.y = nIdx % nSide;
                tagPOINT posChip = operator+(*reinterpret_cast<const tagPOINT*>(&posChipBase), *reinterpret_cast<const tagPOINT*>(&posChipAdd));
                SPoint2D posCrust = WrapCrustPos(*reinterpret_cast<const SPoint2D*>(&operator*(*reinterpret_cast<const tagPOINT*>(&posChip), 16)));
                if ((reinterpret_cast<COceanMapData*>(pOceanScene->m_MapData)->IsLandPos((*reinterpret_cast<struct tagPOINT const*>(&posCrust)))) == 0) {
                    pos = posCrust;
                    break;
                }
                nIdx++;
                if (nIdx >= nMax) {
                    if (bWrap) {
                        nIdx = 0;
                        bWrap = 0;
                    } else {
                        break;
                    }
                }
            }
            fn_1400fe1b0(a1, *(SPoint*)&pos);
        }
    }
}

// FUNCTION: DK4HD 0x140101890
int fn_140101890(void* a1, int a2) {
    int nIdx = fn_1400f3390(a1, a2);
    if (nIdx != 5) {
        fn_140101900(a1, nIdx);
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140101900
void fn_140101900(void* a1, int a2) {
    CFleet* pFleet = (CFleet*)((void*)((reinterpret_cast<CFleetElement*>(a1)->Get((static_cast<int>(((CFleetElement*)a1)->m_aMobileFleet[a2].GetFleetID()))))));
    if (pFleet && pFleet->IsValid()) {
        fn_1400f9e80(pFleet);
    }
    fn_1400fe330(&((CFleetElement*)a1)->m_aMobileFleet[a2], 0x46);
    fn_1400fe960(&((CFleetElement*)a1)->m_aMobileFleet[a2], 5);
}

// FUNCTION: DK4HD 0x1401019f0
void fn_1401019f0(void* a1, int a2, int a3) {
    int bFlag = (a2 == 0x18 || a2 == 0x0c);
    switch ((static_cast<int>((reinterpret_cast<const CPerson*>(a1)->GetCondition())))) {
        case 0: {
            int nMax = reinterpret_cast<const CPerson*>(a1)->GetMaxHP();
            if ((reinterpret_cast<const CPerson*>(a1)->GetHP()) < (GetCrtRandMod((static_cast<int>(nMax)))) - nMax / 10) {
                if (a3 == 0 || a3 == 0x17) {
                    (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(5))));
                } else {
                    (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(1))));
                }
            }
            break;
        }
        case 3: {
            int nMax = reinterpret_cast<const CPerson*>(a1)->GetMaxHP();
            if (!bFlag && (reinterpret_cast<const CPerson*>(a1)->GetHP()) < (GetCrtRandMod((static_cast<int>(nMax)))) - nMax / 2) {
                (reinterpret_cast<CPerson*>(a1)->SetCondition((static_cast<enum ECondition>(4))));
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140101b90
int fn_140101b90(void* a1) {
    if (g_abForceFlag_14054e770[((CFleet*)a1)->GetForceID()]) {
        switch ((reinterpret_cast<const CFleet*>(a1)->GetOrder())) {
            case 0:
            case 4:
            case 5:
                return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140101c20
int fn_140101c20(void* a1) {
    void* pShip = fn_1400f3490(a1);
    if (pShip) {
        int nType = ((CMobileShip*)pShip)->GetMode();
        if (nType == 4 || nType == 5) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140101ca0
int fn_140101ca0(void* a1) {
    return (((CObject*)a1)->IsValid() && (reinterpret_cast<const CForce*>(a1)->IsPlayerVassal()) && (reinterpret_cast<const CForce*>(a1)->GetMoney()) >= 100000);
}

// FUNCTION: DK4HD 0x140101d30
int fn_140101d30() {
    COceanScene* pOceanScene = dynamic_cast<COceanScene*>((CScene*)((void*)((reinterpret_cast<const CDk4Game*>(((void*)((GetDk4Game()))))->GetCurScene()))));
    if (pOceanScene) {
        return (fn_1401aeb90((reinterpret_cast<class COceanScene *>(pOceanScene))));
    }
    return 0;
}
