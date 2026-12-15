#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x14429cfe0
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "OceanScene.h"
#include "Base/InputManager.h"
int AbsCrt(int nVal);  // 0x14005cf10 (Base/MainWindow.cpp)

// === CANONICAL_FREE_FUNCS_BEGIN ===
class CDk4Game;
class CBalloon;
class CFleetElement;
class CForceElement;
class CItem;
class CItemElement;
class CRenderQueue;
class CRequest;
class CShipElement;
class CShipType;
class CTownElement;
struct SElementalMenuItem;
struct SFixGun;
struct SMenuOption;
struct SPoint;
struct SSeaAreaData;
struct SCombatCrewResult { int m_nWinCount; int m_nLoseCount; int m_nCapturePersonId; };
struct SKtglMatrix44 { float m[4][4]; };
struct SKtglVector4 { float x, y, z, w; };
struct SPoint2D { int32_t x; int32_t y; };

POINT ScalePoint(POINT, int); // 0x14002efa0 [AcrossGame.cpp]
RECT ScaleRect(RECT, int); // 0x14002f050 [AcrossGame.cpp]
CBalloon* GetBalloon(); // 0x14002f9a0 [AcrossGame.cpp]
CPerson* GetPerson(int); // 0x14002fdc0 [AcrossGame.cpp]
RECT MakeRectLTRB(int, int, int, int); // 0x1400307c0 [AcrossGame.cpp]
int ScaleInt(int, int); // 0x140035190 [Balloon.cpp]
int GetRectHeight(const RECT&); // 0x1400353a0 [Balloon.cpp]
int GetRectWidth(const RECT&); // 0x140035c00 [Balloon.cpp]
SIZE GetRectSize(const RECT&); // 0x140035c20 [Balloon.cpp]
SIZE MakeSize(int, int); // 0x1400360c0 [Balloon.cpp]
RECT MakeRectWH(int, int, int, int); // 0x140036210 [Balloon.cpp]
void* GetKtglContext(int); // 0x14003caf0 [D3DManager.cpp]
CRenderQueue* GetRenderQueue(); // 0x14003e890 [DDrawManager.cpp]
unsigned long MakeColor(unsigned char, unsigned char, unsigned char, unsigned char); // 0x14004be10 [Font.cpp]
SKtglMatrix44 KtglMakePerspective(float, float, float); // 0x140053980 [KtglWrapper.cpp]
SKtglMatrix44 KtglMakeLookAt(const SKtglVector4*, const SKtglVector4*, const SKtglVector4*); // 0x1400543c0 [KtglWrapper.cpp]
long BltSurfaceEx(void*, const RECT*, void*, const RECT*, unsigned long, unsigned const long*, int, int, int); // 0x140060280 [Surface.cpp]
int GetPostCabin(int); // 0x140069180 [Cabin.cpp]
void SetRectSize(RECT&, const SIZE&); // 0x14006ef80 [CatchGame.cpp]
CItem* GetItem(int); // 0x14006fe40 [Character.cpp]
SCombatCrewResult RunCombatCrewBox(int); // 0x1400819a0 [CombatCrew.cpp]
SCombatCrewResult RunCombatCrewDeck(int); // 0x140081ac0 [CombatCrew.cpp]
int RunCombatSingle(int, int); // 0x14008ee50 [CombatSingle.cpp]
void PlayDeckCharaAnime(); // 0x140092460 [DeckCharaAnime.cpp]
int DeckMinInt(int, int); // 0x140094060 [DeckCharaAnime.cpp]
void ExecDeckPersonnel(); // 0x140096640 [DeckPersonnel.cpp]
void ShowDiscoverTitle(int); // 0x1400b4260 [DiscoverTitle.cpp]
int DivideCrew(int, int); // 0x1400b9470 [DivideCrew.cpp]
CFleet* GetFleet(int); // 0x1400bbb60 [DivideCrew.cpp]
CMobileShip* GetMobileShip(int); // 0x1400bbc40 [DivideCrew.cpp]
CRequest* GetRequest(int); // 0x1400bc3c0 [DivideCrew.cpp]
CShipType* GetShipType(int); // 0x1400bc4a0 [DivideCrew.cpp]
int GetPlayerForceIdHelper(); // 0x1400c6090 [EventScript.cpp]
void fn_1400ea860(void*, int); // 0x1400ea860 [Fleet.cpp]
unsigned __int64 fn_1400eb8e0(void*, int, int, int); // 0x1400eb8e0 [Fleet.cpp]
unsigned __int64 fn_1400ebbb0(void*, int, int); // 0x1400ebbb0 [Fleet.cpp]
int fn_1400ece90(void*); // 0x1400ece90 [Fleet.cpp]
void fn_1400edb60(void*); // 0x1400edb60 [Fleet.cpp]
void fn_1400eef90(void*); // 0x1400eef90 [Fleet.cpp]
int fn_1400f0ca0(void*, int); // 0x1400f0ca0 [Fleet.cpp]
void* fn_1400f1c20(void*, int); // 0x1400f1c20 [Fleet.cpp]
int fn_1400f28f0(void*); // 0x1400f28f0 [Fleet.cpp]
void fn_1400f3010(void*, void*, void*); // 0x1400f3010 [Fleet.cpp]
int fn_1400f3110(void*); // 0x1400f3110 [Fleet.cpp]
int fn_1400f4de0(void*); // 0x1400f4de0 [Fleet.cpp]
void* fn_1400f4f40(void*); // 0x1400f4f40 [Fleet.cpp]
void* fn_1400f4f60(void*); // 0x1400f4f60 [Fleet.cpp]
int fn_1400f53a0(void*); // 0x1400f53a0 [Fleet.cpp]
int fn_1400f8a70(void*, int, int); // 0x1400f8a70 [Fleet.cpp]
int fn_1400f8b60(void*); // 0x1400f8b60 [Fleet.cpp]
int fn_1400f8ef0(void*); // 0x1400f8ef0 [Fleet.cpp]
int fn_1400f8fc0(void*); // 0x1400f8fc0 [Fleet.cpp]
int fn_1400f9140(void*); // 0x1400f9140 [Fleet.cpp]
void fn_1400fcd10(void*); // 0x1400fcd10 [Fleet.cpp]
void fn_1400fcee0(void*); // 0x1400fcee0 [Fleet.cpp]
void fn_1400fe1b0(void*, const SPoint&); // 0x1400fe1b0 [Fleet.cpp]
void fn_1400fe230(void*, int); // 0x1400fe230 [Fleet.cpp]
void fn_1400fe960(void*, int); // 0x1400fe960 [Fleet.cpp]
void fn_1400feb90(void*, int); // 0x1400feb90 [Fleet.cpp]
void fn_1400fecc0(void*, int); // 0x1400fecc0 [Fleet.cpp]
void fn_140101490(void*); // 0x140101490 [Fleet.cpp]
int fn_140101890(void*, int); // 0x140101890 [Fleet.cpp]
void fn_140101900(void*, int); // 0x140101900 [Fleet.cpp]
void ShowFleetInformationView(int, int, const POINT*, int); // 0x140104970 [FleetInformationView.cpp]
CDk4Game* GetDk4Game(); // 0x140112350 [Dk4Game.cpp]
void ShowSystemMenu(int); // 0x14011a7a0 [GameMenu.cpp]
void ShowInfoMenu(); // 0x14011aaa0 [GameMenu.cpp]
int GetGunRange(int); // 0x1401232d0 [Gun.cpp]
const SFixGun* GetFixGun(int); // 0x140123340 [Gun.cpp]
void AddWorldPos(SPoint2D*, const SPoint2D&); // 0x14013f740 [ListView.cpp]
int GetDistanceRank(const SPoint2D&, const SPoint2D&, int*); // 0x14013f9b0 [ListView.cpp]
void CrustPosToLatLon(const SPoint2D&, int*, int*); // 0x14013feb0 [ListView.cpp]
SPoint2D GetWorldDelta(const SPoint2D&, const SPoint2D&); // 0x140140140 [ListView.cpp]
SPoint2D AngleToVectorWorld(const CAngle&, int); // 0x140140210 [ListView.cpp]
int VecWorldLengthSq(const SPoint2D&); // 0x140140300 [ListView.cpp]
int VecLengthSq(const SPoint2D&); // 0x140140390 [ListView.cpp]
SPoint2D GetCrustDelta(const SPoint2D&, const SPoint2D&); // 0x1401403d0 [ListView.cpp]
SPoint2D AngleToVectorCrust(const CAngle&, int); // 0x1401404a0 [ListView.cpp]
CAngle VectorToAngle(const SPoint2D&); // 0x140140550 [ListView.cpp]
CAngle VectorToAngleExact(const SPoint2D&); // 0x140140630 [ListView.cpp]
int GetCrtRandMod(int); // 0x140140ab0 [ListView.cpp]
SPoint2D RotatePoint(const SPoint2D&, const SPoint2D&, const CAngle&); // 0x140140b20 [ListView.cpp]
unsigned int IntSqrtScaled(unsigned int, unsigned int); // 0x140140e10 [ListView.cpp]
int ShowStringMenu(const char**, int, const SMenuOption*); // 0x140144340 [MenuBase.cpp]
int ShowElementalMenu(const SElementalMenuItem*, int, const SMenuOption*); // 0x1401443f0 [MenuBase.cpp]
void ShowNarrationMessageId(int, ...); // 0x1401472a0 [Message.cpp]
void ShowPersonMessageTable(CPerson*, const int*, ...); // 0x1401476c0 [Message.cpp]
void ShowPersonMessageId(CPerson*, int, ...); // 0x140147810 [Message.cpp]
void ShowPostMessageTable(int, const int*, ...); // 0x140147a10 [Message.cpp]
void ShowHeroMessageTable(const int*, ...); // 0x140147f80 [Message.cpp]
int ShowYesNoPostTable(int, const int*, ...); // 0x1401489b0 [Message.cpp]
void CaptureFleetLoad(CFleet*); // 0x1401e2ee0 [OrganizeLoad.cpp]
void ShowRouteMap(); // 0x1401fb660 [RouteMap.cpp]
const SSeaAreaData* GetSeaAreaData(int); // 0x14020c3f0 [ScrollBar.cpp]
int GetSeaAreaFromPos(const POINT&); // 0x14020c470 [ScrollBar.cpp]
const char* GetSupplyName(int); // 0x140230530 [Ship.cpp]
int GetGunUnitPower(int); // 0x14023ebd0 [ShipType.cpp]
char* LongToString(int); // 0x140246370 [RingStringBuffer.cpp]
void WaitInputRelease(); // 0x14029ff20 [ViewManager.cpp]
int AdvanceWorld(); // 0x1402a77b0 [World.cpp]
CFleetElement* GetFleetElement(); // 0x1402a7c30 [World.cpp]
CForceElement* GetForceElement(); // 0x1402a7c90 [World.cpp]
extern CForce* GetForce(int eForce);  // 0x14008c7a0
extern CForce* GetPlayerForce();      // 0x14008c850
CItemElement* GetItemElement(); // 0x1402a7e30 [World.cpp]
CMobileShipElement* GetMobileShipElement(); // 0x1402a8050 [World.cpp]
CShipElement* GetShipElement(); // 0x1402a8a80 [World.cpp]
CTownElement* GetTownElement(); // 0x1402a8c30 [World.cpp]
CWorldData* GetWorldData(); // 0x1402a8d50 [World.cpp]
// === CANONICAL_FREE_FUNCS_END ===

// === CANONICAL_MEMBER_FUNCS_BEGIN ===
class CKtglTexture;
enum EAbility : int;
enum ECabinKind : int;
enum ECondition : int;
enum EFleet : int;
enum EFleetFlag : int;
enum EFleetShip : int;
enum EForce : int;
enum EForcePolicy : int;
enum EForceRelation : int;
enum EInfoLevel : int;
enum EItem : int;
enum EMobileFleet : int;
enum EMobileShip : int;
enum EMood : int;
enum ECharacterType : int;
enum EPerson : int;
enum EPost : int;
enum ERequestKind : int;
enum ESeaArea : int;
enum EShipCabin : int;
enum ESkill : int;
enum ETown : int;
enum ETownDevelop : int;
enum EVillage : int;
enum EWeather : int;
class KtDx11IndexBuffer;
class KtDx11VertexBuffer;
class KtDx11VertexDecl;
struct KtDx11VertexElem;
enum EItemOwnerType : int;
struct SItemOwner {
    SItemOwner(EItemOwnerType eType);
    virtual ~SItemOwner();
    int m_eType;
    int m_nID;
};
struct SLocus;
struct SMobileFleet;
struct SPoint { int x; int y; };
struct SWorldPos {
    int x; int y;
    SPoint ToCrustPos() const; // 0x140149a00 [MobileShip.cpp]
};
class CBattleGun;
class CDk4Mouse;
class CKtglRefObject;
class CPlayerFleetData;
class CPlayerPerson;
class CShip;
class CShipBase;
class CShipObject;
class CTextArea;
class CTownNavigator;
class CUpdateRectList;
struct KtDx11Device;

class CBattleGun {
public:
    int CanFire() const; // 0x140149420 [MobileShip.cpp]
    void Clear(); // 0x140149480 [MobileShip.cpp]
    EMobileShip GetMobileShipID() const; // 0x14014a090 [MobileShip.cpp]
    int IsActive() const; // 0x14014ade0 [MobileShip.cpp]
    void ResetReload(); // 0x14014b8b0 [MobileShip.cpp]
    void Update(); // 0x14014cb60 [MobileShip.cpp]
};

class CDk4Game {
public:
    int GetScenario() const; // 0x14002ff40 [AcrossGame.cpp]
    int IsPkScenario() const; // 0x140112440 [Dk4Game.cpp]
    int IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};

class CDk4Mouse {
public:
    void* GetMouseTexture(); // 0x14003e810 [DDrawManager.cpp]
};

class CLocator {
public:
    virtual SPoint GetPos() const; // slot 0
};

class CObject {
public:
    virtual int GetObjectType() const;   // slot 0
    virtual int GetObjectID() const;     // slot 1 (+0x08)
    virtual const char* GetName() const; // slot 2 (+0x10)
    virtual int GetNameLength() const;   // slot 3 (+0x18)
    virtual int IsValid() const;         // slot 4 (+0x20)
};

struct SGameSeed;
class CSaveDataFile;

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pInfo);          // slot 5 (+0x28)
    virtual int Save(CSaveDataFile* pFile) const; // slot 6 (+0x30)
    virtual int Load(CSaveDataFile* pFile);       // slot 7 (+0x38)
};

class CFleet : public CSaveObject, public CLocator {
public:
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int Dissolve(int bFlag);                            // 0x1400ef0d0 (Fleet.cpp)
    void RemoveShip(int eFleetShip);                    // 0x1400ef370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    class CForce* GetForce() const;                     // 0x1400f2770 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetID();                                        // 0x1400f2f20 (Fleet.cpp)
    class CMobileShip* GetMobileShip(int eFleetShip);   // 0x1400f32a0 (Fleet.cpp)
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    void SetSupplies(int nFood, int nWater, int bAddCurrent); // 0x1400fed90 (Fleet.cpp)
    CShipObject* GetShipObject(EFleetShip); // 0x1400ba4f0 [DivideCrew.cpp]
    CShip* GetShip(EFleetShip); // 0x1400a7f00 [DeckRemodel.cpp]
    int GetLeaderPersonId() const; // 0x1400be480 [Event.cpp]
    int GetFlagshipId() const; // 0x1400beb20 [Event.cpp]
    EMobileShip GetMobileShipID(int) const; // 0x140149e20 [MobileShip.cpp]
    void SetFatigue(int); // 0x140160a70 [MpInn.cpp]
    CAngle GetCourse() const; // 0x1400f1100 [Fleet.cpp]
    int GetOrder() const; // 0x1400c4dc0 [EventScript.cpp]
    int GetFatigue() const; // 0x1400c54f0 [EventScript.cpp]
    void SetFlag(int, int); // 0x1400e7ac0 [EventSeeker.cpp]
};

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    struct SMobileFleet* GetMobileFleet(int);      // 0x1400f3360 (Fleet.cpp)
    int GetPlayerDeckSkill(int, int);       // 0x1400f3ef0 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 [CombatCrew.cpp]
    CFleet* Get(int); // 0x1400bbba0 [DivideCrew.cpp]
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40 [DeckPersonnel.cpp]
};

class CForce {
public:
    virtual int GetObjectType() const;   // slot 0 (+0x00)
    virtual int GetObjectID() const;     // slot 1 (+0x08)
    virtual const char* GetName() const; // slot 2 (+0x10)
    virtual int GetNameLength() const;   // slot 3 (+0x18)
    virtual int IsValid() const;         // slot 4 (+0x20)
    void SubMoney(unsigned int);
    void AddAttitude(EForce, int); // 0x1401063c0 [Force.cpp]
    void AddMoney(int); // 0x1401064d0 [Force.cpp]
    EForce GetPolicyTarget() const; // 0x140109d50 [Force.cpp]
    EForcePolicy GetPolicy() const; // 0x140109da0 [Force.cpp]
    EForce GetPactTarget() const; // 0x140109df0 [Force.cpp]
    EForceRelation GetRelation(EForce) const; // 0x14010a440 [Force.cpp]
    unsigned int GetMoney() const; // 0x14010a5a0 [Force.cpp]
    CPerson* GetLeader() const; // 0x14010a840 [Force.cpp]
    EForce GetOverlord() const; // 0x14010acf0 [Force.cpp]
    int IsKnown() const; // 0x14010ae50 [Force.cpp]
    void SetRelation(EForce, EForceRelation, EForce); // 0x14010d930 [Force.cpp]
};

class CForceElement {
public:
    void AddPowerByBattle(EForce, EForce); // 0x140106610 [Force.cpp]
};


class CItem : public CSaveObject, public CLocator {
public:
    SItemOwner GetOwner() const; // 0x140127d80 [Item.cpp]
    int CanDiscover() const; // 0x140127260 [Item.cpp]
    int ChangeOwner(const SItemOwner&, int, int); // 0x1401272d0 [Item.cpp]
    void Discover(); // 0x140127590 [Item.cpp]
    int GetKind() const; // 0x140127bc0 [Item.cpp]
    int IsDiscovered() const; // 0x1401282d0 [Item.cpp]
    CSurface* CreateSurface56() const; // 0x1401289c0 [Item.cpp]
    void SetFlag5(int); // 0x1401290c0 [Item.cpp]
};

class CItemElement {
public:
    CItem* GetItem(int); // 0x14006fe80 [Character.cpp]
};

class CKtglRefObject {
public:
    int Release(); // 0x1400420e0 [DInputManager.cpp]
};

class CShipBase {
public:
    virtual ~CShipBase();                          // slot  0
    virtual BOOL IsValid() const;                  // slot  1 (+0x08)
    virtual const char* GetName() const;           // slot  2 (+0x10)
    virtual int GetShipTypeID() const;             // slot  3 (+0x18)
    virtual int GetPrice() const;                  // slot  4 (+0x20)
    virtual uint8_t GetMastFlags(int nMast) const; // slot  5 (+0x28)
    virtual uint16_t GetEquipFlags() const;        // slot  6 (+0x30)
    virtual int GetCabinKind(int nCabin) const;    // slot  7 (+0x38)
    virtual int GetGunType() const;                // slot  8 (+0x40)
    virtual int GetFigureHead() const;             // slot  9 (+0x48)
    virtual int GetDurability() const;             // slot 10 (+0x50)
    virtual int GetCrew() const;                   // slot 11 (+0x58)
    int GetRowSpeed() const; // 0x14023e220 [ShipType.cpp]
    int GetCabinCount(int) const; // 0x14023e530 [ShipType.cpp]
    int GetGrade() const; // 0x14023e980 [ShipType.cpp]
    int GetGunCount() const; // 0x14023eb80 [ShipType.cpp]
    int GetGunPowerUnit() const; // 0x14023ec20 [ShipType.cpp]
    int GetMainSquareSpeed() const; // 0x14023f100 [ShipType.cpp]
    int GetMainLateenSpeed() const; // 0x14023f1b0 [ShipType.cpp]
    int GetMaxCrew() const; // 0x14023f260 [ShipType.cpp]
    int GetMaxDurability() const; // 0x14023f2e0 [ShipType.cpp]
    int GetMinCrew() const; // 0x14023f3e0 [ShipType.cpp]
    int GetSubSquareSpeed() const; // 0x14023fa60 [ShipType.cpp]
    int GetSubLateenSpeed() const; // 0x14023faf0 [ShipType.cpp]
    int HasEquip(int) const; // 0x14023fd30 [ShipType.cpp]
};

class CShipObject : public CShipBase {
public:
    void SubCrew(int);                      // 0x1400fec20 (Fleet.cpp)
    void SubDurability(int);                // 0x1400fec70 (Fleet.cpp)
    virtual int GetV12() const;           // slot 12 (+0x60)
    virtual int GetV13() const;           // slot 13 (+0x68)
    virtual void SetDurability(int nDur); // slot 14 (+0x70)
    virtual void ClearShip();             // slot 15 (+0x78)
    virtual void SetCrew(int nCrew);      // slot 16 (+0x80)
    virtual int GetShipID() const;        // slot 17 (+0x88)
    CShip* GetShip() const; // 0x14023f760 [ShipType.cpp]
};

class CMobileShip : public CShipObject, public CLocator, public CSaveObject {
public:
    int GetMode() const;                    // 0x1400f49e0 (Fleet.cpp)
    virtual BOOL IsValid() const;        // CShipBase slot 1 (+0x08)
    virtual const char* GetName() const; // CShipBase slot 2 (+0x10)
    CItem* CaptureFigureHead(); // 0x1401492e0 [MobileShip.cpp]
    CBattleGun* GetBattleGun() const; // 0x140149870 [MobileShip.cpp]
    EFleet GetFleetID() const; // 0x140149bd0 [MobileShip.cpp]
    EMobileShip GetID() const; // 0x140149d50 [MobileShip.cpp]
    SMobileFleet* GetMobileFleet() const; // 0x140149e80 [MobileShip.cpp]
    EMobileFleet GetMobileFleetID() const; // 0x140149ee0 [MobileShip.cpp]
    int GetPostAbility(int, int) const; // 0x14014a3e0 [MobileShip.cpp]
    CPerson* GetPostPerson(int) const; // 0x14014a4e0 [MobileShip.cpp]
    int GetPostSkill(int, int) const; // 0x14014a610 [MobileShip.cpp]
    int IsActive() const; // 0x14014ab10 [MobileShip.cpp]
    int IsFlag(int) const; // 0x14014acd0 [MobileShip.cpp]
    int IsNormalShip() const; // 0x14014ad40 [MobileShip.cpp]
    int IsPlayerSide() const; // 0x14014aea0 [MobileShip.cpp]
    void ResetBattleState(); // 0x14014bb20 [MobileShip.cpp]
    void SetFlag(int, int); // 0x14014c720 [MobileShip.cpp]
    CAngle GetAngle() const; // 0x1401a9ca0
    CPoint GetMicroPos() const; // 0x1401ab0b0
    void SetAngle(CAngle cAng); // 0x1401b7170
    uint8_t m_pad18[4];
    SWorldPos m_Pos;   // +0x1C
    uint8_t m_byAngle; // +0x24
};
static_assert(offsetof(CMobileShip, m_Pos) == 0x1C, "CMobileShip::m_Pos");
static_assert(offsetof(CMobileShip, m_byAngle) == 0x24, "CMobileShip::m_byAngle");

class CMobileShipElement {
public:
    ETown GetCurrentTown() const; // 0x140126540 [Gun.cpp]
    void AddLocus(EMobileFleet, const SLocus&); // 0x1401490f0 [MobileShip.cpp]
    void AddFloatPos(const SWorldPos&); // 0x140149200 [MobileShip.cpp]
    CBattleGun* GetBattleGun(int); // 0x1401498d0 [MobileShip.cpp]
    CTown* GetBattleTown() const; // 0x140149970 [MobileShip.cpp]
    EFleet GetFixedTargetFleet() const; // 0x140149b80 [MobileShip.cpp]
    const SLocus* GetLocus(EMobileFleet, int) const; // 0x140149da0 [MobileShip.cpp]
    CMobileShip* GetMobileShip(EMobileShip); // 0x140149f90 [MobileShip.cpp]
    CShell* GetEmptyShell(); // 0x14014a1f0 [MobileShip.cpp]
    EFleet GetTargetFleet(int) const; // 0x14014a710 [MobileShip.cpp]
    int IsFloatPosActive(int) const; // 0x14014ab90 [MobileShip.cpp]
    int HasFixedTargetFleet() const; // 0x14014af50 [MobileShip.cpp]
    void MoveFloatPos(int, COceanMapData*); // 0x14014b760 [MobileShip.cpp]
    void ResetBattleTown(); // 0x14014bb80 [MobileShip.cpp]
    void SetAllLocus(EMobileFleet, const SLocus&); // 0x14014c2f0 [MobileShip.cpp]
    void SetBattleTown(ETown); // 0x14014c390 [MobileShip.cpp]
    uint8_t m_pad0000[0xFFC];
    uint8_t m_byItemFlags;   // +0x0FFC
    uint8_t m_pad0FFD[0x33];
    uint8_t m_byTargetFleet; // +0x1030
};

class COldMapManager {
public:
    RECT GetTreasureRect(int); // 0x14017d940 [OldMap.cpp]
    int CanFindTreasure(int); // 0x140179d40 [OldMap.cpp]
    void GiveTreasure(int); // 0x14017c550 [OldMap.cpp]
    int GetMapRegionFlag(int); // 0x14017d8d0 [OldMap.cpp]
};

class CPerson {
public:
    virtual int GetObjectType() const;            // slot  0 (+0x00)
    virtual int GetObjectID() const;              // slot  1 (+0x08)
    virtual const char* GetName() const;          // slot  2 (+0x10)
    virtual int GetNameLength() const;            // slot  3 (+0x18)
    virtual int IsValid() const;                  // slot  4 (+0x20)
    virtual void Init(SGameSeed* pInfo);          // slot  5 (+0x28)
    virtual int Save(CSaveDataFile* pFile) const; // slot  6 (+0x30)
    virtual int Load(CSaveDataFile* pFile);       // slot  7 (+0x38)
    virtual const char* GetFirstName() const;     // slot  8 (+0x40)
    virtual const char* GetFamilyName() const;    // slot  9 (+0x48)
    virtual const char* GetMiddleName() const;    // slot 10 (+0x50)
    virtual int GetZodiac() const;                // slot 11 (+0x58) (EZodiac in Person.h)
    virtual BOOL IsPlayer() const;                // slot 12 (+0x60)
    int GetMaxHP() const; // 0x14008c810 [CombatScreen.cpp]
    void AddExp(unsigned int, unsigned int, int); // 0x1401c8070 [Person.cpp]
    void AddHP(int); // 0x1401c8230 [Person.cpp]
    void AddMentalExp(unsigned int, int); // 0x1401c82a0 [Person.cpp]
    void AddPhysicalExp(unsigned int, int); // 0x1401c8470 [Person.cpp]
    int CanCommandSubFleet() const; // 0x1401c8640 [Person.cpp]
    int GetAbility(EAbility) const; // 0x1401c8930 [Person.cpp]
    const char* GetFirstAndLastName() const; // 0x1401c8d70 [Person.cpp]
    int GetHP() const; // 0x1401c8ff0 [Person.cpp]
    EPerson GetID() const; // 0x1401c9010 [Person.cpp]
    int GetMentalLevel() const; // 0x1401c9320 [Person.cpp]
    EMood GetMood() const; // 0x1401c93a0 [Person.cpp]
    ECharacterType GetCharacterType() const; // 0x1401c94f0 [Person.cpp]
    ECondition GetCondition() const; // 0x1401c9890 [Person.cpp]
    EInfoLevel GetInfoLevel() const; // 0x1401c9a10 [Person.cpp]
    int GetSkill(ESkill) const; // 0x1401c9fd0 [Person.cpp]
    int GetMoodAdjustedAbility(EAbility) const; // 0x1401ca0e0 [Person.cpp]
    int GetSkillWithCabin(ESkill, ECabinKind) const; // 0x1401ca2c0 [Person.cpp]
    int IsInPlayerMainFleet() const; // 0x1401ca500 [Person.cpp]
    int IsPlayerForce() const; // 0x1401ca620 [Person.cpp]
    void SetHP(int); // 0x1401cb7d0 [Person.cpp]
    void SetMood(EMood); // 0x1401cb8f0 [Person.cpp]
    void SetCondition(ECondition); // 0x1401cb9d0 [Person.cpp]
    void SetInfoLevel(EInfoLevel, int); // 0x1401cba20 [Person.cpp]
};

class CPlayerFleetData {
public:
    int AddExpToFirstPost(EPost, unsigned int, unsigned int); // 0x1401dc7d0 [PersonInformationView.cpp]
    EPerson GetFirstCabinPerson(ECabinKind); // 0x1401dd5c0 [PersonInformationView.cpp]
    int GetCabinPersons(ECabinKind, EPerson*); // 0x1401dd690 [PersonInformationView.cpp]
    EPerson GetCabinPerson(EShipCabin); // 0x1401dd7a0 [PersonInformationView.cpp]
    EShipCabin FindEmptyCabin(ECabinKind); // 0x1401dd7f0 [PersonInformationView.cpp]
    EWeather GetWeather(); // 0x1401dd960 [PersonInformationView.cpp]
    int GetWeatherTime() const; // 0x1401dda40 [PersonInformationView.cpp]
    ESeaArea GetSeaArea(); // 0x1401dda80 [PersonInformationView.cpp]
    int GetSeaAreaTime() const; // 0x1401ddad0 [PersonInformationView.cpp]
    CAngle* GetSailAngle(); // 0x1401defc0 [PersonInformationView.cpp]
    int TestFlag(EFleetFlag); // 0x1401df490 [PersonInformationView.cpp]
    void ResetWeather(); // 0x1401dfd50 [PersonInformationView.cpp]
    int ToggleFlag(EFleetFlag); // 0x1401dfde0 [PersonInformationView.cpp]
    void SetFlag(EFleetFlag, int); // 0x1401e0320 [PersonInformationView.cpp]
    void SetWeather(EWeather); // 0x1401e0420 [PersonInformationView.cpp]
    void UpdateSeaAreaTime(); // 0x1401e0550 [PersonInformationView.cpp]
    void SetSailAngle(const CAngle&); // 0x1401e05a0 [PersonInformationView.cpp]
};

class CPlayerPerson {
public:
    EItem GetBaseProofItem() const; // 0x1401e08b0 [PersonInformationView.cpp]
    EItem GetTreasureMapItem() const; // 0x1401352d0 [ItemInformationView.cpp]
    int IsTreasureMapFlag() const; // 0x140135320 [ItemInformationView.cpp]
    void SetTreasureMapFlag(int); // 0x140153f90 [MpBar.cpp]
    void SetTreasureMapItem(EItem); // 0x14015e6e0 [MpGuild.cpp]
};

class CRenderQueue {
public:
    void AddReleaseSurface(CKtglTexture*); // 0x140059b10 [MainWindow.cpp]
};

class CRequest : public CSaveObject {
public:
    EPerson GetPirateID() const; // 0x140159a80 [MpGuild.cpp]
    EVillage GetVillageID() const; // 0x140159b20 [MpGuild.cpp]
    ERequestKind GetKind() const; // 0x140135170 [ItemInformationView.cpp]
};

class CRingStringBuffer {
public:
    char* GetBuffer(); // 0x1402462e0 [RingStringBuffer.cpp]
};

class CShell {
public:
    void Create(CBattleGun*, int, SWorldPos, SWorldPos); // 0x1401495c0 [MobileShip.cpp]
    int GetHeight() const; // 0x140149c20 [MobileShip.cpp]
    CMobileShip* GetMobileShip() const; // 0x140149fd0 [MobileShip.cpp]
    int IsFlying() const; // 0x14014ac70 [MobileShip.cpp]
    int IsValidShell() const; // 0x14014aef0 [MobileShip.cpp]
    void Clear(); // 0x14014c820 [MobileShip.cpp]
    void Update(); // 0x14014cbd0 [MobileShip.cpp]
};

class CShip : public CShipObject, public CSaveObject {
public:
    virtual BOOL IsValid() const;        // CShipBase slot 1 (+0x08)
    virtual const char* GetName() const; // CShipBase slot 2 (+0x10)
    int GetSupply(int) const; // 0x1400a82c0 [DeckRemodel.cpp]
    void SetSupply(int, int); // 0x1400aa7b0 [DeckRemodel.cpp]
    CPerson* GetCaptain() const; // 0x14022fad0 [Ship.cpp]
};

class CShipType : public CShipBase, public CSaveObject {
public:
    virtual BOOL IsValid() const;        // CShipBase slot 1 (+0x08)
    virtual const char* GetName() const; // CShipBase slot 2 (+0x10)
};

class CShipElement {
public:
    int DestroyCapturedShips(); // 0x140231150 [Ship.cpp]
};

class CSound {
public:
    int IsSePlaying(int); // 0x140241540 [Sound.cpp]
    void PlayBgm(int, int, int, float); // 0x140241cc0 [Sound.cpp]
    void PlaySe(int, int, int, float); // 0x140241d80 [Sound.cpp]
    void StopBgm(int); // 0x140243090 [Sound.cpp]
    void StopSe(int, int); // 0x140243100 [Sound.cpp]
    void StopAllSe(); // 0x140243320 [Sound.cpp]
    void StopEnv(); // 0x1402434f0 [Sound.cpp]
    signed char StopSeInternal(int, float); // 0x140243530 [Sound.cpp]
};

class CSystemData {
public:
    int GetMessageSpeed() const; // 0x140121960 [SaveDataFile.cpp]
};

class CTown : public CSaveObject, public CLocator {
public:
    void SubArmament(int); // 0x140126fb0 [Gun.cpp]
    int DecreaseShareByCapture(EForce); // 0x14025f190 [Town.cpp]
    EForce GetExclusiveForce() const; // 0x1402605f0 [Town.cpp]
    ETown GetID() const; // 0x140260a10 [Town.cpp]
    ESeaArea GetSeaArea() const; // 0x140261390 [Town.cpp]
    int GetDevelop(ETownDevelop) const; // 0x140262580 [Town.cpp]
    int IsCapital() const; // 0x140262730 [Town.cpp]
    int GetShare(EForce) const; // 0x1402629a0 [Town.cpp]
    int IsDiscovered() const; // 0x140264660 [Town.cpp]
    void SetDiscovered(int); // 0x140265880 [Town.cpp]
    void SetHostile(int); // 0x140265a30 [Town.cpp]
};

class CTownElement {
public:
    CTown* GetTown(int eTown);
    int DecreaseShareByBattleArea(EForce, const SPoint*, EForce); // 0x14025f010 [Town.cpp]
};

class CRouteNavigator {
public:
    int IsRouteFinished() const; // 0x1400f94f0 (Fleet.cpp)
};
struct SMobileFleet {
    uint8_t m_byFleet; // +0x00
    uint8_t m_bySide;  // +0x01
    uint8_t m_byUnk02; // +0x02
    uint8_t m_byUnk03; // +0x03

    int GetFleetID() const;   // 0x1400f2100 (Fleet.cpp)
    int GetSide() const;      // 0x1400f3440 (Fleet.cpp)
    int IsValid() const;      // 0x1400f88f0 (Fleet.cpp)
    int IsPlayerSide() const; // 0x1400f9420 (Fleet.cpp)
};
static_assert(sizeof(SMobileFleet) == 4, "SMobileFleet size must be 4");
class CTownNavigator {
public:
    virtual ~CTownNavigator();         // slot 0
    virtual BOOL IsFinished() const;   // slot 1 (+0x08)
    virtual ETown GetDestTown() const; // slot 2 (+0x10)
    int AdvanceRoute(); // 0x1401f3910 [RouteNavigator.cpp]
};

class CUpdateRectList {
public:
    void SetFullUpdate(); // 0x140046970 [DisplayManager.cpp]
};

class CViewManager {
public:
    int PumpMessage(); // 0x14029f160 [ViewManager.cpp]
};

class CVillage : public CObject, public CLocator {
public:
    int IsDiscovered() const; // 0x1402a06d0 [Village.cpp]
    void SetDiscovered(int); // 0x1402a0870 [Village.cpp]
};

class CWorldData {
public:
    int GetTime() const;
    void GetStream(CAngle*, int*) const; // 0x1402ab8a0 [WorldData.cpp]
    void GetMonthDayTick(int*, int*, int*) const; // 0x1402aba20 [WorldData.cpp]
    void GetWind(CAngle*, int*) const; // 0x1402abcf0 [WorldData.cpp]
};


struct KtDx11Device {
    KtDx11IndexBuffer* CreateIndexBuffer(const void*, unsigned __int64, int, unsigned int); // 0x1402eba10 [ktgl_dx11_shader.cpp]
    KtDx11VertexDecl* CreateVertexDecl(const KtDx11VertexElem*, unsigned int); // 0x1402f2b20 [ktgl_dx11_device.cpp]
    KtDx11VertexBuffer* CreateVertexBufferSimple(const void*, unsigned __int64, unsigned int); // 0x1402f2db0 [ktgl_dx11_device.cpp]
};

struct SFixGun {
    const char* GetName() const; // 0x1400a7fa0 [DeckRemodel.cpp]
};

struct SSeaAreaData {
    const char* GetName() const; // 0x1401114f0 [ForceInformationView.cpp]
};
// === CANONICAL_MEMBER_FUNCS_END ===

// === PHASE2C_CANON_DECLS_BEGIN ===
enum EEventFleet : int;
enum EEventTriggerKind : int;
enum EEventSeaArea : int;
enum EEventRemain : int;

POINT operator/(const SIZE&, int); // 0x140033f30 [Balloon.cpp]

struct SEventTriggerParam {
    SEventTriggerParam(EEventFleet eFleet, EEventTriggerKind eKind); // 0x1400bcd20 [Event.cpp]
    SEventTriggerParam(EEventSeaArea eSeaArea);                      // 0x1400bcee0 [Event.cpp]
    SEventTriggerParam(EEventRemain eRemain);                        // 0x1400bcfb0 [Event.cpp]
    int64_t m_a, m_b, m_c;
};


class CEvent {
public:
    SSceneDesc Trigger(const SEventTriggerParam& rParam); // 0x1400c0ec0 [Event.cpp]
};

class CCrustPos {
public:
    int x;
    int y;
    SPoint GetWorldPos() const; // 0x1400f3080 [Fleet.cpp]
};
// === PHASE2C_CANON_DECLS_END ===

// === PHASE2D_CANON_AND_HELPERS_BEGIN ===
class CDDrawManager {
public:
    DWORD ConvertColor(DWORD dwColor); // 0x140035b50 [DDrawManager.h]
};

class CPersonElement {
public:
    CPerson* GetPlayerPerson();
};


class CVillageElement {
public:
    CVillage* GetAt(int eVillage);
};

CPersonElement* GetPersonElement();
CVillageElement* GetVillageElement();
BOOL operator!=(const POINT& a, const POINT& b); // 0x140064d20
int ShowItemInfo(int eItem, const POINT* pPos, int nPriority); // 0x1400b45b0 [DiscoverTitle.cpp]

BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);  // 0x140034dc0 (Base/Balloon.cpp)
#define Ocean_FillRectColor(p, r, c) CSurface_FillRectColor((p), (r), (c))

void CSurfaceBase_SetAlpha(CSurfaceBase* pThis, int nAlpha);  // 0x140036d60 (Base/Balloon.cpp)
#define Ocean_SetAlpha(p, a) CSurfaceBase_SetAlpha((p), (a))

BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);  // 0x140036de0 (Base/Balloon.cpp)
#define Ocean_SetColorKeyPoint(p, pt, f) CSurfaceBase_SetColorKeyPoint((p), (pt), (f))

RECT& SetRectValues(RECT& rc, int left, int top, int right, int bottom);  // 0x14007ee50 (CoinGame.cpp)
#define Ocean_SetRectValues(rc, l, t, r, b) SetRectValues((rc), (l), (t), (r), (b))

BOOL DrawCombatNumber(CSurface* pDst, const char* pszNum, int nFontIdx, const POINT* pPos);  // 0x14008b940 (CombatScreen.cpp)
#define Ocean_DrawNumber(d, s, f, p) DrawCombatNumber((d), (s), (f), (p))

CPerson* GetPlayerPersonLocal();  // 0x14009bde0 (DeckPersonnel.cpp)
#define Ocean_GetPlayerPerson() GetPlayerPersonLocal()

CTown* GetTownByID(int eTown);  // 0x1400a8330 (DeckRemodel.cpp)
#define Ocean_GetTown(e) GetTownByID(e)

CVillage* GetVillage(EVillage eVillage);  // 0x1400b5110 (DiscoverTitle.cpp)
#define Ocean_GetVillage(e) GetVillage((EVillage)(e))

BOOL IsPointInRect(const POINT& pt, const RECT& rc);  // 0x14013d640 (ListView.cpp)
#define Ocean_IsPointInRect(pt, rc) IsPointInRect((pt), (rc))

static const char* const s_apszOceanWeatherName[26] = {
    "\x89\xf3\x8c\x8c\x95""a",
    "\x91l\x94\xad\x90\xb6",
    "\x97\x92",
    "\x90\x81\x90\xe1",
    "\x89J",
    "\x90\xe1",
    "\x97\x8b",
    "\x96\xb6",
    "\x83I\x81[\x83\x8d\x83\x89",
    "\x91\xe5\x83""C\x83J",
    "\x89\xbb\x82\xaf\x8b\x9b",
    "\x8c~",
    "\x83""C\x83\x8b\x83J",
    "\x83Z\x83""C\x83\x8c\x81[\x83\x93",
    "\x90l\x8b\x9b",
    "\x93\xe4\x82\xcc\x96""A",
    "\x97\xb3\x8a\xaa",
    "\x91\xe5\x89Q\x92\xaa",
    "\x88\xc3\x8f\xca",
    "\x97\xac\x95X",
    "\x94\xbd\x97\x90",
    "\x8d\xac\x97\x90",
    "\x90\x85\x98R\x82\xea",
    "\x93`\x90\xf5\x95""a",
    "\x93\xe2",
    "\x83T\x83\x81",
};

const char* GetWeatherNameStatic(EWeather eWeather, const char* pszDefault);  // 0x1401dd9b0 (PersonInformationView.cpp)
#define Ocean_GetWeatherName(e, d) GetWeatherNameStatic((EWeather)(e), (d))
// === PHASE2D_CANON_AND_HELPERS_END ===





#include <stdlib.h>

#pragma warning(disable: 4250) // dominance in virtual inheritance

// External helper declarations used in ctors/dtors
CWorldData* GetWorldData();                                            // 0x1402a8d50

void* fn_1401aba50(); // 0x1401aba50

// ============================================================================
// Part 0: Constructors, Destructors, Operators, Vbase Dtors, Thunks, SDDs
//         ([0..136], 0x140184d00..0x14018985f)
// ============================================================================

// FUNCTION: DK4HD 0x140184d00
C3DMapData::C3DMapData(const RECT& rc) {
    m_rcView = rc;
    m_nGridSize = 0x20;
    m_nRowCount = 0;
    m_pRows = NULL;
    m_nSeaColor = 4;
    m_nPrevSeaColor = 4;
    m_cur.pVertexShader = NULL;
    m_cur.pVB0 = NULL;
    m_cur.pVB1 = NULL;
    m_cur.pPixelShader = NULL;
}

// FUNCTION: DK4HD 0x140184df0
CAfterBattleSituation::CAfterBattleSituation(int nA, int nB) {
    m_n00 = nA;
    m_n04 = nB;
}

// FUNCTION: DK4HD 0x140184e30
CCatchedShipArray::CCatchedShipArray() {
    m_nCount = 0;
}

// FUNCTION: DK4HD 0x140184e50
CCloudData::CCloudData() {
    for (int i = 0; i < _countof(m_apSurf); i++) {
        m_apSurf[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140184ed0
CDamageDisplay::CDamageDisplay() {
    m_n08 = 0;
    m_n0C = 0;
}

// FUNCTION: DK4HD 0x140184f20
CDrawShipManager::CDrawShipManager(COceanScene* pScene)
    : m_pScene(pScene) {
    m_n1AE8 = 9;
}

// FUNCTION: DK4HD 0x140185050
CEffectSprite::CEffectSprite() {
    m_n3C = 0;
    m_n38 = 0;
    m_p48 = NULL;
    m_p50 = NULL;
}

// FUNCTION: DK4HD 0x140185130
CFrameInfoSprite::CFrameInfoSprite() {
    m_pSurface = NULL;
}

// FUNCTION: DK4HD 0x1401851a0
CFrameSprite::CFrameSprite() {
    m_pSurface = NULL;
}

// FUNCTION: DK4HD 0x140185210
CInfoSurface::CInfoSurface() {
    m_n90 = 1;
    m_p98 = NULL;
    m_pSurfD0 = NULL;
    m_pSurfD8 = NULL;
    m_pSurfE0 = NULL;
}

// FUNCTION: DK4HD 0x1401852d0
CIntoBattleView::CIntoBattleView() {
    m_p80 = NULL;
}

// FUNCTION: DK4HD 0x140185350
CIntoBattleViewButton::CIntoBattleViewButton(int nParam) {
    m_nParam = nParam;
}

// FUNCTION: DK4HD 0x140185500
CLandTextureSurface::CLandTextureSurface() {
    m_p08 = NULL;
    m_p10 = NULL;
    m_n18 = 0;
    m_p20 = NULL;
    m_p28 = NULL;
}

// FUNCTION: DK4HD 0x140185580
CMapSolidSprite::CMapSolidSprite(C3DMapData* pMapData) {
    m_pMapData = pMapData;
    m_p40 = NULL;
    m_p48 = NULL;
    m_p50 = NULL;
    m_p58 = NULL;
    m_p60 = NULL;
    m_p68 = NULL;
    m_p70 = NULL;
    m_p78 = NULL;
    m_p80 = NULL;
}

// FUNCTION: DK4HD 0x140185680
CMapView::CMapView() {
    m_p98 = NULL;
    m_pA0 = NULL;
    m_pA8 = NULL;
    m_pB0 = NULL;
    m_pB8 = NULL;
    m_pC0 = NULL;
    m_pC8 = NULL;
    m_pD0 = NULL;
}

// FUNCTION: DK4HD 0x140185790
CMobileShipInfo::CMobileShipInfo()
    : m_pSurf(NULL)
    , m_n10(0)
    , m_n14(0)
    , m_n18(GetCrtRandMod(0x10))
    , m_n24(0) {
}

// FUNCTION: DK4HD 0x140185870
COceanScene::COceanScene()
    : m_cAngleA8(0) {
    int i, j, k;
    m_pB0 = NULL;
    m_pB8 = NULL;
    m_pC0 = NULL;
    m_pC8 = NULL;
    m_pD0 = NULL;
    m_pE8 = NULL;
    m_pD8 = NULL;
    m_pE0 = NULL;
    m_pF0 = NULL;
    for (i = 0; i < 5; i++) {
        m_apF8[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        m_ap120[i] = NULL;
        for (j = 0; j < 2; j++) {
            m_ap168[i][j] = NULL;
        }
    }
    for (i = 0; i < 4; i++) {
        m_ap130[i] = NULL;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                m_ap188[i][j][k] = NULL;
            }
        }
    }
    m_p150 = NULL;
    m_p158 = NULL;
    m_p160 = NULL;
    SetMode(2, 0);
    m_n20C = 0;
}

// FUNCTION: DK4HD 0x140185c10
COceanStillSprite::COceanStillSprite() {
    m_pSurface = NULL;
}

// FUNCTION: DK4HD 0x140185c80
COceanSurface::COceanSurface() {
    m_n94 = 0;
    m_n90 = 0;
    m_n9C = 0;
    m_n98 = 0;
}

// FUNCTION: DK4HD 0x140185d20
COceanTextureSurface::COceanTextureSurface() {
    m_n7C = 0;
    m_n78 = 0;
    m_n84 = 0;
    m_n80 = 0;
}

// FUNCTION: DK4HD 0x140185dc0
CPauseSprite::CPauseSprite() {
    m_n38 = 0;
    m_pSurf = NULL;
}

// FUNCTION: DK4HD 0x140185e40
CRightFrameSprite::CRightFrameSprite() {
    m_n38 = 0;
    m_p40 = NULL;
    m_p48 = NULL;
    m_p50 = NULL;
    m_p58 = NULL;
}

// FUNCTION: DK4HD 0x140185ef0
CSearchCircleSolidSprite::CSearchCircleSolidSprite(C3DMapData* pMapData, int nRadius) {
    CAngle cAngle(0);
    for (int i = 0; i < _countof(m_aVerts); i++, cAngle += 4) {
        SOceanFloat2 vpt;
        vpt.x = (float)((nRadius * cAngle.Sin256()) / 256 + 0xC4);
        vpt.y = (float)(0xC0 - (nRadius * cAngle.Cos256()) / 256);
        float dvRHW;
        pMapData->ProjectPoint(&vpt, &dvRHW, 0);
        m_aVerts[i].Set(vpt.x, vpt.y, dvRHW, 0.0f, 0.0f, MakeColor(0xFF, 0xFF, 0xFF, 0xBF));
    }
}

// FUNCTION: DK4HD 0x140186100
CShellInfo::CShellInfo() {
    m_n08 = 0;
    m_n0C = -1;
}

// FUNCTION: DK4HD 0x140186150
CShipSprite::CShipSprite(int nA, void* pB) {
    m_n38 = nA;
    m_p40 = pB;
    m_p48 = NULL;
    m_n50 = 0;
}

// FUNCTION: DK4HD 0x1401861f0
CShipStateSprite::CShipStateSprite()
    : m_p38(NULL)
    , m_cWindAngle(0) {
    ((const CWorldData*)(GetWorldData()))->GetWind(&m_cWindAngle, &m_nWindVel);
}

// FUNCTION: DK4HD 0x140186640
CSkySprite::CSkySprite() {
    m_bNight = ((int)((CPlayerFleetData*)fn_1401aba50())->GetWeather() == 8);
    m_n3C = 0;
    m_n40 = 0x40;
    m_n44 = 0x0F;
    m_p48 = NULL;
    m_p50 = NULL;
    m_p58 = NULL;
}

// FUNCTION: DK4HD 0x140186740
CSpeedBarSprite::CSpeedBarSprite() {
    m_n38 = 0;
    m_pSurf = NULL;
}

// FUNCTION: DK4HD 0x140186a60
CWheelSprite::CWheelSprite()
    : m_n38(0)
    , m_cAngle(0) {
    m_p40 = NULL;
    m_p48 = NULL;
}

// FUNCTION: DK4HD 0x140186b10
CWheelView::CWheelView() {
}

// FUNCTION: DK4HD 0x140186b80
SOceanMatrix::SOceanMatrix() {
}

// FUNCTION: DK4HD 0x140186b90
C3DMapData::~C3DMapData() {
    if (m_pRows != NULL) {
        delete[] m_pRows;
        m_pRows = NULL;
    }
    ReleaseTexArray(&m_cur);
}

// FUNCTION: DK4HD 0x140186c50
CCloudData::~CCloudData() {
}

// FUNCTION: DK4HD 0x140186c70
CDamageDisplay::~CDamageDisplay() {
}

// FUNCTION: DK4HD 0x140186c90
CDrawShipManager::~CDrawShipManager() {
}

// FUNCTION: DK4HD 0x140186d70
CEffectSprite::~CEffectSprite() {
}

// FUNCTION: DK4HD 0x140186e00
CFrameInfoSprite::~CFrameInfoSprite() {
}

// FUNCTION: DK4HD 0x140186e90
CInfoSurface::~CInfoSurface() {
    if (m_pSurfD0 != NULL) {
        m_pSurfD0->Release();
        delete m_pSurfD0;
        m_pSurfD0 = NULL;
    }
    if (m_pSurfD8 != NULL) {
        m_pSurfD8->Release();
        delete m_pSurfD8;
        m_pSurfD8 = NULL;
    }
    if (m_pSurfE0 != NULL) {
        m_pSurfE0->Release();
        delete m_pSurfE0;
        m_pSurfE0 = NULL;
    }
}

// FUNCTION: DK4HD 0x1401871d0
CLandTextureSurface::~CLandTextureSurface() {
}

// FUNCTION: DK4HD 0x1401871f0
CMapSolidSprite::~CMapSolidSprite() {
}

// FUNCTION: DK4HD 0x140187240
CMapView::~CMapView() {
}

// FUNCTION: DK4HD 0x1401872a0
CMobileShipInfo::~CMobileShipInfo() {
    Destroy();
}

// FUNCTION: DK4HD 0x140187330
COceanScene::~COceanScene() {
}

// FUNCTION: DK4HD 0x140187430
COceanSurface::~COceanSurface() {
}

// FUNCTION: DK4HD 0x140187480
COceanTextureSurface::~COceanTextureSurface() {
}

// FUNCTION: DK4HD 0x1401874d0
CPauseSprite::~CPauseSprite() {
}

// FUNCTION: DK4HD 0x140187520
CRightFrameSprite::~CRightFrameSprite() {
}

// FUNCTION: DK4HD 0x140187570
CSearchCircleSolidSprite::~CSearchCircleSolidSprite() {
}

// FUNCTION: DK4HD 0x1401875c0
CShellInfo::~CShellInfo() {
}

// FUNCTION: DK4HD 0x1401875e0
CShipSprite::~CShipSprite() {
}

// FUNCTION: DK4HD 0x140187630
CShipStateSprite::~CShipStateSprite() {
}

// FUNCTION: DK4HD 0x140188140
CSkySprite::~CSkySprite() {
}

// FUNCTION: DK4HD 0x140188190
CSpeedBarSprite::~CSpeedBarSprite() {
}

// FUNCTION: DK4HD 0x140188220
CWheelSprite::~CWheelSprite() {
}

// FUNCTION: DK4HD 0x140188270
CWheelView::~CWheelView() {
}

// FUNCTION: DK4HD 0x1401882d0
SOceanMatrix& SOceanMatrix::operator=(const SOceanMatrix& rhs) {
    SOceanMatrixBase::operator=(rhs);
    return *this;
}

// FUNCTION: DK4HD 0x140188320
SOceanMatrixBase& SOceanMatrixBase::operator=(const SOceanMatrixBase& rhs) {
    r[0] = rhs.r[0];
    r[1] = rhs.r[1];
    r[2] = rhs.r[2];
    r[3] = rhs.r[3];
    return *this;
}

// FUNCTION: DK4HD 0x1401883f0
SOceanMatrix& SOceanMatrix::AsBase() {
    return *this;
}

// FUNCTION: DK4HD 0x140188400
EOcSurfA& operator++(EOcSurfA& e) {
    e = (EOcSurfA)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188430
static EBattleGun& operator++(EBattleGun& e) {
    e = (EBattleGun)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188460
EOcSurfB& operator++(EOcSurfB& e) {
    e = (EOcSurfB)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188490
EOcSurfC& operator++(EOcSurfC& e) {
    e = (EOcSurfC)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401884c0
EOcSurfD& operator++(EOcSurfD& e) {
    e = (EOcSurfD)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401884f0
EOcSurfE& operator++(EOcSurfE& e) {
    e = (EOcSurfE)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188520
static EFleet& operator++(EFleet& e) {
    e = (EFleet)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188550
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188580
static EForce& operator++(EForce& e) {
    e = (EForce)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401885b0
EOcSurfF& operator++(EOcSurfF& e) {
    e = (EOcSurfF)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401885e0
EOcSurfG& operator++(EOcSurfG& e) {
    e = (EOcSurfG)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188610
static EItem& operator++(EItem& e) {
    e = (EItem)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188640
EMobileFleet& operator++(EMobileFleet& e) {
    e = (EMobileFleet)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188670
EMobileShip& operator++(EMobileShip& e) {
    e = (EMobileShip)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401886a0
EOcSceneBtn& operator++(EOcSceneBtn& e) {
    e = (EOcSceneBtn)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401886d0
EPerson& operator++(EPerson& e) {
    e = (EPerson)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188700
EShell& operator++(EShell& e) {
    e = (EShell)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188730
EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188760
static EShipType& operator++(EShipType& e) {
    e = (EShipType)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188790
EOcSurfH& operator++(EOcSurfH& e) {
    e = (EOcSurfH)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401887c0
static ETown& operator++(ETown& e) {
    e = (ETown)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401887f0
EVillage& operator++(EVillage& e) {
    e = (EVillage)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188820
EOcSurfI& operator++(EOcSurfI& e) {
    e = (EOcSurfI)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140188850
void CAngle::operator++() {
    m_ucAngle++;
}

// FUNCTION: DK4HD 0x140188870
void CAngle::operator--() {
    m_ucAngle--;
}

// FUNCTION: DK4HD 0x140188890
CAngle CAngle::operator+(int nDelta) const {
    return CAngle(m_ucAngle + nDelta);
}

// FUNCTION: DK4HD 0x1401888f0
CAngle CAngle::operator/(int nDiv) const {
    return CAngle(m_ucAngle / nDiv);
}

// FUNCTION: DK4HD 0x140188950
void CAngle::operator-=(int nDelta) {
    m_ucAngle = (uint8_t)(m_ucAngle - nDelta);
}

// ============================================================================
// Part 1 ([137..262], 0x140189860..0x14019ddcf)
// ============================================================================

// === INTERNAL_FWD_DECLS_BEGIN ===
struct SP1MesArgs;
struct SP2CloseCombatSide;

void fn_140189860(int nDelta); // 0x140189860
void fn_140189af0(COceanScene* pThis, const CAfterBattleSituation& rSit, CCatchedShipArray rCatched); // 0x140189af0
BOOL fn_14018a1d0(COceanScene* pThis, const CAfterBattleSituation& rSit, CCatchedShipArray rCatched, int nCaptureCrew); // 0x14018a1d0
void fn_14018b8f0(int nA, int nB); // 0x14018b8f0
void fn_14018b9b0(int nPost, int nA, int nB); // 0x14018b9b0
void fn_14018bae0(int nA, int nB); // 0x14018bae0
void fn_14018bba0(int nA, int nB); // 0x14018bba0
void fn_14018bd10(void (*pfn)(void*)); // 0x14018bd10
void fn_14018be50(void (*pfn)(void*, BOOL*)); // 0x14018be50
void fn_14018bfa0(COceanScene* pThis, int eShipType); // 0x14018bfa0
BOOL fn_14018c100(COceanScene* pThis); // 0x14018c100
void fn_14018c490(COceanScene* pThis); // 0x14018c490
int fn_14018c870(const uint8_t* pThis); // 0x14018c870
uint8_t fn_14018c890(const uint8_t* pThis); // 0x14018c890
void fn_14018d730(COceanScene* pThis, CMobileShip* pShip, const CAngle& rTargetAngle); // 0x14018d730
void fn_14018de50(COceanScene* pThis); // 0x14018de50
void fn_14018e3b0(); // 0x14018e3b0
void fn_14018e5f0(); // 0x14018e5f0
int fn_14018e730(void* pWorld, int nA, int nB); // 0x14018e730
BOOL fn_14018e940(COceanScene* pThis, int eFleetTarget, int eTown, const SP1MesArgs* pMes); // 0x14018e940
void fn_14018f320(void* pPerson); // 0x14018f320
void fn_14018f3f0(COceanScene* pThis); // 0x14018f3f0
void fn_14018f440(void* pPerson); // 0x14018f440
void fn_14018f4b0(void* pPerson); // 0x14018f4b0
void fn_14018f540(COceanScene* pThis, int nReason); // 0x14018f540
void fn_14018f930(void* pPerson); // 0x14018f930
void fn_14018f9a0(void* pPerson, BOOL* pbShown); // 0x14018f9a0
void fn_14018fa70(CFrameInfoSprite* pThis, CMobileShip* pShip); // 0x14018fa70
void fn_14018fbd0(COceanScene* pThis); // 0x14018fbd0
BOOL fn_14018fe30(COceanScene* pThis); // 0x14018fe30
void fn_14018fe80(COceanScene* pThis); // 0x14018fe80
void fn_14018fef0(COceanScene* pThis); // 0x14018fef0
void fn_14018ffc0(COceanScene* pThis); // 0x14018ffc0
void fn_1401906c0(COceanScene* pThis, BOOL bSameDay); // 0x1401906c0
BOOL fn_140190ac0(COceanScene* pThis); // 0x140190ac0
BOOL fn_140190af0(void* pThis, int nX, int nY, int nMapIdx); // 0x140190af0
BOOL fn_140190c20(C3DMapData* pThis, const POINT& rMouse); // 0x140190c20
void fn_140191110(COceanScene* pThis, int nParam); // 0x140191110
BOOL fn_140191b90(C3DMapData* pThis, const POINT& rMouse); // 0x140191b90
BOOL fn_140192070(C3DMapData* pThis, const POINT& rMouse); // 0x140192070
void fn_140192470(COceanScene* pThis); // 0x140192470
void fn_140192ca0(COceanScene* pThis, BOOL bNear); // 0x140192ca0
void fn_140192e90(COceanScene* pThis); // 0x140192e90
void fn_140193000(COceanScene* pThis); // 0x140193000
void fn_140193310(CEffectSprite* pThis); // 0x140193310
void fn_1401935a0(CMapView* pThis); // 0x1401935a0
void fn_1401936a0(CIntoBattleView* pThis, CObject* pObj); // 0x1401936a0
void fn_140193a20(COceanScene* pThis, CMobileShip* pShip); // 0x140193a20
void fn_140193b90(CIntoBattleView* pThis, CObject* pObj); // 0x140193b90
void fn_140193ef0(CInfoSurface* pThis, int eTown); // 0x140193ef0
void fn_140193f30(CInfoSurface* pThis, int eVillage); // 0x140193f30
void fn_140193f70(CMobileShip* pShip); // 0x140193f70
BOOL fn_140194be0(CIntoBattleView* pThis, C3DMapData* pMapData); // 0x140194be0
void fn_1401968e0(CMobileShipInfo* pThis); // 0x1401968e0
BOOL fn_140196b00(COceanScene* pThis); // 0x140196b00
BOOL fn_140198a60(COceanStillSprite* pThis, CSurface* pSurf); // 0x140198a60
BOOL fn_140198c50(COceanStillSprite* pThis, const char* pszFile, int nIdx); // 0x140198c50
BOOL fn_1401997a0(CPauseSprite* pThis, const RECT& rc); // 0x1401997a0
BOOL fn_140199ac0(CRightFrameSprite* pThis, const RECT& rc); // 0x140199ac0
BOOL fn_14019a400(CSearchCircleSolidSprite* pThis, const RECT& rc); // 0x14019a400
BOOL fn_14019a490(CShipSprite* pThis, const RECT& rc); // 0x14019a490
BOOL fn_14019a6f0(CShipStateSprite* pThis, const RECT& rc); // 0x14019a6f0
BOOL fn_14019a8a0(CSkySprite* pThis, const RECT& rc); // 0x14019a8a0
BOOL fn_14019aa50(CWheelSprite* pThis, const RECT& rc); // 0x14019aa50
BOOL fn_14019acd0(CWheelView* pThis, const RECT& rc, int nId, CView* pParent); // 0x14019acd0
void fn_14019ad60(CMobileShip* pShip); // 0x14019ad60
void fn_14019b050(COceanScene* pThis); // 0x14019b050
void fn_14019b100(void* pThis, int nBit); // 0x14019b100
void fn_14019b270(CEffectSprite* pThis); // 0x14019b270
void fn_14019b310(CFrameInfoSprite* pThis); // 0x14019b310
void fn_14019b3e0(CFrameSprite* pThis); // 0x14019b3e0
void fn_14019b730(CMapSolidSprite* pThis); // 0x14019b730
void fn_14019cbb0(COceanStillSprite* pThis); // 0x14019cbb0
void fn_14019cc90(CPauseSprite* pThis); // 0x14019cc90
void fn_14019cd70(CRightFrameSprite* pThis); // 0x14019cd70
void fn_14019d0a0(CSearchCircleSolidSprite* pThis); // 0x14019d0a0
void fn_14019d0e0(CShipSprite* pThis); // 0x14019d0e0
BOOL fn_14019d720(COceanScene* pThis, CMobileShip* pSunk, CMobileShip* pAttacker); // 0x14019d720
int fn_14019ddd0(); // 0x14019ddd0
void fn_14019dee0(); // 0x14019dee0
BOOL fn_14019e370(C3DMapData* self, POINT* pPt); // 0x14019e370
void fn_14019ec90(COceanScene* self, const POINT* pPt); // 0x14019ec90
void fn_1401a2150(CShipSprite* self, CSurfaceBase* pDstSurf, const RECT* pClip); // 0x1401a2150
BOOL fn_1401a5610(COceanScene* self, void* pFleetA, int eForce); // 0x1401a5610
BOOL fn_1401a5af0(COceanScene* self, void* pFleetA, int eFleetA, int eForce, const char* pszDir); // 0x1401a5af0
BOOL fn_1401a72d0(void* self); // 0x1401a72d0
void fn_1401a76b0(CLandTextureSurface* self); // 0x1401a76b0
uint8_t fn_1401a7920(const int& nVal); // 0x1401a7920
uint8_t fn_1401a7960(int nBit); // 0x1401a7960
int fn_1401a83a0(void* self); // 0x1401a83a0
CSurface* fn_1401a83f0(CDrawShipManager* self, int nIdx); // 0x1401a83f0
int fn_1401a8570(CMobileShipInfo* self, int nMax); // 0x1401a8570
int fn_1401a85b0(CMobileShipInfo* self, int nMax); // 0x1401a85b0
#define fn_1401a85f0(p) (reinterpret_cast<const CSurfaceSpriteModelButton*>(p)->GetState())  // 0x1401a85f0 CSurfaceSpriteModelButton::GetState
int fn_1401a8a30(void* self, int nVal); // 0x1401a8a30
void fn_1401a8a80(CLandTextureSurface* self, const POINT* pDest, const POINT* pChip); // 0x1401a8a80
int fn_1401a8e00(const void* self); // 0x1401a8e00
const POINT* fn_1401a8e20(void* self); // 0x1401a8e20
CSurface* fn_1401a8e40(CDrawShipManager* self); // 0x1401a8e40
void* fn_1401a90f0(CDrawShipManager* self); // 0x1401a90f0
int fn_1401a9160(const void* self); // 0x1401a9160
int fn_1401a9190(const void* self); // 0x1401a9190
CSurface* fn_1401a91b0(CDrawShipManager* self, int nIdx); // 0x1401a91b0
BOOL fn_1401a9380(void* self, SP2CloseCombatSide* pOutA, SP2CloseCombatSide* pOutB); // 0x1401a9380
int fn_1401a98b0(CMobileShipInfo* self); // 0x1401a98b0
int fn_1401a9950(const void* self); // 0x1401a9950
int fn_1401a9990(void* self); // 0x1401a9990
int fn_1401a9b00(CMobileShipInfo* self, int nMax); // 0x1401a9b00
int fn_1401a9b80(CMobileShipInfo* self, int nMax); // 0x1401a9b80
const char* fn_1401a9d00(POINT vec); // 0x1401a9d00
const SSimpleVertex* fn_1401a9e40(const C3DMapData* self); // 0x1401a9e40
void fn_1401a9e70(CLandTextureSurface* self, RECT* pOut, const RECT* pDst); // 0x1401a9e70
void fn_1401aa060(COceanTextureSurface* self, RECT* pOut, const RECT* pDst); // 0x1401aa060
int fn_1401aa110(CMobileShipInfo* self); // 0x1401aa110
int fn_1401aa160(CMobileShipInfo* self); // 0x1401aa160
int fn_1401aa200(const void* self); // 0x1401aa200
void* fn_1401aa220(void* self); // 0x1401aa220
int fn_1401aa240(const void* self); // 0x1401aa240
CSurface* fn_1401aa2b0(CDrawShipManager* self, int nIdx); // 0x1401aa2b0
CSurface* fn_1401aa5a0(CShipSurfaceManager* self, int nIdx); // 0x1401aa5a0
int fn_1401aa760(COceanScene* self, int eForce); // 0x1401aa760
int fn_1401aa8f0(const void* self); // 0x1401aa8f0
int fn_1401aa910(const void* self); // 0x1401aa910
int fn_1401aa930(C3DMapData* self); // 0x1401aa930
int fn_1401aa970(void* self); // 0x1401aa970
int fn_1401aaa70(int n); // 0x1401aaa70
int fn_1401aaa90(const void* self); // 0x1401aaa90
CSurface* fn_1401aaab0(CShipSurfaceManager* self, int nIdx); // 0x1401aaab0
int fn_1401aac10(const void* self); // 0x1401aac10
unsigned int fn_1401aac30(void* pShip); // 0x1401aac30
CSurface* fn_1401aaca0(CDrawShipManager* self, int nIdx, int bFlag); // 0x1401aaca0
CSurface* fn_1401aad00(CShipSurfaceManager* self, int nIdx, int bFlag); // 0x1401aad00
BOOL fn_1401ab000(CSurface* pDst, CSurfaceBase* pSrc, const RECT* pRcDst, const RECT* pRcSrc); // 0x1401ab000
int fn_1401ab060(const void* self); // 0x1401ab060
SLocus* fn_1401ab080(void* self, int nIdx); // 0x1401ab080
const POINT* fn_1401ab0e0(void* self); // 0x1401ab0e0
int fn_1401ab160(const void* self); // 0x1401ab160
CMobileShipInfo* fn_1401ab210(CDrawShipManager* self, int eMobileShip); // 0x1401ab210
int fn_1401ab240(int nType); // 0x1401ab240
int fn_1401ab2c0(int nType); // 0x1401ab2c0
void fn_1401ab3c0(RECT* pRc, int nType); // 0x1401ab3c0
ETown fn_1401ab5d0(void* self); // 0x1401ab5d0
void fn_1401ab630(void* self, RECT* pRc); // 0x1401ab630
int fn_1401ab6f0(const void* self); // 0x1401ab6f0
int fn_1401ab710(); // 0x1401ab710
void* fn_1401aba10(); // 0x1401aba10
void* fn_1401aba50(); // 0x1401aba50
int fn_1401aba90(); // 0x1401aba90
void* fn_1401abb20(void* self); // 0x1401abb20
int fn_1401abdd0(void* self); // 0x1401abdd0
int fn_1401ac1a0(void* self); // 0x1401ac1a0
int fn_1401ac510(int a, int b); // 0x1401ac510
int fn_1401ac560(const void* self); // 0x1401ac560
int fn_1401ac580(const void* self); // 0x1401ac580
int fn_1401ac5f0(void* self); // 0x1401ac5f0
int fn_1401ac640(const POINT* pPos); // 0x1401ac640
CShell* fn_1401ac820(void* self, int eShell); // 0x1401ac820
CShellInfo* fn_1401ac850(CDrawShipManager* self, int eShell); // 0x1401ac850
const POINT* fn_1401ac880(const void* self); // 0x1401ac880
CSurface* fn_1401ac8a0(CDrawShipManager* self); // 0x1401ac8a0
int fn_1401aca20(void* pShip); // 0x1401aca20
int fn_1401acac0(const void* self); // 0x1401acac0
const POINT* fn_1401acae0(const void* self); // 0x1401acae0
CSurface* fn_1401acb00(const void* self); // 0x1401acb00
int fn_1401acb20(int nGrade); // 0x1401acb20
int fn_1401acb80(const void* self); // 0x1401acb80
void* fn_1401acba0(); // 0x1401acba0
const SWorldPos* fn_1401acc20(const void* self, int nIdx); // 0x1401acc20
CSurface* fn_1401acc50(CDrawShipManager* self, int nIdx); // 0x1401acc50
BOOL fn_1401ace00(RECT* pOutRc, int nType, int nDelta); // 0x1401ace00
int fn_1401ad080(int nState, int nSide); // 0x1401ad080
int fn_1401ad150(const void* self); // 0x1401ad150
void* fn_1401ad170(const void* self); // 0x1401ad170
int fn_1401ad190(const C3DMapData* self); // 0x1401ad190
int fn_1401ad1d0(const void* self); // 0x1401ad1d0
int fn_1401ad210(void* pShip); // 0x1401ad210
int fn_1401ad270(void* pShip); // 0x1401ad270
int fn_1401ad2d0(CDrawShipManager* self); // 0x1401ad2d0
int fn_1401ad320(CDrawShipManager* self); // 0x1401ad320
POINT fn_1401ad370(const POINT* pA, const POINT* pB); // 0x1401ad370
const char* fn_1401ad480(); // 0x1401ad480
int fn_1401ad500(const void* self); // 0x1401ad500
void fn_1401ad520(CMobileShip* pShip); // 0x1401ad520
void fn_1401ad750(); // 0x1401ad750
int& fn_1401ad8e0(int& r); // 0x1401ad8e0
int& fn_1401ad910(int& r); // 0x1401ad910
void fn_1401ad940(COceanScene* self); // 0x1401ad940
void fn_1401ad9c0(COceanScene* self); // 0x1401ad9c0
void fn_1401adb70(COceanScene* self); // 0x1401adb70
BOOL fn_1401ade90(COceanScene* self); // 0x1401ade90
void fn_1401ae0b0(COceanScene* self); // 0x1401ae0b0
BOOL fn_1401ae590(const void* self); // 0x1401ae590
BOOL fn_1401ae5f0(const void* self); // 0x1401ae5f0
BOOL fn_1401ae650(const void* self); // 0x1401ae650
BOOL fn_1401ae730(const void* self); // 0x1401ae730
BOOL fn_1401ae790(const void* self); // 0x1401ae790
BOOL fn_1401ae800(const void* self); // 0x1401ae800
BOOL fn_1401ae870(const void* self); // 0x1401ae870
BOOL fn_1401ae8e0(const void* self); // 0x1401ae8e0
BOOL fn_1401ae900(CMobileShip* self); // 0x1401ae900
BOOL fn_1401ae950(int nType); // 0x1401ae950
BOOL fn_1401ae9a0(const void* self); // 0x1401ae9a0
BOOL fn_1401aea40(CMobileShip* self); // 0x1401aea40
BOOL fn_1401aea90(int nType); // 0x1401aea90
BOOL fn_1401aeae0(void* self); // 0x1401aeae0
BOOL fn_1401aeb40(void* self); // 0x1401aeb40
BOOL fn_1401aec00(int nType); // 0x1401aec00
BOOL fn_1401aec50(BOOL a, BOOL b); // 0x1401aec50
BOOL fn_1401aecc0(const COceanScene* self, int nBit); // 0x1401aecc0
BOOL fn_1401aed30(POINT pt); // 0x1401aed30
BOOL fn_1401aeda0(const void* self, int nType); // 0x1401aeda0
BOOL fn_1401aee00(const void* self); // 0x1401aee00
BOOL fn_1401aee70(const void* self); // 0x1401aee70
void fn_1401aeed0(COceanScene* self, int nType); // 0x1401aeed0
BOOL fn_1401af610(C3DMapData* self, POINT* pPt); // 0x1401af610
int fn_1401af6f0(void* self, SOceanFloat2* pPt, float* pRhw, float* pScale); // 0x1401af6f0
SOceanMatrix* fn_1401af760(SOceanMatrix* pOut, SOceanMatrix* pM1, SOceanMatrix* pM2); // 0x1401af760
void fn_1401af890(); // 0x1401af890
uint8_t fn_1401afb00(int nBit); // 0x1401afb00
void fn_1401afb90(CWheelView* self, const POINT* pPt); // 0x1401afb90
void fn_1401afd10(COceanScene* self); // 0x1401afd10
void fn_1401affc0(COceanScene* self); // 0x1401affc0
void fn_1401b0270(COceanScene* self); // 0x1401b0270
BOOL fn_1401b0ef0(COceanScene* self); // 0x1401b0ef0
void fn_1401b1310(COceanScene* self); // 0x1401b1310
void fn_1401b1330(void* self); // 0x1401b1330
void fn_1401b1360(); // 0x1401b1360
void fn_1401b1510(COceanScene* self); // 0x1401b1510
void fn_1401b20f0(COceanScene* self); // 0x1401b20f0
uint8_t fn_1401b22c0(int nBit); // 0x1401b22c0
BOOL fn_1401b2c30(COceanScene* self, const DWORD* pKey); // 0x1401b2c30
BOOL fn_1401b2cb0(COceanScene* self, BOOL bArg); // 0x1401b2cb0
BOOL fn_1401b3250(COceanScene* self); // 0x1401b3250
int fn_1401b38a0(int nBit); // 0x1401b38a0
DWORD fn_1401b38f0(uint8_t r, uint8_t g, uint8_t b); // 0x1401b38f0
void fn_1401b40a0(CSkySprite* self); // 0x1401b40a0
void fn_1401b40c0(COceanSurface* self); // 0x1401b40c0
void fn_1401b40e0(CMobileShipElement* self); // 0x1401b40e0
void fn_1401b4210(CMobileShipElement* self); // 0x1401b4210
void fn_1401b4230(COceanScene* self, int nResult, int bFlag); // 0x1401b4230
int fn_1401b4600(COceanScene* self, int nBit); // 0x1401b4600
void fn_1401b4d10(COceanScene* self); // 0x1401b4d10
int fn_1401b5680(COceanScene* self, BOOL bCheckEnter); // 0x1401b5680
int fn_1401b5a10(BOOL bCheckEnter); // 0x1401b5a10
int fn_1401b5dd0(const uint8_t* self); // 0x1401b5dd0
BOOL fn_1401b5df0(C3DMapData* self, int nAngle); // 0x1401b5df0
void fn_1401b6cb0(CFrameInfoSprite* self, CMobileShip* pShip); // 0x1401b6cb0
void fn_1401b6e20(CRightFrameSprite* self, int nVal); // 0x1401b6e20
void fn_1401b6eb0(SMobileFleet* self, int nVal); // 0x1401b6eb0
void fn_1401b6f50(CCatchedShipArray* self, void* pFleet, EFleetShip eStart); // 0x1401b6f50
void fn_1401b7030(POINT* self, int x, int y); // 0x1401b7030
void fn_1401b7070(CMapView* self, int nIdx, int nDmg); // 0x1401b7070
void fn_1401b7290(CMobileShipElement* self, int nVal); // 0x1401b7290
BOOL fn_1401b7380(C3DMapData* self, int nVal); // 0x1401b7380
void fn_1401b7430(CMobileShip* self, const POINT& pt); // 0x1401b7430
void fn_1401b7a00(CMapView* self, int nIdx, const POINT* pVec); // 0x1401b7a00
void fn_1401b7bb0(CCatchedShipArray* self, CMobileShip* pShip); // 0x1401b7bb0
void fn_1401b7d30(CPauseSprite* self, int nVal); // 0x1401b7d30
void fn_1401b7e20(CInfoSurface* self, const POINT& pt); // 0x1401b7e20
void fn_1401b7e50(const CAngle& cShipAngle, const CAngle& cWindAngle); // 0x1401b7e50
void fn_1401b8220(CMapView* self, int nIdx); // 0x1401b8220
void fn_1401b8760(COceanScene* self, int nCount, int nDir); // 0x1401b8760
void fn_1401b88e0(CSpeedBarSprite* self, int nSpeed); // 0x1401b88e0
void fn_1401b8eb0(CSkySprite* self); // 0x1401b8eb0
void fn_1401b9880(void* pObj); // 0x1401b9880
void fn_1401b98e0(SSimpleVertex* self, float x, float y, float u, float v); // 0x1401b98e0
void fn_1401ba4a0(COceanScene* self, const CAngle& cAngle); // 0x1401ba4a0
void fn_1401ba650(void* self, int nVal); // 0x1401ba650
void fn_1401bb620(COceanScene* self); // 0x1401bb620
void fn_1401bcc40(COceanScene* self); // 0x1401bcc40
BOOL fn_1401bd3a0(void* pGun, CMobileShip* pShip, const CPoint& ptTarget); // 0x1401bd3a0
void fn_1401bdac0(CMapView* self, int nDx); // 0x1401bdac0
BOOL fn_1401bdb10(BOOL bShown, int nPost); // 0x1401bdb10
void fn_1401bdd70(CMapView* self); // 0x1401bdd70
void fn_1401be330(int nLoss); // 0x1401be330
BOOL fn_1401be5e0(void* pGun, const CPoint& ptTarget); // 0x1401be5e0
void fn_1401be930(COceanScene* self, const CAngle& ang); // 0x1401be930
void fn_1401beae0(CShipStateSprite* self, const CAngle& rTargetAngle); // 0x1401beae0
BOOL fn_1401bf710(CInfoSurface* self); // 0x1401bf710
void fn_1401c23e0(CMapView* self); // 0x1401c23e0
void fn_1401c3280(COceanScene* self); // 0x1401c3280
BOOL fn_1401c3c70(CDrawShipManager* self); // 0x1401c3c70
void fn_1401c3fc0(CShipStateSprite* self); // 0x1401c3fc0
void fn_1401c4570(); // 0x1401c4570
void fn_1401c45a0(); // 0x1401c45a0
void fn_1401c46a0(); // 0x1401c46a0
void fn_1401c47f0(); // 0x1401c47f0
void fn_1401c48b0(); // 0x1401c48b0
void fn_1401c49a0(); // 0x1401c49a0
void fn_1401c4ae0(COceanScene* self, int nType); // 0x1401c4ae0
void fn_1401c5610(COceanScene* self, CTown* pTown); // 0x1401c5610
SOceanMatrix __vectorcall fn_1401c5d80(SOceanMatrix M1, const SOceanMatrix& M2); // 0x1401c5d80
BOOL fn_1401c6900(COceanScene* self); // 0x1401c6900

// === INTERNAL_FWD_DECLS_END ===

// === CANONICAL_GLOBALS_BEGIN ===
class CDisplayManager;
class CDInputManager;
class CEvent;
class CDk4Game;
class CSystemData;
class COldMapManager;
class CSound;
class CRingStringBuffer;
class CViewManager;

struct SMesId {
    int m_anMsg[10];
};

extern CConfig g_Config;
extern CDisplayManager g_DisplayManager;
extern CInputManager g_DInputManager;
extern CEvent g_Event;
extern CDk4Game g_Dk4Game;
extern CSystemData g_SystemData;
extern COldMapManager g_OldMap;
extern CSound g_Sound;
extern CRingStringBuffer g_RingStringBuffer;
extern CViewManager g_ViewManager;

extern const SMesId g_Mes_14055e9a0;
extern const SMesId g_Mes_14055ef28;
extern const SMesId g_Mes_14055ef50;

// === CANONICAL_GLOBALS_END ===


// === P1_DECLS_BEGIN ===
struct SLocus {
    uint8_t   m_byAngle; // +0x00
    uint8_t   m_pad01[3];
    SWorldPos m_Pos;     // +0x04..+0x0B
};
static_assert(sizeof(SLocus) == 0x0C, "SLocus size must be 0x0C");

struct SP1MesArgs {
    const SMesId* pMes;
    const void* pArg1;
    const void* pArg2;
};
static const SMesId p1_g_Mes_14055fc80 = { { 1757, 1758, 1759, -1, 1760, 1761, 1762, 1763, -1, 0 } };
static const SMesId p1_g_Mes_1405601f8 = { { 2061, 2062, 2063, 2064, 2065, 2066, 2067, 2068, -1, 0 } };
static const SMesId p1_g_Mes_140560220 = { { 2069, 2070, 2071, 2072, 2073, 2074, 2075, 2076, -1, 0 } };
static const SMesId p1_g_Mes_1405604b8 = { { 2197, -1, 2198, -1, 2199, 2200, 2201, 2202, -1, 0 } };
static const SMesId p1_g_Mes_1405604e0 = { { 2203, -1, 2204, -1, -1, 2205, 2206, 2207, 2208, 0 } };
static const SMesId p1_g_Mes_1405605f8 = { { 2252, 2253, 2254, 2255, 2256, 2257, 2258, -1, 2259, 0 } };

CAngle fn_14018e2b0(CMobileShip* pShip); // 0x14018e2b0


                                      // GetPlayerFleet
                                  // GetPlayerFleetData
                               // GetTexRefCount
                 // GetResult
                        // ClearShipInfo
         // SetCatchedShips
                 // GetWinnerForce
               // AddCatchedShip
CAngle* p1_ext_1401a9ca0(void* pMS, CAngle* pOut);                       // GetShipAngle
SWorldPos* p1_ext_1401ab0b0(void* pMS, SWorldPos* pOut);                       // GetShipPos
                                     // IsArrivedTown
                                      // GetDestTown
                                       // ResetOceanScroll
                                                  // GetCurTown
                                       // GetParam0
void p1_ext_14018e940(COceanScene* pScene, int nA, int nB, int nC);      // StartAutoMove
                   // ChangeOceanMode
                                     // IsMoving
               // UpdateWindEffect
                  // SetShipPos
               // SetShipAngle
                              // ScrollOceanX
         // SetShipMoveVec
// UpdateWheelAngle
                                   // GetMaxSpeed
                        // SetSpeed
                           // SetAIState
                                           // GetTurnRate
                                      // IsShipFlag1
                                      // IsShipFlag2
                                       // GetShipVal1
                                       // GetShipVal2
                                       // GetSailPower
                                       // GetRowPower
BOOL p1_ext_140183d90(COceanMapData* pMap, const SPoint& rPos);          // COceanMapData::IsLandPos
                                         // GetTargetMode
                                         // GetAIMode
 // CreateStill
                                         // AddActionTime
                           // DestroyStill
                          // HideShipInfo
                                        // IsEventBattle
                            // SetBattleTown
                              // ResetBattleUI
                   // ShowDamageNum
                              // OnStartBattleScene
               // UpdateBattleSky
                                       // RefreshShipInfo1
                                       // RefreshShipInfo2
                                       // ClearBattleMSE
                          // GetShell
                                       // ClearEffects
CAngle fn_14018e2b0(CMobileShip* pShip);
BOOL fn_14018e940(COceanScene* pThis, int eFleetTarget, int eTown, const SP1MesArgs* pMes);
void fn_14018f540(COceanScene* pThis, int nReason);

static const SMesId p1_g_Mes_140560870 = { { 2373, 2374, 2375, 2376, 2377, 2378, 2379, -1, 2380, 0 } };












static const SMesId p1_g_Mes_14055efa0 = { { 685, 686, 687, 688, 689, 690, 691, 692, 693, 0 } };
static const SMesId p1_g_Mes_14055efc8 = { { 694, -1, 695, 696, 697, 698, 699, 700, -1, 0 } };
static const SMesId p1_g_Mes_14055ffa0 = { { 1937, 1938, 1939, 1940, 1941, 1942, 1943, 1944, 1945, 0 } };
static const SMesId p1_g_Mes_1405600e0 = { { 2001, 2002, 2003, 2004, 2005, 2006, 2007, 2008, -1, 0 } };
static const SMesId p1_g_Mes_140560108 = { { 2009, 2010, 2011, 2012, 2013, 2014, 2015, 2016, -1, 0 } };
static const SMesId p1_g_Mes_140560f00 = { { 2650, -1, 2651, -1, 2652, 2653, 2654, 2655, -1, 0 } };
static const SMesId p1_g_Mes_140560f50 = { { 2663, -1, -1, -1, -1, 2664, 2665, 2666, -1, 0 } };
















static const SMesId p1_g_Mes_14055f8d0 = { { 1536, 1537, 1538, 1539, 1540, 1541, 1542, 1543, -1, 0 } };
static const SMesId p1_g_Mes_14055fbe0 = { { 1728, 1729, 1730, 1731, 1732, 1733, 1734, 1735, -1, 0 } };
static const SMesId p1_g_Mes_14055fc08 = { { 1736, -1, 1737, 1738, 1739, 1740, 1741, 1742, -1, 0 } };
static const SMesId p1_g_Mes_14055fc30 = { { 1743, 1744, 1745, 1746, 1747, 1748, 1749, 1750, -1, 0 } };
static const SMesId p1_g_Mes_14055ffc8 = { { 1946, 1947, 1948, 1949, 1950, 1951, 1952, 1953, -1, 0 } };
static const SMesId p1_g_Mes_140560180 = { { 2034, 2035, 2036, 2037, 2038, 2039, 2040, 2041, -1, 0 } };
static const SMesId p1_g_Mes_1405602e8 = { { 2110, 2111, 2112, 2113, 2114, 2115, 2116, 2117, 2118, 0 } };
static const SMesId p1_g_Mes_140560350 = { { 2134, 2135, 2136, 2137, 2138, 2139, 2140, 2141, -1, 0 } };


BOOL fn_14018e790(void* pWorld, int eFleet, int nArg);
void fn_14018fa70(CFrameInfoSprite* pThis, CMobileShip* pShip);
BOOL fn_14018fad0(CInfoSurface* pThis, CMobileShip* pShip);
BOOL fn_14018fd00(C3DMapData* pThis);
BOOL fn_140191aa0(CMobileShip* pShip);
void fn_140193480(CDamageDisplay* pThis);
void fn_1401934b0(CDrawShipManager* pThis);
void fn_1401935f0(CMobileShipInfo* pThis);
void fn_140193670(CShellInfo* pThis);














void fn_1401898f0(CMapSolidSprite* pThis, void* pA, void* pB);
BOOL fn_140194400(CEffectSprite* pThis, const RECT& rc);
BOOL fn_140195900(CLandTextureSurface* pThis, const CSize* pSize, void* pArg);
BOOL fn_140195be0(CMapSolidSprite* pThis, const RECT& rc, void* pArg);
static const SIZE p1_g_SizeShipIcon = { 24, 24 };
















void fn_14018a640(COceanScene* pThis, BOOL bArg);
BOOL fn_1401944f0(CFrameInfoSprite* pThis, const RECT& rc);
BOOL fn_1401962a0(CMapView* pThis, const RECT& rc, int nId, CView* pParent, void* pArg);

static const SMesId p1_g_Mes_140560068 = { { 1976, 1977, 1978, 1979, 1980, 1981, 1982, 1983, -1, 0 } };
static const SMesId p1_g_Mes_140560040 = { { 1967, 1968, 1969, 1970, 1971, 1972, 1973, 1974, 1975, 0 } };

void fn_14019b170(CCloudData* pThis);
void fn_14019b270(CEffectSprite* pThis);
void fn_14019b310(CFrameInfoSprite* pThis);
void fn_14019b730(CMapSolidSprite* pThis);
void fn_14019cbb0(COceanStillSprite* pThis);
void fn_14019cc90(CPauseSprite* pThis);
void fn_14019cd70(CRightFrameSprite* pThis);
void fn_14019d0a0(CSearchCircleSolidSprite* pThis);
void fn_14019d0e0(CShipSprite* pThis);
void fn_14019d1b0(CShipStateSprite* pThis);
void fn_14019d280(CSkySprite* pThis);
void fn_14019d4b0(CSpeedBarSprite* pThis);
void fn_14019d580(CWheelSprite* pThis);
void fn_14019db60(CMobileShip* pShip);
// === P1_DECLS_END ===

// ============================================================================
// Part 1: [137..262] (0x140189860..0x14019db60)
// ============================================================================

// FUNCTION: DK4HD 0x140189860
void fn_140189860(int nDelta) {
    if (nDelta != 0) {
        fn_1400ea860(((CFleet*)(fn_1401aba10())), nDelta);
        if (nDelta > 0) {
            ShowNarrationMessageId(0x147, ((const char*)(LongToString(nDelta))));
        } else {
            ShowNarrationMessageId(0x148, ((const char*)(LongToString(-nDelta))));
        }
    }
}

// FUNCTION: DK4HD 0x1401898f0
void fn_1401898f0(CMapSolidSprite* pThis, void* pA, void* pB) {
    pThis->m_p78 = pA;
    pThis->m_p70 = pB;
}

// FUNCTION: DK4HD 0x140189930
void C3DMapData::ReleaseTexArray(SMeshDrawParam* pMesh) {
    void* p0 = pMesh->pVertexShader;
    pMesh->pVertexShader = NULL;
    void* p1 = pMesh->pVB0;
    pMesh->pVB0 = NULL;
    void* p2 = pMesh->pVB1;
    pMesh->pVB1 = NULL;
    void* p3 = pMesh->pPixelShader;
    pMesh->pPixelShader = NULL;
    if (p0 != NULL) {
        ((CRenderQueue*)(((void*)(GetRenderQueue()))))->AddReleaseSurface((CKtglTexture*)(p0));
    }
    if (p1 != NULL) {
        ((CRenderQueue*)(((void*)(GetRenderQueue()))))->AddReleaseSurface((CKtglTexture*)(p1));
    }
    if (p2 != NULL) {
        ((CRenderQueue*)(((void*)(GetRenderQueue()))))->AddReleaseSurface((CKtglTexture*)(p2));
    }
    if (p3 != NULL) {
        if (static_cast<unsigned int>(fn_1401ac580((const void*)(p3))) > 1) {
            if (p3 != NULL) {
                ((CKtglRefObject*)(p3))->Release();
                p3 = NULL;
            }
        } else {
            ((CRenderQueue*)(((void*)(GetRenderQueue()))))->AddReleaseSurface((CKtglTexture*)(p3));
        }
    }
}

// FUNCTION: DK4HD 0x140189aa0
void fn_140189aa0(void* pFleet) {
    ((CTownNavigator*)(fn_1400f4f40(pFleet)))->AdvanceRoute();
}

// FUNCTION: DK4HD 0x140189af0
void fn_140189af0(COceanScene* pThis, const CAfterBattleSituation& rSit, CCatchedShipArray rCatched) {
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid()) {
            void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
            if (pFleet != NULL) {
                for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                    CMobileShip* pMS = ((CMobileShip*)(((CFleet*)pFleet)->GetMobileShip(eFleetShip)));
                    if (pMS != NULL && pMS->IsValid()) {
                        switch (pMS->GetMode()) {
                        case 4:
                            if (((SMobileFleet*)pMF)->GetSide() == 1) {
                                if (fn_1401a8e00((const void*)(&rSit)) != 1) {
                                    if (pMS->GetCrew() == 0) {
                                        pMS->SetCrew(1);
                                    }
                                    ((CMobileShip*)(pMS))->ResetBattleState();
                                } else {
                                    fn_14018fa70((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pMS));
                                    ((CFleet*)pFleet)->RemoveShip(eFleetShip);
                                }
                            } else {
                                if (fn_1401a8e00((const void*)(&rSit)) != 0) {
                                    if (pMS->GetCrew() == 0) {
                                        pMS->SetCrew(1);
                                    }
                                    ((CMobileShip*)(pMS))->ResetBattleState();
                                } else {
                                    fn_14018fa70((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pMS));
                                    ((CFleet*)pFleet)->RemoveShip(eFleetShip);
                                }
                            }
                            break;
                        case 5:
                            fn_14018fa70((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pMS));
                            ((CFleet*)pFleet)->RemoveShip(eFleetShip);
                            break;
                        default:
                            if (pMS->GetCrew() == 0) {
                                pMS->SetCrew(1);
                            }
                            if (pMS->GetDurability() == 0) {
                                pMS->SetDurability(1);
                            }
                            ((CMobileShip*)(pMS))->ResetBattleState();
                            break;
                        }
                    }
                }
                int eForce = ((CFleet*)pFleet)->GetForceID();
                int nSide = ((SMobileFleet*)pMF)->GetSide();
                fn_140101900(((void*)(GetFleetElement())), eMobileFleet);
                if (((const CFleet*)(pFleet))->GetFlagshipId() == 0xD0 && !fn_1400ece90(pFleet)) {
                    ((CFleet*)pFleet)->Dissolve(0);
                } else {
                    int nShips = ((CFleet*)pFleet)->CompactShips();
                    if (eForce != 0x1A) {
                        if (nSide == 1) {
                            if (fn_1401a8e00((const void*)(&rSit)) == 1) {
                                fn_1400edb60(pFleet);
                            }
                        } else {
                            if (fn_1401a8e00((const void*)(&rSit)) == 0) {
                                fn_1400edb60(pFleet);
                            }
                        }
                    } else if (nSide == 2 && fn_1401a8e00((const void*)(&rSit)) == 1) {
                        fn_1401b6f50((CCatchedShipArray*)(&rCatched), pFleet, (EFleetShip)(nShips));
                    }
                }
                if (eForce != 0x1A && ((CForce*)GetForce(eForce))->IsValid() && nSide == 2) {
                    switch (fn_1401a8e00((const void*)(&rSit))) {
                    case 0:
                        if (eForce != 0x1A) {
                            ((CTownElement*)(((void*)(GetTownElement()))))->DecreaseShareByBattleArea((EForce)(eForce), (const SPoint*)(&(((CFleet*)(fn_1401aba10()))->GetPos())), (EForce)(fn_1401aa200((const void*)(&rSit))));
                        }
                        ((CForceElement*)(((void*)(GetForceElement()))))->AddPowerByBattle((EForce)(fn_1401aa200((const void*)(&rSit))), (EForce)(eForce));
                        break;
                    case 1:
                        if (fn_1401aa200((const void*)(&rSit)) != 0x1A) {
                            ((CTownElement*)(((void*)(GetTownElement()))))->DecreaseShareByBattleArea((EForce)(fn_1401aa200((const void*)(&rSit))), (const SPoint*)(&(((CFleet*)(fn_1401aba10()))->GetPos())), (EForce)(eForce));
                        }
                        ((CForceElement*)(((void*)(GetForceElement()))))->AddPowerByBattle((EForce)(eForce), (EForce)(fn_1401aa200((const void*)(&rSit))));
                        break;
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14018a1d0
BOOL fn_14018a1d0(COceanScene* pThis, const CAfterBattleSituation& rSit, CCatchedShipArray rCatched, int nCaptureCrew) {
    CFleet* pPlayerFleet = ((CFleet*)(fn_1401aba10()));
    BOOL bNeedDivide = (nCaptureCrew > 0);
    int nTotalCrew = nCaptureCrew;
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CMobileShip* pMS = ((CMobileShip*)(pPlayerFleet->GetMobileShip(eFleetShip)));
        if (pMS != NULL && pMS->IsValid()) {
            switch (pMS->GetMode()) {
            case 4:
                if (fn_1401a8e00((const void*)(&rSit)) != 1) {
                    ((CMobileShip*)(pMS))->ResetBattleState();
                    bNeedDivide = TRUE;
                } else {
                    fn_1401b7bb0(&rCatched, (CMobileShip*)(pMS));
                    fn_14018fa70((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pMS));
                    pPlayerFleet->RemoveShip(eFleetShip);
                    pMS = NULL;
                }
                break;
            case 5:
                fn_14018fa70((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pMS));
                pPlayerFleet->RemoveShip(eFleetShip);
                pMS = NULL;
                break;
            default:
                if (pMS->GetCrew() == 0) {
                    if (fn_1401a8e00((const void*)(&rSit)) != 1) {
                        ((CMobileShip*)(pMS))->ResetBattleState();
                        bNeedDivide = TRUE;
                    } else {
                        fn_1401b7bb0(&rCatched, (CMobileShip*)(pMS));
                        fn_14018fa70((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pMS));
                        pPlayerFleet->RemoveShip(eFleetShip);
                        pMS = NULL;
                    }
                } else {
                    ((CMobileShip*)(pMS))->ResetBattleState();
                }
                break;
            }
            if (pMS != NULL) {
                nTotalCrew += pMS->GetCrew();
            }
        }
    }
    if (nTotalCrew == 0 || (((const CFleet*)(pPlayerFleet))->GetFlagshipId() == 0xD0 && !fn_1400ece90(pPlayerFleet))) {
        pPlayerFleet->Dissolve(0);
        return FALSE;
    } else {
        pPlayerFleet->CompactShips();
        if (bNeedDivide) {
            DivideCrew(nCaptureCrew, 0x191);
        }
        CMobileShip* pFlagShip = ((CMobileShip*)(pPlayerFleet->GetMobileShip(0)));
        fn_1400fe1b0(pPlayerFleet, (*(const SPoint*)(&(pFlagShip->GetPos()))));
        SLocus sLocus;
        sLocus.m_byAngle = (uint8_t)((const CMobileShip*)pFlagShip)->GetAngle().Get();
        sLocus.m_Pos = (*(const SWorldPos*)&((const CMobileShip*)pFlagShip)->GetMicroPos());
        ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->SetAllLocus((EMobileFleet)(0), sLocus);
        return TRUE;
    }
}

// FUNCTION: DK4HD 0x14018a640
void fn_14018a640(COceanScene* pThis, BOOL bDisable) {
    RECT rc;
    if (!bDisable) {
        BOOL bHasRowShip = FALSE;
        CFleet* pPlayerFleet = ((CFleet*)(fn_1401aba10()));
        for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
            CShip* pShip = ((CFleet*)(pPlayerFleet))->GetShip((EFleetShip)(eFleetShip));
            if (pShip != NULL && pShip->IsValid()) {
                switch (pShip->GetFigureHead()) {
                case 0:
                    bHasRowShip = TRUE;
                    goto L_CheckRowShipDone;
                }
            }
        }
    L_CheckRowShipDone:
        if (bHasRowShip) {
            pThis->m_p150 = new CStandardGraphicalButton();
            Ocean_SetRectValues(*(&rc), 0x5CA, 0x336, 0x674, 0x37A);
            rc = ScaleRect(rc, TRUE);
            if (!((CStandardGraphicalButton*)pThis->m_p150)->Create(
                    0x12C, rc, 0x0B, (CView*)pThis, "InfoBox.dk4", 0x47,
                    "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE)) {
                delete (CStandardGraphicalButton*)pThis->m_p150;
                pThis->m_p150 = NULL;
                return;
            }
            ((CStandardGraphicalButton*)pThis->m_p150)->Open();

            pThis->m_p158 = new CStandardGraphicalButton();
            Ocean_SetRectValues(*(&rc), 0x674, 0x336, 0x71E, 0x37A);
            rc = ScaleRect(rc, TRUE);
            if (!((CStandardGraphicalButton*)pThis->m_p158)->Create(
                    0x12C, rc, 0x0C, (CView*)pThis, "InfoBox.dk4", 0x47,
                    "\x8d\x82\x91\xac\x88\xda\x93\xae\x82\xd6", TRUE, NULL, FALSE)) {
                delete (CStandardGraphicalButton*)pThis->m_p158;
                pThis->m_p158 = NULL;
                return;
            }
            ((CStandardGraphicalButton*)pThis->m_p158)->Open();

            pThis->m_p160 = new CStandardGraphicalButton();
            Ocean_SetRectValues(*(&rc), 0x674, 0x336, 0x71E, 0x37A);
            rc = ScaleRect(rc, TRUE);
            if (!((CStandardGraphicalButton*)pThis->m_p160)->Create(
                    0x12C, rc, 0x0C, (CView*)pThis, "InfoBox.dk4", 0x47,
                    "\x92\xca\x8f\xed\x88\xda\x93\xae\x82\xd6", TRUE, NULL, FALSE)) {
                delete (CStandardGraphicalButton*)pThis->m_p160;
                pThis->m_p160 = NULL;
                return;
            }
        } else {
            pThis->m_p150 = new CStandardGraphicalButton();
            Ocean_SetRectValues(*(&rc), 0x5D9, 0x336, 0x711, 0x37A);
            rc = ScaleRect(rc, TRUE);
            if (!((CStandardGraphicalButton*)pThis->m_p150)->Create(
                    0x12C, rc, 0x0B, (CView*)pThis, "InfoBox.dk4", 0x44,
                    "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE)) {
                delete (CStandardGraphicalButton*)pThis->m_p150;
                pThis->m_p150 = NULL;
                return;
            }
            ((CStandardGraphicalButton*)pThis->m_p150)->Open();
        }
    }
    int i;
    for (i = 0; i < 2; i++) {
        ((CSurfaceSpriteModelButton*)(pThis->m_ap120[i]))->SetEnabled(bDisable);
    }
    for (i = 0; i < 4; i++) {
        if (bDisable) {
            ((CStandardGraphicalButton*)pThis->m_ap130[i])->Open();
        } else {
            ((CStandardGraphicalButton*)pThis->m_ap130[i])->Close();
        }
    }
    if (bDisable) {
        if (pThis->m_p150 != NULL) {
            ((CStandardGraphicalButton*)pThis->m_p150)->Release();
            delete (CStandardGraphicalButton*)pThis->m_p150;
            pThis->m_p150 = NULL;
        }
        if (pThis->m_p158 != NULL) {
            ((CStandardGraphicalButton*)pThis->m_p158)->Release();
            delete (CStandardGraphicalButton*)pThis->m_p158;
            pThis->m_p158 = NULL;
        }
        if (pThis->m_p160 != NULL) {
            ((CStandardGraphicalButton*)pThis->m_p160)->Release();
            delete (CStandardGraphicalButton*)pThis->m_p160;
            pThis->m_p160 = NULL;
        }
        pThis->SetMode(2, 0);
    }
}

// FUNCTION: DK4HD 0x14018b8f0
void fn_14018b8f0(int nA, int nB) {
    for (EPerson ePerson = (EPerson)0; ePerson < 0xEB; ++ePerson) {
        void* pPerson = ((void*)(GetPerson(ePerson)));
        if (pPerson != NULL && ((const CPerson*)(pPerson))->IsPlayerForce()) {
            ((CPerson*)(pPerson))->AddExp((unsigned int)(nA), (unsigned int)(nB), FALSE);
        }
    }
}

// FUNCTION: DK4HD 0x14018b9b0
void fn_14018b9b0(int nPost, int nA, int nB) {
    int aePerson[0x1F];
    int nCount = ((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPersons((ECabinKind)(nPost), (EPerson*)(aePerson));
    for (int i = 0; i < nCount; i++) {
        void* pPerson = ((void*)(GetPerson(aePerson[i])));
        ((CPerson*)(pPerson))->AddExp((unsigned int)(nA), (unsigned int)(nB), TRUE);
    }
}

// FUNCTION: DK4HD 0x14018bae0
void fn_14018bae0(int nA, int nB) {
    for (EPerson ePerson = (EPerson)0; ePerson < 0xEB; ++ePerson) {
        void* pPerson = ((void*)(GetPerson(ePerson)));
        if (pPerson != NULL && ((const CPerson*)(pPerson))->IsInPlayerMainFleet()) {
            ((CPerson*)(pPerson))->AddExp((unsigned int)(nA), (unsigned int)(nB), TRUE);
        }
    }
}

// FUNCTION: DK4HD 0x14018bba0
void fn_14018bba0(int nA, int nB) {
    void* pPerson;
    union {
        EShipCabin eCabin;
        EFleetShip eFleetShip;
    };
    for (eCabin = (EShipCabin)0; eCabin < 0x1F; ++eCabin) {
        int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eCabin))));
        if (ePerson != 0xEC) {
            pPerson = ((void*)(GetPerson(ePerson)));
            ((CPerson*)(pPerson))->AddExp((unsigned int)(nA), (unsigned int)(nB), TRUE);
        }
    }
    for (eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CShip* pShip = ((CFleet*)(fn_1401aba10()))->GetShip((EFleetShip)(eFleetShip));
        if (pShip != NULL && pShip->IsValid()) {
            pPerson = ((void*)(((const CShip*)(pShip))->GetCaptain()));
            if (((const CPerson*)(pPerson))->IsInPlayerMainFleet()) {
                ((CPerson*)(pPerson))->AddExp((unsigned int)(nA), (unsigned int)(nB), TRUE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14018bd10
void fn_14018bd10(void (*pfn)(void*)) {
    void* pPerson;
    union {
        EShipCabin eCabin;
        EFleetShip eFleetShip;
    };
    for (eCabin = (EShipCabin)0; eCabin < 0x1F; ++eCabin) {
        int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eCabin))));
        if (ePerson != 0xEC) {
            pPerson = ((void*)(GetPerson(ePerson)));
            pfn(pPerson);
        }
    }
    for (eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CShip* pShip = ((CFleet*)(fn_1401aba10()))->GetShip((EFleetShip)(eFleetShip));
        if (pShip != NULL && pShip->IsValid()) {
            pPerson = ((void*)(((const CShip*)(pShip))->GetCaptain()));
            if (((const CPerson*)(pPerson))->IsInPlayerMainFleet()) {
                pfn(pPerson);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14018be50
void fn_14018be50(void (*pfn)(void*, BOOL*)) {
    BOOL fMessage = FALSE;
    void* pPerson;
    union {
        EShipCabin eCabin;
        EFleetShip eFleetShip;
    };
    for (eCabin = (EShipCabin)0; eCabin < 0x1F; ++eCabin) {
        int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eCabin))));
        if (ePerson != 0xEC) {
            pPerson = ((void*)(GetPerson(ePerson)));
            pfn(pPerson, &fMessage);
        }
    }
    for (eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CShip* pShip = ((CFleet*)(fn_1401aba10()))->GetShip((EFleetShip)(eFleetShip));
        if (pShip != NULL && pShip->IsValid()) {
            pPerson = ((void*)(((const CShip*)(pShip))->GetCaptain()));
            if (((const CPerson*)(pPerson))->IsInPlayerMainFleet()) {
                pfn(pPerson, &fMessage);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14018bfa0
void fn_14018bfa0(COceanScene* pThis, int eShipType) {
    void* pFleet = ((void*)(GetFleet(0x3E)));
    ((CFleet*)(pFleet))->SetFlag(0, 0);
    if (((CFleet*)(pFleet))->GetShip((EFleetShip)(0)) != NULL) {
        ((CFleet*)pFleet)->RemoveShip(0);
    }
    ((CFleet*)pFleet)->AddShip(eShipType, 6);
    SPoint cpt;
    ((COceanMapData*)((char*)pThis + 0x88))->SearchOceanPos(
        *(const POINT*)&((CFleet*)(fn_1401aba10()))->GetPos(), *(POINT*)&cpt, GetCrtRandMod(8), GetCrtRandMod(2) + 1);
    fn_1400fe1b0(pFleet, (*(const SPoint*)(&(cpt))));
}

// FUNCTION: DK4HD 0x14018c100
BOOL fn_14018c100(COceanScene* pThis) {
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    if (fn_1401aeae0(pFleet)) {
        int eTown = (int)fn_1401ab5d0(pFleet);
        fn_1401b9880(pThis->m_pB0);
        if (ShowYesNoPostTable(1, (const int*)(&g_Mes_14055e9a0), Ocean_GetTown(eTown)->GetName())) {
            if (((CScene*)(pThis))->ChangeScene((ESceneTown)(eTown))) {
                return TRUE;
            }
            if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() == 1) {
                fn_14018e940(pThis, ((const SSceneDesc*)(((void*)(&(((const CScene*)(pThis))->GetCurSceneDesc())))))->GetFleet(), fn_1401aba90(), NULL);
            } else {
                *(int32_t*)(pThis->m_data98 + 8) = eTown;
                fn_14018f540(pThis, 5);
            }
        } else {
            *(int32_t*)(pThis->m_data98 + 8) = eTown;
            fn_14018f540(pThis, 5);
        }
    } else if (fn_1401aeb40(pFleet)) {
        int anSupplyAmount[2];
        int nSupply = pFleet->GetSupplies((void*)(anSupplyAmount));
        if (nSupply != 3) {
            char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
            const char* pszName;
            if (anSupplyAmount[0] <= 0 && anSupplyAmount[1] <= 0) {
                wsprintfA(pszBuf, "%s\x82\xc6%s", GetSupplyName(0), GetSupplyName(1));
                pszName = pszBuf;
            } else {
                pszName = GetSupplyName(nSupply);
            }
            fn_1401b9880(pThis->m_pB0);
            ShowPostMessageTable(1, (const int*)(&g_Mes_14055ef50), pszName, "\x8e\xa9\x93\xae\x88\xda\x93\xae");
            *(int32_t*)(pThis->m_data98 + 8) = 0x62;
            fn_14018f540(pThis, 5);
        } else {
            fn_140189aa0(pFleet);
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14018c490
void fn_14018c490(COceanScene* pThis) {
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    CMobileShip* pFlagShip = ((CMobileShip*)(pFleet->GetMobileShip(0)));
    CAngle cShipAngle = ((const CFleet*)pFleet)->GetCourse();
    CAngle cWindAngle(0);
    int iWindVelocity;
    ((const CWorldData*)(((void*)(GetWorldData()))))->GetWind((CAngle*)(&cWindAngle), &iWindVelocity);
    fn_1401b7e50((*(const CAngle*)(&cShipAngle)), (*(const CAngle*)(&cWindAngle)));
    SLocus sLocus = *((const SLocus*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetLocus((EMobileFleet)(0), 0)));
    CPoint posFlagShip = ((const CMobileShip*)pFlagShip)->GetMicroPos();
    SPoint posFleet = ((const CCrustPos*)&pFleet->GetPos())->GetWorldPos();
    sLocus.m_byAngle = (uint8_t)cShipAngle.Get();
    sLocus.m_Pos = *(const SWorldPos*)&posFleet;
    ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->AddLocus((EMobileFleet)(0), sLocus);
    fn_1401b7430((CMobileShip*)(pFlagShip), (*(const POINT*)(&(sLocus.m_Pos))));
    pFlagShip->SetAngle(sLocus.m_byAngle);
    POINT vec = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&(*(const SWorldPos*)&posFlagShip))), (*(const SPoint2D*)(&(posFleet)))))));
    fn_1401bdac0((CMapView*)(pThis->m_pB0), -vec.x);
    fn_1401b7a00((CMapView*)(pThis->m_pB0), ((int)(((const CMobileShip*)(pFlagShip))->GetID())), (const POINT*)(&vec));
    fn_1401ba4a0(pThis, sLocus.m_byAngle);
    int nMax = fn_1401ab160((const void*)(pThis->m_pE8));
    if (AbsCrt(vec.x) > nMax || AbsCrt(vec.y) > nMax) {
        fn_1401b88e0((CSpeedBarSprite*)(pThis->m_pE8), nMax);
    } else {
        fn_1401b88e0((CSpeedBarSprite*)(pThis->m_pE8), ((int)(IntSqrtScaled((unsigned int)(vec.x * vec.x + vec.y * vec.y), (unsigned int)(1)))));
    }
    ((CSprite*)pThis->m_pD8)->Invalidate();
}

// FUNCTION: DK4HD 0x14018c870
int fn_14018c870(const uint8_t* pThis) {
    return *pThis;
}

// FUNCTION: DK4HD 0x14018c890
uint8_t fn_14018c890(const uint8_t* pThis) {
    return *pThis;
}

// FUNCTION: DK4HD 0x14018c8b0
CAngle fn_14018c8b0(CMobileShip* pShip, CFleet* pFleet) {
    SPoint2D sMVector = GetWorldDelta((*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()), (*(const SPoint2D*)&(((const CCrustPos*)&pFleet->GetPos())->GetWorldPos())));
    CAngle cTergetAngle = VectorToAngle(sMVector);
    unsigned int uDistSq = ((unsigned int)(VecWorldLengthSq(sMVector)));
    unsigned int uRange = ((unsigned int)(GetGunRange(pShip->GetGunType())));
    if (uDistSq < 0x384) {
        cTergetAngle += 0x80;
    } else if (uDistSq < uRange * uRange) {
        cTergetAngle += 0x40;
        CAngle cAngle = ((const CMobileShip*)pShip)->GetAngle() - cTergetAngle.Get();
        if (cAngle.Get() >= 0x40 && cAngle.Get() <= 0xC0) {
            cTergetAngle += 0x80;
        }
    }
    return cTergetAngle;
}

// FUNCTION: DK4HD 0x14018caf0
CAngle fn_14018caf0(void* pObj, CMobileShip* pShip, CMobileShip* pTarget) {
    SPoint2D sMVector = GetWorldDelta((*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()), (*(const SPoint2D*)&((const CMobileShip*)pTarget)->GetMicroPos()));
    CAngle cTergetAngle = VectorToAngle(sMVector);
    unsigned int uDistSq = ((unsigned int)(VecWorldLengthSq(sMVector)));
    unsigned int uRange = ((unsigned int)(GetGunRange(pShip->GetGunType())));
    uRange += uRange / 2;
    if (uDistSq > uRange * uRange) {
        CAngle cRelationAngle = ((const CMobileShip*)pTarget)->GetAngle() - cTergetAngle.Get();
        if (cRelationAngle.Get() > 0x80) {
            cTergetAngle += 0x80;
        } else {
            cTergetAngle -= 0x80;
        }
        fn_1401b6eb0((SMobileFleet*)(pObj), 4);
    }
    return cTergetAngle;
}

// FUNCTION: DK4HD 0x14018cd00
CAngle fn_14018cd00(CMobileShip* pShip, CMobileShip* pTarget) {
    SPoint2D sMVector = GetWorldDelta((*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()), (*(const SPoint2D*)&((const CMobileShip*)pTarget)->GetMicroPos()));
    CAngle cTergetAngle = VectorToAngle(sMVector);
    unsigned int uDistSq = ((unsigned int)(VecWorldLengthSq(sMVector)));
    unsigned int uRange = ((unsigned int)(GetGunRange(pShip->GetGunType())));
    uRange += uRange / 2;
    if (uDistSq > uRange * uRange) {
        CAngle cRelationAngle = ((const CMobileShip*)pTarget)->GetAngle() - cTergetAngle.Get();
        if (cRelationAngle.Get() > 0x80) {
            cTergetAngle += 0x40;
        } else {
            cTergetAngle -= 0x40;
        }
    } else {
        cTergetAngle += 0x80;
    }
    return cTergetAngle;
}

// FUNCTION: DK4HD 0x14018cf00
CAngle fn_14018cf00(CMobileShip* pShip, CMobileShip* pTarget) {
    return VectorToAngle(GetWorldDelta((*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()), (*(const SPoint2D*)&((const CMobileShip*)pTarget)->GetMicroPos())));
}

// FUNCTION: DK4HD 0x14018cfa0
CAngle fn_14018cfa0(CMobileShip* pShip, CMobileShip* pTarget) {
    SPoint2D sMVector = GetWorldDelta((*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()), (*(const SPoint2D*)&((const CMobileShip*)pTarget)->GetMicroPos()));
    CAngle cTergetAngle = VectorToAngle(sMVector);
    unsigned int uDistSq = ((unsigned int)(VecWorldLengthSq(sMVector)));
    unsigned int uRange = ((unsigned int)(GetGunRange(pShip->GetGunType())));
    uRange -= uRange / 5;
    if (uDistSq < uRange * uRange) {
        CAngle cRelationAngle = ((const CMobileShip*)pTarget)->GetAngle() - cTergetAngle.Get();
        if (cRelationAngle.Get() > 0x80) {
            cTergetAngle += 0x40;
        } else {
            cTergetAngle -= 0x40;
        }
    }
    return cTergetAngle;
}

// FUNCTION: DK4HD 0x14018d190
CMobileShip* fn_14018d190(int nIdx) {
    CMobileShip* pBest = NULL;
    int nMinDur = 0x7FFFFFFF;
    CFleet* pFleet = (CFleet*)((void*)(GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetTargetFleet(nIdx))))));
    if (pFleet != NULL && pFleet->IsValid()) {
        for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
            CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(eFleetShip)));
            if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
                int nDur = pShip->GetDurability();
                if (nDur < nMinDur) {
                    nMinDur = nDur;
                    pBest = pShip;
                }
            }
        }
    }
    return pBest;
}

// FUNCTION: DK4HD 0x14018d2e0
CMobileShip* fn_14018d2e0(int nIdx) {
    CFleet* pFleet = (CFleet*)((void*)(GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetTargetFleet(nIdx))))));
    if (pFleet != NULL && pFleet->IsValid()) {
        CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(0)));
        if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
            return pShip;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14018d390
CMobileShip* fn_14018d390(int nIdx, const SWorldPos& rPos) {
    CMobileShip* pBest = NULL;
    unsigned int uMinDist = 0xFFFFFFFF;
    CFleet* pFleet = (CFleet*)((void*)(GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetTargetFleet(nIdx))))));
    if (pFleet != NULL && pFleet->IsValid()) {
        for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
            CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(eFleetShip)));
            if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
                unsigned int uDist = (unsigned int)VecWorldLengthSq(GetWorldDelta((*(const SPoint2D*)(&(rPos))), (*(const SPoint2D*)(&((const CMobileShip*)pShip)->GetMicroPos()))));
                if (uDist < uMinDist) {
                    uMinDist = uDist;
                    pBest = pShip;
                }
            }
        }
    }
    return pBest;
}

// FUNCTION: DK4HD 0x14018d520
CAngle fn_14018d520(void* pObj, CMobileShip* pShip, CMobileShip* pTarget) {
    SPoint2D sMVector = GetWorldDelta((*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()), (*(const SPoint2D*)&((const CMobileShip*)pTarget)->GetMicroPos()));
    CAngle cTergetAngle = VectorToAngle(sMVector);
    unsigned int uDistSq = ((unsigned int)(VecWorldLengthSq(sMVector)));
    unsigned int uRange = ((unsigned int)(GetGunRange(pShip->GetGunType())));
    uRange -= uRange / 5;
    if (uDistSq < uRange * uRange) {
        CAngle cRelationAngle = ((const CMobileShip*)pTarget)->GetAngle() - cTergetAngle.Get();
        if (cRelationAngle.Get() > 0x80) {
            cTergetAngle += 0x80;
        } else {
            cTergetAngle -= 0x80;
        }
        fn_1401b6eb0((SMobileFleet*)(pObj), 3);
    }
    return cTergetAngle;
}

// FUNCTION: DK4HD 0x14018d730
void fn_14018d730(COceanScene* pThis, CMobileShip* pShip, const CAngle& rTargetAngle) {
    int nSpeed = 0;
    CAngle cShipAngle = ((const CMobileShip*)pShip)->GetAngle();
    CAngle cAngle = rTargetAngle - cShipAngle.Get();
    int nDir = (cAngle.Get() <= 0x80) ? 1 : -1;
    int nTurnRate = fn_1401acb20(((const CShipBase*)(pShip))->GetGrade());
    for (int i = 0; cShipAngle.Get() != rTargetAngle.Get(); i++) {
        if (i == nTurnRate) {
            break;
        }
        cShipAngle += nDir;
    }
    if (fn_1401aea40((CMobileShip*)(pShip)) && !fn_1401ae900((CMobileShip*)(pShip))) {
        if (fn_1401ab2c0(pShip->GetShipTypeID()) <= 2) {
            nSpeed = GetCrtRandMod(fn_1401ab240(pShip->GetShipTypeID()) * 2 * 2);
        } else {
            nSpeed = GetCrtRandMod(0x14);
        }
    } else {
        int nSail = fn_1401ad270(pShip);
        int nRow = fn_1401ad210(pShip);
        CAngle cWindAngle(0);
        int iWindVelocity;
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetWind((CAngle*)(&cWindAngle), &iWindVelocity);
        nSpeed = nRow;
        int nDiff = abs(cShipAngle.Get() - cWindAngle.Get());
        if (nDiff >= 0x20) {
            nSpeed += nSail;
        } else {
            nSpeed += nSail / 4;
        }
        CAngle cCurrentAngle(0);
        int iCurrentVelocity;
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetStream((CAngle*)(&cCurrentAngle), &iCurrentVelocity);
        CAngle cShipToCurrentAngle = cCurrentAngle - cShipAngle.Get();
        nSpeed = ((int)(IntSqrtScaled((unsigned int)(nSpeed * nSpeed + (nSpeed * iCurrentVelocity * cShipToCurrentAngle.Cos256()) / 256 + iCurrentVelocity * iCurrentVelocity), (unsigned int)(1))));
        nSpeed += ((const CShipBase*)(pShip))->GetRowSpeed();
        nSpeed *= 8;
        nSpeed /= 30;
    }
    CPoint sMagCruPnt = ((const CMobileShip*)pShip)->GetMicroPos();
    POINT sMagVector = (*(const POINT*)(&(AngleToVectorWorld(cShipAngle, nSpeed))));
    AddWorldPos((SPoint2D*)&sMagCruPnt, *(const SPoint2D*)&sMagVector);
    if (((COceanMapData*)((char*)pThis + 0x88))->IsLandPos((*(const POINT*)(&(((const SWorldPos*)&sMagCruPnt)->ToCrustPos()))))) {
        cShipAngle = ((const CMobileShip*)pShip)->GetAngle();
        nTurnRate *= 2;
        for (int i = 1; i < nTurnRate; i++) {
            if (i % 2 != 0) {
                cShipAngle += i;
            } else {
                ((CAngle*)&cShipAngle)->operator-=(i);
            }
            sMagCruPnt = ((const CMobileShip*)pShip)->GetMicroPos();
            sMagVector = (*(const POINT*)(&(AngleToVectorWorld(cShipAngle, nSpeed))));
            AddWorldPos((SPoint2D*)&sMagCruPnt, *(const SPoint2D*)&sMagVector);
            if (!((COceanMapData*)((char*)pThis + 0x88))->IsLandPos((*(const POINT*)(&(((const SWorldPos*)&sMagCruPnt)->ToCrustPos()))))) {
                break;
            }
        }
    }
    pShip->SetAngle((*(CAngle*)(&(cShipAngle))));
    if (!((COceanMapData*)((char*)pThis + 0x88))->IsLandPos((*(const POINT*)(&(((const SWorldPos*)&sMagCruPnt)->ToCrustPos()))))) {
        fn_1401b7430((CMobileShip*)(pShip), (*(const POINT*)(&(sMagCruPnt))));
        fn_1401b7a00((CMapView*)(pThis->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), (const POINT*)(&sMagVector));
    } else {
        fn_1401b7a00((CMapView*)(pThis->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), (const POINT*)(NULL));
    }
}

// FUNCTION: DK4HD 0x14018de50
void fn_14018de50(COceanScene* pThis) {
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid()) {
            CFleet* pFleet = (CFleet*)fn_1400f1c20(((void*)(GetFleetElement())), eMobileFleet);
            if (pFleet != NULL && pFleet->IsValid()) {
                CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(0)));
                if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
                    CAngle cAngle(0);
                    if (((const CMobileShip*)(pShip))->IsFlag(0)) {
                        cAngle = fn_14018e2b0(pShip);
                    } else {
                        CMobileShip* pTarget = NULL;
                        switch (fn_1401ac5f0(pMF)) {
                        case 0:
                            pTarget = fn_14018d2e0(((SMobileFleet*)pMF)->IsPlayerSide());
                            break;
                        case 1:
                            pTarget = fn_14018d190(((SMobileFleet*)pMF)->IsPlayerSide());
                            break;
                        default:
                            pTarget = fn_14018d390(((SMobileFleet*)pMF)->IsPlayerSide(), (*(const SWorldPos*)&((const CMobileShip*)pShip)->GetMicroPos()));
                            break;
                        }
                        if (pTarget != NULL) {
                            int nAI = fn_1401a83a0(pMF);
                            switch (nAI) {
                            case 0:
                                cAngle = fn_14018cfa0(pShip, pTarget);
                                break;
                            case 1:
                                cAngle = fn_14018cf00(pShip, pTarget);
                                break;
                            case 2:
                                cAngle = fn_14018cd00(pShip, pTarget);
                                break;
                            case 3:
                                cAngle = fn_14018d520(pMF, pShip, pTarget);
                                break;
                            default:
                                cAngle = fn_14018caf0(pMF, pShip, pTarget);
                                break;
                            }
                        }
                    }
                    fn_14018d730(pThis, pShip, cAngle);
                    SLocus sLocus = *((const SLocus*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetLocus((EMobileFleet)(eMobileFleet), 0)));
                    sLocus.m_byAngle = (uint8_t)((const CMobileShip*)pShip)->GetAngle().Get();
                    sLocus.m_Pos = (*(const SWorldPos*)&((const CMobileShip*)pShip)->GetMicroPos());
                    ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->AddLocus((EMobileFleet)(eMobileFleet), sLocus);
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14018e2b0
CAngle fn_14018e2b0(CMobileShip* pShip) {
    SPoint2D sMVector = GetWorldDelta((*(const SPoint2D*)&(((const CCrustPos*)&((CFleet*)(fn_1401aba10()))->GetPos())->GetWorldPos())), (*(const SPoint2D*)&((const CMobileShip*)pShip)->GetMicroPos()));
    return VectorToAngle(sMVector);
}

// FUNCTION: DK4HD 0x14018e3b0
void fn_14018e3b0() {
    COceanStillSprite* pSprite = new COceanStillSprite();
    fn_140198c50(pSprite, "Search.DK4", 3);
    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1D, 2, 1, 0.0f);
    ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_1405604b8)));
    fn_1401be330(0x15 - ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetSkill((ESkill)(5)) / 0x19 + GetCrtRandMod(3));
    if (((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetMoodAdjustedAbility((EAbility)(5)) / 2 >= GetCrtRandMod(0x64)) {
        fn_14018bae0(0x0F, 0x0A);
    } else if ((int)((CPlayerFleetData*)fn_1401aba50())->GetWeather() == 0x1B) {
        ShowPostMessageTable(7, (const int*)(&(p1_g_Mes_1405604e0)));
        ((CPlayerFleetData*)(fn_1401aba50()))->SetWeather((EWeather)(0x17));
        fn_14018bae0(0x0F, 0x0F);
    }
    fn_14019cbb0(pSprite);
    delete pSprite;
}

// FUNCTION: DK4HD 0x14018e5f0
void fn_14018e5f0() {
    COceanStillSprite* pSprite = new COceanStillSprite();
    fn_140198c50(pSprite, "Search.DK4", 7);
    ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_1405605f8)));
    fn_1401be330(GetCrtRandMod(3) + 3);
    fn_14018bae0(0x0F, 0x0A);
    fn_14019cbb0(pSprite);
    delete pSprite;
}

// FUNCTION: DK4HD 0x14018e730
int fn_14018e730(void* pWorld, int nA, int nB) {
    return ((int)(fn_1400eb8e0(pWorld, nA, nB, 1)));
}

// FUNCTION: DK4HD 0x14018e790
int fn_14018e790(void* pWorld, int nA, int nB) {
    return ((int)(fn_1400eb8e0(pWorld, nA, nB, 0)));
}

// FUNCTION: DK4HD 0x14018e7f0
BOOL fn_14018e7f0(void* pPerson) {
    switch (((int)(((const CPerson*)(pPerson))->GetID()))) {
    case 0x1B:
    case 0x20:
    case 0x22:
    case 0x26:
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14018e860
void fn_14018e860(void* pPerson) {
    if (fn_14018e7f0(pPerson) && GetCrtRandMod(0x64) == 0) {
        switch (((int)(((const CPerson*)(pPerson))->GetCharacterType()))) {
        case 2:
        case 3:
            ((CPerson*)(pPerson))->SetMood((EMood)(0));
            ShowPersonMessageTable((CPerson*)(pPerson), (const int*)(&(p1_g_Mes_1405601f8)));
            break;
        case 4:
        case 6:
            ((CPerson*)(pPerson))->SetMood((EMood)(1));
            ShowPersonMessageTable((CPerson*)(pPerson), (const int*)(&(p1_g_Mes_140560220)));
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14018e940
BOOL fn_14018e940(COceanScene* pThis, int eFleetTarget, int eTown, const SP1MesArgs* pMes) {
    fn_1401b6cb0((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(0));
    if (pThis->m_p150 != NULL) {
        fn_1400fcee0(((CFleet*)(fn_1401aba10())));
        fn_14018a640(pThis, TRUE);
    }
    if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() != 1) {
        ((CScene*)(pThis))->StartBattle((ESceneFleet)(eFleetTarget));
        if (fn_1401ae870((const void*)(((void*)(GetDk4Game()))))) {
            ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(3), 1);
        }
        if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() != 1) {
            fn_14018f540(pThis, 5);
            return FALSE;
        }
    }
    if (eFleetTarget != 0x46) {
        for (EFleet eFleet = (EFleet)0; eFleet < 0x45; ++eFleet) {
            CFleet* pFleet = (CFleet*)((void*)(GetFleet(eFleet)));
            if (pFleet->IsValid() && !pFleet->IsPlayerFleet() && pFleet->IsPlayerForce()
                && ((const CFleet*)(pFleet))->GetOrder() != 6
                && GetDistanceRank((*(const SPoint2D*)(&(((CFleet*)(fn_1401aba10()))->GetPos()))), (*(const SPoint2D*)(&(pFleet->GetPos()))), (int*)(0)) == 0) {
                if (fn_14018e790(((void*)(GetFleetElement())), eFleet, 1)) {
                    ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_14055fc80)), ((CPerson*)(pFleet->GetLeaderPerson()))->GetFirstName());
                    break;
                    break;
                }
            }
        }
    }
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid() && fn_1400f9140(pMF)) {
            fn_140101900(((void*)(GetFleetElement())), eMobileFleet);
        }
    }
    if (pMes != NULL) {
        ShowPostMessageTable(7, (const int*)(&(*pMes->pMes)), pMes->pArg1, pMes->pArg2);
    }
    fn_14018bd10(fn_14018e860);
    fn_14018b9b0(2, 5, 5);
    fn_1401b7290((CMobileShipElement*)(((void*)(GetMobileShipElement()))), eTown);
    fn_14018fbd0(pThis);
    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x17, 2, 1, 0.0f);
    pThis->RestoreBgm();
    ((CSurfaceSpriteModelButton*)(pThis->m_ap130[0]))->SetEnabled(FALSE);
    ((CSurfaceSpriteModelButton*)(pThis->m_apF8[3]))->SetEnabled(FALSE);
    ((CSurfaceSpriteModelButton*)(pThis->m_ap130[1]))->SetEnabled(FALSE);
    BOOL bHasSpecialFlag = FALSE;
    BOOL bAllPlayer = TRUE;
    for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
        CMobileShip* pShip = ((CMobileShip*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetMobileShip((EMobileShip)(eMobileShip))));
        if (pShip != NULL && pShip->IsValid()) {
            if (((const CMobileShip*)(pShip))->IsNormalShip()) {
                ((CBattleGun*)(((void*)(((const CMobileShip*)(pShip))->GetBattleGun()))))->ResetReload();
                if (((const CMobileShip*)(pShip))->IsPlayerSide() && pShip->GetFigureHead() == 0x0A) {
                    bHasSpecialFlag = TRUE;
                }
            } else {
                bAllPlayer = FALSE;
                if (fn_1401ae900((CMobileShip*)(pShip))) {
                    ((CBattleGun*)(((void*)(((const CMobileShip*)(pShip))->GetBattleGun()))))->ResetReload();
                }
            }
            ((CMobileShip*)(pShip))->SetFlag(1, 1);
        }
    }
    if (bHasSpecialFlag && bAllPlayer) {
        BOOL bStun = (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(3)) && GetCrtRandMod(5) == 0);
        for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
            void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
            if (((SMobileFleet*)pMF)->IsValid() && fn_1400f8b60(pMF)) {
                void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
                ((CPerson*)(((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()))))->SetMood((EMood)(5));
                for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                    CMobileShip* pShip = ((CMobileShip*)(((CFleet*)pFleet)->GetMobileShip(eFleetShip)));
                    if (pShip != NULL && pShip->IsValid()) {
                        int nDmg = pShip->GetCrew() / 10;
                        ((CShipObject*)pShip)->SubCrew(nDmg);
                        fn_1401b7070((CMapView*)(pThis->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), nDmg);
                        if (bStun) {
                            ((CMobileShip*)(pShip))->SetFlag(0, 1);
                        }
                    }
                }
            }
        }
    }
    if ((int)((CPlayerFleetData*)fn_1401aba50())->GetWeather() != 0x1B) {
        ((CPlayerFleetData*)(fn_1401aba50()))->ResetWeather();
        fn_1401b20f0(pThis);
    }
    ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(2), 0);
    int nPrevTime = ((const CPlayerFleetData*)(fn_1401aba50()))->GetSeaAreaTime();
    int nCurTime = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
    fn_1401906c0(pThis, nCurTime == nPrevTime);
    return TRUE;
}

// FUNCTION: DK4HD 0x14018f320
void fn_14018f320(void* pPerson) {
    switch (((int)(((const CPerson*)(pPerson))->GetMood()))) {
    case 3:
    case 4:
        ((CPerson*)(pPerson))->SetMood((EMood)(2));
        break;
    }
}

// FUNCTION: DK4HD 0x14018f390
void fn_14018f390(void* pObj) {
    fn_140193310((CEffectSprite*)(pObj));
    ((CSprite*)pObj)->Invalidate();
    fn_1401b8eb0((CSkySprite*)(pObj));
}

// FUNCTION: DK4HD 0x14018f3f0
void fn_14018f3f0(COceanScene* pThis) {
    fn_14018f390(pThis->m_pC8);
}

// FUNCTION: DK4HD 0x14018f440
void fn_14018f440(void* pPerson) {
    int nHp = ((const CPerson*)(pPerson))->GetHP();
    ((CPerson*)(pPerson))->SetHP(nHp - (GetCrtRandMod(2) + 1));
}

// FUNCTION: DK4HD 0x14018f4b0
void fn_14018f4b0(void* pPerson) {
    if (!((int)(((const CPerson*)(pPerson))->GetCondition()))) {
        ((CPerson*)(pPerson))->SetCondition((ECondition)(1));
    }
    switch (((int)(((const CPerson*)(pPerson))->GetMood()))) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        ((CPerson*)(pPerson))->SetMood((EMood)(5));
        break;
    }
}

// FUNCTION: DK4HD 0x14018f540
void fn_14018f540(COceanScene* pThis, int nReason) {
    fn_1401b6cb0((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(0));
    if (pThis->m_p150 != NULL) {
        fn_1400fcee0(((CFleet*)(fn_1401aba10())));
        fn_14018a640(pThis, TRUE);
    }
    if (((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPkScenario()) {
        switch (nReason) {
        case 1:
        case 2:
            if (((CShipElement*)(((void*)(GetShipElement()))))->DestroyCapturedShips()) {
                ShowNarrationMessageId(0x144);
            }
            break;
        }
    }
    ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->ResetBattleTown();
    fn_1401b40e0((CMobileShipElement*)(((void*)(GetMobileShipElement()))));
    if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() != 0 || ((const SSceneDesc*)(((void*)(&(((const CScene*)(pThis))->GetCurSceneDesc())))))->GetOceanMode()) {
        ((CScene*)(pThis))->EndBattle((EOceanMode)(0), (EBattleEndReason)(nReason));
        if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() != 0) {
            ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(3), 1);
            fn_14018e940(pThis, ((const SSceneDesc*)(((void*)(&(((const CScene*)(pThis))->GetCurSceneDesc())))))->GetFleet(), fn_1401aba90(), NULL);
            return;
        }
    }
    fn_14018fbd0(pThis);
    pThis->RestoreBgm();
    ((CSurfaceSpriteModelButton*)(pThis->m_ap130[0]))->SetEnabled(TRUE);
    ((CSurfaceSpriteModelButton*)(pThis->m_apF8[3]))->SetEnabled(TRUE);
    ((CSurfaceSpriteModelButton*)(pThis->m_ap130[1]))->SetEnabled(TRUE);
    for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
        CMobileShip* pShip = ((CMobileShip*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetMobileShip((EMobileShip)(eMobileShip))));
        if (pShip != NULL && pShip->IsValid()) {
            ((CBattleGun*)(((void*)(((const CMobileShip*)(pShip))->GetBattleGun()))))->Clear();
            ((CMobileShip*)(pShip))->SetFlag(1, 0);
        }
    }
    for (EShell eShell = (EShell)0; eShell < 0x64; ++eShell) {
        void* pShell = ((void*)(fn_1401ac820(((void*)(GetMobileShipElement())), eShell)));
        if (((const CShell*)(pShell))->IsValidShell()) {
            ((CShell*)(pShell))->Clear();
        }
    }
    fn_1401935a0((CMapView*)(pThis->m_pB0));
    fn_1401906c0(pThis, FALSE);
    ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(3), 0);
}

// FUNCTION: DK4HD 0x14018f930
void fn_14018f930(void* pPerson) {
    switch (((int)(((const CPerson*)(pPerson))->GetMood()))) {
    case 0:
    case 1:
    case 2:
    case 3:
        ((CPerson*)(pPerson))->SetMood((EMood)(4));
        break;
    }
}

// FUNCTION: DK4HD 0x14018f9a0
void fn_14018f9a0(void* pPerson, BOOL* pbShown) {
    if (((const CPerson*)(pPerson))->GetAbility((EAbility)(4)) <= GetCrtRandMod(0x65) && ((int)(((const CPerson*)(pPerson))->GetMood())) != 5) {
        if (!*pbShown) {
            ShowPersonMessageTable((CPerson*)(pPerson), (const int*)(&(p1_g_Mes_140560870)));
            *pbShown = TRUE;
        }
        ((CPerson*)(pPerson))->SetMood((EMood)(5));
        ((CPerson*)(pPerson))->AddMentalExp(100, TRUE);
    }
}

// FUNCTION: DK4HD 0x14018fa70
void fn_14018fa70(CFrameInfoSprite* pThis, CMobileShip* pShip) {
    fn_14018fad0(pThis->m_pSurface, pShip);
    pThis->Invalidate();
}

// FUNCTION: DK4HD 0x14018fad0
BOOL fn_14018fad0(CInfoSurface* pThis, CMobileShip* pShip) {
    if (pShip == NULL) {
        pShip = ((CMobileShip*)(((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0)));
    }
    if (pThis->m_p98 != NULL && ((CMobileShip*)pThis->m_p98)->GetShipID() == pShip->GetShipID()) {
        pThis->m_p98 = NULL;
        pThis->m_n90 = 1;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14018fbd0
void fn_14018fbd0(COceanScene* pThis) {
    BOOL bMode = fn_1401c6900(pThis);
    pThis->SetMode(1, bMode);
    for (int i = 0; i < 2; ++i) {
        if (bMode) {
            ((CSurfaceSpritePushButton*)pThis->m_ap120[i])->Close();
        } else {
            ((CSurfaceSpritePushButton*)pThis->m_ap120[i])->Open();
        }
    }
}

// FUNCTION: DK4HD 0x14018fd00
BOOL fn_14018fd00(C3DMapData* pThis) {
    POINT ptMouse = g_DInputManager.GetMousePos();
    if (Ocean_IsPointInRect(ptMouse, ((const C3DMapData*)pThis)->GetRect()) && fn_14019e370((C3DMapData*)(pThis), (POINT*)(&(ptMouse)))) {
        return fn_140190c20(pThis, ptMouse) || fn_140191b90(pThis, ptMouse) || fn_140192070(pThis, ptMouse);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14018fe30
BOOL fn_14018fe30(COceanScene* pThis) {
    return fn_14018fd00(*(C3DMapData**)pThis->m_data98);
}

// FUNCTION: DK4HD 0x14018fe80
void fn_14018fe80(COceanScene* pThis) {
    if (((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetCurrentTown())) == 0x62 && fn_1400f3110(((void*)(GetFleetElement()))) == 5) {
        fn_1401c4ae0(pThis, 2);
    }
}

// FUNCTION: DK4HD 0x14018fef0
void fn_14018fef0(COceanScene* pThis) {
    if (fn_1401a85f0(pThis->m_ap120[0]) == 2) {
        fn_1401be930(pThis, -4);
    }
    if (fn_1401a85f0(pThis->m_ap120[1]) == 2) {
        fn_1401be930(pThis, 4);
    }
}

// FUNCTION: DK4HD 0x14018ffc0
void fn_14018ffc0(COceanScene* pThis) {
    POINT pt;
    const char* pszText = NULL;
    if (fn_1401a85f0(pThis->m_ap120[0]) == 1) {
        pt = ((CSurfaceSpriteNonFocusButton*)pThis->m_ap120[0])->GetPos();
        pszText = "\x94\xbf\x82\xf0\x8d\xb6\x82\xd6";
    }
    if (pszText == NULL && fn_1401a85f0(pThis->m_ap120[1]) == 1) {
        pt = ((CSurfaceSpriteNonFocusButton*)pThis->m_ap120[1])->GetPos();
        pszText = "\x94\xbf\x82\xf0\x89""E\x82\xd6";
    }
    if (pszText == NULL && fn_1401a85f0(pThis->m_ap130[0]) == 1 && ((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() == 0) {
        pt = ((CSurfaceSpritePushButton*)pThis->m_ap130[0])->GetPos();
        pszText = "\x90\xed\x93\xac\x82\xf0\x8aJ\x8en\x82\xb7\x82\xe9";
    }
    if (pszText == NULL && fn_1401a85f0(pThis->m_ap130[1]) == 1) {
        pt = ((CSurfaceSpritePushButton*)pThis->m_ap130[1])->GetPos();
        pszText = "\x92T\x8d\xf5\x82\xb7\x82\xe9";
    }
    if (pszText == NULL && fn_1401a85f0(pThis->m_ap130[2]) == 1) {
        pt = ((CSurfaceSpritePushButton*)pThis->m_ap130[2])->GetPos();
        if (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
            pszText = "\x92\xe2\x94\x91\x82\xb7\x82\xe9";
        } else {
            pszText = "\x8dq\x8ds\x82\xb7\x82\xe9";
        }
    }
    if (pszText == NULL && fn_1401a85f0(pThis->m_ap130[3]) == 1) {
        pt = ((CSurfaceSpritePushButton*)pThis->m_ap130[3])->GetPos();
        if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(0))) {
            pszText = "\x91S\x8aJ\x82\xc9\x82\xb7\x82\xe9";
        } else {
            pszText = "\x94\xbc\x8aJ\x82\xc9\x82\xb7\x82\xe9";
        }
    }
    if (pszText != NULL) {
        ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)(pszText), pt, 0, 0, -4, NULL);
    }
}

// FUNCTION: DK4HD 0x1401906c0
void fn_1401906c0(COceanScene* pThis, BOOL bSameDay) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    for (EMobileFleet eMobileFleet = (EMobileFleet)0; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid()) {
            CFleet* pFleet = (CFleet*)((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
            BOOL bReset = (bSameDay && !pFleet->IsPlayerFleet() && fn_1401aed30((*(POINT*)(&((*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&(pFleet->GetPos()))), (*(const SPoint2D*)(&(posPlayerFleet))))))))))));
            SPoint cpt;
            if (bReset) {
                ((COceanMapData*)((COceanMapData*)((uint8_t*)pThis + 0x88)))->SearchOceanPos((*(const POINT*)(&(posPlayerFleet))), (*(POINT*)(&cpt)), GetCrtRandMod(8), 2);
            }
            for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(eFleetShip)));
                if (pShip != NULL && pShip->IsValid()) {
                    if (bReset) {
                        fn_1401b7430((CMobileShip*)(pShip), (*(const POINT*)(&(((const CCrustPos*)&cpt)->GetWorldPos()))));
                    } else {
                        CPoint pos = ((const CMobileShip*)pShip)->GetMicroPos();
                        if (((COceanMapData*)((COceanMapData*)((uint8_t*)pThis + 0x88)))->AdjustToCoastWorldPos((*(SWorldPos*)(&(pos))))) {
                            fn_1401b7430((CMobileShip*)(pShip), (*(const POINT*)(&(pos))));
                        }
                    }
                }
            }
            SLocus* pLocus = ((SLocus*)(fn_1401ab080(((void*)(GetMobileShipElement())), eMobileFleet)));
            for (int i = 0; i < 0x41; ++i) {
                if (bReset) {
                    pLocus[i].m_Pos = *(const SWorldPos*)&(((const CCrustPos*)&cpt)->GetWorldPos());
                } else {
                    ((COceanMapData*)((COceanMapData*)((uint8_t*)pThis + 0x88)))->AdjustToCoastWorldPos((*(SWorldPos*)(&(pLocus[i].m_Pos))));
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140190ac0
BOOL fn_140190ac0(COceanScene* pThis) {
    if (pThis->m_n210 < 0x14) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140190af0
BOOL fn_140190af0(void* pThis, int nX, int nY, int nMapIdx) {
    (void)pThis;
    RECT event_area = g_OldMap.GetTreasureRect(nMapIdx);
    POINT start_point;
    start_point.x = event_area.left * 16;
    start_point.y = event_area.top * 16;
    if (nX < start_point.x || nY < start_point.y) {
        return FALSE;
    }
    start_point.x = event_area.right * 16;
    start_point.y = event_area.bottom * 16;
    if (nX > start_point.x || nY > start_point.y) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140190c20
BOOL fn_140190c20(C3DMapData* pThis, const POINT& rMouse) {
    for (EMobileFleet eMobileFleet = (EMobileFleet)0; eMobileFleet < 4; ++eMobileFleet) {
        CFleet* pFleet = (CFleet*)fn_1400f1c20(((void*)(GetFleetElement())), eMobileFleet);
        if (pFleet != NULL) {
            for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(eFleetShip)));
                if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
                    SPoint posShip = ((const SWorldPos*)&((const CMobileShip*)pShip)->GetMicroPos())->ToCrustPos();
                    POINT vecShip = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&(((CFleet*)(fn_1401aba10()))->GetPos()))), (*(const SPoint2D*)(&(posShip)))))));
                    POINT ptShip;
                    ptShip.x = vecShip.x + 0xC4;
                    ptShip.y = vecShip.y + 0xC0;
                    if (ptShip.x >= 0 && ptShip.x < 0x1E0 && ptShip.y >= 0 && ptShip.y < 0x100) {
                        POINT ptShipToMouse;
                        ptShipToMouse.x = ptShip.x - rMouse.x;
                        ptShipToMouse.y = ptShip.y - rMouse.y;
                        if (ptShipToMouse.x * ptShipToMouse.x + ptShipToMouse.y * ptShipToMouse.y <= 0x40) {
                            POINT ptDispShip = ptShip;
                            if (fn_1401af610((C3DMapData*)(pThis), &ptDispShip)) {
                                if (!pFleet->IsPlayerForce() && (((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(1)))) != 0x20 || (int)((CPlayerFleetData*)fn_1401aba50())->GetWeather() == 7)) {
                                    ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)("\x81H\x81H\x81H"), ptDispShip, 0, 0, -4, NULL);
                                } else {
                                    char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
                                    if (fn_1400f8fc0(pFleet)) {
                                        lstrcpyA(pszBuf, pShip->GetName());
                                    } else {
                                        const char* pszForce;
                                        CForce* pForce = ((CForce*)(pFleet->GetForce()));
                                        if (pForce == NULL) {
                                            pszForce = "\x8a""C\x91\xaf";
                                        } else if (!((const CForce*)(pForce))->IsKnown()) {
                                            pszForce = "\x81H\x81H\x81H";
                                        } else {
                                            pszForce = pForce->GetName();
                                        }
                                        wsprintfA(pszBuf, "%s\n%s", pszForce, pShip->GetName());
                                    }
                                    ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)(pszBuf), ptDispShip, 0, 0, -4, NULL);
                                }
                                return TRUE;
                            }
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140191110
void fn_140191110(COceanScene* pThis, int nParam) {
    SPoint posTergetFleet;
    CTown* pTown = ((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetBattleTown();
    if (pTown != NULL) {
        int nArm = ((const CTown*)(pTown))->GetDevelop((ETownDevelop)(1));
        if (nArm == 0) {
            fn_1401c5610(pThis, (CTown*)(pTown));
            return;
        }
        if (nArm < fn_1401ad500((const void*)(((void*)(GetMobileShipElement()))))) {
            fn_1401ba650(((void*)(GetMobileShipElement())), nArm - nArm / 10);
            if ((fn_1401ac510(1, 7) + fn_1401ac510(0, 7)) / 20 <= GetCrtRandMod(100)) {
                fn_1401c5610(pThis, (CTown*)(pTown));
                return;
            }
        }
        posTergetFleet = pTown->GetPos();
    } else {
        CFleet* pTgtFleet = (CFleet*)((void*)(GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet())))));
        if (pTgtFleet == NULL || !pTgtFleet->IsValid()) {
            fn_1401c4ae0(pThis, 1);
            return;
        }
        CMobileShip* pFlagShip = ((CMobileShip*)(pTgtFleet->GetMobileShip(0)));
        if (pFlagShip == NULL || !((const CMobileShip*)(pFlagShip))->IsActive()) {
            fn_1401c4ae0(pThis, 1);
            return;
        }
        posTergetFleet = pFlagShip->GetPos();
    }
    for (EMobileFleet eMobileFleet = (EMobileFleet)0; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid()) {
            CFleet* pFleet = (CFleet*)((void*)(((CFleetElement*)(((void*)(GetFleetElement()))))->Get(((SMobileFleet*)pMF)->GetFleetID())));
            if (pFleet != NULL && pFleet->IsValid()) {
                int nActive = 0;
                for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                    CMobileShip* pShip = ((CMobileShip*)(pFleet->GetMobileShip(eFleetShip)));
                    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
                        nActive++;
                        if (pShip->GetDurability() == 0) {
                            pShip->SetDurability(1);
                        }
                        if (GetDistanceRank((*(const SPoint2D*)(&(posTergetFleet))), (*(const SPoint2D*)(&(((const SWorldPos*)&((const CMobileShip*)pShip)->GetMicroPos())->ToCrustPos()))), (int*)(0)) == 3) {
                            if (((const CMobileShip*)(pShip))->IsFlag(0)) {
                                fn_1400feb90(pShip, 6);
                                ((CBattleGun*)(((void*)(((const CMobileShip*)(pShip))->GetBattleGun()))))->Clear();
                                fn_14018fa70((CFrameInfoSprite*)pThis->m_pC8, pShip);
                            }
                            if (eFleetShip == 0) {
                                switch (((SMobileFleet*)pMF)->GetSide()) {
                                case 2:
                                    if (!fn_1400f8fc0(pFleet)) {
                                        if (((const CMobileShip*)(pShip))->IsFlag(0)) {
                                            fn_1401c4ae0(pThis, 2);
                                        } else {
                                            fn_1401aeed0(pThis, 2);
                                        }
                                    } else {
                                        fn_1401b4230(pThis, 2, 0);
                                    }
                                    return;
                                case 0:
                                    fn_1401aeed0(pThis, 2);
                                    return;
                                case 1:
                                    if (((SMobileFleet*)pMF)->GetFleetID() == ((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet()))) {
                                        fn_1401aeed0(pThis, 2);
                                        return;
                                    }
                                    break;
                                }
                            }
                        } else if (nParam != 0x3E && fn_140191aa0(pShip)) {
                            switch (((SMobileFleet*)pMF)->GetSide()) {
                            case 0:
                                if (eFleetShip == 0) {
                                    continue;
                                }
                                ShowPersonMessageTable((CPerson*)(((void*)(((const CShip*)(((void*)(((const CShipObject*)(pShip))->GetShip()))))->GetCaptain()))), (const int*)(&(p1_g_Mes_14055ffa0)));
                                break;
                            case 1:
                                if (eFleetShip != 0) {
                                    ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_1405600e0)), pShip->GetName());
                                } else {
                                    ShowPersonMessageTable((CPerson*)(((CPerson*)(pFleet->GetLeaderPerson()))), (const int*)(&(p1_g_Mes_14055ffa0)));
                                }
                                break;
                            case 2:
                                if (eFleetShip == 0) {
                                    continue;
                                }
                            default:
                                ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_140560108)), pShip->GetName());
                                break;
                            }
                            fn_1400feb90(pShip, 4);
                            ((CBattleGun*)(((void*)(((const CMobileShip*)(pShip))->GetBattleGun()))))->Clear();
                            fn_14018fa70((CFrameInfoSprite*)pThis->m_pC8, pShip);
                        }
                    }
                }
                if (nActive == 0) {
                    switch (((SMobileFleet*)pMF)->GetSide()) {
                    case 2:
                        if (!fn_1400f8fc0(pFleet)) {
                            fn_1401c4ae0(pThis, 1);
                        } else {
                            fn_1401b4230(pThis, 0, 1);
                        }
                        return;
                    case 0:
                        if (!fn_1400f8fc0(pFleet)) {
                            fn_1401aeed0(pThis, 1);
                        } else {
                            fn_1401b4230(pThis, 1, 1);
                        }
                        return;
                    case 1:
                        if (((SMobileFleet*)pMF)->GetFleetID() == ((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet()))) {
                            fn_1401aeed0(pThis, 3);
                            return;
                        }
                        break;
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140191aa0
BOOL fn_140191aa0(CMobileShip* pShip) {
    if (((const CShipBase*)(pShip))->GetMaxDurability() / 2 > pShip->GetDurability()) {
        int nCrew = pShip->GetCrew();
        int nMinCrew = ((const CShipBase*)(pShip))->GetMinCrew();
        if (nMinCrew > nCrew && ((nMinCrew - nCrew) * 50) / nMinCrew >= GetCrtRandMod(100)) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140191b90
BOOL fn_140191b90(C3DMapData* pThis, const POINT& rMouse) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    for (ETown eTown = (ETown)0; eTown < 0x61; ++eTown) {
        CTown* pTown = Ocean_GetTown(eTown);
        if (pTown->IsValid() && ((const CTown*)(pTown))->IsDiscovered()) {
            SPoint posTown = pTown->GetPos();
            int nSize = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x30 : 0x20;
            posTown.x += nSize / 2;
            posTown.y += nSize / 2;
            POINT vecTown = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&(posPlayerFleet))), (*(const SPoint2D*)(&(posTown)))))));
            if (vecTown.y > fn_1401aa930((C3DMapData*)(pThis)) - 0xC0) {
                POINT ptTown;
                ptTown.x = vecTown.x + 0xC4;
                ptTown.y = vecTown.y + 0xC0;
                if (ptTown.x >= 0 && ptTown.x < 0x1E0 && ptTown.y >= 0 && ptTown.y < 0x100) {
                    POINT ptTownToMouse;
                    ptTownToMouse.x = ptTown.x - rMouse.x;
                    ptTownToMouse.y = ptTown.y - rMouse.y;
                    if (ptTownToMouse.x * ptTownToMouse.x + ptTownToMouse.y * ptTownToMouse.y <= 0x100) {
                        POINT ptDispTown = ptTown;
                        if (fn_1401af610((C3DMapData*)(pThis), &ptDispTown)) {
                            if ((int)((CPlayerFleetData*)fn_1401aba50())->GetWeather() == 7) {
                                ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)("\x81H\x81H\x81H"), ptDispTown, 0, 0, -4, NULL);
                            } else {
                                char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
                                wsprintfA(pszBuf, "%s  %6s\x81\x93\n\x95\x90\x91\x95\x93x %8s",
                                    pTown->GetName(),
                                    ((const char*)(LongToString(((const CTown*)(pTown))->GetShare((EForce)(GetPlayerForceIdHelper()))))),
                                    ((const char*)(LongToString(((const CTown*)(pTown))->GetDevelop((ETownDevelop)(1))))));
                                ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)(pszBuf), ptDispTown, 0, 0, -4, NULL);
                            }
                            return TRUE;
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140192070
BOOL fn_140192070(C3DMapData* pThis, const POINT& rMouse) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    for (EVillage eVillage = (EVillage)0; eVillage < 0x18; ++eVillage) {
        CVillage* pVillage = Ocean_GetVillage(eVillage);
        if (pVillage->IsValid() && ((const CVillage*)(pVillage))->IsDiscovered()) {
            SPoint posVillage = pVillage->GetPos();
            const int nSize = 0x20;
            posVillage.x += nSize / 2;
            posVillage.y += nSize / 2;
            POINT vecVillage = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&(posPlayerFleet))), (*(const SPoint2D*)(&(posVillage)))))));
            POINT ptVillage;
            ptVillage.x = vecVillage.x + 0xC4;
            ptVillage.y = vecVillage.y + 0xC0;
            if (ptVillage.x >= 0 && ptVillage.x < 0x1E0 && ptVillage.y >= 0 && ptVillage.y < 0x100) {
                POINT ptVillageToMouse;
                ptVillageToMouse.x = ptVillage.x - rMouse.x;
                ptVillageToMouse.y = ptVillage.y - rMouse.y;
                if (ptVillageToMouse.x * ptVillageToMouse.x + ptVillageToMouse.y * ptVillageToMouse.y <= 0x100) {
                    POINT ptDispVillage = ptVillage;
                    if (fn_1401af610((C3DMapData*)(pThis), &ptDispVillage)) {
                        if (((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(1)))) != 0x20 || (int)((CPlayerFleetData*)fn_1401aba50())->GetWeather() == 7) {
                            ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)("\x81H\x81H\x81H"), ptDispVillage, 0, 0, -4, NULL);
                        } else {
                            char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
                            wsprintfA(pszBuf, "%s", pVillage->GetName());
                            ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)(pszBuf), ptDispVillage, 0, 0, -4, NULL);
                        }
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140192470
void fn_140192470(COceanScene* pThis) {
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        int eFleet = ((SMobileFleet*)pMF)->GetFleetID();
        if (eFleet != 0x46) {
            CFleet* pFleet = (CFleet*)((void*)(((CFleetElement*)(((void*)(GetFleetElement()))))->Get(eFleet)));
            if (pFleet != NULL && pFleet->IsValid()
                && GetDistanceRank((*(const SPoint2D*)(&(((CFleet*)(fn_1401aba10()))->GetPos()))), (*(const SPoint2D*)(&(pFleet->GetPos()))), (int*)(0)) == 0
                && !fn_1401ae800((const void*)(pFleet))) {
                const char* pszDir = fn_1401a9d00((*(POINT*)(&((*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&(((CFleet*)(fn_1401aba10()))->GetPos()))), (*(const SPoint2D*)(&(pFleet->GetPos())))))))))));
                fn_1400fe230(pFleet, 1);
                SEventTriggerParam sEventTrigger((EEventFleet)eFleet, (EEventTriggerKind)3);
                SSceneDesc sSceneDesc = g_Event.Trigger(sEventTrigger);
                if (sSceneDesc.GetSubType() == 1) {
                    ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(3), 1);
                    fn_14018e940(pThis, sSceneDesc.GetFleet(), fn_1401aba90(), NULL);
                    return;
                } else {
                    int eForce = pFleet->GetForceID();
                    if (eForce == 0x1A) {
                        int nOrder = ((const CFleet*)(pFleet))->GetOrder();
                        switch (nOrder) {
                        case 0:
                        case 8:
                        case 9: {
                            fn_1400fe960(pMF, 2);
                            SP1MesArgs sChangeBattle;
                            sChangeBattle.pMes = (nOrder == 8) ? &p1_g_Mes_140560f00 : &p1_g_Mes_140560f50;
                            sChangeBattle.pArg1 = pszDir;
                            sChangeBattle.pArg2 = ((const CPerson*)(((CPerson*)(pFleet->GetLeaderPerson()))))->GetFirstAndLastName();
                            if (fn_14018e940(pThis, eFleet, fn_1401aba90(), &sChangeBattle)) {
                                return;
                            }
                            break;
                        }
                        }
                    } else if (eForce != GetPlayerForceIdHelper()) {
                        int eRel = ((int)(((const CForce*)(((CForce*)GetForce(eForce))))->GetRelation((EForce)(GetPlayerForceIdHelper()))));
                        if (eRel == 1) {
                            if (fn_1401a5610(pThis, pMF, eForce)) {
                                return;
                            }
                        } else {
                            if (fn_1401a5af0(pThis, pMF, eFleet, eForce, pszDir)) {
                                return;
                            }
                            if (eRel == 2 || (eRel == 0 && ((int)(((const CForce*)(((CForce*)GetForce(eForce))))->GetPolicy())) == 2 && ((int)(((const CForce*)(((CForce*)GetForce(eForce))))->GetPolicyTarget())) == GetPlayerForceIdHelper())) {
                                fn_1400fe960(pMF, 2);
                                SP1MesArgs sChangeBattle;
                                sChangeBattle.pMes = (eRel == 2) ? &p1_g_Mes_14055efa0 : &p1_g_Mes_14055efc8;
                                sChangeBattle.pArg1 = pszDir;
                                sChangeBattle.pArg2 = ((CForce*)GetForce(eForce))->GetName();
                                if (fn_14018e940(pThis, eFleet, fn_1401aba90(), &sChangeBattle)) {
                                    if (eRel != 2) {
                                        ((CForce*)(((CForce*)GetForce(eForce))))->SetRelation((EForce)(GetPlayerForceIdHelper()), (EForceRelation)(2), (EForce)(0x1A));
                                        ((CForce*)(((CForce*)GetForce(eForce))))->AddAttitude((EForce)(GetPlayerForceIdHelper()), -25);
                                    }
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    fn_140193000(pThis);
    if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() == 0) {
        fn_1401ad9c0(pThis);
        pThis->RestoreBgm();
    }
}

// FUNCTION: DK4HD 0x140192ca0
void fn_140192ca0(COceanScene* pThis, BOOL bNear) {
    (void)pThis;
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    int nCurTown = fn_1401aba90();
    for (EFleet eFleet = (EFleet)0; eFleet < 0x45; ++eFleet) {
        if (eFleet != nCurTown) {
            CFleet* pFleet = (CFleet*)((void*)(GetFleet(eFleet)));
            if (fn_1400f8fc0(pFleet)) {
                continue;
            }
            if (pFleet->IsValid() && !fn_1400f8ef0(pFleet) && ((const CFleet*)(pFleet))->GetOrder() != 6) {
                switch (GetDistanceRank((*(const SPoint2D*)(&(posPlayerFleet))), (*(const SPoint2D*)(&(pFleet->GetPos()))), (int*)(0))) {
                case 0:
                    if (bNear) {
                        fn_14018e790(((void*)(GetFleetElement())), eFleet, 5);
                    }
                    break;
                case 1:
                case 2:
                    if (!bNear) {
                        fn_14018e790(((void*)(GetFleetElement())), eFleet, 5);
                    }
                    break;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140192e90
void fn_140192e90(COceanScene* pThis) {
    (void)pThis;
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        CFleet* pFleet = (CFleet*)fn_1400f1c20(((void*)(GetFleetElement())), eMobileFleet);
        if (pFleet != NULL && pFleet->IsValid() && GetDistanceRank((*(const SPoint2D*)(&(posPlayerFleet))), (*(const SPoint2D*)(&(pFleet->GetPos()))), (int*)(0)) == 3) {
            fn_140101900(((void*)(GetFleetElement())), eMobileFleet);
            if (fn_1400f8fc0(pFleet)) {
                ((CFleet*)(pFleet))->SetFlag(0, 1);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140193000
void fn_140193000(COceanScene* pThis) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    int ePlayerForce = GetPlayerForceIdHelper();
    int eBestTown = 0x62;
    unsigned int dwBestDist = 0x4000;
    CTown* pTown;
    for (ETown eTown = (ETown)0; eTown < 0x61; ++eTown) {
        pTown = Ocean_GetTown(eTown);
        if (pTown->IsValid() && ((const CTown*)(pTown))->IsDiscovered()) {
            SPoint posTown = pTown->GetPos();
            int nSize = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x30 : 0x20;
            posTown.x += nSize / 2;
            posTown.y += nSize / 2;
            unsigned int dwDist = (unsigned int)VecLengthSq(GetCrustDelta((*(const SPoint2D*)(&(posPlayerFleet))), (*(const SPoint2D*)(&(posTown)))));
            if (dwDist < dwBestDist) {
                int eForce = ((int)(((const CTown*)(pTown))->GetExclusiveForce()));
                if (eForce != 0x1A && eForce != ePlayerForce && ((int)(((const CForce*)(((CForce*)GetForce(eForce))))->GetRelation((EForce)(ePlayerForce)))) == 2) {
                    eBestTown = eTown;
                    dwBestDist = dwDist;
                }
            }
        }
    }
    if (eBestTown != 0x62) {
        ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_14055f8d0)), Ocean_GetTown(eBestTown)->GetName());
        ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->SetBattleTown((ETown)(eBestTown));
        fn_14018e940(pThis, 0x46, fn_1401aba90(), NULL);
    }
}

// FUNCTION: DK4HD 0x140193310
void fn_140193310(CEffectSprite* pThis) {
    if (pThis->m_p48 != NULL) {
        ((CSurface*)pThis->m_p48)->Release();
        delete (CSurface*)pThis->m_p48;
        pThis->m_p48 = NULL;
    }
    if (pThis->m_p50 != NULL) {
        ((CSurface*)pThis->m_p50)->Release();
        delete (CSurface*)pThis->m_p50;
        pThis->m_p50 = NULL;
    }
    pThis->m_n3C = 0;
    pThis->m_n38 = 0;
}

// FUNCTION: DK4HD 0x140193480
void fn_140193480(CDamageDisplay* pThis) {
    pThis->m_n08 = 0;
    pThis->m_n0C = 0;
}

// FUNCTION: DK4HD 0x1401935a0
void fn_1401935a0(CMapView* pThis) {
    fn_1401934b0((CDrawShipManager*)pThis->m_pD0);
}

// FUNCTION: DK4HD 0x1401935f0
void fn_1401935f0(CMobileShipInfo* pThis) {
    for (int i = 0; i < 2; ++i) {
        fn_140193480(&pThis->m_aDamage[i]);
    }
}

// FUNCTION: DK4HD 0x140193670
void fn_140193670(CShellInfo* pThis) {
    pThis->m_n08 = 0;
    pThis->m_n0C = -1;
}

// FUNCTION: DK4HD 0x1401936a0
void fn_1401936a0(CIntoBattleView* pThis, CObject* pObj) {
    CMobileShip* pShip = dynamic_cast<CMobileShip*>(pObj);
    void* pMF = GetFleetElement()->GetMobileFleet(((int)(((const CMobileShip*)(pShip))->GetMobileFleetID())));
    int eFleet = ((SMobileFleet*)pMF)->GetFleetID();
    void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
    int eForce = ((CFleet*)pFleet)->GetForceID();
    int ePlayerForce = GetPlayerForceIdHelper();
    if (eFleet == fn_1401aba90()) {
        return;
    } else if (eForce == ePlayerForce) {
        void* pAdmiral = ((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()));
        ShowPersonMessageTable((CPerson*)(pAdmiral), (const int*)(&(p1_g_Mes_1405602e8)));
        return;
    } else if (eForce == 0x1A) {
        ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_14055fbe0)));
    } else if (eForce == ((int)(((const CForce*)(((void*)GetPlayerForce())))->GetOverlord()))) {
        ShowNarrationMessageId(0x140);
        return;
    } else {
        CForce* pForce = ((CForce*)GetForce(eForce));
        if (ePlayerForce == ((int)(((const CForce*)(pForce))->GetOverlord()))) {
            ShowNarrationMessageId(0x140);
            return;
        }
        switch (((int)(((const CForce*)(pForce))->GetRelation((EForce)(ePlayerForce))))) {
        case 1:
            ShowNarrationMessageId(0x140);
            return;
        case 2:
            ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_14055fbe0)));
            break;
        default: {
            void* pLeader = ((void*)(((const CForce*)(pForce))->GetLeader()));
            if (((int)(((const CPerson*)(pLeader))->GetInfoLevel()))) {
                if (!ShowYesNoPostTable(1, (const int*)(&(p1_g_Mes_14055fc08)), pForce->GetName())) {
                    return;
                }
            } else {
                if (!ShowYesNoPostTable(1, (const int*)(&(p1_g_Mes_14055fc30)))) {
                    return;
                } else {
                    ((CPerson*)(pLeader))->SetInfoLevel((EInfoLevel)(1), TRUE);
                }
            }
            ShowPersonMessageTable((CPerson*)(pLeader), (const int*)(&(p1_g_Mes_140560350)));
            ((CForce*)(pForce))->SetRelation((EForce)(ePlayerForce), (EForceRelation)(2), (EForce)(0x1A));
            ((CForce*)(pForce))->AddAttitude((EForce)(ePlayerForce), -25);
            break;
        }
        }
    }
    fn_1400fe960(pMF, 2);
    fn_1400fe230(pFleet, 1);
    if (((CFleet*)pFleet)->GetTownID() != 0x62) {
        fn_1400eef90(pFleet);
    }
    pThis->EndModal((intptr_t)pFleet, TRUE);
}

// FUNCTION: DK4HD 0x140193a20
void fn_140193a20(COceanScene* pThis, CMobileShip* pShip) {
    if (pShip->IsValid()) {
        if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
            if (((const CMobileShip*)(pShip))->IsActive()) {
                fn_1401b6cb0((CFrameInfoSprite*)(pThis->m_pC8), (CMobileShip*)(pShip));
            }
        } else {
            int eFleet = ((int)(((const CMobileShip*)(pShip))->GetFleetID()));
            void* pFleet = ((void*)(GetFleet(eFleet)));
            void* pForce = ((CForce*)(((CFleet*)pFleet)->GetForce()));
            BOOL bShow = TRUE;
            if (((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(1)))) != 0x20) {
                bShow = FALSE;
            }
            if (((CFleet*)pFleet)->IsPlayerForce()) {
                bShow = TRUE;
            }
            if (bShow && pForce != NULL && ((const CForce*)(pForce))->IsKnown()) {
                ((CBalloon*)(((void*)(GetBalloon()))))->Hide();
                ShowFleetInformationView(eFleet, FALSE, NULL, 0x191);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140193b90
void fn_140193b90(CIntoBattleView* pThis, CObject* pObj) {
    CTown* pTown = dynamic_cast<CTown*>(pObj);
    int eTown = ((int)(((const CTown*)(pTown))->GetID()));
    int ePlayerForce = GetPlayerForceIdHelper();
    if (((const CTown*)(pTown))->GetShare((EForce)(ePlayerForce)) > 0) {
        return;
    }
    void* pPlayerForce = ((CForce*)GetForce(ePlayerForce));
    for (EForce eForce = (EForce)0; eForce < 0x19; ++eForce) {
        CForce* pForce = ((CForce*)GetForce(ePlayerForce));
        if (pForce->IsValid() && eForce != ePlayerForce && ((const CTown*)(pTown))->GetShare((EForce)(eForce)) > 0) {
            if (eForce == ((int)(((const CForce*)(pPlayerForce))->GetOverlord()))
                || ePlayerForce == ((int)(((const CForce*)(pForce))->GetOverlord()))
                || ((int)(((const CForce*)(pPlayerForce))->GetRelation((EForce)(eForce)))) == 1) {
                ShowNarrationMessageId(0x13F);
                return;
            }
        }
    }
    if (!ShowYesNoPostTable(1, (const int*)(&(p1_g_Mes_140560180)), pTown->GetName())) {
        return;
    }
    for (EFleet eFleet = (EFleet)0; eFleet < 0x45; ++eFleet) {
        CFleet* pFleet = (CFleet*)((void*)(GetFleet(eFleet)));
        if (pFleet->IsValid() && eTown == pFleet->GetTownID()) {
            int eForce = pFleet->GetForceID();
            if (eForce != 0x1A && ((const CTown*)(pTown))->GetShare((EForce)(eForce)) > 0 && GetCrtRandMod(3) == 0) {
                if (!((int)(fn_1400ebbb0(((void*)(GetFleetElement())), eFleet, 2)))) {
                    return;
                }
                ShowPersonMessageTable((CPerson*)(((CPerson*)(pFleet->GetLeaderPerson()))), (const int*)(&(p1_g_Mes_14055ffc8)));
                pThis->EndModal((intptr_t)pFleet, TRUE);
            }
        }
    }
    ((CTown*)(pTown))->SetHostile(1);
    ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->SetBattleTown((ETown)(eTown));
    pThis->EndModal((intptr_t)pObj, TRUE);
}

// FUNCTION: DK4HD 0x140193ef0
void fn_140193ef0(CInfoSurface* pThis, int eTown) {
    if (*(int*)pThis->m_dataA0 == eTown) {
        *(int*)pThis->m_dataA0 = 0x62;
    }
}

// FUNCTION: DK4HD 0x140193f30
void fn_140193f30(CInfoSurface* pThis, int eVillage) {
    if (*(int*)(pThis->m_dataA0 + 4) == eVillage) {
        *(int*)(pThis->m_dataA0 + 4) = 0x19;
    }
}

// FUNCTION: DK4HD 0x140193f70
void fn_140193f70(CMobileShip* pShip) {
    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
        if (((int)(((const CMobileShip*)(pShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
            for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < 0x1F; ++eShipCabin) {
                int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eShipCabin))));
                if (ePerson != 0xEC) {
                    void* pPerson = ((void*)(GetPerson(ePerson)));
                    switch (pShip->GetCabinKind(eShipCabin)) {
                    case 7:
                        ((CPerson*)(pPerson))->AddPhysicalExp(15, TRUE);
                        break;
                    case 2:
                        ((CPerson*)(pPerson))->AddPhysicalExp(10, TRUE);
                        break;
                    default:
                        ((CPerson*)(pPerson))->AddPhysicalExp(5, TRUE);
                        break;
                    }
                }
            }
        } else {
            void* pFleet = ((void*)(GetFleet(((int)(((const CMobileShip*)(pShip))->GetFleetID())))));
            if (((CFleet*)pFleet)->IsPlayerFleet()) {
                void* pCaptain = ((void*)(((const CShip*)(((void*)(((const CShipObject*)(pShip))->GetShip()))))->GetCaptain()));
                if (((const CPerson*)(pCaptain))->IsPlayerForce()) {
                    ((CPerson*)(pCaptain))->AddPhysicalExp(15, FALSE);
                }
            } else if (!fn_1400f8fc0(pFleet)) {
                ((CPerson*)(((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()))))->AddPhysicalExp(15, FALSE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401941a0
void fn_1401941a0(CCloudData* pThis, const RECT& rc, int nIdx) {
    for (int i = 0; i < sizeof(pThis->m_apSurf) / sizeof(pThis->m_apSurf[0]); ++i) {
        pThis->m_apSurf[i] = new CSurface();
        pThis->m_apSurf[i]->LoadFromFile("Weather.dk4", (int)((i + 5) + nIdx * sizeof(pThis->m_apSurf) / sizeof(pThis->m_apSurf[0])), 0, 1);
        Ocean_SetColorKeyPoint((CSurfaceBase*)(pThis->m_apSurf[i]), &POS_ZERO, -1);
    }
    SIZE size = ((CSurfaceBase*)pThis->m_apSurf[0])->GetSize();
    pThis->m_n08 = GetCrtRandMod(rc.right - rc.left - size.cx) + rc.left;
    pThis->m_n0C = GetCrtRandMod(rc.bottom - rc.top - size.cy) + rc.top;
}

// FUNCTION: DK4HD 0x140194400
BOOL fn_140194400(CEffectSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcDest = rc;
    fn_1401b8eb0((CSkySprite*)(pThis));
    for (int i = 0; i < sizeof(pThis->m_aCloud) / sizeof(pThis->m_aCloud[0]); ++i) {
        fn_1401941a0(&pThis->m_aCloud[i], rc, i);
    }
    if (!pThis->Attach(0xCB)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019b270(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x1401944f0
BOOL fn_1401944f0(CFrameInfoSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcDest = ScaleRect(rc, TRUE);
    pThis->m_pSurface = new CInfoSurface();
    SIZE pt = GetRectSize(rc);
    if (!pThis->m_pSurface->Create((const CSize*)&pt)) {
        goto Err;
    }
    fn_1401b7e20(pThis->m_pSurface, (*(const POINT*)(&(MakeSize(rc.left, rc.top)))));
    if (!pThis->Attach(0xD7)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019b310(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x140194740
BOOL fn_140194740(CFrameSprite* pThis, const RECT& rc, int nIdx) {
    *(RECT*)&pThis->m_rcDest = rc;
    pThis->m_pSurface = new CSurface();
    if (!pThis->m_pSurface->LoadFromFile("OcFrm.DK4", nIdx, 0, 0)) {
        goto Err;
    }
    if (!pThis->Attach(1)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019b3e0(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x140194870
BOOL CInfoSurface::Create(const CSize* pSize) {
    if (!CSurface::Create(pSize)) {
        return FALSE;
    }
    if (!Ocean_FillRectColor(this, NULL, 0xFF00FF)) {
        return FALSE;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(this), &POS_ZERO, -1)) {
        return FALSE;
    }
    m_pSurfD0 = new CSurface();
    if (!m_pSurfD0->LoadFromFile("OcFrm.DK4", 0x18, 0, 0)) {
        return FALSE;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(m_pSurfD0), &POS_ZERO, -1)) {
        return FALSE;
    }
    m_pSurfD8 = new CSurface();
    if (!m_pSurfD8->LoadFromFile("OcFrm.DK4", 0x19, 0, 0)) {
        return FALSE;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(m_pSurfD8), &POS_ZERO, -1)) {
        return FALSE;
    }
    m_pSurfE0 = new CSurface();
    if (!m_pSurfE0->LoadFromFile("OcFrm.DK4", 0x1A, 0, 0)) {
        return FALSE;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(m_pSurfE0), &POS_ZERO, -1)) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140194be0
BOOL fn_140194be0(CIntoBattleView* pThis, C3DMapData* pMapData) {
    pThis->m_p88 = pMapData;
    if (!pThis->CView::Create(0, NULL)) {
        return FALSE;
    }
    RECT rc;
    RECT rc2;
    for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
        CMobileShip* pShip = ((CMobileShip*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetMobileShip((EMobileShip)(eMobileShip))));
        if (pShip != NULL && pShip->IsValid() && ((const CMobileShip*)(pShip))->IsActive()) {
            CObject* pObj = pShip;
            if (pObj != NULL) {
                POINT mvecShip = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&(((const CCrustPos*)&((CFleet*)(fn_1401aba10()))->GetPos())->GetWorldPos()))), (*(const SPoint2D*)(&((*(const SWorldPos*)&((const CMobileShip*)pShip)->GetMicroPos()))))))));
                if (mvecShip.y > (fn_1401aa930((C3DMapData*)pThis->m_p88) - 0xC0) * 0x80) {
                    SOceanFloat2 pt;
                    pt.x = (float)mvecShip.x / 128.0f + 196.0f;
                    pt.y = (float)mvecShip.y / 128.0f + 192.0f;
                    float valLength = (float)fn_1401aca20(pShip);
                    if (((C3DMapData*)pThis->m_p88)->ProjectPoint(&pt, NULL, &valLength)) {
                        rc.left = (int)(pt.x - valLength * 0.5f);
                        rc.right = (int)(pt.x + valLength * 0.5f);
                        rc.top = (int)(pt.y - valLength * 0.625f);
                        rc.bottom = (int)(pt.y + valLength * 0.375f);
                        if (IntersectRectHelper(((const C3DMapData*)pThis->m_p88)->GetRect(), rc, rc2)) {
                            CIntoBattleViewButton* pBtn = new CIntoBattleViewButton(((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(1)))) != 0x20);
                            pBtn->Create(rc2, (intptr_t)pObj, pThis);
                            pBtn->Open();
                        }
                    }
                }
            }
        }
    }
    for (ETown eTown = (ETown)0; eTown < 0x61; ++eTown) {
        CTown* pTown = Ocean_GetTown(eTown);
        if (pTown != NULL && pTown->IsValid()) {
            void* pObj = pTown;
            if (pObj != NULL) {
                SPoint posTown = pTown->GetPos();
                int nSize = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x30 : 0x20;
                posTown.x += nSize / 2;
                posTown.y += nSize / 2;
                POINT vecTown = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&(((CFleet*)(fn_1401aba10()))->GetPos()))), (*(const SPoint2D*)(&(posTown)))))));
                if (vecTown.y > fn_1401aa930((C3DMapData*)pThis->m_p88) - 0xC0) {
                    SOceanFloat2 pt;
                    pt.x = (float)vecTown.x + 196.0f;
                    pt.y = (float)vecTown.y + 192.0f;
                    float valLength = (float)nSize;
                    if (((C3DMapData*)pThis->m_p88)->ProjectPoint(&pt, NULL, &valLength)) {
                        rc.left = (int)(pt.x - valLength * 0.5f);
                        rc.right = (int)(pt.x + valLength * 0.5f);
                        rc.top = (int)(pt.y - valLength * 0.375f);
                        rc.bottom = (int)(pt.y + valLength * 0.375f);
                        if (IntersectRectHelper(((const C3DMapData*)pThis->m_p88)->GetRect(), rc, rc2)) {
                            CIntoBattleViewButton* pBtn = new CIntoBattleViewButton(((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(1)))) != 0x20);
                            pBtn->Create(rc2, (intptr_t)pObj, pThis);
                            pBtn->Open();
                        }
                    }
                }
            }
        }
    }
    Ocean_SetRectValues(*(&rc), 0x5D9, 0x336, 0x711, 0x37A);
    rc = ScaleRect(rc, TRUE);
    pThis->m_p80 = new CStandardGraphicalButton();
    if (!((CStandardGraphicalButton*)pThis->m_p80)->Create(0x12C, rc, 0, pThis, "InfoBox.dk4", 0x44, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE)) {
        goto Err;
    }
    ((CStandardGraphicalButton*)pThis->m_p80)->Open();
    pThis->Open();
    return TRUE;
Err:
    pThis->Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x140195900
BOOL fn_140195900(CLandTextureSurface* pThis, const CSize* pSize, void* pArg) {
    pThis->m_p20 = pArg;
    pThis->m_p28 = new CTextureSurface();
    if (!((CTextureSurface*)pThis->m_p28)->LoadFromFile("Chip.DK4", 0, 0, 0)) {
        goto Err;
    }
    pThis->m_n18 = ((CTextureSurface*)pThis->m_p28)->vfunc_28((void*)&POS_ZERO, 0xFF);
    pThis->m_p08 = new CTextureSurface();
    if (!((CTextureSurface*)pThis->m_p08)->CTextureSurface::Create(pSize)) {
        goto Err;
    }
    if (g_SystemData.GetMessageSpeed() != 2) {
        if (!((CTextureSurface*)pThis->m_p08)->SetColorKey(pThis->m_n18)) {
            goto Err;
        }
    }
    pThis->m_p10 = new CTextureSurface();
    if (!((CTextureSurface*)pThis->m_p10)->CTextureSurface::Create(pSize)) {
        goto Err;
    }
    fn_1401a76b0(pThis);
    return TRUE;
Err:
    pThis->Destroy();
    return FALSE;
}

// FUNCTION: DK4HD 0x140195be0
BOOL fn_140195be0(CMapSolidSprite* pThis, const RECT& rc, void* pArg) {
    *(RECT*)&pThis->m_rcBound = rc;
    pThis->m_p40 = new CTexture();
    CSize ptSize;
    ptSize.Set(0x3C0, 0x200);
    if (!((CTexture*)pThis->m_p40)->Create(&ptSize)) {
        goto Err;
    }
    if (!((CTexture*)pThis->m_p40)->LoadFromG1T("Chip.DK4", 0)) {
        goto Err;
    }
    if (g_SystemData.GetMessageSpeed() != 2) {
        pThis->m_p48 = new COceanTextureSurface();
        ptSize.Set(0x5C0, 0x400);
        if (!((COceanTextureSurface*)pThis->m_p48)->Create(&ptSize)) {
            goto Err;
        }
    }
    pThis->m_p50 = new CLandTextureSurface();
    ptSize.Set(0x3E0, 0x220);
    if (!fn_140195900((CLandTextureSurface*)pThis->m_p50, &ptSize, pArg)) {
        goto Err;
    }
    pThis->m_p58 = new CTextureSurface();
    if (!((CTextureSurface*)pThis->m_p58)->LoadFromFile("Chip.DK4", 1, 0, 0)) {
        goto Err;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CTextureSurface*)pThis->m_p58), &POS_ZERO, -1)) {
        goto Err;
    }
    pThis->m_p60 = new CTextureSurface();
    if (!((CTextureSurface*)pThis->m_p60)->LoadFromFile("Chip.DK4", 2, 0, 0)) {
        goto Err;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CTextureSurface*)pThis->m_p60), &POS_ZERO, -1)) {
        goto Err;
    }
    pThis->m_p68 = new CTextureSurface();
    if (!((CTextureSurface*)pThis->m_p68)->LoadFromFile("Chip.DK4", 3, 0, 0)) {
        goto Err;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CTextureSurface*)pThis->m_p68), &POS_ZERO, -1)) {
        goto Err;
    }
    if (!pThis->Attach(0xC9)) {
        goto Err;
    }
    pThis->m_p80 = new CSurface();
    if (!((CSurface*)pThis->m_p80)->LoadFromFile("Chip.DK4", 5, 0, 1)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019b730(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x1401962a0
BOOL fn_1401962a0(CMapView* pThis, const RECT& rcMap, int nId, CView* pParent, void* pArg) {
    if (!pThis->CRectView::Create(rcMap, nId, pParent)) {
        goto Err;
    }
    pThis->m_p98 = new C3DMapData(rcMap);
    if (!fn_1401b5df0((C3DMapData*)pThis->m_p98, 0)) {
        goto Err;
    }
    pThis->m_pD0 = new CDrawShipManager((COceanScene*)pThis->m_p98);
    pThis->m_pA0 = new CMapSolidSprite((C3DMapData*)pThis->m_p98);
    if (!fn_140195be0((CMapSolidSprite*)pThis->m_pA0, rcMap, pArg)) {
        goto Err;
    }
    pThis->m_pB0 = new CSkySprite();
    RECT rc = rcMap;
    SetRectHeight(rc, 0x60);
    if (!fn_14019a8a0((CSkySprite*)pThis->m_pB0, rc)) {
        goto Err;
    }
    pThis->m_pB8 = new CShipSprite(0, pThis->m_pD0);
    if (!fn_14019a490((CShipSprite*)pThis->m_pB8, rcMap)) {
        goto Err;
    }
    pThis->m_pC0 = new CShipSprite(1, pThis->m_pD0);
    if (!fn_14019a490((CShipSprite*)pThis->m_pC0, rcMap)) {
        goto Err;
    }
    fn_1401898f0((CMapSolidSprite*)pThis->m_pA0, pThis->m_pC0, pThis->m_pB8);
    pThis->m_pC8 = new CEffectSprite();
    if (!fn_140194400((CEffectSprite*)pThis->m_pC8, rcMap)) {
        goto Err;
    }
    return TRUE;
Err:
    pThis->Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x1401968e0
void fn_1401968e0(CMobileShipInfo* pThis) {
    if (pThis->m_pSurf == NULL) {
        pThis->m_n18 = GetCrtRandMod(16);
        pThis->m_pSurf = new CSurface();
        int nSize = (fn_1401aea90(*(int*)pThis->m_data48) && !fn_1401ae950(*(int*)pThis->m_data48) && *(int*)pThis->m_data48 != 0x24) ? 0x100 : 0x80;
        CSize pt;
        pt.cx = nSize;
        pt.cy = nSize;
        if (!pThis->m_pSurf->Create(&pt)) {
            goto Err;
        }
        pThis->m_n10 = pThis->m_pSurf->vfunc_28((void*)&POS_ZERO, 0xFF00FF);
        if (!pThis->m_pSurf->SetColorKey(pThis->m_n10)) {
            goto Err;
        }
    }
    return;
Err:
    pThis->Destroy();
}

// FUNCTION: DK4HD 0x140196b00
BOOL fn_140196b00(COceanScene* pThis) {
    RECT rc;
    CSize pt;
    if (!((CView*)((uint8_t*)pThis + 8))->Create(0, NULL)) {
        goto Err;
    }
    *(uint8_t*)pThis->m_data98 = 0;
    *(int32_t*)(pThis->m_data98 + 4) = (int)((CPlayerFleetData*)fn_1401aba50())->GetWeather();
    *(int32_t*)(pThis->m_data98 + 8) = 0x62;
    *(int32_t*)(pThis->m_data98 + 0xC) = 0x19;
    pThis->m_cAngleA8 = ((const CMobileShip*)((CMobileShip*)(((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0))))->GetAngle();
    *(int32_t*)(pThis->m_padA9 + 3) = 1;
    fn_1401b1310(pThis);

    Ocean_SetRectValues(*(&rc), 0x5E2, 0x22D, 0x658, 0x2A3);
    rc = ScaleRect(rc, TRUE);
    pThis->m_pD8 = new CShipStateSprite();
    if (!fn_14019a6f0((CShipStateSprite*)pThis->m_pD8, rc)) {
        goto Err;
    }

    if (!((COceanMapData*)((uint8_t*)pThis + 0x88))->Load()) {
        goto Err;
    }
    fn_1401ab630(pThis, &rc);
    pThis->m_pB0 = new CMapView();
    if (!fn_1401962a0((CMapView*)pThis->m_pB0, rc, 0, (CView*)pThis, (COceanMapData*)pThis)) {
        goto Err;
    }
    ((CMapView*)pThis->m_pB0)->Open();

    Ocean_SetRectValues(*(&rc), 0x348, 0x204, 0x438, 0x234);
    rc = ScaleRect(rc, TRUE);
    pThis->m_pF0 = new CPauseSprite();
    if (!fn_1401997a0((CPauseSprite*)pThis->m_pF0, rc)) {
        goto Err;
    }

    Ocean_SetRectValues(*(&rc), 0x690, 0x22C, 0x706, 0x2A2);
    rc = ScaleRect(rc, TRUE);
    pThis->m_pE0 = new CWheelSprite();
    if (!fn_14019aa50((CWheelSprite*)pThis->m_pE0, rc)) {
        goto Err;
    }
    pThis->m_pB8 = new CWheelView();
    if (!fn_14019acd0((CWheelView*)pThis->m_pB8, rc, 0, (CView*)pThis)) {
        goto Err;
    }
    ((CWheelView*)pThis->m_pB8)->Open();

    pThis->m_pC8 = new CFrameInfoSprite();
    Ocean_SetRectValues(*(&rc), 0x56C, 0x64, 0x77A, 0x230);
    if (!fn_1401944f0((CFrameInfoSprite*)pThis->m_pC8, rc)) {
        goto Err;
    }

    pThis->m_pD0 = new CRightFrameSprite();
    Ocean_SetRectValues(*(&rc), 0x58F, 0x81, 0x759, 0x3E5);
    rc = ScaleRect(rc, TRUE);
    if (!fn_140199ac0((CRightFrameSprite*)pThis->m_pD0, rc)) {
        goto Err;
    }

    pThis->m_pE8 = new CSpeedBarSprite();
    Ocean_SetRectValues(*(&rc), 0x5DF, 0x396, 0x707, 0x39E);
    rc = ScaleRect(rc, TRUE);
    if (!((CSpeedBarSprite*)pThis->m_pE8)->Create(rc)) {
        goto Err;
    }

    pThis->m_pC0 = new CSurfaceSprite();
    ((CSurfaceSprite*)pThis->m_pC0)->LoadFromFile("TownGrp.DK4", 1, 0, 0);
    rc = MakeRectLTRB(0xC7, 0x3C4, 0x4EF, 0x434);
    rc = ScaleRect(rc, TRUE);
    ((CSurfaceSprite*)pThis->m_pC0)->Attach(rc, 0x12C, NULL);

    pt.Set(0xEB, 0x3E1);
    EOcSceneBtn eOSBI;
    int nIdx;
    int j;
    int k;
    for (eOSBI = (EOcSceneBtn)0; eOSBI < 5; ++eOSBI) {
        nIdx = eOSBI;
        pThis->m_apF8[nIdx] = new CStandardGraphicalButton();
        rc.left = pt.cx;
        rc.top = pt.cy;
        SetRectWidth(rc, 0xB6);
        SetRectHeight(rc, 0x4A);
        rc = ScaleRect(rc, TRUE);
        static const int anIconIdx[5] = { 0, 3, 6, 9, 12 };
        if (!((CStandardGraphicalButton*)pThis->m_apF8[nIdx])->Create(0x12D, rc, eOSBI, (CView*)pThis, "IconJP.dk4", anIconIdx[nIdx], NULL, TRUE, NULL, FALSE)) {
            goto Err;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CSurfaceBase*)(CStandardGraphicalButton*)pThis->m_apF8[nIdx]), &POS_ZERO, -1)) {
            goto Err;
        }
        ((CStandardGraphicalButton*)pThis->m_apF8[nIdx])->Open();
        pt.cx += 0xC9;
    }

    int aeSailButton[2][2] = { { 6, 7 }, { 8, 9 } };
    pt.Set(0x601, 0x2BD);
    for (eOSBI = (EOcSceneBtn)5; eOSBI < 7; ++eOSBI) {
        nIdx = eOSBI - 5;
        for (j = 0; j < 2; ++j) {
            pThis->m_ap168[nIdx][j] = new CSurface();
            if (!((CSurface*)pThis->m_ap168[nIdx][j])->LoadFromFile("OcFrm.DK4", aeSailButton[nIdx][j], 0, 0)) {
                goto Err;
            }
        }
        pThis->m_ap120[nIdx] = new CSurfaceSpriteNonFocusButton;
        rc.left = pt.cx;
        rc.top = pt.cy;
        SetRectSize(rc, *(const SIZE*)&((CSurfaceBase*)pThis->m_ap168[nIdx][0])->GetSize());
        rc = ScaleRect(rc, TRUE);
        if (!((CSurfaceSpriteModelButton*)(pThis->m_ap120[nIdx]))->Create(0x12C, rc, (CSurface*)pThis->m_ap168[nIdx][0], (CSurface*)pThis->m_ap168[nIdx][1], eOSBI, (CView*)pThis, TRUE)) {
            goto Err;
        }
        ((CSurfaceSpriteNonFocusButton*)pThis->m_ap120[nIdx])->Open();
        pt.cx += 0x72;
    }

    int aeOperateButton[4][2][2] = {
        { { 0x0A, 0x0B }, { -1, -1 } },
        { { 0x0E, 0x0F }, { -1, -1 } },
        { { 0x10, 0x11 }, { 0x12, 0x13 } },
        { { 0x14, 0x15 }, { 0x16, 0x17 } },
    };
    pt.Set(0x5BE, 0x334);
    for (eOSBI = (EOcSceneBtn)7; eOSBI < 0xB; ++eOSBI) {
        nIdx = eOSBI - 7;
        for (j = 0; j < 2; ++j) {
            for (k = 0; k < 2; ++k) {
                if (aeOperateButton[nIdx][j][k] != -1) {
                    pThis->m_ap188[nIdx][j][k] = new CSurface();
                    if (!((CSurface*)pThis->m_ap188[nIdx][j][k])->LoadFromFile("OcFrm.DK4", aeOperateButton[nIdx][j][k], 0, 0)) {
                        goto Err;
                    }
                }
            }
        }
        pThis->m_ap130[nIdx] = new CSurfaceSpritePushButton();
        rc.left = pt.cx;
        rc.top = pt.cy;
        SetRectSize(rc, *(const SIZE*)&((CSurfaceBase*)pThis->m_ap188[nIdx][0][0])->GetSize());
        rc = ScaleRect(rc, TRUE);
        if (!((CSurfaceSpriteModelButton*)(pThis->m_ap130[nIdx]))->Create(0x12C, rc, (CSurface*)pThis->m_ap188[nIdx][0][0], (CSurface*)pThis->m_ap188[nIdx][0][1], eOSBI, (CView*)pThis, TRUE)) {
            goto Err;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CSurfaceBase*)(CSurfaceSpritePushButton*)pThis->m_ap130[nIdx]), &POS_ZERO, -1)) {
            goto Err;
        }
        ((CSurfaceSpritePushButton*)pThis->m_ap130[nIdx])->Open();
        pt.cx += 0x5C;
    }

    if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
        ((CSurfaceSpritePushButton*)pThis->m_ap130[2])->ChangeSurface((CSurface*)pThis->m_ap188[2][1][0], (CSurface*)pThis->m_ap188[2][1][1]);
        fn_1401b6e20((CRightFrameSprite*)((CWheelSprite*)pThis->m_pE0), 1);
    }
    if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(0))) {
        ((CSurfaceSpritePushButton*)pThis->m_ap130[3])->ChangeSurface((CSurface*)pThis->m_ap188[3][1][0], (CSurface*)pThis->m_ap188[3][1][1]);
    }
    if (((const CScene*)(pThis))->GetCurSceneDesc().GetSubType() == 0 && ((const SSceneDesc*)(((void*)(&(((const CScene*)(pThis))->GetCurSceneDesc())))))->GetOceanMode()) {
        fn_14018a640(pThis, FALSE);
    }
    ((CBalloon*)(((void*)(GetBalloon()))))->Suspend();
    return TRUE;
Err:
    ((CView*)((uint8_t*)pThis + 8))->Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x140198a60
BOOL fn_140198a60(COceanStillSprite* pThis, CSurface* pSurf) {
    pThis->m_pSurface = pSurf;
    SIZE ptSize = ((CSurfaceBase*)pThis->m_pSurface)->GetSize();
    ptSize.cx /= 2;
    ptSize.cy /= 2;
    *(RECT*)&pThis->m_rcDest = ScaleRect(RECT{ 0x2EE - ptSize.cx, 0x14E - ptSize.cy, ptSize.cx + 0x2EE, ptSize.cy + 0x14E }, TRUE);
    if (!pThis->Attach(0x190)) {
        goto Err;
    }
    pThis->Invalidate();
    return TRUE;
Err:
    fn_14019cbb0(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x140198c50
BOOL fn_140198c50(COceanStillSprite* pThis, const char* pszFile, int nIdx) {
    SIZE ptSize;
    pThis->m_pSurface = new CSurface();
    if (!pThis->m_pSurface->LoadFromFile(pszFile, nIdx, 0, 0)) {
        goto Err;
    }
    ptSize = *(const SIZE*)&((CSurfaceBase*)pThis->m_pSurface)->GetSize();
    ptSize.cx /= 2;
    ptSize.cy /= 2;
    *(RECT*)&pThis->m_rcDest = ScaleRect(RECT{ 0x2EE - ptSize.cx, 0x14E - ptSize.cy, ptSize.cx + 0x2EE, ptSize.cy + 0x14E }, TRUE);
    if (!pThis->Attach(0x190)) {
        goto Err;
    }
    pThis->Invalidate();
    return TRUE;
Err:
    fn_14019cbb0(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x140198f00
BOOL COceanSurface::Create(const CSize* pSize) {
    if (!CSurface::Create(pSize)) {
        goto Err;
    }
    CSurface* pSrc = new CSurface();
    if (!pSrc->LoadFromFile("Chip.DK4", 4, 0, 0)) {
        delete pSrc;
        goto Err;
    }
    RECT rcSrc;
    rcSrc.left = 0;
    rcSrc.top = 0;
    rcSrc.right = 0x200;
    rcSrc.bottom = 0x200;
    RECT rcDest;
    for (rcDest.top = 0; rcDest.top < pSize->cy; rcDest.top += GetRectHeight(rcSrc)) {
        for (rcDest.left = 0; rcDest.left < pSize->cx; rcDest.left += GetRectWidth(rcSrc)) {
            SetRectSize(rcDest, GetRectSize(rcSrc));
            if (!CopyFrom(pSrc, &rcDest, &rcSrc)) {
                delete pSrc;
                goto Err;
            }
        }
    }
    pSrc->Release();
    delete pSrc;
    *(SPoint*)&m_n90 = ((CFleet*)(fn_1401aba10()))->GetPos();
    return TRUE;
Err:
    Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x140199350
BOOL COceanTextureSurface::Create(const CSize* pSize) {
    if (!CTextureSurface::Create(pSize)) {
        goto Err;
    }
    CTextureSurface* pSrc = new CTextureSurface();
    if (!pSrc->LoadFromFile("Chip.DK4", 4, 0, 0)) {
        delete pSrc;
        goto Err;
    }
    RECT rcSrc;
    rcSrc.left = 0;
    rcSrc.top = 0;
    rcSrc.right = 0x200;
    rcSrc.bottom = 0x200;
    RECT rcDest;
    for (rcDest.top = 0; rcDest.top < pSize->cy; rcDest.top += GetRectHeight(rcSrc)) {
        for (rcDest.left = 0; rcDest.left < pSize->cx; rcDest.left += GetRectWidth(rcSrc)) {
            SetRectSize(rcDest, GetRectSize(rcSrc));
            if (!fn_1401ab000((CSurface*)(this), (CSurfaceBase*)(pSrc), &rcDest, &rcSrc)) {
                delete pSrc;
                goto Err;
            }
        }
    }
    pSrc->Release();
    delete pSrc;
    *(SPoint*)&m_n78 = ((CFleet*)(fn_1401aba10()))->GetPos();
    return TRUE;
Err:
    Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x1401997a0
BOOL fn_1401997a0(CPauseSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcDest = rc;
    pThis->m_pSurf = new CSurface();
    if (!pThis->m_pSurf->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(*(const RECT*)&pThis->m_rcDest))))) {
        goto Err;
    }
    DWORD dwColorKey = pThis->m_pSurf->vfunc_28((void*)&POS_ZERO, 0xFF00FF);
    pThis->m_pSurf->SetColorKey(dwColorKey);
    pThis->m_pSurf->FillRect(NULL, dwColorKey);
    {
        CSurfaceTextArea cWriter(pThis->m_pSurf);
        CSize ptFontSize = *reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 0x18, 0x30 }, TRUE)));
        cWriter.SetFontSize(&ptFontSize);
        cWriter.SetTextColor(0xFFEAEAEA);
        ((CTextArea*)(&cWriter))->SetPosXY(0, 0);
        cWriter.Printf("\x82o\x82`\x82t\x82r\x82""d");
    }
    if (!pThis->Attach(0xCB)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019cc90(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x140199ac0
BOOL fn_140199ac0(CRightFrameSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcDest = rc;
    pThis->m_p40 = new CSurface();
    if (!((CSurface*)pThis->m_p40)->LoadFromFile("OcFrm.DK4", 4, 0, 0)) {
        goto Err;
    }
    pThis->m_p48 = new CSurface();
    if (!((CSurface*)pThis->m_p48)->LoadFromFile("OcFrm.DK4", 5, 0, 0)) {
        goto Err;
    }
    pThis->m_p50 = new CSurfaceSprite();
    int nOffX = 0x4B6;
    int nOffY = 0x11;
    ((CSurfaceSprite*)pThis->m_p50)->LoadFromFile("TownGrp.DK4", 0x3C, 0, 0);
    {
        CSurfaceTextArea cWriter((CSurfaceSprite*)pThis->m_p50);
        cWriter.SetTextColor(0xFFEAEAEA);
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetMonthDayTick((int*)(pThis->m_data60 + 0), (int*)(pThis->m_data60 + 4), (int*)(pThis->m_data60 + 8));
        POINT posDate;
        posDate.x = 0x4DE - nOffX;
        posDate.y = 0x2C - nOffY;
        ((CTextArea*)(&cWriter))->SetPos(*(&posDate));
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 0x10, 0x20 })));
        cWriter.Printf("%2s\x8c\x8e%2s\x93\xfa",
            ((const char*)(LongToString(*(int*)(pThis->m_data60 + 0) + 1))),
            ((const char*)(LongToString(*(int*)(pThis->m_data60 + 4) + 1))));
        *(int*)(pThis->m_data60 + 0xC) = (int)((CPlayerFleetData*)fn_1401aba50())->GetWeather();
        const char* pszState = Ocean_GetWeatherName(*(int*)(pThis->m_data60 + 0xC), "\x92\xca\x8f\xed");
        RECT rcStateKind = MakeRectWH(0x597 - nOffX, 0x2D - nOffY, 0xB4, 0x1E);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 0xF, 0x1E })));
        cWriter.SetRect(rcStateKind);
        cWriter.DrawTextCenter(pszState, FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        cWriter.InitArea();
        RECT rcCoin = MakeRectWH(0x65C - nOffX, 0x27 - nOffY, 0x2A, 0x2A);
        ((CSurfaceSprite*)pThis->m_p50)->LoadG1TEx("TownGrp.DK4", 0x3D, &rcCoin, NULL, 0, 0);
        *(uint32_t*)(pThis->m_data60 + 0x10) = ((const CForce*)(((void*)GetPlayerForce())))->GetMoney();
        RECT rcMoney = MakeRectWH(0x687 - nOffX, 0x2C - nOffY, 0xBE, 0x20);
        cWriter.SetRect(rcMoney);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 0x10, 0x20 })));
        cWriter.DrawTextRight(((const char*)(LongToString(*(uint32_t*)(pThis->m_data60 + 0x10)))), NULL);
        cWriter.InitArea();
        ((CSurfaceSprite*)pThis->m_p50)->Invalidate();
    }
    pThis->m_p58 = new CSurface();
    if (!((CSurface*)pThis->m_p58)->LoadFromFile("InfoBox2.dk4", 0x48, 0, 0)) {
        goto Err;
    }
    if (!pThis->Attach(0xD6)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019cd70(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019a400
BOOL fn_14019a400(CSearchCircleSolidSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcBound = rc;
    if (!pThis->Attach(0xC9)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019d0a0(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019a490
BOOL fn_14019a490(CShipSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcDest = rc;
    pThis->m_p48 = new CSurface();
    CSize ptSize;
    ptSize.cx = p1_g_SizeShipIcon.cx * 3;
    ptSize.cy = p1_g_SizeShipIcon.cy;
    if (!((CSurface*)pThis->m_p48)->Create(&ptSize)) {
        goto Err;
    }
    pThis->m_n50 = ((CSurface*)pThis->m_p48)->vfunc_28((void*)&POS_ZERO, 0xFF00FF);
    ((CSurface*)pThis->m_p48)->SetColorKey(pThis->m_n50);
    if (!pThis->Attach(0xC9 + (fn_1401aee70((const void*)(pThis)) ? 1 : -1))) {
        goto Err;
    }
    *(DWORD*)(pThis->m_data54 + 0) = ((CDDrawManager*)&g_DisplayManager)->ConvertColor(0x39290C);
    *(DWORD*)(pThis->m_data54 + 4) = ((CDDrawManager*)&g_DisplayManager)->ConvertColor(0xFF);
    return TRUE;
Err:
    fn_14019d0e0(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019a6f0
BOOL fn_14019a6f0(CShipStateSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcBound = rc;
    *(int*)(pThis->m_data48 + 0) = (pThis->m_rcBound.right + pThis->m_rcBound.left) / 2;
    *(int*)(pThis->m_data48 + 4) = (pThis->m_rcBound.bottom + pThis->m_rcBound.top) / 2;
    pThis->m_p38 = new CTexture();
    if (!((CTexture*)pThis->m_p38)->LoadFromFile("OcFrm.DK4", 0, 0, 0)) {
        goto Err;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CTexture*)pThis->m_p38), &POS_ZERO, -1)) {
        goto Err;
    }
    ((CTexture*)pThis->m_p38)->IsTextureReady();
    if (!pThis->Attach(0x12C)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019d1b0(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019a8a0
BOOL fn_14019a8a0(CSkySprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcDest = rc;
    if (!pThis->Attach(1)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019d280(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019a930
BOOL CSpeedBarSprite::Create(const RECT& rc) {
    *(RECT*)&m_rcDest = rc;
    m_pSurf = new CSurface();
    if (!m_pSurf->LoadFromFile("OcFrm.DK4", 3, 0, 0)) {
        goto Err;
    }
    if (!Attach(0x12C)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019d4b0(this);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019aa50
BOOL fn_14019aa50(CWheelSprite* pThis, const RECT& rc) {
    *(RECT*)&pThis->m_rcBound = rc;
    pThis->m_p40 = new CTexture();
    if (!((CTexture*)pThis->m_p40)->LoadFromFile("OcFrm.DK4", 1, 0, 0)) {
        goto Err;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CTexture*)pThis->m_p40), &POS_ZERO, -1)) {
        goto Err;
    }
    ((CTexture*)pThis->m_p40)->IsTextureReady();
    pThis->m_p48 = new CTexture();
    if (!((CTexture*)pThis->m_p48)->LoadFromFile("OcFrm.DK4", 2, 0, 0)) {
        goto Err;
    }
    if (!Ocean_SetColorKeyPoint((CSurfaceBase*)((CTexture*)pThis->m_p48), &POS_ZERO, -1)) {
        goto Err;
    }
    ((CTexture*)pThis->m_p48)->IsTextureReady();
    if (!pThis->Attach(0x12C)) {
        goto Err;
    }
    return TRUE;
Err:
    fn_14019d580(pThis);
    return FALSE;
}

// FUNCTION: DK4HD 0x14019acd0
BOOL fn_14019acd0(CWheelView* pThis, const RECT& rc, int nId, CView* pParent) {
    if (!pThis->CRectView::Create(rc, nId, pParent)) {
        goto Err;
    }
    return TRUE;
Err:
    pThis->Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x14019ad60
void fn_14019ad60(CMobileShip* pShip) {
    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
        if (((int)(((const CMobileShip*)(pShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
            for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < 0x1F; ++eShipCabin) {
                int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eShipCabin))));
                if (ePerson != 0xEC) {
                    void* pPerson = ((void*)(GetPerson(ePerson)));
                    switch (pShip->GetCabinKind(eShipCabin)) {
                    case 8:
                        ((CPerson*)(pPerson))->AddPhysicalExp(5, TRUE);
                        break;
                    case 2:
                        ((CPerson*)(pPerson))->AddPhysicalExp(3, TRUE);
                        break;
                    default:
                        ((CPerson*)(pPerson))->AddPhysicalExp(1, TRUE);
                        break;
                    }
                }
            }
        } else {
            void* pFleet = ((void*)(GetFleet(((int)(((const CMobileShip*)(pShip))->GetFleetID())))));
            if (((CFleet*)pFleet)->IsPlayerFleet()) {
                void* pCap = ((void*)(((const CShip*)(((void*)(((const CShipObject*)(pShip))->GetShip()))))->GetCaptain()));
                if (((const CPerson*)(pCap))->IsPlayerForce()) {
                    ((CPerson*)(pCap))->AddPhysicalExp(5, FALSE);
                }
            } else if (!fn_1400f8fc0(pFleet)) {
                ((CPerson*)(((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()))))->AddPhysicalExp(5, FALSE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14019af90
void CMobileShipInfo::Destroy() {
    if (m_pSurf != NULL) {
        m_pSurf->Release();
        delete m_pSurf;
        m_pSurf = NULL;
    }
}

// FUNCTION: DK4HD 0x14019b050
void fn_14019b050(COceanScene* pThis) {
    (void)pThis;
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid()) {
            fn_140101900(((void*)(GetFleetElement())), eMobileFleet);
        }
    }
}

// FUNCTION: DK4HD 0x14019b100
void fn_14019b100(void* pThis, int nBit) {
    *(uint8_t*)((uint8_t*)pThis + 0xFFC) &= ~(1 << nBit);
}

// FUNCTION: DK4HD 0x14019b170
void fn_14019b170(CCloudData* pThis) {
    for (int i = 0; i < sizeof(pThis->m_apSurf) / sizeof(pThis->m_apSurf[0]); ++i) {
        pThis->m_apSurf[i]->Release();
        delete pThis->m_apSurf[i];
        pThis->m_apSurf[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x14019b270
void fn_14019b270(CEffectSprite* pThis) {
    pThis->Detach();
    fn_140193310((CEffectSprite*)(pThis));
    for (int i = 0; i < sizeof(pThis->m_aCloud) / sizeof(pThis->m_aCloud[0]); ++i) {
        fn_14019b170(&pThis->m_aCloud[i]);
    }
}

// FUNCTION: DK4HD 0x14019b310
void fn_14019b310(CFrameInfoSprite* pThis) {
    pThis->Detach();
    if (pThis->m_pSurface != NULL) {
        pThis->m_pSurface->Release();
        delete pThis->m_pSurface;
        pThis->m_pSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x14019b3e0
void fn_14019b3e0(CFrameSprite* pThis) {
    pThis->Detach();
    if (pThis->m_pSurface != NULL) {
        pThis->m_pSurface->Release();
        delete pThis->m_pSurface;
        pThis->m_pSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x14019b4b0
void CIntoBattleView::Release() {
    CView::Release();
    m_p88 = NULL;
    DestroyChildren();
}

// FUNCTION: DK4HD 0x14019b510
void CLandTextureSurface::Destroy() {
    if (m_p08 != NULL) {
        ((CSurfaceBase*)m_p08)->Release();
        delete (CSurfaceBase*)m_p08;
        m_p08 = NULL;
    }
    if (m_p10 != NULL) {
        ((CSurfaceBase*)m_p10)->Release();
        delete (CSurfaceBase*)m_p10;
        m_p10 = NULL;
    }
    if (m_p28 != NULL) {
        ((CSurfaceBase*)m_p28)->Release();
        delete (CSurfaceBase*)m_p28;
        m_p28 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019b730
void fn_14019b730(CMapSolidSprite* pThis) {
    pThis->Detach();
    if (pThis->m_p68 != NULL) {
        ((CSurfaceBase*)pThis->m_p68)->Release();
        delete (CSurfaceBase*)pThis->m_p68;
        pThis->m_p68 = NULL;
    }
    if (pThis->m_p60 != NULL) {
        ((CSurfaceBase*)pThis->m_p60)->Release();
        delete (CSurfaceBase*)pThis->m_p60;
        pThis->m_p60 = NULL;
    }
    if (pThis->m_p58 != NULL) {
        ((CSurfaceBase*)pThis->m_p58)->Release();
        delete (CSurfaceBase*)pThis->m_p58;
        pThis->m_p58 = NULL;
    }
    if (pThis->m_p48 != NULL) {
        ((CSurfaceBase*)pThis->m_p48)->Release();
        delete (CSurfaceBase*)pThis->m_p48;
        pThis->m_p48 = NULL;
    }
    if (pThis->m_p50 != NULL) {
        ((CLandTextureSurface*)pThis->m_p50)->Destroy();
        delete (CLandTextureSurface*)pThis->m_p50;
        pThis->m_p50 = NULL;
    }
    if (pThis->m_p40 != NULL) {
        ((CSurfaceBase*)pThis->m_p40)->Release();
        delete (CSurfaceBase*)pThis->m_p40;
        pThis->m_p40 = NULL;
    }
    if (pThis->m_p80 != NULL) {
        ((CSurfaceBase*)pThis->m_p80)->Release();
        delete (CSurfaceBase*)pThis->m_p80;
        pThis->m_p80 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019bc60
void CMapView::Release() {
    CView::Release();
    if (m_p98 != NULL) {
        delete (C3DMapData*)m_p98;
        m_p98 = NULL;
    }
    if (m_pD0 != NULL) {
        delete (CDrawShipManager*)m_pD0;
        m_pD0 = NULL;
    }
    if (m_pA0 != NULL) {
        fn_14019b730((CMapSolidSprite*)m_pA0);
        delete (CMapSolidSprite*)m_pA0;
        m_pA0 = NULL;
    }
    if (m_pA8 != NULL) {
        fn_14019d0a0((CSearchCircleSolidSprite*)m_pA8);
        delete (CSearchCircleSolidSprite*)m_pA8;
        m_pA8 = NULL;
    }
    if (m_pB0 != NULL) {
        fn_14019d280((CSkySprite*)m_pB0);
        delete (CSkySprite*)m_pB0;
        m_pB0 = NULL;
    }
    if (m_pC8 != NULL) {
        fn_14019b270((CEffectSprite*)m_pC8);
        delete (CEffectSprite*)m_pC8;
        m_pC8 = NULL;
    }
    if (m_pC0 != NULL) {
        fn_14019d0e0((CShipSprite*)m_pC0);
        delete (CShipSprite*)m_pC0;
        m_pC0 = NULL;
    }
    if (m_pB8 != NULL) {
        fn_14019d0e0((CShipSprite*)m_pB8);
        delete (CShipSprite*)m_pB8;
        m_pB8 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019c210
void COceanScene::Release() {
    CView::Release();
    GetBalloon()->Resume();
    COceanMapData::Release();
    if (m_pF0 != NULL) {
        fn_14019cc90((CPauseSprite*)m_pF0);
        delete (CPauseSprite*)m_pF0;
        m_pF0 = NULL;
    }
    if (m_pE0 != NULL) {
        fn_14019d580((CWheelSprite*)m_pE0);
        delete (CWheelSprite*)m_pE0;
        m_pE0 = NULL;
    }
    if (m_pD8 != NULL) {
        fn_14019d1b0((CShipStateSprite*)m_pD8);
        delete (CShipStateSprite*)m_pD8;
        m_pD8 = NULL;
    }
    if (m_pE8 != NULL) {
        fn_14019d4b0((CSpeedBarSprite*)m_pE8);
        delete (CSpeedBarSprite*)m_pE8;
        m_pE8 = NULL;
    }
    if (m_pD0 != NULL) {
        fn_14019cd70((CRightFrameSprite*)m_pD0);
        delete (CRightFrameSprite*)m_pD0;
        m_pD0 = NULL;
    }
    if (m_pC8 != NULL) {
        fn_14019b310((CFrameInfoSprite*)m_pC8);
        delete (CFrameInfoSprite*)m_pC8;
        m_pC8 = NULL;
    }
    if (m_pC0 != NULL) {
        ((CSurfaceSprite*)m_pC0)->Release();
        ((CSurfaceSprite*)m_pC0)->Detach();
        delete (CSurfaceSprite*)m_pC0;
        m_pC0 = NULL;
    }
    DestroyChildren();
    if (m_p150 != NULL) {
        fn_1400fcee0(((CFleet*)(fn_1401aba10())));
        m_p150 = NULL;
        m_p158 = NULL;
        m_p160 = NULL;
        SetMode(2, 0);
    }
    m_pB0 = NULL;
    m_pB8 = NULL;
    int i;
    int j;
    int k;
    for (i = 0; i < 5; ++i) {
        m_apF8[i] = NULL;
    }
    for (i = 0; i < 2; ++i) {
        m_ap120[i] = NULL;
        for (j = 0; j < 2; ++j) {
            delete (CSurface*)m_ap168[i][j];
            m_ap168[i][j] = NULL;
        }
    }
    for (i = 0; i < 4; ++i) {
        m_ap130[i] = NULL;
        for (j = 0; j < 2; ++j) {
            for (k = 0; k < 2; ++k) {
                delete (CSurface*)m_ap188[i][j][k];
                m_ap188[i][j][k] = NULL;
            }
        }
    }
}

// FUNCTION: DK4HD 0x14019cbb0
void fn_14019cbb0(COceanStillSprite* pThis) {
    pThis->Detach();
    pThis->Invalidate();
    if (pThis->m_pSurface != NULL) {
        pThis->m_pSurface->Release();
        delete pThis->m_pSurface;
        pThis->m_pSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x14019cc90
void fn_14019cc90(CPauseSprite* pThis) {
    pThis->Detach();
    pThis->Invalidate();
    if (pThis->m_pSurf != NULL) {
        pThis->m_pSurf->Release();
        delete pThis->m_pSurf;
        pThis->m_pSurf = NULL;
    }
}

// FUNCTION: DK4HD 0x14019cd70
void fn_14019cd70(CRightFrameSprite* pThis) {
    pThis->Detach();
    if (pThis->m_p48 != NULL) {
        ((CSurface*)pThis->m_p48)->Release();
        delete (CSurface*)pThis->m_p48;
        pThis->m_p48 = NULL;
    }
    if (pThis->m_p40 != NULL) {
        ((CSurface*)pThis->m_p40)->Release();
        delete (CSurface*)pThis->m_p40;
        pThis->m_p40 = NULL;
    }
    if (pThis->m_p58 != NULL) {
        ((CSurface*)pThis->m_p58)->Release();
        delete (CSurface*)pThis->m_p58;
        pThis->m_p58 = NULL;
    }
    if (pThis->m_p50 != NULL) {
        ((CSurfaceSprite*)pThis->m_p50)->Release();
        ((CSurfaceSprite*)pThis->m_p50)->Detach();
        delete (CSurfaceSprite*)pThis->m_p50;
        pThis->m_p50 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019d0a0
void fn_14019d0a0(CSearchCircleSolidSprite* pThis) {
    pThis->Detach();
}

// FUNCTION: DK4HD 0x14019d0e0
void fn_14019d0e0(CShipSprite* pThis) {
    pThis->Detach();
    if (pThis->m_p48 != NULL) {
        ((CSurface*)pThis->m_p48)->Release();
        delete (CSurface*)pThis->m_p48;
        pThis->m_p48 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019d1b0
void fn_14019d1b0(CShipStateSprite* pThis) {
    pThis->Detach();
    if (pThis->m_p38 != NULL) {
        ((CTexture*)pThis->m_p38)->Release();
        delete (CTexture*)pThis->m_p38;
        pThis->m_p38 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019d280
void fn_14019d280(CSkySprite* pThis) {
    pThis->Detach();
    if (pThis->m_p48 != NULL) {
        ((CSurface*)pThis->m_p48)->Release();
        delete (CSurface*)pThis->m_p48;
        pThis->m_p48 = NULL;
    }
    if (pThis->m_p50 != NULL) {
        ((CSurface*)pThis->m_p50)->Release();
        delete (CSurface*)pThis->m_p50;
        pThis->m_p50 = NULL;
    }
    if (pThis->m_p58 != NULL) {
        ((CSurface*)pThis->m_p58)->Release();
        delete (CSurface*)pThis->m_p58;
        pThis->m_p58 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019d4b0
void fn_14019d4b0(CSpeedBarSprite* pThis) {
    pThis->Detach();
    if (pThis->m_pSurf != NULL) {
        pThis->m_pSurf->Release();
        delete pThis->m_pSurf;
        pThis->m_pSurf = NULL;
    }
}

// FUNCTION: DK4HD 0x14019d580
void fn_14019d580(CWheelSprite* pThis) {
    pThis->Detach();
    if (pThis->m_p48 != NULL) {
        ((CTexture*)pThis->m_p48)->Release();
        delete (CTexture*)pThis->m_p48;
        pThis->m_p48 = NULL;
    }
    if (pThis->m_p40 != NULL) {
        ((CTexture*)pThis->m_p40)->Release();
        delete (CTexture*)pThis->m_p40;
        pThis->m_p40 = NULL;
    }
}

// FUNCTION: DK4HD 0x14019d6e0
void CWheelView::Release() {
    CView::Release();
}

// FUNCTION: DK4HD 0x14019d720
BOOL fn_14019d720(COceanScene* pThis, CMobileShip* pSunk, CMobileShip* pAttacker) {
    if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x1A)) {
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1A, 2, 1, 0.0f);
    }
    if (pSunk == NULL) {
        fn_1401c4ae0(pThis, 1);
        return TRUE;
    }
    fn_1400feb90(pSunk, 5);
    if (((const CMobileShip*)(pSunk))->IsNormalShip() || fn_1401ae900((CMobileShip*)(pSunk))) {
        ((CBattleGun*)(((void*)(((const CMobileShip*)(pSunk))->GetBattleGun()))))->Clear();
        fn_1401b8220((CMapView*)(pThis->m_pB0), ((int)(((const CMobileShip*)(pSunk))->GetID())));
    }
    fn_14018fa70((CFrameInfoSprite*)pThis->m_pC8, pSunk);
    if (pAttacker != NULL && pAttacker->IsValid() && ((const CMobileShip*)(pAttacker))->IsPlayerSide()) {
        if (!((const CMobileShip*)(pSunk))->IsPlayerSide()) {
            fn_1401b9880(pThis->m_pB0);
            ShowPersonMessageTable((CPerson*)(((void*)(((const CMobileShip*)(pAttacker))->GetPostPerson(9)))), (const int*)(&p1_g_Mes_140560068), pSunk->GetName());
        }
        fn_14019db60(pAttacker);
    }
    void* pMF = ((void*)(((const CMobileShip*)(pSunk))->GetMobileFleet()));
    void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
    if (pFleet == NULL) {
        fn_1401c4ae0(pThis, 1);
        return TRUE;
    }
    if (((int)(((const CMobileShip*)(pSunk))->GetID())) == ((int)(((const CFleet*)(pFleet))->GetMobileShipID(0)))) {
        switch (((SMobileFleet*)pMF)->GetSide()) {
        case 2:
            if (!fn_1400f8fc0(pFleet)) {
                fn_1401c4ae0(pThis, 1);
            } else {
                fn_1401b4230(pThis, 0, 1);
            }
            return TRUE;
        case 0:
            if (!fn_1400f8fc0(pFleet)) {
                fn_1401aeed0(pThis, 1);
            } else {
                fn_1401b4230(pThis, 1, 1);
            }
            return TRUE;
        case 1:
            if (((SMobileFleet*)pMF)->GetFleetID() == ((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet()))) {
                fn_1401aeed0(pThis, 3);
                return TRUE;
            }
            break;
        }
    } else {
        CMobileShip* pFlag = ((CMobileShip*)(((CFleet*)pFleet)->GetMobileShip(0)));
        if (pFlag != NULL && ((const CMobileShip*)(pFlag))->IsActive()) {
        } else {
            fn_1401c4ae0(pThis, 1);
            return TRUE;
        }
    }
    if (((SMobileFleet*)pMF)->IsPlayerSide()) {
        ShowPostMessageTable(1, (const int*)(&(p1_g_Mes_140560040)), pSunk->GetName());
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14019db60
void fn_14019db60(CMobileShip* pShip) {
    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
        if (((int)(((const CMobileShip*)(pShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
            ((CPerson*)(((void*)Ocean_GetPlayerPerson())))->AddPhysicalExp(0x32, TRUE);
            for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < 0x1F; ++eShipCabin) {
                int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eShipCabin))));
                if (ePerson != 0xEC) {
                    CPerson* pPerson = (CPerson*)((void*)(GetPerson(ePerson)));
                    if (!pPerson->IsPlayer()) {
                        switch (pShip->GetCabinKind(eShipCabin)) {
                        case 8:
                            ((CPerson*)(pPerson))->AddPhysicalExp(0x32, TRUE);
                            break;
                        case 2:
                            ((CPerson*)(pPerson))->AddPhysicalExp(0x14, TRUE);
                            break;
                        default:
                            ((CPerson*)(pPerson))->AddPhysicalExp(0x0A, TRUE);
                            break;
                        }
                    }
                }
            }
        } else {
            void* pFleet = ((void*)(GetFleet(((int)(((const CMobileShip*)(pShip))->GetFleetID())))));
            if (((CFleet*)pFleet)->IsPlayerFleet()) {
                void* pCap = ((void*)(((const CShip*)(((void*)(((const CShipObject*)(pShip))->GetShip()))))->GetCaptain()));
                if (((const CPerson*)(pCap))->IsPlayerForce()) {
                    ((CPerson*)(pCap))->AddPhysicalExp(0x32, FALSE);
                }
            } else if (!fn_1400f8fc0(pFleet)) {
                ((CPerson*)(((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()))))->AddPhysicalExp(0x32, FALSE);
            }
        }
    }
}

// ============================================================================
// Part 2 ([263..505], 0x14019ddd0..0x1401b249f)
// ============================================================================

// === P2_DECLS_BEGIN ===

struct SP2ZOrderInfo {
    int nCur;
    int nNext;
};



static const int p2_g_140560620[10] = { 2260, 2261, 2262, 2263, 2264, 2265, 2266, 2267, 2268, 0 };

// Cross-TU / cross-part extern declarations






















































// CMobileShip defined above

















// CMobileShip defined above

static const int p2_g_14055fc58[10] = { 1751, -1, 1752, -1, 1753, 1754, 1755, 1756, -1, 0 };
static const int p2_g_14055f8a8[10] = { 1528, 1529, 1530, 1531, 1532, 1533, 1534, 1535, -1, 0 };


































































// Batch 1 [310..375] decls

struct SP2CloseCombatSide {
    void* pFleet;
    CMobileShip* pShip;
    int nSideType;
    int nShipIdx;
};














CSurface* fn_1401a8440(CShipSurfaceManager* self, int nIdx);
CSurface* fn_1401a8eb0(CShipSurfaceManager* self, unsigned int nType);
void* fn_1401a9140(CShipSurfaceManager* self);
CSurface* fn_1401a9200(CShipSurfaceManager* self, int nIdx);
BOOL fn_1401a95c0(void* self, SP2CloseCombatSide* pOut, CMobileShip* pShip, BOOL bFlag);
int fn_1401a98b0(CMobileShipInfo* self);
int fn_1401a9900(CMobileShipInfo* self);
int fn_1401a9970(CDamageDisplay* self);
int fn_1401a9c00(CDamageDisplay* self);
int fn_1401a9c80(CDamageDisplay* self);
int fn_1401aa110(CMobileShipInfo* self);
int fn_1401aa1b0(CMobileShipInfo* self);
CSurface* fn_1401aa300(CShipSurfaceManager* self, int nIdx);
int fn_1401aa930(C3DMapData* self);
unsigned int fn_1401aac30(void* pShip);

// Batch 2 [376..435] decls













int fn_1401ab2c0(int nType);
CSurface* fn_1401ac8f0(CShipSurfaceManager* self);
CSurface* fn_1401acca0(CShipSurfaceManager* self, int nIdx);
int fn_1401ad190(const C3DMapData* self);

// Batch 3 [436..490] decls

struct SElementalMenuItem {
    const char* pszText;    // +0x00
    BOOL bVisible;          // +0x08
    BOOL bEnabled;          // +0x0C
    DWORD dwFlags;          // +0x10
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size");

static const int p2_g_140560530[10] = { 2216, 2217, 2218, 2219, 2220, 2221, 2222, -1, 2223, 0 };
static const int p2_g_140560558[10] = { 2224, 2225, 2226, 2227, -1, 2228, 2229, -1, 2230, 0 };
static const int p2_g_14055ff50[10] = { 1920, 1921, 1922, 1923, 1924, 1925, 1926, -1, 1927, 0 };
static const int p2_g_1405601d0[10] = { 2051, 2052, 2053, 2054, 2055, 2056, 2057, 2058, 2059, 0 };
static const int p2_g_14055ff00[10] = { 1909, -1, -1, -1, 1910, 1911, 1912, 1913, 1914, 0 };
static const int p2_g_140560158[10] = { 2026, 2027, 2028, 2029, 2030, 2031, 2032, 2033, -1, 0 };
static const int p2_g_140560298[10] = { 2095, 2096, 2097, 2098, 2099, 2100, 2101, 2102, 2103, 0 };
static const int p2_g_140560418[10] = { 2170, -1, 2171, -1, 2172, 2173, 2174, -1, 2175, 0 };
static const int p2_g_140560440[10] = { 2176, -1, 2177, -1, -1, 2178, 2179, -1, -1, 0 };
static const int p2_g_140560468[10] = { 2180, 2181, 2182, -1, 2183, 2184, 2185, 2186, 2187, 0 };
















BOOL fn_1401ae5f0(const void* self);
BOOL fn_1401ae6d0(const void* self);
BOOL fn_1401ae8c0(const void* self);
BOOL fn_1401ae8e0(const void* self);
BOOL fn_1401ae950(int nType);
BOOL fn_1401aea90(int nType);

// Batch 4 [491..505] decls

extern const int g_anMsg_14055eb30[10];
extern const int g_anMsg_14055ece0[10];
static const int p2_g_1405606c0[10] = { 2292, 2293, 2294, 2295, 2296, 2297, 2298, 2299, 2300, 0 };
static const int p2_g_140560580[10] = { 2231, 2232, 2233, -1, 2234, 2235, 2236, -1, -1, 0 };
static const int p2_g_1405605a8[10] = { 2237, 2238, 2239, 2240, 2241, 2242, 2243, -1, 2244, 0 };
static const int p2_g_1405605d0[10] = { 2245, 2246, 2247, 2248, 2249, 2250, 2251, -1, -1, 0 };
static const int p2_g_140560710[10] = { 2309, 2310, 2311, 2312, 2313, 2314, 2315, -1, 2316, 0 };
static const int p2_g_140560738[10] = { 2317, 2318, 2319, 2320, 2321, 2322, 2323, -1, -1, 0 };
static const int p2_g_140560a80[10] = { 2488, 2489, 2490, 2491, 2492, 2493, 2494, -1, -1, 0 };
static const int p2_g_1405606e8[10] = { 2301, -1, 2302, 2303, 2304, 2305, 2306, 2307, 2308, 0 };
static const int p2_g_1405607d0[10] = { 2348, -1, 2349, 2350, -1, 2351, 2352, 2353, 2354, 0 };
static const int p2_g_140560760[10] = { 2324, 2325, 2326, 2327, 2328, 2329, 2330, -1, 2331, 0 };
static const int p2_g_140560788[8] = { 2332, 2333, 2334, 2335, 2336, 2337, 2338, 0 };
static const int p2_g_1405607a8[10] = { 2339, 2340, 2341, 2342, 2343, 2344, 2345, 2346, 2347, 0 };
static const int p2_g_1405609b8[10] = { 2447, 2448, 2449, 2450, 2451, 2452, 2453, 2454, 2455, 0 };
static const int p2_g_1405607f8[10] = { 2355, 2356, 2357, 2358, 2359, 2360, 2361, 2362, 2363, 0 };










// COceanScene::SetMode declared in OceanScene.h


















void fn_1401b1310(COceanScene* self);
void fn_1401b1000(COceanScene* self, int nFlag);

// === P2_DECLS_END ===

// FUNCTION: DK4HD 0x14019ddd0
int fn_14019ddd0() {
    int nRange = 0x20;
    nRange += fn_1401ac510(7, 9) / 10;
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = ((CFleet*)(fn_1401aba10()))->GetShip((EFleetShip)(eFleetShip));
        if (pShip != NULL && pShip->IsValid() && pShip->GetFigureHead() == 5) {
            nRange += 0x10;
            break;
        }
    }
    return nRange;
}

// FUNCTION: DK4HD 0x14019dee0
void fn_14019dee0() {
    COceanStillSprite* pSprite = new COceanStillSprite();
    fn_140198c50(pSprite, "Search.DK4", 8);
    ShowPostMessageTable(1, p2_g_140560620);
    int nVal = GetCrtRandMod(((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetMoodAdjustedAbility((EAbility)(5))) * 10 + 100;
    ((CForce*)(((void*)GetPlayerForce())))->AddMoney(nVal);
    ShowNarrationMessageId(0x14A, ((const char*)(LongToString(nVal))));
    fn_14019cbb0(pSprite);
    delete pSprite;
}

// FUNCTION: DK4HD 0x14019e050
BOOL fn_14019e050(C3DMapData* self, SOceanFloat2* pPt) {
    if (self->m_aVerts[self->m_nGridSize].y > pPt->y) {
        return FALSE;
    }
    if (pPt->y > self->m_aVerts[32].y) {
        return FALSE;
    }
    int i;
    for (i = self->m_nGridSize; (size_t)i < 30; i += 2) {
        if (self->m_aVerts[i + 2].y >= pPt->y) {
            break;
        }
    }
    i = (int)((i <= self->m_nGridSize) ? (size_t)self->m_nGridSize : ((size_t)i >= 30ULL ? 30ULL : (size_t)i));
    float fT = (pPt->y - self->m_aVerts[i].y) / (self->m_aVerts[i + 2].y - self->m_aVerts[i].y);
    float fLeft = fT * self->m_aVerts[i + 2].x + (1.0f - fT) * self->m_aVerts[i].x;
    float fRight = fT * self->m_aVerts[i + 3].x + (1.0f - fT) * self->m_aVerts[i + 1].x;
    pPt->x = (pPt->x - fLeft) * 480.0f / (fRight - fLeft);
    pPt->y = (fT * self->m_aVerts[i + 2].v + (1.0f - fT) * self->m_aVerts[i].v) * 256.0f;
    return TRUE;
}

// FUNCTION: DK4HD 0x14019e370
BOOL fn_14019e370(C3DMapData* self, POINT* pPt) {
    SOceanFloat2 pt3dVal;
    pt3dVal.x = (float)pPt->x;
    pt3dVal.y = (float)pPt->y;
    if (!fn_14019e050(self, &pt3dVal)) {
        return FALSE;
    }
    pPt->x = (int)(pt3dVal.x + 0.5f);
    pPt->y = (int)(pt3dVal.y + 0.5f);
    return TRUE;
}

// FUNCTION: DK4HD 0x14019e450
BOOL fn_14019e450(SSimpleVertex* pVerts, CRenderTarget* pTgt, const POINT* pCenter, const CAngle& rAngle, const RECT* pRect, int nTexSize) {
    SKtglFloatRect vrc;
    vrc.left = (float)pRect->left / (float)nTexSize;
    vrc.top = (float)pRect->top / (float)nTexSize;
    vrc.right = (float)pRect->right / (float)nTexSize;
    vrc.bottom = (float)pRect->bottom / (float)nTexSize;

    CSize apt[4];
    int nHalfW = AbsCrt(GetRectWidth((*(const RECT*)(pRect)))) / 2;
    int nHalfH = AbsCrt(GetRectHeight((*(const RECT*)(pRect)))) / 2;

    apt[0].Set(pCenter->x - nHalfW, pCenter->y - nHalfH);
    apt[1].Set(pCenter->x + nHalfW, pCenter->y - nHalfH);
    apt[2].Set(pCenter->x - nHalfW, pCenter->y + nHalfH);
    apt[3].Set(pCenter->x + nHalfW, pCenter->y + nHalfH);

    if (rAngle.Get()) {
        for (int i = 0; (size_t)i < 4; ++i) {
            apt[i] = (*(const CSize*)(&(RotatePoint((*(const SPoint2D*)(&apt[i])), (*(const SPoint2D*)(pCenter)), (*(const CAngle*)(&rAngle))))));
        }
    }

    if (apt[0].cy <= apt[1].cy) {
        fn_1401b98e0(&pVerts[0], (float)apt[0].cx, (float)apt[0].cy, vrc.left, vrc.top);
        fn_1401b98e0(&pVerts[1], (float)apt[1].cx, (float)apt[1].cy, vrc.right, vrc.top);
        fn_1401b98e0(&pVerts[2], (float)apt[2].cx, (float)apt[2].cy, vrc.left, vrc.bottom);
        fn_1401b98e0(&pVerts[3], (float)apt[3].cx, (float)apt[3].cy, vrc.right, vrc.bottom);
    } else {
        fn_1401b98e0(&pVerts[3], (float)apt[0].cx, (float)apt[0].cy, vrc.left, vrc.top);
        fn_1401b98e0(&pVerts[2], (float)apt[1].cx, (float)apt[1].cy, vrc.right, vrc.top);
        fn_1401b98e0(&pVerts[1], (float)apt[2].cx, (float)apt[2].cy, vrc.left, vrc.bottom);
        fn_1401b98e0(&pVerts[0], (float)apt[3].cx, (float)apt[3].cy, vrc.right, vrc.bottom);
    }

    return pTgt->DrawPrimitive(4, 3, &pVerts[0], 4);
}

// FUNCTION: DK4HD 0x14019ebd0
void fn_14019ebd0(CDrawShipManager* self, const POINT* pPt, CSprite* pSprite) {
    *(POINT*)&self->m_n1AE0 = *pPt;
    for (self->m_n1AE8 = 0; self->m_n1AE8 < 9; ++self->m_n1AE8) {
        pSprite->Invalidate();
        ((CViewManager*)(((uint8_t*)&g_ViewManager)))->PumpMessage();
    }
}

// FUNCTION: DK4HD 0x14019ec90
void fn_14019ec90(COceanScene* self, const POINT* pPt) {
    fn_1401b9880(self);
    fn_14019ebd0((CDrawShipManager*)self->m_pD0, pPt, *(CSprite**)((uint8_t*)self + 0xA0));
}

// FUNCTION: DK4HD 0x14019ed00
void fn_14019ed00(CShipSprite* self, CRenderTarget* pTgt, const RECT* pClip) {
    CSurface* pSurf;
    SOceanFloat2 vpt;
    float valLength;
    RECT rcDest;
    RECT rcSrc;
    RECT rcDest2;
    RECT rcSrc2;
    POINT mvector;

    pSurf = fn_1401a8e40((CDrawShipManager*)(self->m_p40));
    if (pSurf != NULL) {
        mvector = *fn_1401a8e20(self->m_p40);
        vpt.x = 196.0f + (float)mvector.x / 128.0f;
        vpt.y = 192.0f + (float)mvector.y / 128.0f;
        valLength = 16.0f;
        if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
            rcDest.left = (int)(vpt.x - valLength * 0.5f);
            rcDest.right = (int)(vpt.x + valLength * 0.5f);
            rcDest.top = (int)(vpt.y - valLength * 0.5f);
            rcDest.bottom = (int)(vpt.y + valLength * 0.5f);
            if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                rcSrc = pSurf->GetRect();
                if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                    pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, NULL);
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14019f010
void fn_14019f010(CShipSprite* self, CRenderTarget* pTgt, const RECT* pClip, SP2ZOrderInfo* pZOrder) {
    SOceanFloat2 vpt;
    float valLength;
    CSurface* pSurf = NULL;
    RECT rcDest;
    RECT rcSrc;
    RECT rcDest2;
    RECT rcSrc2;

    for (EShell eShell = (EShell)0; eShell < NUM_SHELL; ++eShell) {
        void* pShellInfo = ((void*)(fn_1401ac850((CDrawShipManager*)(self->m_p40), eShell)));
        if (fn_1401ae790((const void*)(pShellInfo))) {
        POINT mvector = *fn_1401ac880((const void*)(pShellInfo));
        if (pZOrder->nCur == mvector.y) {
            if (fn_1401ae8e0((const void*)(pShellInfo))) {
                vpt.x = 196.0f + (float)mvector.x / 128.0f;
                vpt.y = 192.0f + (float)mvector.y / 128.0f;
                valLength = 5.0f;
                if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
                    rcDest.left = (int)(vpt.x - valLength * 0.5f);
                    rcDest.right = (int)(vpt.x + valLength * 0.5f);
                    rcDest.top = (int)(vpt.y - valLength * 0.625f - (float)fn_1401aac10((const void*)(pShellInfo)) * valLength);
                    rcDest.bottom = (int)(vpt.y + valLength * 0.375f - (float)fn_1401aac10((const void*)(pShellInfo)) * valLength);
                    if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                        pSurf = fn_1401ac8a0((CDrawShipManager*)(self->m_p40));
                        rcSrc = pSurf->GetRect();
                        if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                            pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, fn_1401a90f0((CDrawShipManager*)(self->m_p40)));
                        }
                    }
                }
            } else {
                vpt.x = 196.0f + (float)mvector.x / 128.0f;
                vpt.y = 192.0f + (float)mvector.y / 128.0f;
                valLength = 16.0f;
                if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
                    rcDest.left = (int)(vpt.x - valLength * 0.5f);
                    rcDest.right = (int)(vpt.x + valLength * 0.5f);
                    rcDest.top = (int)(vpt.y - valLength * 0.625f);
                    rcDest.bottom = (int)(vpt.y + valLength * 0.375f);
                    if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                        pSurf = fn_1401a91b0((CDrawShipManager*)(self->m_p40), fn_1401a9190((const void*)(pShellInfo)));
                        rcSrc = pSurf->GetRect();
                        if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                            pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, fn_1401a90f0((CDrawShipManager*)(self->m_p40)));
                        }
                    }
                }
            }
        } else {
            if (pZOrder->nCur < mvector.y && pZOrder->nNext > mvector.y) {
                pZOrder->nNext = mvector.y;
            }
        }
        }
    }
}

// FUNCTION: DK4HD 0x14019f730
void fn_14019f730(CShipSprite* self, CRenderTarget* pTgt, const RECT* pClip, SP2ZOrderInfo* pZOrder) {
    SOceanFloat2 vpt;
    float valLength;
    CSurface* pSurf = NULL;
    RECT rcDest;
    RECT rcSrc;
    RECT rcDest2;
    RECT rcSrc2;

    for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < NUM_MOBILESHIP; ++eMobileShip) {
        void* pShipInfo = ((void*)(fn_1401ab210((CDrawShipManager*)(self->m_p40), eMobileShip)));
        if (fn_1401ae730((const void*)(pShipInfo))) {
        POINT mvector = *fn_1401acae0((const void*)(pShipInfo));
        if (pZOrder->nCur == mvector.y) {
            vpt.x = 196.0f + (float)mvector.x / 128.0f;
            vpt.y = 192.0f + (float)mvector.y / 128.0f;
            valLength = (float)fn_1401acac0((const void*)(pShipInfo));
            int nDmg1 = fn_1401aa110((CMobileShipInfo*)(pShipInfo));
            int nDmg2 = fn_1401a98b0((CMobileShipInfo*)(pShipInfo));
            if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
                rcDest.left = (int)(vpt.x - valLength * 0.5f);
                rcDest.right = (int)(vpt.x + valLength * 0.5f);
                rcDest.top = (int)(vpt.y - valLength * 0.625f);
                rcDest.bottom = (int)(vpt.y + valLength * 0.375f);
                if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                    pSurf = fn_1401acb00((const void*)(pShipInfo));
                    rcSrc = pSurf->GetRect();
                    if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                        pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, NULL);
                    }
                    if (!fn_1401ad150((const void*)(pShipInfo))) {
                        rcDest.left = (int)(vpt.x - valLength * 0.25f);
                        rcDest.right = (int)(vpt.x + valLength * 0.25f);
                        rcDest.top = (int)(vpt.y - valLength * 0.4375f);
                        rcDest.bottom = (int)(vpt.y + valLength * 0.0625f);
                        if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                            pSurf = fn_1401aa2b0((CDrawShipManager*)(self->m_p40), fn_1401aa240((const void*)(pShipInfo)));
                            rcSrc = pSurf->GetRect();
                            if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, NULL);
                            }
                        }
                    }
                    if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
                        if (nDmg1 > 0) {
                            rcDest.left = (int)(vpt.x - valLength * 0.25f);
                            rcDest.right = (int)(vpt.x + valLength * 0.25f);
                            rcDest.top = (int)(vpt.y - valLength * 0.4375f);
                            rcDest.bottom = (int)(vpt.y + valLength * 0.0625f);
                            if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                int nId = fn_1401acb80((const void*)(pShipInfo));
                                pSurf = fn_1401aaca0((CDrawShipManager*)(self->m_p40), fn_1401aa160((CMobileShipInfo*)(pShipInfo)), (fn_1401aea90(nId) && !fn_1401ae950(nId)) ? 1 : 0);
                                rcSrc = pSurf->GetRect();
                                if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                    pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, NULL);
                                }
                            }
                            ((CSurface*)self->m_p48)->FillRect(NULL, self->m_n50);
                            rcSrc = ((CSurface*)self->m_p48)->GetRect();
                            char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
                            wsprintfA(pszBuf, "%3d", nDmg1);
                            Ocean_DrawNumber((CSurface*)self->m_p48, pszBuf, 1, (const POINT*)(intptr_t)(0));
                            int nx = (int)vpt.x;
                            int ny = (int)(vpt.y - valLength * 0.5f);
                            Ocean_SetRectValues(*(&rcDest), nx - p1_g_SizeShipIcon.cx * 3, ny, nx, ny + p1_g_SizeShipIcon.cy);
                            if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                    pTgt->Blt((CSurface*)self->m_p48, &rcDest2, &rcSrc2, 0x1008000, NULL);
                                }
                            }
                        }
                        if (nDmg2 > 0) {
                            ((CSurface*)self->m_p48)->FillRect(NULL, self->m_n50);
                            rcSrc = ((CSurface*)self->m_p48)->GetRect();
                            char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
                            wsprintfA(pszBuf, "%d", nDmg2);
                            Ocean_DrawNumber((CSurface*)self->m_p48, pszBuf, 0, (const POINT*)(intptr_t)(0));
                            int nx = (int)vpt.x;
                            int ny = (int)(vpt.y - valLength * 0.5f);
                            Ocean_SetRectValues(*(&rcDest), nx, ny, nx + p1_g_SizeShipIcon.cx * 3, ny + p1_g_SizeShipIcon.cy);
                            if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                    pTgt->Blt((CSurface*)self->m_p48, &rcDest2, &rcSrc2, 0x1008000, NULL);
                                }
                            }
                        }
                    }
                }
                if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
                    int nx = (int)vpt.x;
                    int ny = (int)(vpt.y + valLength * 0.25f);
                    pSurf = fn_1401a83f0((CDrawShipManager*)(self->m_p40), 1);
                    rcSrc = pSurf->GetRect();
                    Ocean_SetRectValues(*(&rcDest), nx - 0x20, ny, nx + 0x20, ny + 8);
                    if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                        if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                            pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1000000, NULL);
                        }
                    }
                    int nBar1 = fn_1401a85b0((CMobileShipInfo*)(pShipInfo), 0x3E);
                    if (nBar1 > 0) {
                        ++rcDest.top;
                        --rcDest.right;
                        --rcDest.bottom;
                        int nSub1 = fn_1401a9b80((CMobileShipInfo*)(pShipInfo), 0x3E);
                        rcDest.left = rcDest.right - nBar1 + nSub1;
                        if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                            pTgt->FillRect(&rcDest2, *(DWORD*)((uint8_t*)self + 0x54), 0xFF);
                        }
                        if (nSub1 > 0) {
                            rcDest.right = rcDest.left;
                            rcDest.left = rcDest.left - nSub1;
                            if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                pTgt->FillRect(&rcDest2, *(DWORD*)((uint8_t*)self + 0x58), 0xFF);
                            }
                        }
                    }
                    if (fn_1401aec00(fn_1401acb80((const void*)(pShipInfo)))) {
                        pSurf = fn_1401a83f0((CDrawShipManager*)(self->m_p40), 0);
                        Ocean_SetRectValues(*(&rcDest), nx - 0x20, ny + 8, nx + 0x20, ny + 0x10);
                        if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                            if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1000000, NULL);
                            }
                        }
                        int nBar2 = fn_1401a8570((CMobileShipInfo*)(pShipInfo), 0x3E);
                        if (nBar2 > 0) {
                            ++rcDest.top;
                            --rcDest.right;
                            --rcDest.bottom;
                            int nSub2 = fn_1401a9b00((CMobileShipInfo*)(pShipInfo), 0x3E);
                            rcDest.left = rcDest.right - nBar2 + nSub2;
                            if (rcDest.left < rcDest.right) {
                                if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                    pTgt->FillRect(&rcDest2, *(DWORD*)((uint8_t*)self + 0x54), 0xFF);
                                }
                            } else {
                                rcDest.left = rcDest.right;
                            }
                            if (nSub2 > 0) {
                                rcDest.right = rcDest.left;
                                rcDest.left = rcDest.left - nSub2;
                                if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                    pTgt->FillRect(&rcDest2, *(DWORD*)((uint8_t*)self + 0x58), 0xFF);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            if (pZOrder->nCur < mvector.y && pZOrder->nNext > mvector.y) {
                pZOrder->nNext = mvector.y;
            }
        }
        }
    }
}

// FUNCTION: DK4HD 0x1401a09a0
BOOL CMapSolidSprite::DrawSolid(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
        pTgt->SetClipRect(&rcDest);
        pTgt->SetTexture((CTexture*)m_p40, ((const CSurfaceBase*)(m_p40))->IsColorKeyValid());
        BOOL bRet = pTgt->DrawMesh(&rcDest, &m_pMapData->GetMeshParam());
        pTgt->ClearTexture();
        pTgt->SetClipRect(NULL);

        int nHorz = fn_1401ad190((const C3DMapData*)(m_pMapData));
        int nFogBottom = (int)((float)nHorz * 0.82f);
        if (fn_1401aa8f0((const void*)(m_pMapData)) == 1) {
            nFogBottom = (int)((float)nHorz * 1.0f);
            RECT rcMask = rcDest;
            rcMask.top = nHorz;
            pTgt->FillRect(&rcMask, 0, 0x40);
        } else if (fn_1401aa8f0((const void*)(m_pMapData)) == 3) {
            nFogBottom = (int)((float)nHorz * 1.0f);
            RECT rcMask = rcDest;
            rcMask.top = nHorz;
            pTgt->FillRect(&rcMask, 0, 0x20);
        }

        RECT rcFog;
        rcFog.left = rcDest.left;
        rcFog.top = nHorz;
        rcFog.right = rcDest.right;
        rcFog.bottom = nFogBottom;
        SIZE sizeFog = ((CSurfaceBase*)m_p80)->GetSize();
        float fRate = (fn_1401aa8f0((const void*)(m_pMapData)) == 0) ? 0.5f : 0.6f;
        RECT srcFog;
        srcFog.left = 0;
        srcFog.top = (int)((float)sizeFog.cy * fRate);
        srcFog.right = sizeFog.cx;
        srcFog.bottom = sizeFog.cy;
        pTgt->Blt((CSurfaceBase*)m_p80, &rcFog, &srcFog, 0x1000000, NULL);

        nHorz = fn_1401ad190((const C3DMapData*)(m_pMapData));
        nFogBottom = (int)((const SOceanFloat2*)(fn_1401a9e40((const C3DMapData*)(m_pMapData))))->y;
        rcFog = { rcDest.left, nHorz, rcDest.right, nFogBottom };

        DWORD fogcolor = 0;
        if (fn_1401aee00((const void*)(m_pMapData))) {
            switch (fn_1401aa8f0((const void*)(m_pMapData))) {
            case 0:
                fogcolor = fn_1401b38f0(0xDF, 0xDF, 0xDF);
                break;
            case 1:
                fogcolor = fn_1401b38f0(0, 0, 0);
                break;
            case 3:
                fogcolor = fn_1401b38f0(0x1F, 0x1F, 0x1F);
                break;
            default:
                fogcolor = fn_1401b38f0(0xB2, 0x1F, 0x1F);
                break;
            }
        } else {
            int r0, g0, b0;
            switch (fn_1401aa910((const void*)(m_pMapData))) {
            case 0:
                r0 = 0xDF; g0 = 0xDF; b0 = 0xDF;
                break;
            case 1:
                r0 = 0; g0 = 0; b0 = 0;
                break;
            case 3:
                r0 = 0x1F; g0 = 0x1F; b0 = 0x1F;
                break;
            default:
                r0 = 0xB2; g0 = 0x1F; b0 = 0x1F;
                break;
            }
            int r1, g1, b1;
            switch (fn_1401aa8f0((const void*)(m_pMapData))) {
            case 0:
                r1 = 0xDF; g1 = 0xDF; b1 = 0xDF;
                break;
            case 1:
                r1 = 0; g1 = 0; b1 = 0;
                break;
            case 3:
                r1 = 0x1F; g1 = 0x1F; b1 = 0x1F;
                break;
            default:
                r1 = 0xB2; g1 = 0x1F; b1 = 0x1F;
                break;
            }
            float fBlend = (float)fn_1401a9950((const void*)(m_pMapData)) / 16.0f;
            fogcolor = fn_1401b38f0((BYTE)((float)r0 + (float)(r1 - r0) * fBlend), (BYTE)((float)g0 + (float)(g1 - g0) * fBlend), (BYTE)((float)b0 + (float)(b1 - b0) * fBlend));
        }
        pTgt->Blt((CSurfaceBase*)m_p80, &rcFog, NULL, 0, &fogcolor);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a1360
BOOL CSearchCircleSolidSprite::DrawSolid(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
        pTgt->SetClipRect(&rcDest);
        BOOL bRet = pTgt->DrawPrimitive(5, 0, m_aVerts, 0x40);
        pTgt->SetClipRect(NULL);
        return bRet;
    }
    return FALSE;
}

// Forward declarations within Batch 2
void fn_1401a2290(CShipSprite* self, CSurfaceBase* pDstSurf, const RECT* pClip, int nMinY, int nMaxY);
void fn_1401a2790(CShipSprite* self, CSurfaceBase* pDstSurf, const RECT* pClip, SP2ZOrderInfo* pZOrder);
void fn_1401a2cc0(CShipSprite* self, CRenderTarget* pTgt, RECT rcClip, int nMinY, int nMaxY);
void fn_1401a3810(CShipSprite* self, CRenderTarget* pTgt, const RECT* pClip, SP2ZOrderInfo* pZOrder);
BOOL fn_1401a3d50(CCloudData* self, CRenderTarget* pTgt, const RECT* pClip, int nType);

// FUNCTION: DK4HD 0x1401a14c0
BOOL CShipStateSprite::DrawSolid(CRenderTarget* pTgt) {
    void* pFleet = fn_1401aba10();
    if (pFleet != NULL) {
        void* pShip = ((CFleet*)pFleet)->GetMobileShip(0);
        if (pShip != NULL) {
            RECT rcDest;
            if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
                pTgt->SetClipRect(&rcDest);
                pTgt->SetTexture((CTexture*)m_p38, ((const CSurfaceBase*)(m_p38))->IsColorKeyValid());

                POINT ptCenter;
                ptCenter.x = (m_rcBound.right + m_rcBound.left) / 2;
                ptCenter.y = (m_rcBound.bottom + m_rcBound.top) / 2;

                BOOL bRet;
                RECT rc;
                CAngle cAngle = ((CMobileShip*)pShip)->GetAngle();

                rc.left = 0xA0;
                rc.top = 0x60;
                rc.right = 0x100;
                rc.bottom = 0x100;
                rc = ScaleRect(rc, 1) * 4 / 5;

                bRet = fn_14019e450((SSimpleVertex*)(m_data48 + 0x08), pTgt, &ptCenter, cAngle, &rc, ScaleInt(0x100, 1) * 4 / 5);
                if (bRet) {
                    CAngle cSailAngle = *((const CAngle*)(((CPlayerFleetData*)(fn_1401aba50()))->GetSailAngle()));
                    if (cSailAngle.Get() <= 0x2A || cSailAngle.Get() >= 0xD6) {
                        rc.left = 0;
                        rc.right = 0x80;
                        rc.top = 0;
                        rc.bottom = 0x40;
                    } else {
                        if (cSailAngle.Get() > 0x80) {
                            rc.left = 0;
                            rc.right = 0x80;
                        } else {
                            rc.left = 0x80;
                            rc.right = 0;
                        }
                        rc.top = 0x40;
                        rc.bottom = 0x80;
                    }
                    cAngle += cSailAngle.Get();
                    rc = ScaleRect(rc, 1) * 4 / 5;
                    bRet = fn_14019e450((SSimpleVertex*)(m_data48 + 0x68), pTgt, &ptCenter, cAngle, &rc, ScaleInt(0x100, 1) * 4 / 5);
                }

                if (m_nWindVel > 0) {
                    rc.left = 0xB0;
                    rc.top = 0;
                    rc.right = 0x100;
                    rc.bottom = 0x50;
                    rc = ScaleRect(rc, 1) * 4 / 5;
                    if (bRet) {
                        bRet = fn_14019e450((SSimpleVertex*)(m_data48 + 0xC8), pTgt, (const POINT*)m_data48, m_cWindAngle, &rc, ScaleInt(0x100, 1) * 4 / 5);
                    }
                }

                pTgt->ClearTexture();
                pTgt->SetClipRect(NULL);
                return bRet;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a1d20
BOOL CWheelSprite::DrawSolid(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
        pTgt->SetClipRect(&rcDest);

        RECT rc;
        rc.left = 0;
        rc.top = 0;
        rc.right = 0x76;
        rc.bottom = 0x76;
        rc = ScaleRect(rc, 1);

        POINT ptCenter;
        ptCenter.x = (m_rcBound.right + m_rcBound.left) / 2;
        ptCenter.y = (m_rcBound.bottom + m_rcBound.top) / 2;

        BOOL bRet;
        if (m_n38 == 0) {
            pTgt->SetTexture((CTexture*)m_p40, ((const CSurfaceBase*)(m_p40))->IsColorKeyValid());
            bRet = fn_14019e450((SSimpleVertex*)m_data50, pTgt, &ptCenter, m_cAngle + CAngle(0x40).Get(), &rc, ScaleInt(0x76, 1));
        } else {
            pTgt->SetTexture((CTexture*)m_p48, ((const CSurfaceBase*)(m_p48))->IsColorKeyValid());
            bRet = fn_14019e450((SSimpleVertex*)m_data50, pTgt, &ptCenter, 0, &rc, ScaleInt(0x76, 1));
        }

        pTgt->ClearTexture();
        pTgt->SetClipRect(NULL);
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401a2150
void fn_1401a2150(CShipSprite* self, CSurfaceBase* pDstSurf, const RECT* pClip) {
    int nMinY;
    int nMaxY;
    if (!fn_1401aee70((const void*)(self))) {
        nMinY = -0x6000;
        nMaxY = (fn_1401aa970(self->m_p40) - 0xC0) * 0x80;
    } else {
        nMinY = (fn_1401aa970(self->m_p40) - 0xC0) * 0x80;
        nMaxY = 0x7FFFFFFF;
        fn_1401a2290(self, pDstSurf, pClip, nMinY, nMaxY);
    }

    SP2ZOrderInfo sZOrderInfo;
    sZOrderInfo.nNext = nMinY;
    while (sZOrderInfo.nNext < nMaxY) {
        sZOrderInfo.nCur = sZOrderInfo.nNext;
        sZOrderInfo.nNext = nMaxY;
        fn_1401a2790(self, pDstSurf, pClip, &sZOrderInfo);
    }
}

// FUNCTION: DK4HD 0x1401a2290
void fn_1401a2290(CShipSprite* self, CSurfaceBase* pDstSurf, const RECT* pClip, int nMinY, int nMaxY) {
    void* pObj = fn_1401aba50();
    int nType = fn_1401ad080(((int)(((CPlayerFleetData*)(pObj))->GetWeather())), 1);
    if (nType != 8 && fn_1401aeda0((const void*)(self), nType)) {
        int nStart = ((const CPlayerFleetData*)(pObj))->GetWeatherTime();
        int nNow = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
        RECT rcSrc1;
        if (fn_1401ace00(&rcSrc1, nType, nNow - nStart)) {
            for (int i = 0; i < 6; ++i) {
                if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->IsFloatPosActive(i)) {
                    POINT mvector = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CCrustPos*)&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())->GetWorldPos())), (*(const SPoint2D*)(fn_1401acc20((const void*)(((void*)(GetMobileShipElement()))), i)))))));
                    if (nMinY <= mvector.y && mvector.y <= nMaxY) {
                        float fLen = 32.0f;
                        SOceanFloat2 vpt;
                        vpt.x = 196.0f + (float)mvector.x / 128.0f;
                        vpt.y = 192.0f + (float)mvector.y / 128.0f;
                        RECT rcDest1;
                        rcDest1.left = (int)(vpt.x - fLen * 0.5f) * 2;
                        rcDest1.right = (int)(vpt.x + fLen * 0.5f) * 2;
                        rcDest1.top = (int)(vpt.y - fLen * 0.5f) * 2;
                        rcDest1.bottom = (int)(vpt.y + fLen * 0.5f) * 2;
                        RECT rcDest2;
                        if (IntersectRectHelper(*pClip, rcDest1, rcDest2)) {
                            RECT rcSrc2;
                            if (CalcClippedSubRect(rcDest1, rcDest2, rcSrc1, &rcSrc2)) {
                                CSurface* pSurf = fn_1401acc50((CDrawShipManager*)(self->m_p40), nType);
                                BltSurfaceEx(pDstSurf->GetTexture(), &rcDest2, ((CDk4Mouse*)(pSurf))->GetMouseTexture(), &rcSrc2, 0, NULL, 0, 0xFF, 0);
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401a2790
void fn_1401a2790(CShipSprite* self, CSurfaceBase* pDstSurf, const RECT* pClip, SP2ZOrderInfo* pZOrder) {
    void* pObj = fn_1401aba50();
    int nType = fn_1401ad080(((int)(((CPlayerFleetData*)(pObj))->GetWeather())), 2);
    if (nType != 8 && fn_1401aeda0((const void*)(self), nType)) {
        int nStart = ((const CPlayerFleetData*)(pObj))->GetWeatherTime();
        int nNow = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
        RECT rcSrc1;
        if (fn_1401ace00(&rcSrc1, nType, nNow - nStart)) {
            for (int i = 0; i < 6; ++i) {
                if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->IsFloatPosActive(i)) {
                    POINT mvector = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CCrustPos*)&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())->GetWorldPos())), (*(const SPoint2D*)(fn_1401acc20((const void*)(((void*)(GetMobileShipElement()))), i)))))));
                    if (pZOrder->nCur == mvector.y) {
                        float fLen = 32.0f;
                        SOceanFloat2 vpt;
                        vpt.x = 196.0f + (float)mvector.x / 128.0f;
                        vpt.y = 192.0f + (float)mvector.y / 128.0f;
                        RECT rcDest1;
                        rcDest1.left = (int)(vpt.x - fLen * 0.5f) * 2;
                        rcDest1.right = (int)(vpt.x + fLen * 0.5f) * 2;
                        rcDest1.top = (int)(vpt.y - fLen * 0.5f) * 2;
                        rcDest1.bottom = (int)(vpt.y + fLen * 0.5f) * 2;
                        RECT rcDest2;
                        if (IntersectRectHelper(*pClip, rcDest1, rcDest2)) {
                            RECT rcSrc2;
                            if (CalcClippedSubRect(rcDest1, rcDest2, rcSrc1, &rcSrc2)) {
                                CSurface* pSurf = fn_1401acc50((CDrawShipManager*)(self->m_p40), nType);
                                BltSurfaceEx(pDstSurf->GetTexture(), &rcDest2, ((CDk4Mouse*)(pSurf))->GetMouseTexture(), &rcSrc2, 0, NULL, 0, 0xFF, 0);
                            }
                        }
                    } else {
                        if (pZOrder->nCur < mvector.y && pZOrder->nNext > mvector.y) {
                            pZOrder->nNext = mvector.y;
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401a2cc0
void fn_1401a2cc0(CShipSprite* self, CRenderTarget* pTgt, RECT rcClip, int nMinY, int nMaxY) {
    SOceanFloat2 vpt;
    float valLength;
    CSurface* pSurf = NULL;
    RECT rcDest;
    RECT rcSrc;
    RECT rcDest2;
    RECT rcSrc2;

    if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
        void* pTown = ((void*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetBattleTown()));
        if (pTown != NULL) {
            SPoint posTown = ((CLocator*)((uint8_t*)pTown + 8))->GetPos();
            int nOff = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x18 : 0x10;
            posTown.x += nOff;
            posTown.y += nOff;
            POINT vector = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())), (*(const SPoint2D*)(&posTown))))));
            vpt.x = (float)(vector.x + 0xC4);
            vpt.y = (float)(vector.y + 0xC0);
            valLength = 21.0f;
            if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
                int nDmg = fn_1401ad2d0((CDrawShipManager*)(self->m_p40));
                if (nDmg > 0) {
                    rcDest.left = (int)(vpt.x - valLength * 0.25f);
                    rcDest.right = (int)(vpt.x + valLength * 0.25f);
                    rcDest.top = (int)(vpt.y - valLength * 0.4375f);
                    rcDest.bottom = (int)(vpt.y + valLength * 0.0625f);
                    if (IntersectRectHelper(rcClip, rcDest, rcDest2)) {
                        pSurf = fn_1401aaca0((CDrawShipManager*)(self->m_p40), fn_1401ad320((CDrawShipManager*)(self->m_p40)), 0);
                        rcSrc = pSurf->GetRect();
                        if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                            pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, NULL);
                        }
                    }
                    ((CSurface*)self->m_p48)->FillRect(NULL, self->m_n50);
                    rcSrc = ((CSurface*)self->m_p48)->GetRect();
                    char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
                    wsprintfA(pszBuf, "%3d", nDmg);
                    Ocean_DrawNumber((CSurface*)self->m_p48, pszBuf, 1, (const POINT*)(intptr_t)(0));
                    Ocean_SetRectValues(*(&rcDest), (int)vpt.x - p1_g_SizeShipIcon.cx * 3, (int)(vpt.y - valLength * 0.5f), (int)vpt.x, (int)(vpt.y - valLength * 0.5f) + p1_g_SizeShipIcon.cy);
                    if (IntersectRectHelper(rcClip, rcDest, rcDest2)) {
                        if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                            pTgt->Blt((CSurface*)self->m_p48, &rcDest2, &rcSrc2, 0x1008000, NULL);
                        }
                    }
                }
            }
        }
    }

    int nHorz = fn_1401ad1d0((const void*)(self->m_p40));
    if (nHorz >= rcClip.bottom) {
        return;
    }
    if (rcClip.top < nHorz) {
        rcClip.top = nHorz;
    }

    void* pObj = fn_1401aba50();
    int nType = fn_1401ad080(((int)(((CPlayerFleetData*)(pObj))->GetWeather())), 1);
    if (nType != 8 && !fn_1401aeda0((const void*)(self), nType)) {
        int nStart = ((const CPlayerFleetData*)(pObj))->GetWeatherTime();
        int nNow = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
        if (fn_1401ace00(&rcSrc, nType, nNow - nStart)) {
            for (int i = 0; i < 6; ++i) {
                if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->IsFloatPosActive(i)) {
                    POINT mvector = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CCrustPos*)&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())->GetWorldPos())), (*(const SPoint2D*)(fn_1401acc20((const void*)(((void*)(GetMobileShipElement()))), i)))))));
                    if (nMinY <= mvector.y && mvector.y <= nMaxY) {
                        vpt.x = 196.0f + (float)mvector.x / 128.0f;
                        vpt.y = 192.0f + (float)mvector.y / 128.0f;
                        valLength = 32.0f;
                        if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
                            rcDest.left = (int)(vpt.x - valLength * 0.5f);
                            rcDest.right = (int)(vpt.x + valLength * 0.5f);
                            rcDest.top = (int)(vpt.y - valLength * 0.5f);
                            rcDest.bottom = (int)(vpt.y + valLength * 0.5f);
                            if (IntersectRectHelper(rcClip, rcDest, rcDest2)) {
                                pSurf = fn_1401acc50((CDrawShipManager*)(self->m_p40), nType);
                                if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                    pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, fn_1401a90f0((CDrawShipManager*)(self->m_p40)));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401a3810
void fn_1401a3810(CShipSprite* self, CRenderTarget* pTgt, const RECT* pClip, SP2ZOrderInfo* pZOrder) {
    SOceanFloat2 vpt;
    float valLength;
    CSurface* pSurf = NULL;
    RECT rcDest;
    RECT rcSrc;
    RECT rcDest2;
    RECT rcSrc2;

    void* pObj = fn_1401aba50();
    int nType = fn_1401ad080(((int)(((CPlayerFleetData*)(pObj))->GetWeather())), 2);
    if (nType != 8 && !fn_1401aeda0((const void*)(self), nType)) {
        int nStart = ((const CPlayerFleetData*)(pObj))->GetWeatherTime();
        int nNow = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
        if (fn_1401ace00(&rcSrc, nType, nNow - nStart)) {
            for (int i = 0; i < 6; ++i) {
                if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->IsFloatPosActive(i)) {
                    POINT mvector = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CCrustPos*)&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())->GetWorldPos())), (*(const SPoint2D*)(fn_1401acc20((const void*)(((void*)(GetMobileShipElement()))), i)))))));
                    if (pZOrder->nCur == mvector.y) {
                        vpt.x = 196.0f + (float)mvector.x / 128.0f;
                        vpt.y = 192.0f + (float)mvector.y / 128.0f;
                        valLength = 32.0f;
                        if (fn_1401af6f0(self->m_p40, &vpt, 0, &valLength)) {
                            rcDest.left = (int)(vpt.x - valLength * 0.5f);
                            rcDest.right = (int)(vpt.x + valLength * 0.5f);
                            rcDest.top = (int)(vpt.y - valLength * 0.5f);
                            rcDest.bottom = (int)(vpt.y + valLength * 0.5f);
                            if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
                                pSurf = fn_1401acc50((CDrawShipManager*)(self->m_p40), nType);
                                if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
                                    pTgt->Blt(pSurf, &rcDest2, &rcSrc2, 0x1008000, fn_1401a90f0((CDrawShipManager*)(self->m_p40)));
                                }
                            }
                        }
                    } else {
                        if (pZOrder->nCur < mvector.y && pZOrder->nNext > mvector.y) {
                            pZOrder->nNext = mvector.y;
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401a3d50
BOOL fn_1401a3d50(CCloudData* self, CRenderTarget* pTgt, const RECT* pClip, int nType) {
    RECT rcDest;
    RECT rcDest2;
    SIZE size = self->m_apSurf[nType]->GetSize();
    rcDest.left = self->m_n08;
    rcDest.top = self->m_n0C;
    rcDest.right = rcDest.left + (*(const SIZE*)(&(ScalePoint((*(const POINT*)(&(size))), 1)))).cx;
    rcDest.bottom = rcDest.top + (*(const SIZE*)(&(ScalePoint((*(const POINT*)(&(size))), 1)))).cy;
    if (IntersectRectHelper(*pClip, rcDest, rcDest2)) {
        RECT rcSrc;
        rcSrc.left = 0;
        rcSrc.top = 0;
        rcSrc.right = size.cx;
        rcSrc.bottom = size.cy;
        RECT rcSrc2;
        if (CalcClippedSubRect(rcDest, rcDest2, rcSrc, &rcSrc2)) {
            return pTgt->Blt(self->m_apSurf[nType], &rcDest2, &rcSrc2, 0x1008000, NULL);
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401a3fb0
BOOL CEffectSprite::Draw(CRenderTarget* pTgt) {
    RECT rcNowDraw;
    if (pTgt->IntersectClipRect(m_rcDest, &rcNowDraw)) {
        switch (((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()))) {
        case 7:
        case 24:
            break;
        default: {
            int nCloudType;
            switch (fn_1400f53a0(((void*)(GetWorldData())))) {
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
            case 10:
            case 12:
            case 13:
                nCloudType = 1;
                break;
            default:
                nCloudType = 0;
                break;
            }
            for (int i = 0; (size_t)i < 4; ++i) {
                fn_1401a3d50(&m_aCloud[i], pTgt, &rcNowDraw, nCloudType);
            }
            break;
        }
        }

        DWORD dwFlags = 0x1000000;
        if (m_p50 != NULL) {
            if (*(int*)&m_n40 == -1) {
                return FALSE;
            }
        } else {
            dwFlags |= 0x8000;
        }

        if (m_p48 != NULL) {
            RECT rcSrc;
            rcSrc.left = rcNowDraw.left - m_rcDest.left + m_n38;
            rcSrc.top = rcNowDraw.top - m_rcDest.top + m_n3C;
            rcSrc.right = rcNowDraw.right - m_rcDest.left + m_n38;
            rcSrc.bottom = rcNowDraw.bottom - m_rcDest.top + m_n3C;
            pTgt->Blt((CSurfaceBase*)m_p48, &rcNowDraw, &rcSrc, dwFlags, NULL);
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a4330
BOOL CFrameInfoSprite::Draw(CRenderTarget* pTgt) {
    fn_1401b40c0((COceanSurface*)(m_pSurface));
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
        BOOL bRet = pTgt->Blt(m_pSurface, &rcDest, NULL, 0x1008000, NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a4460
BOOL CFrameSprite::Draw(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
        RECT rcSrc;
        rcSrc.left = rcDest.left - m_rcDest.left;
        rcSrc.top = rcDest.top - m_rcDest.top;
        rcSrc.right = rcDest.right - m_rcDest.left;
        rcSrc.bottom = rcDest.bottom - m_rcDest.top;
        BOOL bRet = pTgt->Blt(m_pSurface, &rcDest, &rcSrc, 0x1000000, NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a4610
BOOL COceanStillSprite::Draw(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
        BOOL bRet = pTgt->Blt(m_pSurface, &rcDest, NULL, 0x1000000, NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a4730
BOOL CPauseSprite::Draw(CRenderTarget* pTgt) {
    if (m_n38 != 0) {
        RECT rcDest;
        if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
            RECT rcSrc;
            rcSrc.left = rcDest.left - m_rcDest.left;
            rcSrc.top = rcDest.top - m_rcDest.top;
            rcSrc.right = rcDest.right - m_rcDest.left;
            rcSrc.bottom = rcDest.bottom - m_rcDest.top;
            BOOL bRet = pTgt->Blt(m_pSurf, &rcDest, &rcSrc, 0x1008000, NULL);
            return bRet;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a4900
BOOL CRightFrameSprite::Draw(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
        BOOL bRet = pTgt->Blt((CSurfaceBase*)(m_n38 != 0 ? m_p48 : m_p40), &rcDest, NULL, 0x1000000, NULL);
        rcDest = MakeRectLTRB(0x4B6, 0x11, 0x772, 0x69);
        rcDest = ScaleRect(rcDest, 1);
        bRet = pTgt->Blt((CSurfaceBase*)m_p50, &rcDest, NULL, 0x1000000, NULL);
        rcDest = MakeRectLTRB(0x56C, 0x64, 0x77A, 0xCC);
        rcDest = ScaleRect(rcDest, 1);
        bRet = pTgt->Blt((CSurfaceBase*)m_p58, &rcDest, NULL, 0x1000000, NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a4cd0
BOOL CShipSprite::Draw(CRenderTarget* pTgt) {
    RECT rcDisplay;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDisplay)) {
        int nMinY;
        int nMaxY;
        if (!fn_1401aee70((const void*)(this))) {
            nMinY = -0x6000;
            nMaxY = (fn_1401aa970(m_p40) - 0xC0) * 0x80;
        } else {
            nMinY = (fn_1401aa970(m_p40) - 0xC0) * 0x80;
            nMaxY = 0x7FFFFFFF;
            fn_1401a2cc0(this, pTgt, rcDisplay, nMinY, nMaxY);
        }

        SP2ZOrderInfo sZOrderInfo;
        sZOrderInfo.nNext = nMinY;
        while (sZOrderInfo.nNext < nMaxY) {
            sZOrderInfo.nCur = sZOrderInfo.nNext;
            sZOrderInfo.nNext = nMaxY;
            fn_14019f730(this, pTgt, &rcDisplay, &sZOrderInfo);
            fn_14019f010(this, pTgt, &rcDisplay, &sZOrderInfo);
            fn_1401a3810(this, pTgt, &rcDisplay, &sZOrderInfo);
        }
        fn_14019ed00(this, pTgt, &rcDisplay);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401a4f40
BOOL CSkySprite::Draw(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
        RECT rcSurface = ((CSurfaceBase*)m_p48)->GetRect();
        RECT rcSrc;
        float fScale = (float)((CSurfaceBase*)m_p48)->GetSize().cx / (float)GetRectWidth((*(const RECT*)(&rcDest)));
        rcSrc.left = 0;
        rcSrc.right = GetRectWidth((*(const RECT*)(&rcSurface)));
        rcSrc.bottom = GetRectHeight((*(const RECT*)(&rcSurface)));
        rcSrc.top = rcSrc.bottom - (int)((float)GetRectHeight((*(const RECT*)(&rcDest))) * fScale);
        BOOL bRet = TRUE;
        if (rcSrc.right > rcSurface.right) {
            int nLeft = rcSrc.left - rcSurface.right;
            int nRight = rcSrc.right - rcSurface.right;
            if (nLeft < 0) {
                rcSrc.right = rcSurface.right;
                rcDest.right -= nRight;
                bRet = pTgt->Blt((CSurfaceBase*)m_p48, &rcDest, &rcSrc, 0x1000000, NULL);
                rcDest.left = rcDest.right;
                rcDest.right += nRight;
                nLeft = 0;
            }
            if (bRet) {
                rcSrc.left = nLeft;
                rcSrc.right = nRight;
                bRet = pTgt->Blt((CSurfaceBase*)m_p48, &rcDest, &rcSrc, 0x1000000, NULL);
            }
        } else {
            bRet = pTgt->Blt((CSurfaceBase*)m_p48, &rcDest, &rcSrc, 0x1000000, NULL);
        }
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a5310
BOOL CSpeedBarSprite::Draw(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcDest, &rcDest)) {
        RECT rcSrc;
        rcSrc.left = rcDest.left - m_rcDest.left;
        rcSrc.top = rcDest.top - m_rcDest.top;
        rcSrc.right = rcDest.right - m_rcDest.left;
        rcSrc.bottom = rcDest.bottom - m_rcDest.top;
        int nWidth = GetRectWidth((*(const RECT*)(&m_rcDest)));
        if (m_n38 < nWidth) {
            int nBarW = m_n38;
            if (rcSrc.right > nBarW) {
                rcSrc.right = nBarW;
                rcDest.right = m_rcDest.left + nBarW;
            }
        }
        if (rcSrc.left < rcSrc.right) {
            return pTgt->Blt(m_pSurf, &rcDest, &rcSrc, 0x1000000, NULL);
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a5550
int fn_1401a5550(int nVal) {
    switch (nVal) {
    case 0:
        return 4;
    case 1:
        return 5;
    case 2:
        return 6;
    case 3:
        return 7;
    case 4:
        return 8;
    case 5:
        return 9;
    case 6:
        return 10;
    default:
        return 0x1B;
    }
}

// FUNCTION: DK4HD 0x1401a5610
BOOL fn_1401a5610(COceanScene* self, void* pFleetA, int eForce) {
    CForce* pForceA = ((CForce*)GetForce(eForce));
    int eParentForce = ((int)(((const CForce*)(pForceA))->GetPactTarget()));
    CForce* pParentForce = ((CForce*)GetForce(eParentForce));
    if (eParentForce != 0x1A && ((int)(((const CForce*)(pParentForce))->GetRelation((EForce)(eForce)))) != 1 && ((int)(((const CForce*)(pParentForce))->GetRelation((EForce)(GetPlayerForceIdHelper())))) != 1) {
        int eHelpFleet = fn_1401aa760(self, eParentForce);
        if (eHelpFleet != 0x46) {
            CFleet* pHelpFleet = ((CFleet*)(GetFleet(eHelpFleet)));
            if (pHelpFleet->IsValid() && ((const CFleet*)(pHelpFleet))->GetOrder() != 6) {
                fn_1400fe230((void*)(pHelpFleet), 1);
                if (((int)(((const CForce*)(pParentForce))->GetRelation((EForce)(GetPlayerForceIdHelper())))) == 2) {
                    fn_1401b9880((COceanScene*)self->m_pB0);
                    const char* pszDir = fn_1401a9d00((*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())), (*(const SPoint2D*)(&((CLocator*)((uint8_t*)pHelpFleet + 8))->GetPos())))))));
                    ShowPostMessageTable(1, p1_g_Mes_14055efa0.m_anMsg, pszDir, pParentForce->GetName());
                    ShowPostMessageTable(1, p2_g_14055fc58, pForceA->GetName());
                    fn_1400fe960(pFleetA, 1);
                    fn_14018e730(((void*)(GetFleetElement())), eHelpFleet, 2);
                    if (fn_14018e940(self, eHelpFleet, fn_1401aba90(), 0)) {
                        if (((int)(((const CForce*)(pParentForce))->GetRelation((EForce)(eForce)))) != 2) {
                            ((CForce*)(pParentForce))->SetRelation((EForce)(eForce), (EForceRelation)(2), (EForce)(0x1A));
                            ((CForce*)(pParentForce))->AddAttitude((EForce)(eForce), -25);
                        }
                        return TRUE;
                    }
                } else {
                    if (ShowYesNoPostTable(1, p2_g_14055f8a8, pForceA->GetName())) {
                        fn_1400fe960(pFleetA, 1);
                        fn_14018e730(((void*)(GetFleetElement())), eHelpFleet, 2);
                        if (fn_14018e940(self, eHelpFleet, ((SMobileFleet*)pFleetA)->GetFleetID(), 0)) {
                            ((CForce*)(pParentForce))->SetRelation((EForce)(GetPlayerForceIdHelper()), (EForceRelation)(2), (EForce)(0x1A));
                            ((CForce*)(pParentForce))->AddAttitude((EForce)(GetPlayerForceIdHelper()), -25);
                            if (((int)(((const CForce*)(pParentForce))->GetRelation((EForce)(eForce)))) != 2) {
                                ((CForce*)(pParentForce))->SetRelation((EForce)(eForce), (EForceRelation)(2), (EForce)(0x1A));
                                ((CForce*)(pParentForce))->AddAttitude((EForce)(eForce), -25);
                            }
                            return TRUE;
                        }
                    } else {
                        ((CForce*)(pForceA))->AddAttitude((EForce)(GetPlayerForceIdHelper()), -GetCrtRandMod(3));
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a5af0
BOOL fn_1401a5af0(COceanScene* self, void* pFleetA, int eFleetA, int eForce, const char* pszDir) {
    CForce* pForceA = ((CForce*)GetForce(eForce));
    for (EForce eAllianceForce = (EForce)0; eAllianceForce < (EForce)0x19; ++eAllianceForce) {
        CForce* pAllyForce = ((CForce*)GetForce(eAllianceForce));
        if (((int)(((const CForce*)(pAllyForce))->GetRelation((EForce)(eForce)))) != 1 && ((int)(((const CForce*)(pAllyForce))->GetRelation((EForce)(GetPlayerForceIdHelper())))) == 1 && eForce == ((int)(((const CForce*)(pAllyForce))->GetPactTarget()))) {
            int eHelpFleet = fn_1401aa760(self, eAllianceForce);
            if (eHelpFleet != 0x46) {
                CFleet* pHelpFleet = ((CFleet*)(GetFleet(eHelpFleet)));
                if (pHelpFleet->IsValid() && ((const CFleet*)(pHelpFleet))->GetOrder() != 6) {
                    fn_1400fe230((void*)(pHelpFleet), 1);
                    if (((int)(((const CForce*)(pForceA))->GetRelation((EForce)(GetPlayerForceIdHelper())))) == 2) {
                        ShowPostMessageTable(1, p1_g_Mes_14055efa0.m_anMsg, pszDir, pForceA->GetName());
                        ShowPostMessageTable(1, p2_g_14055fc58, pAllyForce->GetName());
                        fn_1400fe960(pFleetA, 2);
                        fn_14018e730(((void*)(GetFleetElement())), eHelpFleet, 1);
                        if (fn_14018e940(self, eFleetA, fn_1401aba90(), 0)) {
                            if (((int)(((const CForce*)(pForceA))->GetRelation((EForce)(GetPlayerForceIdHelper())))) != 2) {
                                ((CForce*)(pForceA))->SetRelation((EForce)(GetPlayerForceIdHelper()), (EForceRelation)(2), (EForce)(0x1A));
                                ((CForce*)(pForceA))->AddAttitude((EForce)(GetPlayerForceIdHelper()), -25);
                            }
                            return TRUE;
                        }
                    } else {
                        if (ShowYesNoPostTable(1, p2_g_14055f8a8, pAllyForce->GetName())) {
                            fn_1400fe960(pFleetA, 2);
                            fn_14018e730(((void*)(GetFleetElement())), eHelpFleet, 1);
                            if (fn_14018e940(self, eFleetA, eHelpFleet, 0)) {
                                ((CForce*)(pForceA))->SetRelation((EForce)(GetPlayerForceIdHelper()), (EForceRelation)(2), (EForce)(0x1A));
                                ((CForce*)(pForceA))->AddAttitude((EForce)(GetPlayerForceIdHelper()), -25);
                                if (((int)(((const CForce*)(pForceA))->GetRelation((EForce)(eAllianceForce)))) != 2) {
                                    ((CForce*)(pForceA))->SetRelation((EForce)(eAllianceForce), (EForceRelation)(2), (EForce)(0x1A));
                                    ((CForce*)(pForceA))->AddAttitude((EForce)(eAllianceForce), -25);
                                }
                                return TRUE;
                            }
                        } else {
                            ((CForce*)(pAllyForce))->AddAttitude((EForce)(GetPlayerForceIdHelper()), -GetCrtRandMod(3));
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a5f40
void fn_1401a5f40(COceanScene* self) {
    for (int i = 0x11; i >= 0; --i) {
        fn_1401b5df0((C3DMapData*)(*(void**)((uint8_t*)self + 0x98)), i);
        fn_1401b7380((C3DMapData*)(*(void**)((uint8_t*)self + 0x98)), 1);
        fn_1401c23e0((CMapView*)(self));
        ((CViewManager*)(((uint8_t*)&g_ViewManager)))->PumpMessage();
    }
    fn_1401b40a0((CSkySprite*)(self->m_pB0));
}

// FUNCTION: DK4HD 0x1401a6000
void COceanScene::OnEnter(int bSame, int bArg) {
    fn_1401ad940(this);
    if (!bArg) {
        RestoreBgm();
    }
    fn_140196b00(this);
    Open();
    fn_1401c4570();
    if (GetCurSceneDesc().GetSubType() == 1) {
        ((CSurfaceSpriteModelButton*)(m_ap130[0]))->SetEnabled(FALSE);
        ((CSurfaceSpriteModelButton*)(m_apF8[3]))->SetEnabled(FALSE);
        ((CSurfaceSpriteModelButton*)(m_ap130[1]))->SetEnabled(FALSE);
    }
    fn_14018fbd0(this);
    if (GetCurSceneDesc().GetSubType() != 1) {
        fn_140192ca0(this, 1);
    }
    ((CUpdateRectList*)(((uint8_t*)&g_DisplayManager) + 0x78))->SetFullUpdate();
    fn_1401c23e0((CMapView*)(m_pB0));
    fn_1401c3fc0((CShipStateSprite*)(m_pD8));

    if (fn_1401b2cb0(this, bSame)) {
        for (;;) {
            if (!fn_1401ab6f0((const void*)(m_pF0))) {
                fn_1401c23e0((CMapView*)(m_pB0));
                fn_1401c3fc0((CShipStateSprite*)(m_pD8));
            }
            if (!fn_14018fe30((COceanScene*)(m_pB0))) {
                fn_14018ffc0(this);
            }
            ((CViewManager*)(((uint8_t*)&g_ViewManager)))->PumpMessage();
            fn_1401b20f0(this);
            ((CBalloon*)(((void*)(GetBalloon()))))->Hide();
            fn_14018fef0(this);
            if (!((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPlaying()) {
                goto lbl_exit;
            }

            for (int i = 0; i < (fn_1401aecc0((const COceanScene*)(this), 2) ? 2 : 1); ++i) {
                if (!fn_1401ab6f0((const void*)(m_pF0))) {
                    fn_1401b1510(this);
                    if (GetCurSceneDesc().GetSubType() == 0) {
                        switch (((const SSceneDesc*)(&GetCurSceneDesc()))->GetOceanMode()) {
                        case 1:
                            if (fn_14018c100(this)) {
                                fn_1401b1330(((uint8_t*)&g_OldMap));
                                goto lbl_exit;
                            }
                            break;
                        case 0:
                            if (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
                                if (fn_1401ade90(this)) {
                                    fn_1401b1330(((uint8_t*)&g_OldMap));
                                    goto lbl_exit;
                                }
                                fn_1401ae0b0(this);
                            }
                            break;
                        }
                    }

                    if (GetCurSceneDesc().GetSubType() != 1 || fn_1401b3250(this)) {
                        AdvanceWorld();
                        if (!((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPlaying()) {
                            goto lbl_exit;
                        }
                        if (GetCurSceneDesc().GetSubType() == 1) {
                            fn_14018fe80(this);
                        }
                        fn_1401b20f0(this);
                    }

                    if (GetCurSceneDesc().GetSubType() != 1) {
                        fn_140192e90(this);
                        fn_140192ca0(this, 0);
                        fn_140192470(this);
                    }

                    if (GetCurSceneDesc().GetSubType() == 0 && ((const SSceneDesc*)(&GetCurSceneDesc()))->GetOceanMode() == 1) {
                        fn_14018c490(this);
                    } else {
                        fn_1401b0270(this);
                    }

                    if (GetCurSceneDesc().GetSubType() == 1) {
                        fn_14018de50(this);
                    } else {
                        fn_1401affc0(this);
                    }

                    fn_1401afd10(this);

                    if (GetCurSceneDesc().GetSubType() == 1) {
                        fn_1401bb620(this);
                        if (!((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPlaying()) {
                            goto lbl_exit;
                        }
                    }

                    fn_1401bcc40(this);
                    if (!((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPlaying()) {
                        goto lbl_exit;
                    }

                    if (GetCurSceneDesc().GetSubType() == 1) {
                        fn_1401c3280(this);
                        if (!((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPlaying()) {
                            goto lbl_exit;
                        }
                    }

                    if (GetCurSceneDesc().GetSubType() == 1) {
                        fn_140191110(this, GetCurSceneDesc().GetFleet());
                        if (!((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->IsPlaying()) {
                            goto lbl_exit;
                        }
                    }
                }
            }
        }
    }

lbl_exit:
    ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
    fn_14019b050(this);
    Close();
    Release();
}

// FUNCTION: DK4HD 0x1401a66c0
void CIntoBattleView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    CObject* pObj = (CObject*)nId;
    if (pObj == NULL) {
        EndModal(0, TRUE);
    } else if (pObj->GetObjectType() == 0x0E) {
        fn_1401936a0(this, (CObject*)(pObj));
    } else {
        fn_140193b90(this, (CObject*)(pObj));
    }
}

// FUNCTION: DK4HD 0x1401a6770
void COceanScene::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
        ShowRouteMap();
        break;
    case 1:
        ExecDeckPersonnel();
        fn_14018fbd0(this);
        break;
    case 2:
        ShowInfoMenu();
        break;
    case 3:
        DivideCrew(0, 0x191);
        break;
    case 4:
        ShowSystemMenu(1);
        break;
    case 5:
    case 6:
        break;
    case 7:
        if (fn_1401ab6f0((const void*)(m_pF0))) {
            fn_1401b7d30((CPauseSprite*)(m_pF0), 0);
        }
        fn_1401adb70(this);
        break;
    case 8:
        if (fn_1401ab6f0((const void*)(m_pF0))) {
            fn_1401b7d30((CPauseSprite*)(m_pF0), 0);
        }
        if (!fn_1401b0ef0(this)) {
            fn_1401b4d10(this);
        }
        break;
    case 9: {
        if (fn_1401ab6f0((const void*)(m_pF0))) {
            fn_1401b7d30((CPauseSprite*)(m_pF0), 0);
        }
        int nState = ((CPlayerFleetData*)(fn_1401aba50()))->ToggleFlag((EFleetFlag)(1));
        if (nState == 0) {
            ((CSurfaceSpriteModelButton*)m_ap130[2])->ChangeSurface((CSurface*)m_ap188[2][0][0], (CSurface*)m_ap188[2][0][1]);
        } else {
            ((CSurfaceSpriteModelButton*)m_ap130[2])->ChangeSurface((CSurface*)m_ap188[2][1][0], (CSurface*)m_ap188[2][1][1]);
        }
        fn_1401b6e20((CRightFrameSprite*)(m_pE0), nState);
        break;
    }
    case 10:
        if (fn_1401ab6f0((const void*)(m_pF0))) {
            fn_1401b7d30((CPauseSprite*)(m_pF0), 0);
        }
        if (!((CPlayerFleetData*)(fn_1401aba50()))->ToggleFlag((EFleetFlag)(0))) {
            ((CSurfaceSpriteModelButton*)m_ap130[3])->ChangeSurface((CSurface*)m_ap188[3][0][0], (CSurface*)m_ap188[3][0][1]);
            if (GetCurSceneDesc().GetSubType() == 0) {
                ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x11, 2, 1, 0.0f);
            }
        } else {
            ((CSurfaceSpriteModelButton*)m_ap130[3])->ChangeSurface((CSurface*)m_ap188[3][1][0], (CSurface*)m_ap188[3][1][1]);
        }
        fn_14018fbd0(this);
        break;
    case 11:
        if (fn_1401ab6f0((const void*)(m_pF0))) {
            fn_1401b7d30((CPauseSprite*)(m_pF0), 0);
        }
        if (GetCurSceneDesc().GetSubType() == 0 && ((const SSceneDesc*)(&GetCurSceneDesc()))->GetOceanMode() != 0) {
            fn_1401b9880((COceanScene*)m_pB0);
            ShowPostMessageTable(1, g_Mes_14055ef28.m_anMsg, (((const SSceneDesc*)(&GetCurSceneDesc()))->GetOceanMode() == 1) ? "\x8e\xa9\x93\xae\x88\xda\x93\xae" : "\x8f\xa3\x89\xfa");
            fn_14018f540(this, 5);
        }
        break;
    case 12:
        if (fn_1401ab6f0((const void*)(m_pF0))) {
            fn_1401b7d30((CPauseSprite*)(m_pF0), 0);
        }
        if (fn_1401b4600(this, 2)) {
            ((CSurfaceSpritePushButton*)m_p158)->Close();
            ((CSurfaceSpritePushButton*)m_p160)->Open();
        } else {
            ((CSurfaceSpritePushButton*)m_p160)->Close();
            ((CSurfaceSpritePushButton*)m_p158)->Open();
        }
        break;
    }
}

// FUNCTION: DK4HD 0x1401a7060
uint8_t fn_1401a7060(const uint8_t* self) {
    return *self;
}

// FUNCTION: DK4HD 0x1401a7080
uint8_t fn_1401a7080(const uint8_t* self) {
    return *self;
}

// FUNCTION: DK4HD 0x1401a70a0
void fn_1401a70a0(CMobileShip* pShip) {
    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
        if (((int)(((const CMobileShip*)(pShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
            for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < (EShipCabin)0x1F; ++eShipCabin) {
                int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eShipCabin))));
                if (ePerson != 0xEC) {
                    void* pPerson = ((void*)(GetPerson(ePerson)));
                    switch (pShip->GetCabinKind(eShipCabin)) {
                    case 8:
                        ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(0x14), 1);
                        break;
                    case 2:
                        ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(0x0A), 1);
                        break;
                    default:
                        ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(5), 1);
                        break;
                    }
                }
            }
        } else {
            void* pFleet = ((CFleet*)(GetFleet(((int)(((const CMobileShip*)(pShip))->GetFleetID())))));
            if (((CFleet*)pFleet)->IsPlayerFleet()) {
                void* pPerson = ((void*)(((const CShip*)(((void*)(((const CShipObject*)(pShip))->GetShip()))))->GetCaptain()));
                if (((const CPerson*)(pPerson))->IsPlayerForce()) {
                    ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(5), 0);
                }
            } else if (!fn_1400f8fc0(pFleet)) {
                ((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()))->AddPhysicalExp((unsigned int)(5), 0);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401a72d0
BOOL fn_1401a72d0(void* self) {
    void* pWorld = ((void*)(GetMobileShipElement()));
    int eShip = ((int)(((const CBattleGun*)(self))->GetMobileShipID()));
    void* pShip = ((void*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetMobileShip((EMobileShip)(eShip))));
    if (pShip != NULL) {
        void* pTown = ((void*)(((const CMobileShipElement*)(pWorld))->GetBattleTown()));
        if (pTown != NULL) {
            void* pFleet = GetFleetElement()->GetMobileFleet(((int)(((const CMobileShip*)(pShip))->GetMobileFleetID())));
            if (((SMobileFleet*)pFleet)->IsPlayerSide()) {
                SPoint posTown = ((CLocator*)((uint8_t*)pTown + 8))->GetPos();
                int nOff = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x18 : 0x10;
                posTown.x += nOff;
                posTown.y += nOff;
                SPoint posTerget = ((const CCrustPos*)&posTown)->GetWorldPos();
                if (fn_1401bd3a0(self, (CMobileShip*)(pShip), (*(const CPoint*)(&posTerget)))) {
                    fn_1401a70a0((CMobileShip*)pShip);
                    return TRUE;
                }
            }
        }
    }

    for (EMobileShip eTergetMobileShip = (EMobileShip)0; eTergetMobileShip < NUM_MOBILESHIP; ++eTergetMobileShip) {
        if (pShip == NULL || eTergetMobileShip != eShip) {
            void* pTargetShip = ((void*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetMobileShip((EMobileShip)(eTergetMobileShip))));
            if (pTargetShip != NULL && ((const CMobileShip*)(pTargetShip))->IsActive()) {
                CPoint posTerget = ((const CMobileShip*)pTargetShip)->GetMicroPos();
                if (pShip != NULL) {
                    if (fn_1400f8a70(((void*)(GetFleetElement())), ((int)(((const CMobileShip*)(pShip))->GetMobileFleetID())), ((int)(((const CMobileShip*)(pTargetShip))->GetMobileFleetID())))) {
                        if (fn_1401bd3a0(self, (CMobileShip*)(pShip), (*(const CPoint*)(&posTerget)))) {
                            fn_1401a70a0((CMobileShip*)pShip);
                            return TRUE;
                        }
                    }
                } else {
                    void* pTargetFleet = GetFleetElement()->GetMobileFleet(((int)(((const CMobileShip*)(pTargetShip))->GetMobileFleetID())));
                    if (((SMobileFleet*)pTargetFleet)->IsPlayerSide()) {
                        if (fn_1401be5e0(self, (*(const CPoint*)(&posTerget)))) {
                            return TRUE;
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401a76b0
void fn_1401a76b0(CLandTextureSurface* self) {
    SIZE ptSize = ((CSurfaceBase*)self->m_p08)->GetSize();
    SPoint posTopLeft = ((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos();
    posTopLeft.x -= 0xC4;
    posTopLeft.y -= 0xC0;
    if (posTopLeft.x < 0) {
        posTopLeft.x += 0x9C40;
    }
    fn_1401b7030((POINT*)&self->m_n30, posTopLeft.x / 16, posTopLeft.y / 16);

    POINT ptDest;
    POINT ptChip;
    for (ptDest.y = 0, ptChip.y = self->m_n34; ptDest.y < ptSize.cy; ptDest.y += 0x20, ++ptChip.y) {
        for (ptDest.x = 0, ptChip.x = self->m_n30; ptDest.x < ptSize.cx; ptDest.x += 0x20, ++ptChip.x) {
            if (ptChip.x >= 0x9C4) {
                ptChip.x -= 0x9C4;
            }
            if (ptChip.y >= 0x4E2) {
                ptChip.y -= 0x4E2;
            }
            fn_1401a8a80(self, &ptDest, &ptChip);
        }
    }
}

// FUNCTION: DK4HD 0x1401a7900
uint8_t fn_1401a7900(const uint8_t* self) {
    return *self;
}

// FUNCTION: DK4HD 0x1401a7920
uint8_t fn_1401a7920(const int& nVal) {
    return static_cast<uint8_t>(nVal);
}

// FUNCTION: DK4HD 0x1401a7940
uint8_t fn_1401a7940(const uint8_t* self) {
    return *self;
}

// FUNCTION: DK4HD 0x1401a7960
uint8_t fn_1401a7960(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}

// FUNCTION: DK4HD 0x1401a79b0
void CFrameInfoSprite::Update() {
    if (fn_1401bf710(m_pSurface)) {
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x1401a7a10
void CRightFrameSprite::Update() {
    BOOL bBattle = ((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet();
    if ((!m_n38 && bBattle) || (m_n38 && !bBattle)) {
        Invalidate();
        m_n38 = bBattle;
    }

    BOOL bDirty = FALSE;
    int nMonth;
    int nDay;
    int nTime;
    ((const CWorldData*)(((void*)(GetWorldData()))))->GetMonthDayTick(&nMonth, &nDay, &nTime);
    if (*(int*)(m_data60 + 0x00) != nMonth) {
        *(int*)(m_data60 + 0x00) = nMonth;
        bDirty = TRUE;
    }
    if (*(int*)(m_data60 + 0x04) != nDay) {
        *(int*)(m_data60 + 0x04) = nDay;
        bDirty = TRUE;
    }
    if (*(int*)(m_data60 + 0x0C) != ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()))) {
        *(int*)(m_data60 + 0x0C) = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()));
        bDirty = TRUE;
    }
    if (*(int*)(m_data60 + 0x10) != ((int)(((const CForce*)(((void*)GetPlayerForce())))->GetMoney()))) {
        *(int*)(m_data60 + 0x10) = ((int)(((const CForce*)(((void*)GetPlayerForce())))->GetMoney()));
        bDirty = TRUE;
    }

    if (bDirty) {
        if (m_p50 != NULL) {
            ((CSurfaceSprite*)m_p50)->Release();
            ((CSurfaceSprite*)m_p50)->Detach();
            delete (CSurfaceSprite*)m_p50;
            m_p50 = NULL;
        }
        m_p50 = new CSurfaceSprite();
        int nOffX = 0x4B6;
        int nOffY = 0x11;
        ((CSurfaceSprite*)m_p50)->LoadFromFile("TownGrp.DK4", 0x3C, 0, 0);

        CSurfaceTextArea cWriter((CSurfaceSprite*)m_p50);
        cWriter.SetTextColor(0xFFEAEAEA);
        POINT posDate;
        posDate.x = 0x4DE - nOffX;
        posDate.y = 0x2C - nOffY;
        cWriter.SetPos(posDate);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
        cWriter.Printf("%2s\x8c\x8e%2s\x93\xfa", ((const char*)(LongToString(*(int*)(m_data60 + 0x00) + 1))), ((const char*)(LongToString(*(int*)(m_data60 + 0x04) + 1))));

        const char* pszState = Ocean_GetWeatherName(*(int*)(m_data60 + 0x0C), "\x92\xca\x8f\xed");
        RECT rcStateKind = MakeRectWH(0x597 - nOffX, 0x2D - nOffY, 0xB4, 0x1E);
        cWriter.SetRect(rcStateKind);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0F, 0x1E });
        cWriter.DrawTextCenter(pszState, FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
        cWriter.InitArea();

        RECT rcCoin = MakeRectWH(0x65C - nOffX, 0x27 - nOffY, 0x2A, 0x2A);
        ((CSurfaceSprite*)m_p50)->LoadG1TEx("TownGrp.DK4", 0x3D, &rcCoin, NULL, 0, 0);

        RECT rcMoney = MakeRectWH(0x687 - nOffX, 0x2C - nOffY, 0xBE, 0x20);
        cWriter.SetRect(rcMoney);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
        cWriter.DrawTextRight(((const char*)(LongToString(*(int*)(m_data60 + 0x10)))), NULL);
        cWriter.InitArea();

        ((CSurfaceSprite*)m_p50)->Invalidate();
    }
}

// [310]
// FUNCTION: DK4HD 0x1401a8310
void CShipSprite::Update() {
    if (m_n38 && fn_1401c3c70((CDrawShipManager*)(m_p40))) {
        Invalidate();
    }
}

// [311]
// FUNCTION: DK4HD 0x1401a8380
void* fn_1401a8380(CMapView* self) {
    return self->m_p98;
}

// [312]
// FUNCTION: DK4HD 0x1401a83a0
int fn_1401a83a0(void* self) {
    return fn_14018c870((const uint8_t*)((uint8_t*)self + 2));
}

// [313]
// FUNCTION: DK4HD 0x1401a83f0
CSurface* fn_1401a83f0(CDrawShipManager* self, int nIdx) {
    return fn_1401a8440(&self->m_SurfMgr, nIdx);
}

// [314]
// FUNCTION: DK4HD 0x1401a8440
CSurface* fn_1401a8440(CShipSurfaceManager* self, int nIdx) {
    if (!((CSurface**)((uint8_t*)self + 0x388))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x388))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x388))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x46, 0, 0)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x388))[nIdx];
}

// [315]
// FUNCTION: DK4HD 0x1401a8570
int fn_1401a8570(CMobileShipInfo* self, int nMax) {
    return nMax - nMax * *(int*)((uint8_t*)self + 0x58) / *(int*)((uint8_t*)self + 0x5c);
}

// [316]
// FUNCTION: DK4HD 0x1401a85b0
int fn_1401a85b0(CMobileShipInfo* self, int nMax) {
    return nMax - nMax * *(int*)((uint8_t*)self + 0x50) / *(int*)((uint8_t*)self + 0x54);
}

// [317]
// 0x1401a85f0 is CSurfaceSpriteModelButton::GetState (SurfaceSpriteView.h)

// [318]
// FUNCTION: DK4HD 0x1401a8610
void* fn_1401a8610(int nShipType, int nSkill) {
    void* pBest = NULL;
    int nMaxSkill = 0;
    int aePerson[0x1f];
    int nCount = ((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPersons((ECabinKind)(nShipType), (EPerson*)(aePerson));
    for (int i = 0; i < nCount; ++i) {
        void* pPerson = ((void*)(GetPerson(aePerson[i])));
        if (((const CPerson*)(pPerson))->GetHP() > 0) {
            int nVal = ((const CPerson*)(pPerson))->GetSkill((ESkill)(nSkill));
            if (nVal > nMaxSkill) {
                nMaxSkill = nVal;
                pBest = pPerson;
            }
        }
    }
    return pBest;
}

// [319]
// FUNCTION: DK4HD 0x1401a87a0
int fn_1401a87a0(int nShipType, int nSkill) {
    int nSum = 0;
    int aePerson[0x1f];
    int nCount = ((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPersons((ECabinKind)(nShipType), (EPerson*)(aePerson));
    for (int i = 0; i < nCount; ++i) {
        void* pPerson = ((void*)(GetPerson(aePerson[i])));
        if (((const CPerson*)(pPerson))->GetHP() > 0) {
            nSum += ((const CPerson*)(pPerson))->GetSkill((ESkill)(nSkill));
        }
    }
    return nSum;
}

// [320]
// FUNCTION: DK4HD 0x1401a88f0
CView* CIntoBattleView::GetCancelView() {
    return (CSurfaceSpritePushButton*)m_p80;
}

// [321]
// FUNCTION: DK4HD 0x1401a8980
CView* COceanScene::GetCancelView() {
    return (CSurfaceSpritePushButton*)m_apF8[4];
}

// [322]
// FUNCTION: DK4HD 0x1401a8a30
int fn_1401a8a30(void* self, int nVal) {
    return nVal - ((int)(((const CPlayerPerson*)(self))->GetBaseProofItem()));
}

// [323]
// FUNCTION: DK4HD 0x1401a8a80
void fn_1401a8a80(CLandTextureSurface* self, const POINT* pDest, const POINT* pChip) {
    RECT rcSrc;
    BOOL bIsCorst;
    BOOL bLand = ((COceanMapData*)(self->m_p20))->GetChipRect((*(RECT*)(&rcSrc)), (*(const POINT*)(pChip)), &bIsCorst);
    rcSrc.left *= 2;
    rcSrc.top *= 2;
    rcSrc.right *= 2;
    rcSrc.bottom *= 2;
    RECT rcDest;
    rcDest.left = pDest->x;
    rcDest.top = pDest->y;
    SetRectSize((*(RECT*)(&rcDest)), GetRectSize((*(const RECT*)(&rcSrc))));
    BOOL bHighQual = (((const CSystemData*)(((uint8_t*)&g_SystemData)))->GetMessageSpeed() == 2);
    if (bHighQual) {
        if (!bLand || bIsCorst) {
            RECT rcSrc2;
            rcSrc2.left = (pChip->x % 2 == 0) ? 0 : 0x20;
            rcSrc2.top = (pChip->y % 2 == 0) ? 0 : 0x20;
            rcSrc2.right = rcSrc2.left + 0x20;
            rcSrc2.bottom = rcSrc2.top + 0x20;
            fn_1401ab000((CSurface*)(self->m_p08), (CSurfaceBase*)(self->m_p28), &rcDest, &rcSrc2);
        }
    } else if (!bLand) {
        ((CTextureSurface*)(self->m_p08))->FillRect(&rcDest, self->m_n18);
    }
    if (bLand) {
        if (bHighQual) {
            ((CTextureSurface*)self->m_p28)->SetColorKey(self->m_n18);
        }
        fn_1401ab000((CSurface*)(self->m_p08), (CSurfaceBase*)(self->m_p28), &rcDest, &rcSrc);
        if (bHighQual) {
            ((CTextureSurface*)self->m_p28)->ClearColorKey();
        }
    }
}

// [324]
// FUNCTION: DK4HD 0x1401a8e00
int fn_1401a8e00(const void* self) {
    return *(const int*)self;
}

// [325]
// FUNCTION: DK4HD 0x1401a8e20
const POINT* fn_1401a8e20(void* self) {
    return (const POINT*)((uint8_t*)self + 0x1ae0);
}

// [326]
// FUNCTION: DK4HD 0x1401a8e40
CSurface* fn_1401a8e40(CDrawShipManager* self) {
    if (*(int*)((uint8_t*)self + 0x1ae8) < 9) {
        return fn_1401a8eb0(&self->m_SurfMgr, *(int*)((uint8_t*)self + 0x1ae8));
    }
    return NULL;
}

// [327]
// FUNCTION: DK4HD 0x1401a8eb0
CSurface* fn_1401a8eb0(CShipSurfaceManager* self, unsigned int nType) {
    int eCloseCombatTypeToIndex[9] = { 0, 0, 0, 2, 2, 2, 3, 3, 3 };
    int nIdx = eCloseCombatTypeToIndex[nType];
    if (!((CSurface**)((uint8_t*)self + 0x318))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x318))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x318))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x38, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x318))[nIdx]), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x318))[nIdx];
}

// [328]
// FUNCTION: DK4HD 0x1401a90f0
void* fn_1401a90f0(CDrawShipManager* self) {
    return fn_1401a9140(&self->m_SurfMgr);
}

// [329]
// FUNCTION: DK4HD 0x1401a9140
void* fn_1401a9140(CShipSurfaceManager* self) {
    return (uint8_t*)self + 0x398;
}

// [330]
// FUNCTION: DK4HD 0x1401a9160
int fn_1401a9160(const void* self) {
    return (int)*(const uint16_t*)((const uint8_t*)self + 0x24) - (int)*(const uint16_t*)((const uint8_t*)self + 0x26);
}

// [331]
// FUNCTION: DK4HD 0x1401a9190
int fn_1401a9190(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x0c);
}

// [332]
// FUNCTION: DK4HD 0x1401a91b0
CSurface* fn_1401a91b0(CDrawShipManager* self, int nIdx) {
    return fn_1401a9200(&self->m_SurfMgr, nIdx);
}

// [333]
// FUNCTION: DK4HD 0x1401a9200
CSurface* fn_1401a9200(CShipSurfaceManager* self, int nIdx) {
    if (!((CSurface**)((uint8_t*)self + 0x2b0))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x2b0))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x2b0))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x2b, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x2b0))[nIdx]), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x2b0))[nIdx];
}

// [334]
// FUNCTION: DK4HD 0x1401a9360
ESceneFleet SSceneDesc::GetFleet() const {
    return (ESceneFleet)m_nParam0;
}

// [335]
// FUNCTION: DK4HD 0x1401a9380
BOOL fn_1401a9380(void* self, SP2CloseCombatSide* pOutA, SP2CloseCombatSide* pOutB) {
    int nFleetIdx = (int)((unsigned int)((const CWorldData*)(((void*)(GetWorldData()))))->GetTime() % 4u);
    int nShipIdx = (int)(((unsigned int)((const CWorldData*)(((void*)(GetWorldData()))))->GetTime() / 4u) % 5u);
    void* pMF = GetFleetElement()->GetMobileFleet(nFleetIdx);
    if (((SMobileFleet*)pMF)->IsValid()) {
        void* pFleet = ((CFleet*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
        CMobileShip* pShip = (CMobileShip*)((CFleet*)pFleet)->GetMobileShip(nShipIdx);
        if (pShip && ((const CMobileShip*)(pShip))->IsActive() && pShip->GetCrew() > 0 && pShip->GetDurability() > 0) {
            if (((SMobileFleet*)pMF)->IsPlayerSide()) {
                pOutA->pFleet = pFleet;
                pOutA->pShip = pShip;
                pOutA->nSideType = ((SMobileFleet*)pMF)->GetSide();
                pOutA->nShipIdx = nShipIdx;
                return fn_1401a95c0(self, pOutB, pShip, TRUE);
            } else {
                pOutB->pFleet = pFleet;
                pOutB->pShip = pShip;
                pOutB->nSideType = ((SMobileFleet*)pMF)->GetSide();
                pOutB->nShipIdx = nShipIdx;
                return fn_1401a95c0(self, pOutA, pShip, FALSE);
            }
        }
    }
    return FALSE;
}

// [336]
// FUNCTION: DK4HD 0x1401a95c0
BOOL fn_1401a95c0(void* self, SP2CloseCombatSide* pOut, CMobileShip* pShip, BOOL bFlag) {
    (void)self;
    unsigned int nRadSq = fn_1401aac30(pShip);
    for (int eMobileFleet = 0; eMobileFleet < 4; fn_1401ad910((*(int*)(&eMobileFleet)))) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid() && fn_1401aec50(bFlag, ((SMobileFleet*)pMF)->IsPlayerSide())) {
            pOut->pFleet = ((CFleet*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
            pOut->nSideType = ((SMobileFleet*)pMF)->GetSide();
            for (pOut->nShipIdx = 0; pOut->nShipIdx < 5; fn_1401ad8e0((*(int*)(&pOut->nShipIdx)))) {
                pOut->pShip = (CMobileShip*)((CFleet*)pOut->pFleet)->GetMobileShip(pOut->nShipIdx);
                if (pOut->pShip && ((const CMobileShip*)(pOut->pShip))->IsActive() && pOut->pShip->GetCrew() > 0 && pOut->pShip->GetDurability() > 0) {
                    unsigned int nDistSq = (unsigned int)VecWorldLengthSq((*(const SPoint2D*)(&(const POINT&)(*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)((const SWorldPos*)&((CMobileShip*)pOut->pShip)->GetMicroPos())), (*(const SPoint2D*)((const SWorldPos*)&((CMobileShip*)pShip)->GetMicroPos())))))))));
                    if (nDistSq <= nRadSq + fn_1401aac30(pOut->pShip)) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// [337]
// FUNCTION: DK4HD 0x1401a98b0
int fn_1401a98b0(CMobileShipInfo* self) {
    return fn_1401a9970(&self->m_aDamage[0]);
}

// [338]
// FUNCTION: DK4HD 0x1401a9900
int fn_1401a9900(CMobileShipInfo* self) {
    return fn_1401a9c80(&self->m_aDamage[0]);
}

// [339]
// FUNCTION: DK4HD 0x1401a9950
int fn_1401a9950(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x2c);
}

// [340]
// FUNCTION: DK4HD 0x1401a9970
int fn_1401a9970(CDamageDisplay* self) {
    return self->m_n0C;
}

// [341]
// FUNCTION: DK4HD 0x1401a9990
int fn_1401a9990(void* self) {
    if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(6)) {
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(6, 2, 1, 0.0f);
    }
    int nDmg = fn_1401ac560((const void*)(self));
    void* pShip = ((void*)(((const CShell*)(self))->GetMobileShip()));
    if (pShip && ((const CMobileShip*)(pShip))->IsActive()) {
        fn_1401ad520((CMobileShip*)(pShip));
        if (((const CMobileShip*)(pShip))->GetPostAbility(9, 5) / 10 > GetCrtRandMod(100)) {
            nDmg += nDmg / 2;
            if (((int)(((const CMobileShip*)(pShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
                fn_14019ad60((CMobileShip*)(pShip));
            }
        }
    }
    return nDmg;
}

// [342]
// FUNCTION: DK4HD 0x1401a9b00
int fn_1401a9b00(CMobileShipInfo* self, int nMax) {
    return nMax * fn_1401a98b0(self) * fn_1401a9900(self) / (*(int*)((uint8_t*)self + 0x5c) * 12);
}

// [343]
// FUNCTION: DK4HD 0x1401a9b80
int fn_1401a9b80(CMobileShipInfo* self, int nMax) {
    return nMax * fn_1401aa110(self) * fn_1401aa1b0(self) / (*(int*)((uint8_t*)self + 0x54) * 12);
}

// [344]
// FUNCTION: DK4HD 0x1401a9c00
int fn_1401a9c00(CDamageDisplay* self) {
    int n = 2 - self->m_n08 / 4;
    return (n < 2) ? n : 0;
}

// [345]
// FUNCTION: DK4HD 0x1401a9c80
int fn_1401a9c80(CDamageDisplay* self) {
    return self->m_n08;
}

// [346]
// FUNCTION: DK4HD 0x1401a9ca0
CAngle CMobileShip::GetAngle() const {
    return CAngle(m_byAngle);
}

// [347]
// FUNCTION: DK4HD 0x1401a9d00
const char* fn_1401a9d00(POINT vec) {
    if (fn_1401aed30(vec)) {
        return "\x8e\x8a\x8b\xdf\x8b\x97\x97\xa3";
    }
    CAngle cAngle = VectorToAngleExact((*(const SPoint2D*)(&vec)));
    int n = (((const CAngle*)(&cAngle))->Get() + 0x10) & 0xff;
    if (n < 0x20) {
        return "\x96k";
    }
    if (n < 0x40) {
        return "\x96k\x93\x8c";
    }
    if (n < 0x60) {
        return "\x93\x8c";
    }
    if (n < 0x80) {
        return "\x93\xec\x93\x8c";
    }
    if (n < 0xa0) {
        return "\x93\xec";
    }
    if (n < 0xc0) {
        return "\x93\xec\x90\xbc";
    }
    if (n < 0xe0) {
        return "\x90\xbc";
    }
    return "\x96k\x90\xbc";
}

// [348]
// FUNCTION: DK4HD 0x1401a9e40
const SSimpleVertex* fn_1401a9e40(const C3DMapData* self) {
    return &self->m_aVerts[self->m_nGridSize + 8];
}

// [349]
// FUNCTION: DK4HD 0x1401a9e70
void fn_1401a9e70(CLandTextureSurface* self, RECT* pOut, const RECT* pDst) {
    (void)self;
    SPoint posTopLeft = ((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos();
    posTopLeft.x -= 0xc4;
    posTopLeft.y -= 0xc0;
    if (posTopLeft.x < 0) {
        posTopLeft.x += 0x9c40;
    }
    pOut->left = posTopLeft.x % 16;
    pOut->top = posTopLeft.y % 16;
    pOut->left *= 2;
    pOut->top *= 2;
    SetRectSize((*(RECT*)(pOut)), GetRectSize((*(const RECT*)(pDst))));
}

// [350]
// FUNCTION: DK4HD 0x1401a9fb0
void fn_1401a9fb0(COceanSurface* self, RECT* pOut, const RECT* pDst) {
    pOut->left = self->m_n98 / 0x80;
    pOut->top = self->m_n9C / 0x80;
    SetRectSize((*(RECT*)(pOut)), GetRectSize((*(const RECT*)(pDst))));
}

// [351]
// FUNCTION: DK4HD 0x1401aa060
void fn_1401aa060(COceanTextureSurface* self, RECT* pOut, const RECT* pDst) {
    pOut->left = self->m_n80 / 0x80;
    pOut->top = self->m_n84 / 0x80;
    SetRectSize((*(RECT*)(pOut)), GetRectSize((*(const RECT*)(pDst))));
}

// [352]
// FUNCTION: DK4HD 0x1401aa110
int fn_1401aa110(CMobileShipInfo* self) {
    return fn_1401a9970(&self->m_aDamage[1]);
}

// [353]
// FUNCTION: DK4HD 0x1401aa160
int fn_1401aa160(CMobileShipInfo* self) {
    return fn_1401a9c00(&self->m_aDamage[1]);
}

// [354]
// FUNCTION: DK4HD 0x1401aa1b0
int fn_1401aa1b0(CMobileShipInfo* self) {
    return fn_1401a9c80(&self->m_aDamage[1]);
}

// [355]
// FUNCTION: DK4HD 0x1401aa200
int fn_1401aa200(const void* self) {
    return *(const int*)((const uint8_t*)self + 4);
}

// [356]
// FUNCTION: DK4HD 0x1401aa220
void* fn_1401aa220(void* self) {
    return (uint8_t*)self + 0x10;
}

// [357]
// FUNCTION: DK4HD 0x1401aa240
int fn_1401aa240(const void* self) {
    int n = 0;
    if (*(const int*)((const uint8_t*)self + 0x18) % 8 < 4) {
        n = 0;
    } else {
        n = 1;
    }
    return n;
}

// [358]
// FUNCTION: DK4HD 0x1401aa2b0
CSurface* fn_1401aa2b0(CDrawShipManager* self, int nIdx) {
    return fn_1401aa300(&self->m_SurfMgr, nIdx);
}

// [359]
// FUNCTION: DK4HD 0x1401aa300
CSurface* fn_1401aa300(CShipSurfaceManager* self, int nIdx) {
    if (!((CSurface**)((uint8_t*)self + 0x2f0))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x2f0))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x2f0))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x33, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x2f0))[nIdx]), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x2f0))[nIdx];
}

// [360]
// FUNCTION: DK4HD 0x1401aa460
CView* CIntoBattleView::GetFirstFocusView() {
    return (CSurfaceSpritePushButton*)m_p80;
}

// [361]
// FUNCTION: DK4HD 0x1401aa4f0
CView* COceanScene::GetFirstFocusView() {
    return (CSurfaceSpritePushButton*)m_apF8[4];
}

// [362]
// FUNCTION: DK4HD 0x1401aa5a0
CSurface* fn_1401aa5a0(CShipSurfaceManager* self, int nIdx) {
    if (!((CSurface**)((uint8_t*)self + 0x300))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x300))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x300))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x35, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x300))[nIdx]), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x300))[nIdx];
}

// [363]
// FUNCTION: DK4HD 0x1401aa700
int fn_1401aa700(const uint8_t* self, int nBit) {
    return (*self) & (uint8_t)fn_1401a7960(nBit);
}

// [364]
// FUNCTION: DK4HD 0x1401aa760
int fn_1401aa760(COceanScene* self, int eForce) {
    (void)self;
    for (EFleet eFleet = (EFleet)0; eFleet < (EFleet)0x45; ++eFleet) {
        if (eFleet != fn_1401aba90()) {
            CFleet* pFleet = ((CFleet*)(((CFleetElement*)(((void*)(GetFleetElement()))))->Get(eFleet)));
            if (pFleet && pFleet->IsValid() && pFleet->GetForceID() == eForce) {
                if (GetDistanceRank((*(const SPoint2D*)(&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())), (*(const SPoint2D*)(&((CLocator*)((uint8_t*)pFleet + 8))->GetPos())), NULL) <= 1) {
                    return eFleet;
                }
            }
        }
    }
    return 0x46;
}

// [365]
// FUNCTION: DK4HD 0x1401aa8f0
int fn_1401aa8f0(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x24);
}

// [366]
// FUNCTION: DK4HD 0x1401aa910
int fn_1401aa910(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x28);
}

// [367]
// FUNCTION: DK4HD 0x1401aa930
int fn_1401aa930(C3DMapData* self) {
    return (int)(self->m_aVerts[self->m_nGridSize].v * 256.0f);
}

// [368]
// FUNCTION: DK4HD 0x1401aa970
int fn_1401aa970(void* self) {
    return fn_1401aa930(*(C3DMapData**)((uint8_t*)self + 8));
}

// [369]
// FUNCTION: DK4HD 0x1401aa9b0
CView* COceanScene::GetFunctionKeyView(EFunctionKey eKey) {
    int aeOceanSceneButtonIndex[5] = { 0, 1, 2, 3, 4 };
    return GetChild(aeOceanSceneButtonIndex[eKey]);
}

// [370]
// FUNCTION: DK4HD 0x1401aaa70
int fn_1401aaa70(int n) {
    return n * 3 + 1;
}

// [371]
// FUNCTION: DK4HD 0x1401aaa90
int fn_1401aaa90(const void* self) {
    return *(const uint16_t*)((const uint8_t*)self + 8);
}

// [372]
// FUNCTION: DK4HD 0x1401aaab0
CSurface* fn_1401aaab0(CShipSurfaceManager* self, int nIdx) {
    if (!((CSurface**)((uint8_t*)self + 0x338))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x338))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x338))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x3c, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x338))[nIdx]), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x338))[nIdx];
}

// [373]
// FUNCTION: DK4HD 0x1401aac10
int fn_1401aac10(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x20);
}

// [374]
// FUNCTION: DK4HD 0x1401aac30
unsigned int fn_1401aac30(void* pShip) {
    switch (((const CShipBase*)(pShip))->GetGrade()) {
    case 0:
        return 0x51;
    case 1:
        return 0x64;
    default:
        return 0x79;
    }
}

// [375]
// FUNCTION: DK4HD 0x1401aaca0
CSurface* fn_1401aaca0(CDrawShipManager* self, int nIdx, int bFlag) {
    return fn_1401aad00((CShipSurfaceManager*)(&self->m_SurfMgr), nIdx, bFlag);
}

// [376]
// FUNCTION: DK4HD 0x1401aad00
CSurface* fn_1401aad00(CShipSurfaceManager* self, int nIdx, int bFlag) {
    if (!bFlag) {
        if (!((CSurface**)((uint8_t*)self + 0x2d0))[nIdx]) {
            ((CSurface**)((uint8_t*)self + 0x2d0))[nIdx] = new CSurface();
            if (!((CSurface**)((uint8_t*)self + 0x2d0))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x2f, 0, 0)) {
                return NULL;
            }
            if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x2d0))[nIdx]), &POS_ZERO, -1)) {
                return NULL;
            }
        }
        return ((CSurface**)((uint8_t*)self + 0x2d0))[nIdx];
    } else {
        if (!((CSurface**)((uint8_t*)self + 0x2e0))[nIdx]) {
            ((CSurface**)((uint8_t*)self + 0x2e0))[nIdx] = new CSurface();
            if (!((CSurface**)((uint8_t*)self + 0x2e0))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x31, 0, 0)) {
                return NULL;
            }
            if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x2e0))[nIdx]), &POS_ZERO, -1)) {
                return NULL;
            }
        }
        return ((CSurface**)((uint8_t*)self + 0x2e0))[nIdx];
    }
}

// [377]
// FUNCTION: DK4HD 0x1401ab000
BOOL fn_1401ab000(CSurface* pDst, CSurfaceBase* pSrc, const RECT* pRcDst, const RECT* pRcSrc) {
    return pDst->BltFromSurface(pSrc, pRcDst, pRcSrc);
}

// [378]
// FUNCTION: DK4HD 0x1401ab060
int fn_1401ab060(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x88);
}

// [379]
// FUNCTION: DK4HD 0x1401ab080
SLocus* fn_1401ab080(void* self, int nIdx) {
    return ((SLocus (*)[0x41])((uint8_t*)self + 0x3c8))[nIdx];
}

// [380]
// FUNCTION: DK4HD 0x1401ab0b0
CPoint CMobileShip::GetMicroPos() const {
    return *(const CPoint*)&m_Pos;
}

// [381]
// FUNCTION: DK4HD 0x1401ab0e0
const POINT* fn_1401ab0e0(void* self) {
    const POINT* p = fn_1401ae5f0((const void*)(self)) ? (const POINT*)((uint8_t*)self + 0x0c) : (const POINT*)((uint8_t*)self + 0x14);
    return p;
}

// [382]
// FUNCTION: DK4HD 0x1401ab160
int fn_1401ab160(const void* self) {
    return GetRectWidth((*(const RECT*)((const RECT*)((const uint8_t*)self + 0x28)))) * 8;
}

// [383]
// FUNCTION: DK4HD 0x1401ab1b0
int fn_1401ab1b0(const uint8_t* self, int nBit) {
    return (*self) & (uint8_t)fn_1401afb00(nBit);
}

// [384]
// FUNCTION: DK4HD 0x1401ab210
CMobileShipInfo* fn_1401ab210(CDrawShipManager* self, int eMobileShip) {
    return &self->m_aShipInfo[eMobileShip];
}

// [385]
// FUNCTION: DK4HD 0x1401ab240
int fn_1401ab240(int nType) {
    switch (nType) {
    case 0x22:
        return 0x14;
    case 0x23:
        return 0x0a;
    case 0x24:
        return 0x1e;
    case 0x25:
        return 0x32;
    default:
        return 0;
    }
}

// [386]
// FUNCTION: DK4HD 0x1401ab2c0
int fn_1401ab2c0(int nType) {
    int nStart = ((const CPlayerFleetData*)(fn_1401aba50()))->GetWeatherTime();
    int nCur = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
    int nDiff = nCur - nStart;
    const int nDiv = 4;
    int nMod;
    switch (nType) {
    case 0x22:
        nMod = 6;
        break;
    case 0x23:
        nMod = 5;
        break;
    case 0x24:
        nMod = 5;
        break;
    case 0x25:
        nMod = 8;
        break;
    default:
        return 0;
    }
    return (nDiff / nDiv) % nMod;
}

// [387]
// FUNCTION: DK4HD 0x1401ab3c0
void fn_1401ab3c0(RECT* pRc, int nType) {
    int nFrame = fn_1401ab2c0(nType);
    if (nType == 0x24) {
        pRc->left = 0;
        pRc->right = 0x80;
        pRc->top = nFrame * 0x80;
        pRc->bottom = pRc->top + 0x80;
    } else {
        pRc->left = 0;
        pRc->right = 0x100;
        pRc->top = nFrame * 0x100;
        pRc->bottom = pRc->top + 0x100;
    }
}

// [388]
// FUNCTION: DK4HD 0x1401ab4b0
int fn_1401ab4b0(void* self) {
    int nFound = 0x14;
    void* pFleet = fn_1401aba10();
    if (!pFleet) {
        return nFound;
    }
    int nX = ((CLocator*)((uint8_t*)pFleet + 8))->GetPos().x;
    int nY = ((CLocator*)((uint8_t*)pFleet + 8))->GetPos().y;
    for (int i = 0; i < 0x14; ++i) {
        if (fn_140190af0(self, nX, nY, i)) {
            nFound = i;
            break;
        }
    }
    return nFound;
}

// [389]
// FUNCTION: DK4HD 0x1401ab5d0
ETown fn_1401ab5d0(void* self) {
    CTownNavigator* pNav = (CTownNavigator*)fn_1400f4f60(self);
    return pNav->GetDestTown();
}

// [390]
// FUNCTION: DK4HD 0x1401ab630
void fn_1401ab630(void* self, RECT* pRc) {
    (void)self;
    Ocean_SetRectValues(*(pRc), 0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight);
}

// [391]
// FUNCTION: DK4HD 0x1401ab690
int fn_1401ab690(const uint8_t* self, int nBit) {
    return (*self) & (uint8_t)fn_1401b22c0(nBit);
}

// [392]
// FUNCTION: DK4HD 0x1401ab6f0
int fn_1401ab6f0(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x38);
}

// [393]
// FUNCTION: DK4HD 0x1401ab710
int fn_1401ab710() {
    int nMax1 = 0;
    int nMax2 = 0;
    int nCount;
    int aePerson[0x1f];
    nCount = ((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPersons((ECabinKind)(7), (EPerson*)(aePerson));
    for (int i = 0; i < nCount; ++i) {
        void* pPerson = ((void*)(GetPerson(aePerson[i])));
        if (((const CPerson*)(pPerson))->GetHP() > 0) {
            int nVal = ((const CPerson*)(pPerson))->GetSkill((ESkill)(5));
            if (nVal > nMax1) {
                nMax2 = nMax1;
                nMax1 = nVal;
            } else if (nVal > nMax2) {
                nMax2 = nVal;
            }
        }
    }
    int nDeckSum = fn_1401a87a0(2, 5);
    int nFatigue = ((const CFleet*)(fn_1401aba10()))->GetFatigue();
    if (nCount > 0) {
        return nMax1 * (200 - nFatigue) / 1200 + (GetCrtRandMod(3) + 1) + (nMax2 + nDeckSum) * (200 - nFatigue) / 2000;
    } else {
        return ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetSkill((ESkill)(5)) * (200 - nFatigue) / 2000 + (GetCrtRandMod(3) + 1) + (nMax2 + nDeckSum) * (200 - nFatigue) / 2000;
    }
}

// [394]
// FUNCTION: DK4HD 0x1401aba10
void* fn_1401aba10() {
    return ((void*)(((CFleetElement*)(((void*)(GetFleetElement()))))->GetPlayerFleetRaw()));
}

// [395]
// FUNCTION: DK4HD 0x1401aba50
void* fn_1401aba50() {
    return ((void*)(((CFleetElement*)(((void*)(GetFleetElement()))))->GetPlayerFleet()));
}

// [396]
// FUNCTION: DK4HD 0x1401aba90
int fn_1401aba90() {
    return GetFleetElement()->GetPlayerFleetID();
}

// [397]
// FUNCTION: DK4HD 0x1401abad0
int fn_1401abad0(const int* self, int nBit) {
    return (*self) & fn_1401b38a0(nBit);
}

// [398]
// FUNCTION: DK4HD 0x1401abb20
void* fn_1401abb20(void* self) {
    POINT ptMouse = g_DInputManager.GetMousePos();
    if (Ocean_IsPointInRect(*(&ptMouse), ((const C3DMapData*)self)->GetRect()) && fn_14019e370((C3DMapData*)self, &ptMouse)) {
        for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < NUM_MOBILESHIP; ++eMobileShip) {
            void* pShip = ((void*)(GetMobileShip(eMobileShip)));
            if (pShip && ((const CMobileShip*)(pShip))->IsActive()) {
                SPoint posShip = ((const SWorldPos*)&((CMobileShip*)pShip)->GetMicroPos())->ToCrustPos();
                POINT vecShip = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())), (*(const SPoint2D*)((const SPoint*)&posShip))))));
                POINT ptShip;
                ptShip.x = vecShip.x + 0xc4;
                ptShip.y = vecShip.y + 0xc0;
                if (ptShip.x >= 0 && ptShip.x < 0x1e0 && ptShip.y >= 0 && ptShip.y < 0x100) {
                    POINT ptShipToMouse;
                    ptShipToMouse.x = ptShip.x - ptMouse.x;
                    ptShipToMouse.y = ptShip.y - ptMouse.y;
                    if (ptShipToMouse.x * ptShipToMouse.x + ptShipToMouse.y * ptShipToMouse.y <= 0x40) {
                        return pShip;
                    }
                }
            }
        }
    }
    return NULL;
}

// [399]
// FUNCTION: DK4HD 0x1401abdd0
int fn_1401abdd0(void* self) {
    SPoint posPlayerFleet = ((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos();
    POINT ptMouse = g_DInputManager.GetMousePos();
    if (Ocean_IsPointInRect(*(&ptMouse), ((const C3DMapData*)self)->GetRect()) && fn_14019e370((C3DMapData*)self, &ptMouse)) {
        for (ETown eTown = (ETown)0; eTown < (ETown)0x61; ++eTown) {
            CTown* pTown = Ocean_GetTown(eTown);
            if (pTown->IsValid() && ((const CTown*)(pTown))->IsDiscovered()) {
                SPoint posTown = pTown->GetPos();
                int nSize = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x30 : 0x20;
                posTown.x += nSize / 2;
                posTown.y += nSize / 2;
                POINT vecTown = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&posTown))))));
                POINT ptTown;
                ptTown.x = vecTown.x + 0xc4;
                ptTown.y = vecTown.y + 0xc0;
                if (ptTown.x >= 0 && ptTown.x < 0x1e0 && ptTown.y >= 0 && ptTown.y < 0x100) {
                    POINT ptTownToMouse;
                    ptTownToMouse.x = ptTown.x - ptMouse.x;
                    ptTownToMouse.y = ptTown.y - ptMouse.y;
                    if (ptTownToMouse.x * ptTownToMouse.x + ptTownToMouse.y * ptTownToMouse.y <= 0x100) {
                        POINT ptDispTown = ptTown;
                        if (fn_1401af610((C3DMapData*)(self), &ptDispTown)) {
                            return eTown;
                        }
                    }
                }
            }
        }
    }
    return 0x62;
}

// [400]
// FUNCTION: DK4HD 0x1401ac1a0
int fn_1401ac1a0(void* self) {
    SPoint posPlayerFleet = ((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos();
    POINT ptMouse = g_DInputManager.GetMousePos();
    if (Ocean_IsPointInRect(*(&ptMouse), ((const C3DMapData*)self)->GetRect()) && fn_14019e370((C3DMapData*)self, &ptMouse)) {
        for (EVillage eVillage = (EVillage)0; eVillage < (EVillage)0x18; ++eVillage) {
            CVillage* pVillage = Ocean_GetVillage(eVillage);
            if (pVillage->IsValid() && ((const CVillage*)(pVillage))->IsDiscovered()) {
                SPoint posVillage = pVillage->GetPos();
                const int nSize = 0x20;
                posVillage.x += nSize / 2;
                posVillage.y += nSize / 2;
                POINT vecVillage = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&posVillage))))));
                POINT ptVillage;
                ptVillage.x = vecVillage.x + 0xc4;
                ptVillage.y = vecVillage.y + 0xc0;
                if (ptVillage.x >= 0 && ptVillage.x < 0x1e0 && ptVillage.y >= 0 && ptVillage.y < 0x100) {
                    POINT ptVillageToMouse;
                    ptVillageToMouse.x = ptVillage.x - ptMouse.x;
                    ptVillageToMouse.y = ptVillage.y - ptMouse.y;
                    if (ptVillageToMouse.x * ptVillageToMouse.x + ptVillageToMouse.y * ptVillageToMouse.y <= 0x100) {
                        POINT ptDispVillage = ptVillage;
                        if (fn_1401af610((C3DMapData*)(self), &ptDispVillage)) {
                            return eVillage;
                        }
                    }
                }
            }
        }
    }
    return 0x19;
}

// [401]
// FUNCTION: DK4HD 0x1401ac510
int fn_1401ac510(int a, int b) {
    return GetFleetElement()->GetPlayerDeckSkill(a, b);
}

// [402]
// FUNCTION: DK4HD 0x1401ac560
int fn_1401ac560(const void* self) {
    return *(const uint16_t*)((const uint8_t*)self + 0x28);
}

// [403]
// FUNCTION: DK4HD 0x1401ac580
int fn_1401ac580(const void* self) {
    return *(const int*)((const uint8_t*)self + 8);
}

// [404]
// FUNCTION: DK4HD 0x1401ac5a0
RECT C3DMapData::GetRect() const {
    return m_rcView;
}

// [405]
// FUNCTION: DK4HD 0x1401ac5e0
int COceanScene::GetSceneType() const {
    return 0;
}

// [406]
// FUNCTION: DK4HD 0x1401ac5f0
int fn_1401ac5f0(void* self) {
    return fn_1401b5dd0((const uint8_t*)((uint8_t*)self + 3));
}

// [407]
// FUNCTION: DK4HD 0x1401ac640
int fn_1401ac640(const POINT* pPos) {
    int nLongitude;
    int nLatitude;
    CrustPosToLatLon((*(const SPoint2D*)(pPos)), &nLongitude, &nLatitude);
    if (nLatitude >= 0 && nLatitude <= 0x3c && nLongitude >= 0 && nLongitude <= 0x3c) {
        return 0;
    }
    if (nLatitude >= -0x2d && nLatitude <= 0 && nLongitude >= -0x69 && nLongitude <= -0x1e) {
        return 1;
    }
    if (nLatitude >= 0 && nLatitude <= 0x1e && nLongitude >= -0x69 && nLongitude <= -0x1e) {
        return 0;
    }
    if (nLatitude >= -0x2d && nLatitude <= -0x1e && nLongitude >= 0x78 && nLongitude <= 0x96) {
        return 2;
    }
    if (nLatitude >= -0x1e && nLatitude <= 0x0f && nLongitude >= 0x5a && nLongitude <= 0x96) {
        return 0;
    }
    if (nLatitude >= -0x3c && nLatitude <= -0x1e && nLongitude >= -0x96 && nLongitude <= -0x69) {
        return 3;
    }
    if (nLatitude >= -0x1e && nLatitude <= 0 && nLongitude >= -0x1e && nLongitude <= 0x3c) {
        return 4;
    }
    if (nLatitude >= 0x0f && nLatitude <= 0x2d && nLongitude >= 0x5a && nLongitude <= 0x87) {
        return 4;
    }
    return 5;
}

// [408]
// FUNCTION: DK4HD 0x1401ac820
CShell* fn_1401ac820(void* self, int eShell) {
    return (CShell*)((uint8_t (*)[0x30])((uint8_t*)self + 0x1230))[eShell];
}

// [409]
// FUNCTION: DK4HD 0x1401ac850
CShellInfo* fn_1401ac850(CDrawShipManager* self, int eShell) {
    return &self->m_aShellInfo[eShell];
}

// [410]
// FUNCTION: DK4HD 0x1401ac880
const POINT* fn_1401ac880(const void* self) {
    return (const POINT*)((const uint8_t*)self + 0x14);
}

// [411]
// FUNCTION: DK4HD 0x1401ac8a0
CSurface* fn_1401ac8a0(CDrawShipManager* self) {
    return fn_1401ac8f0(&self->m_SurfMgr);
}

// [412]
// FUNCTION: DK4HD 0x1401ac8f0
CSurface* fn_1401ac8f0(CShipSurfaceManager* self) {
    if (!*(CSurface**)((uint8_t*)self + 0x2a8)) {
        *(CSurface**)((uint8_t*)self + 0x2a8) = new CSurface();
        if (!(*(CSurface**)((uint8_t*)self + 0x2a8))->LoadFromFile("ship.dk4", 0x2a, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(*(CSurface**)((uint8_t*)self + 0x2a8)), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return *(CSurface**)((uint8_t*)self + 0x2a8);
}

// [413]
// FUNCTION: DK4HD 0x1401aca20
int fn_1401aca20(void* pShip) {
    if (fn_1401aea40((CMobileShip*)(pShip)) && !fn_1401ae900((CMobileShip*)(pShip))) {
        return 0x1e;
    } else {
        switch (((const CShipBase*)(pShip))->GetGrade()) {
        case 0:
            return 0x13;
        case 1:
            return 0x14;
        default:
            return 0x15;
        }
    }
}

// [414]
// FUNCTION: DK4HD 0x1401acac0
int fn_1401acac0(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x14);
}

// [415]
// FUNCTION: DK4HD 0x1401acae0
const POINT* fn_1401acae0(const void* self) {
    return (const POINT*)((const uint8_t*)self + 0x1c);
}

// [416]
// FUNCTION: DK4HD 0x1401acb00
CSurface* fn_1401acb00(const void* self) {
    return *(CSurface* const*)((const uint8_t*)self + 8);
}

// [417]
// FUNCTION: DK4HD 0x1401acb20
int fn_1401acb20(int nGrade) {
    switch (nGrade) {
    case 0:
        return 12;
    case 1:
        return 4;
    default:
        return 2;
    }
}

// [418]
// FUNCTION: DK4HD 0x1401acb80
int fn_1401acb80(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x48);
}

// [419]
// FUNCTION: DK4HD 0x1401acba0
void* fn_1401acba0() {
    void* p = fn_1401a8610(7, 5);
    if (p) {
        return p;
    }
    p = fn_1401a8610(2, 5);
    if (p) {
        return p;
    }
    return ((void*)Ocean_GetPlayerPerson());
}

// [420]
// FUNCTION: DK4HD 0x1401acc20
const SWorldPos* fn_1401acc20(const void* self, int nIdx) {
    return &((const SWorldPos*)((const uint8_t*)self + 0x1000))[nIdx];
}

// [421]
// FUNCTION: DK4HD 0x1401acc50
CSurface* fn_1401acc50(CDrawShipManager* self, int nIdx) {
    return fn_1401acca0(&self->m_SurfMgr, nIdx);
}

// [422]
// FUNCTION: DK4HD 0x1401acca0
CSurface* fn_1401acca0(CShipSurfaceManager* self, int nIdx) {
    if (!((CSurface**)((uint8_t*)self + 0x350))[nIdx]) {
        ((CSurface**)((uint8_t*)self + 0x350))[nIdx] = new CSurface();
        if (!((CSurface**)((uint8_t*)self + 0x350))[nIdx]->LoadFromFile("ship.dk4", nIdx + 0x3f, 0, 0)) {
            return NULL;
        }
        if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(((CSurface**)((uint8_t*)self + 0x350))[nIdx]), &POS_ZERO, -1)) {
            return NULL;
        }
    }
    return ((CSurface**)((uint8_t*)self + 0x350))[nIdx];
}

// [423]
// FUNCTION: DK4HD 0x1401ace00
BOOL fn_1401ace00(RECT* pOutRc, int nType, int nDelta) {
    int nMod;
    int nFrame;
    switch (nType) {
    case 0:
        nDelta /= 3;
        nMod = 5;
        nFrame = nDelta % nMod;
        break;
    case 1:
        nDelta /= 6;
        if (nDelta < 10) {
            nMod = 2;
            nFrame = nDelta % nMod;
        } else {
            nMod = 7;
            nFrame = nDelta - 10;
            if (nFrame >= nMod) {
                return FALSE;
            }
        }
        break;
    case 2:
        nDelta /= 3;
        nMod = 3;
        nFrame = nDelta % nMod;
        break;
    case 3:
        nDelta /= 3;
        nMod = 3;
        nFrame = nDelta % nMod;
        break;
    case 4:
        nDelta /= 3;
        nMod = 3;
        nFrame = nDelta % nMod;
        break;
    case 5:
        nDelta /= 12;
        nMod = 3;
        nFrame = nDelta % nMod;
        break;
    case 6:
        nDelta /= 12;
        nMod = 3;
        nFrame = nDelta % nMod;
        break;
    default:
        return FALSE;
    }
    pOutRc->left = 0;
    pOutRc->right = 0x80;
    pOutRc->top = nFrame * 0x80;
    pOutRc->bottom = pOutRc->top + 0x80;
    return TRUE;
}

// [424]
// FUNCTION: DK4HD 0x1401ad080
int fn_1401ad080(int nState, int nSide) {
    if (nSide != 2) {
        switch (nState) {
        case 0x0f:
            return 2;
        case 0x11:
            return 4;
        case 0x12:
            return 6;
        case 0x13:
            return 5;
        }
    }
    if (nSide != 1) {
        switch (nState) {
        case 0x0c:
            return 0;
        case 0x0e:
            return 1;
        case 0x10:
            return 3;
        }
    }
    return 8;
}

// [425]
// FUNCTION: DK4HD 0x1401ad150
int fn_1401ad150(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x4c);
}

// [426]
// FUNCTION: DK4HD 0x1401ad170
void* fn_1401ad170(const void* self) {
    return *(void* const*)((const uint8_t*)self + 8);
}

// [427]
// FUNCTION: DK4HD 0x1401ad190
int fn_1401ad190(const C3DMapData* self) {
    return (int)(self->m_aVerts[self->m_nGridSize].y + 0.5f);
}

// [428]
// FUNCTION: DK4HD 0x1401ad1d0
int fn_1401ad1d0(const void* self) {
    return fn_1401ad190(*(const C3DMapData* const*)((const uint8_t*)self + 8));
}

// [429]
// FUNCTION: DK4HD 0x1401ad210
int fn_1401ad210(void* pShip) {
    return ((const CShipBase*)(pShip))->GetMainSquareSpeed() + ((const CShipBase*)(pShip))->GetSubSquareSpeed();
}

// [430]
// FUNCTION: DK4HD 0x1401ad270
int fn_1401ad270(void* pShip) {
    return ((const CShipBase*)(pShip))->GetMainLateenSpeed() + ((const CShipBase*)(pShip))->GetSubLateenSpeed();
}

// [431]
// FUNCTION: DK4HD 0x1401ad2d0
int fn_1401ad2d0(CDrawShipManager* self) {
    return fn_1401a9970(&self->m_DamageDisplay);
}

// [432]
// FUNCTION: DK4HD 0x1401ad320
int fn_1401ad320(CDrawShipManager* self) {
    return fn_1401a9c00(&self->m_DamageDisplay);
}

// [433]
// FUNCTION: DK4HD 0x1401ad370
POINT fn_1401ad370(const POINT* pA, const POINT* pB) {
    POINT vector;
    vector.x = pB->x - pA->x;
    vector.y = pB->y - pA->y;
    if (vector.x < -0x4e2) {
        vector.x += 0x9c4;
    }
    if (vector.x > 0x4e2) {
        vector.x -= 0x9c4;
    }
    return vector;
}

// [434]
// FUNCTION: DK4HD 0x1401ad440
SMeshDrawParam C3DMapData::GetMeshParam() {
    return m_cur;
}

// [435]
// FUNCTION: DK4HD 0x1401ad480
const char* fn_1401ad480() {
    switch (fn_1400f53a0(((void*)(GetWorldData())))) {
    case 2:
    case 3:
        return "\x93V\x8b""C\x81""E\x93\xdc\x82\xe8";
    case 4:
        return "\x93V\x8b""C\x81""E\x89\xf5\x90\xb0";
    default:
        return "\x93V\x8b""C\x81""E\x90\xb0\x82\xea";
    }
}

// [436]
// FUNCTION: DK4HD 0x1401ad500
int fn_1401ad500(const void* self) {
    return *(const uint16_t*)((const uint8_t*)self + 0xffa);
}

// [437]
// FUNCTION: DK4HD 0x1401ad520
void fn_1401ad520(CMobileShip* pShip) {
    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
        if (((int)(((const CMobileShip*)(pShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
            for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < (EShipCabin)0x1F; ++eShipCabin) {
                int ePerson = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPerson((EShipCabin)(eShipCabin))));
                if (ePerson != 0xEC) {
                    void* pPerson = ((void*)(GetPerson(ePerson)));
                    switch (pShip->GetCabinKind(eShipCabin)) {
                    case 8:
                        ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(0x14), 1);
                        break;
                    case 2:
                        ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(0x0A), 1);
                        break;
                    default:
                        ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(5), 1);
                        break;
                    }
                }
            }
        } else {
            void* pFleet = ((CFleet*)(GetFleet(((int)(((const CMobileShip*)(pShip))->GetFleetID())))));
            if (((CFleet*)pFleet)->IsPlayerFleet()) {
                void* pPerson = ((void*)(((const CShip*)(((void*)(((const CShipObject*)(pShip))->GetShip()))))->GetCaptain()));
                if (((const CPerson*)(pPerson))->IsPlayerForce()) {
                    ((CPerson*)(pPerson))->AddPhysicalExp((unsigned int)(0x0f), 0);
                }
            } else if (!fn_1400f8fc0(pFleet)) {
                ((CPerson*)(((CFleet*)pFleet)->GetLeaderPerson()))->AddPhysicalExp((unsigned int)(0x0f), 0);
            }
        }
    }
}

// [438]
// FUNCTION: DK4HD 0x1401ad750
void fn_1401ad750() {
    COceanStillSprite* pStill = new COceanStillSprite();
    fn_140198c50(pStill, "Search.DK4", 5);
    ShowPostMessageTable(1, p2_g_140560530);
    fn_140189860(-15);
    if (((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetMoodAdjustedAbility((EAbility)(5)) / 2 >= GetCrtRandMod(100)) {
        ShowPostMessageTable(1, p2_g_140560558);
        fn_14018bae0(10, 10);
        ShowNarrationMessageId(0x149);
    }
    fn_14019cbb0(pStill);
    delete pStill;
}

// [439]
// FUNCTION: DK4HD 0x1401ad8e0
int& fn_1401ad8e0(int& r) {
    ++r;
    return r;
}

// [440]
// FUNCTION: DK4HD 0x1401ad910
int& fn_1401ad910(int& r) {
    ++r;
    return r;
}

// [441]
// FUNCTION: DK4HD 0x1401ad940
void fn_1401ad940(COceanScene* self) {
    void* pTown = Ocean_GetTown(((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetSeaArea())));
    int nSeaArea = ((int)(((const CTown*)(pTown))->GetSeaArea()));
    *(int*)((uint8_t*)self + 0x208) = fn_1401a5550(nSeaArea);
}

// [442]
// FUNCTION: DK4HD 0x1401ad9c0
void fn_1401ad9c0(COceanScene* self) {
    (void)self;
    switch (((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()))) {
    case 2:
        if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x24)) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x24, 1, 1, 0.0f);
        }
        break;
    case 3:
    case 0x10:
        if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x22)) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x22, 1, 1, 0.0f);
        }
        break;
    case 4:
        if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x21)) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x21, 1, 1, 0.0f);
        }
        break;
    case 0x0d:
        if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x20)) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x20, 1, 1, 0.0f);
        }
        break;
    }
}

// [443]
// FUNCTION: DK4HD 0x1401adb70
void fn_1401adb70(COceanScene* self) {
    ShowNarrationMessageId(0x13b);
    intptr_t pResult = 0;
    CIntoBattleView* pView = new CIntoBattleView();
    if (fn_140194be0(pView, (C3DMapData*)(fn_1401a8380((CMapView*)self->m_pB0)))) {
        for (int i = 0; i < 4; ++i) {
            ((CSurfaceSpriteModelButton*)self->m_ap130[i])->Close();
        }
        pResult = pView->Modal(0);
        pView->Release();
        for (int i = 0; i < 4; ++i) {
            ((CSurfaceSpriteModelButton*)self->m_ap130[i])->Open();
        }
    }
    delete pView;
    if (pResult) {
        int nFleetId;
        if (((CObject*)pResult)->GetObjectType() == 8) {
            CFleet* pFleet = dynamic_cast<CFleet*>((CObject*)pResult);
            if (!pFleet) {
                return;
            }
            nFleetId = pFleet->GetID();
        } else {
            nFleetId = 0x46;
        }
        fn_14018e940(self, nFleetId, fn_1401aba90(), 0);
    }
}

// [444]
// FUNCTION: DK4HD 0x1401ade90
BOOL fn_1401ade90(COceanScene* self) {
    int eTown = fn_1401b5680(self, self->GetCurSceneDesc().GetSubType() == 0);
    if (eTown != 0x62) {
        if (eTown != *(int*)((uint8_t*)self + 0xa0)) {
            *(int*)((uint8_t*)self + 0xa0) = eTown;
            CTown* pTown = Ocean_GetTown(eTown);
            fn_1401b9880((COceanScene*)self->m_pB0);
            if (ShowYesNoPostTable(1, g_Mes_14055e9a0.m_anMsg, pTown->GetName())) {
                if (self->ChangeScene((ESceneTown)(eTown))) {
                    return TRUE;
                }
                if (self->GetCurSceneDesc().GetSubType() == 1) {
                    fn_14018e940(self, self->GetCurSceneDesc().GetFleet(), fn_1401aba90(), 0);
                } else {
                    *(int*)((uint8_t*)self + 0xa0) = 0x62;
                }
            }
        }
    } else {
        *(int*)((uint8_t*)self + 0xa0) = 0x62;
    }
    return FALSE;
}

// [445]
// FUNCTION: DK4HD 0x1401ae0b0
void fn_1401ae0b0(COceanScene* self) {
    fn_1401b9880((COceanScene*)self->m_pB0);
    int eVillage = fn_1401b5a10(self->GetCurSceneDesc().GetSubType() == 0);
    if (eVillage != 0x19) {
        if (eVillage != *(int*)((uint8_t*)self + 0xa4)) {
            *(int*)((uint8_t*)self + 0xa4) = eVillage;
            CVillage* pVillage = Ocean_GetVillage(eVillage);
            fn_1401b9880((COceanScene*)self->m_pB0);
            if (ShowYesNoPostTable(1, g_Mes_14055e9a0.m_anMsg, pVillage->GetName())) {
                {
                    SEventTriggerParam sEventTrigger((EEventRemain)eVillage);
                    SSceneDesc sSceneDesc = g_Event.Trigger(sEventTrigger);
                }
                ((CPlayerFleetData*)(fn_1401aba50()))->UpdateSeaAreaTime();
                SElementalMenuItem sMenuElement[5] = {
                    { "\x95\xe2\x8b\x8b", TRUE, TRUE, 0 },
                    { "\x8fh\x94\x91", TRUE, TRUE, 0 },
                    { "\x91""D\x8f""C\x97\x9d", TRUE, TRUE, 0 },
                    { "\x90\x85\x95v\x95\xe5\x8fW", TRUE, TRUE, 0 },
                    { "\x8fo\x8d`", TRUE, TRUE, 0 },
                };
                if (eVillage % 2 != 0) {
                    sMenuElement[1].bVisible = FALSE;
                }
                if (eVillage % 3 != 0) {
                    sMenuElement[2].bVisible = FALSE;
                }
                if (eVillage % 5 != 0) {
                    sMenuElement[3].bVisible = FALSE;
                }
                for (;;) {
                    switch (ShowElementalMenu(sMenuElement, 5, (const SMenuOption*)(NULL))) {
                    case 0:
                        fn_1401c45a0();
                        sMenuElement[0].bVisible = FALSE;
                        break;
                    case 1:
                        fn_1401c49a0();
                        sMenuElement[1].bVisible = FALSE;
                        break;
                    case 2:
                        fn_1401c48b0();
                        sMenuElement[2].bVisible = FALSE;
                        break;
                    case 3:
                        fn_1401c46a0();
                        sMenuElement[3].bVisible = FALSE;
                        break;
                    case 4:
                        fn_1401c47f0();
                        goto lbl_done;
                    }
                }
            lbl_done:;
            }
        }
    } else {
        *(int*)((uint8_t*)self + 0xa4) = 0x19;
    }
}

// [446]
// FUNCTION: DK4HD 0x1401ae550
BOOL CMapView::CanFocus() {
    return FALSE;
}

// [447] 0x1401ae55c is compiler-generated vtordisp thunk for CSurfaceSpriteNonFocusButton::CanFocus

// [448]
// FUNCTION: DK4HD 0x1401ae570
BOOL CSurfaceSpriteNonFocusButton::CanFocus() {
    return FALSE;
}

// [449]
// FUNCTION: DK4HD 0x1401ae580
BOOL CWheelView::CanFocus() {
    return FALSE;
}

// [450]
// FUNCTION: DK4HD 0x1401ae590
BOOL fn_1401ae590(const void* self) {
    return *(const uint16_t*)((const uint8_t*)self + 0x24) == *(const uint16_t*)((const uint8_t*)self + 0x26);
}

// [451]
// FUNCTION: DK4HD 0x1401ae5f0
BOOL fn_1401ae5f0(const void* self) {
    return *(const uint16_t*)((const uint8_t*)self + 0x24) >= *(const uint16_t*)((const uint8_t*)self + 0x26);
}

// [452]
// FUNCTION: DK4HD 0x1401ae650
BOOL fn_1401ae650(const void* self) {
    return fn_1401ae5f0(self) && *(const uint16_t*)((const uint8_t*)self + 0x24) < *(const uint16_t*)((const uint8_t*)self + 0x26) + 3;
}

// [453]
// FUNCTION: DK4HD 0x1401ae6d0
BOOL fn_1401ae6d0(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x0c) != -1;
}

// [454]
// FUNCTION: DK4HD 0x1401ae730
BOOL fn_1401ae730(const void* self) {
    return *(void* const*)((const uint8_t*)self + 8) != NULL;
}

// [455]
// FUNCTION: DK4HD 0x1401ae790
BOOL fn_1401ae790(const void* self) {
    return fn_1401ae8e0(self) || fn_1401ae6d0(self);
}

// [456]
// FUNCTION: DK4HD 0x1401ae800
BOOL fn_1401ae800(const void* self) {
    return fn_1401aa700((const uint8_t*)self + 0x80, 2) > 0;
}

// [457]
// FUNCTION: DK4HD 0x1401ae870
BOOL fn_1401ae870(const void* self) {
    return fn_1401ae8c0((const uint8_t*)self + 8);
}

// [458]
// FUNCTION: DK4HD 0x1401ae8c0
BOOL fn_1401ae8c0(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x20);
}

// [459]
// FUNCTION: DK4HD 0x1401ae8e0
BOOL fn_1401ae8e0(const void* self) {
    return *(const int*)((const uint8_t*)self + 8);
}

// [460]
// FUNCTION: DK4HD 0x1401ae900
BOOL fn_1401ae900(CMobileShip* self) {
    return fn_1401ae950(self->GetShipTypeID());
}

// [461]
// FUNCTION: DK4HD 0x1401ae950
BOOL fn_1401ae950(int nType) {
    return nType == 0x26;
}

// [462]
// FUNCTION: DK4HD 0x1401ae9a0
BOOL fn_1401ae9a0(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x0c) != 0 &&
           (*(const uint16_t*)((const uint8_t*)self + 8) == 0 || *(const uint16_t*)((const uint8_t*)self + 8) == 1);
}

// [463]
// FUNCTION: DK4HD 0x1401aea20
BOOL CIntoBattleView::IsModalBarrier() {
    return TRUE;
}

// [464]
// FUNCTION: DK4HD 0x1401aea30
BOOL COceanScene::IsModalBarrier() {
    return TRUE;
}

// [465]
// FUNCTION: DK4HD 0x1401aea40
BOOL fn_1401aea40(CMobileShip* self) {
    return fn_1401aea90(self->GetShipTypeID());
}

// [466]
// FUNCTION: DK4HD 0x1401aea90
BOOL fn_1401aea90(int nType) {
    return nType >= 0x22;
}

// [467]
// FUNCTION: DK4HD 0x1401aeae0
BOOL fn_1401aeae0(void* self) {
    CTownNavigator* pForce = (CTownNavigator*)fn_1400f4f60(self);
    return pForce->IsFinished();
}

// [468]
// FUNCTION: DK4HD 0x1401aeb40
BOOL fn_1401aeb40(void* self) {
    return ((CRouteNavigator*)(fn_1400f4f60(self)))->IsRouteFinished();
}

// [469]
// FUNCTION: DK4HD 0x1401aeb90
BOOL fn_1401aeb90(COceanScene* self) {
    return ((COceanMapData*)((COceanMapData*)((uint8_t*)self + 0x88)))->IsOpenSeaPos((*(const POINT*)(&((CLocator*)((uint8_t*)fn_1401aba10() + 8))->GetPos())));
}

// [470]
// FUNCTION: DK4HD 0x1401aec00
BOOL fn_1401aec00(int nType) {
    return nType < 0x22;
}

// [471]
// FUNCTION: DK4HD 0x1401aec50
BOOL fn_1401aec50(BOOL a, BOOL b) {
    return (!a && b) || (a && !b);
}

// [472]
// FUNCTION: DK4HD 0x1401aecc0
BOOL fn_1401aecc0(const COceanScene* self, int nBit) {
    return fn_1401ab690((const uint8_t*)self + 0x98, nBit) > 0;
}

// [473]
// FUNCTION: DK4HD 0x1401aed30
BOOL fn_1401aed30(POINT pt) {
    return AbsCrt(pt.x) <= 10 && AbsCrt(pt.y) <= 10;
}

// [474]
// FUNCTION: DK4HD 0x1401aeda0
BOOL fn_1401aeda0(const void* self, int nType) {
    (void)self;
    switch (nType) {
    case 1:
    case 2:
    case 3:
    case 5:
        return FALSE;
    default:
        return TRUE;
    }
}

// [475]
// FUNCTION: DK4HD 0x1401aee00
BOOL fn_1401aee00(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x2c) > 0x10 ||
           *(const int*)((const uint8_t*)self + 0x24) == *(const int*)((const uint8_t*)self + 0x28);
}

// [476]
// FUNCTION: DK4HD 0x1401aee70
BOOL fn_1401aee70(const void* self) {
    return *(const int*)((const uint8_t*)self + 0x38);
}

// [477]
// FUNCTION: DK4HD 0x1401aee90
uint8_t fn_1401aee90(const uint8_t* self) {
    return *self;
}

// [478]
// FUNCTION: DK4HD 0x1401aeeb0
uint8_t fn_1401aeeb0(const uint8_t* self) {
    return *self;
}

// [479]
// FUNCTION: DK4HD 0x1401aeed0
void fn_1401aeed0(COceanScene* self, int nType) {
    ((CSound*)(((uint8_t*)&g_Sound)))->StopBgm(0);
    if (((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x1a)) {
        ((int)(((CSound*)(((uint8_t*)&g_Sound)))->StopSeInternal(0x1a, 0.0f)));
    }
    switch (nType) {
    case 0:
        ShowPostMessageTable(1, p2_g_14055ff50);
        ShowPostMessageTable(1, p2_g_1405601d0);
        break;
    case 1:
        ShowPostMessageTable(1, p2_g_14055ff00);
        ShowPostMessageTable(1, p2_g_1405601d0);
        break;
    case 2:
        ShowPostMessageTable(1, p2_g_140560158);
        break;
    default: {
        void* pFleet = ((CFleet*)(GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet())))));
        if (pFleet) {
            CForce* pForce = ((CForce*)GetForce(((CFleet*)pFleet)->GetForceID()));
            if (pForce) {
                ShowPostMessageTable(1, p2_g_140560298, pForce->GetName());
            }
        }
        break;
    }
    }
    CAfterBattleSituation cAfterBattleSituation(
        (nType == 0 || nType == 1) ? 1 : 2,
        ((CFleet*)(CFleet*)(GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet())))))->GetForceID());
    CCatchedShipArray cCatchedShipArray;
    if (fn_14018a1d0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray, 0)) {
        fn_140189af0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray);
        fn_14018f540(self, fn_1401a8e00(&cAfterBattleSituation));
    }
}

// [480]
// FUNCTION: DK4HD 0x1401af1f0
int C3DMapData::ProjectPoint(SOceanFloat2* pPt, float* pRhw, float* pScale) {
    (void)pRhw;
    float fU = pPt->x / 480.0f;
    float fV = pPt->y / 256.0f;
    if (fU < m_aVerts[0].u) {
        return 0;
    }
    if (fU > m_aVerts[1].u) {
        return 0;
    }
    if (fV < m_aVerts[0].v) {
        return 0;
    }
    int i;
    for (i = 0; (size_t)i < 0x1e; i += 2) {
        if (m_aVerts[i + 2].v >= fV) {
            break;
        }
    }
    float fT = (fV - m_aVerts[i].v) / (m_aVerts[i + 2].v - m_aVerts[i].v);
    pPt->x = fT * (fU * m_aVerts[i + 3].x + (1.0f - fU) * m_aVerts[i + 2].x) +
             (1.0f - fT) * (fU * m_aVerts[i + 1].x + (1.0f - fU) * m_aVerts[i].x);
    pPt->y = fT * m_aVerts[i + 2].y + (1.0f - fT) * m_aVerts[i].y;
    if (pScale) {
        *pScale *= (fT * (m_aVerts[i + 3].x - m_aVerts[i + 2].x) + (1.0f - fT) * (m_aVerts[i + 1].x - m_aVerts[i].x)) / 480.0f;
        if (fV < 0.75f) {
            *pScale *= fV + 0.25f;
        }
    }
    return 1;
}

// [481]
// FUNCTION: DK4HD 0x1401af610
BOOL fn_1401af610(C3DMapData* self, POINT* pPt) {
    SOceanFloat2 pt3dVal;
    pt3dVal.x = (float)pPt->x;
    pt3dVal.y = (float)pPt->y;
    if (!self->ProjectPoint(&pt3dVal, NULL, NULL)) {
        return FALSE;
    }
    pPt->x = (int)(pt3dVal.x + 0.5f);
    pPt->y = (int)(pt3dVal.y + 0.5f);
    return TRUE;
}

// [482]
// FUNCTION: DK4HD 0x1401af6f0
int fn_1401af6f0(void* self, SOceanFloat2* pPt, float* pRhw, float* pScale) {
    return (*(C3DMapData**)((uint8_t*)self + 8))->ProjectPoint(pPt, pRhw, pScale);
}

// [483]
// FUNCTION: DK4HD 0x1401af760
SOceanMatrix* fn_1401af760(SOceanMatrix* pOut, SOceanMatrix* pM1, SOceanMatrix* pM2) {
    *pOut = fn_1401c5d80(pM2->AsBase(), pM1->AsBase());
    return pOut;
}

// [484]
// FUNCTION: DK4HD 0x1401af890
void fn_1401af890() {
    int nAbil = ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetMoodAdjustedAbility((EAbility)(2));
    COceanStillSprite* pStill = new COceanStillSprite();
    if (nAbil >= GetCrtRandMod(101)) {
        fn_140198c50(pStill, "Search.DK4", 0);
        ShowPostMessageTable(1, p2_g_140560418);
        fn_140189860(-10);
        if (nAbil / 2 >= GetCrtRandMod(100)) {
            ShowPostMessageTable(1, p2_g_140560440);
            ((CFleet*)(fn_1401aba10()))->SetSupplies(20, 20, 1);
        }
    } else {
        fn_140198c50(pStill, "Search.DK4", 1);
        ShowPostMessageTable(1, p2_g_140560468);
        fn_1401be330(GetCrtRandMod(3) + 10);
        fn_14018bae0(15, 10);
    }
    fn_14019cbb0(pStill);
    delete pStill;
}

// [485]
// FUNCTION: DK4HD 0x1401afaa0
uint8_t fn_1401afaa0(const uint8_t* self) {
    return *self;
}

// [486]
// FUNCTION: DK4HD 0x1401afac0
uint8_t fn_1401afac0(const uint8_t* self) {
    return *self;
}

// [487]
// FUNCTION: DK4HD 0x1401afae0
uint8_t fn_1401afae0(const uint8_t* self) {
    return *self;
}

// [488]
// FUNCTION: DK4HD 0x1401afb00
uint8_t fn_1401afb00(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}

// [489]
// FUNCTION: DK4HD 0x1401afb50
uint8_t fn_1401afb50(const uint8_t* self) {
    return *self;
}

// [490]
// FUNCTION: DK4HD 0x1401afb70
uint8_t fn_1401afb70(const uint8_t* self) {
    return *self;
}

// [491]
// FUNCTION: DK4HD 0x1401afb90
void fn_1401afb90(CWheelView* self, const POINT* pPt) {
    POINT ptCenter = (*(const SIZE*)&self->GetSize()) / 2;
    POINT vector;
    vector.x = pPt->x - ptCenter.x;
    vector.y = pPt->y - ptCenter.y;
    COceanScene* pScene = dynamic_cast<COceanScene*>(((const CView*)(self))->GetParent());
    if (pScene) {
        fn_1401ba4a0(pScene, (*(const CAngle*)(&VectorToAngleExact((*(const SPoint2D*)(&vector))))));
    }
}

// [492]
// FUNCTION: DK4HD 0x1401afcc0
BOOL COceanScene::OnDirKey(const DWORD* pKey) {
    return MoveFocusByOrderKey(pKey);
}

// [493]
// FUNCTION: DK4HD 0x1401afd10
void fn_1401afd10(COceanScene* self) {
    for (EMobileFleet eMobileFleet = (EMobileFleet)0; eMobileFleet < (EMobileFleet)4; ++eMobileFleet) {
        CFleet* pFleet = (CFleet*)fn_1400f1c20(((void*)(GetFleetElement())), eMobileFleet);
        if (pFleet && pFleet->IsValid()) {
            for (EFleetShip eFleetShip = (EFleetShip)1; eFleetShip < (EFleetShip)5; ++eFleetShip) {
                CMobileShip* pShip = (CMobileShip*)pFleet->GetMobileShip(eFleetShip);
                if (pShip && pShip->IsValid()) {
                    if (self->GetCurSceneDesc().GetSubType() == 1 && ((const CMobileShip*)(pShip))->IsFlag(0)) {
                        CAngle cAngle = fn_14018e2b0((CMobileShip*)(pShip));
                        fn_14018d730(self, (CMobileShip*)(pShip), cAngle);
                    } else {
                        CPoint posShip = ((const CMobileShip*)pShip)->GetMicroPos();
                        const SLocus* pLocus = ((const SLocus*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetLocus((EMobileFleet)(eMobileFleet), eFleetShip)));
                        POINT mvec = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)((const SWorldPos*)&posShip)), (*(const SPoint2D*)((const SWorldPos*)&pLocus->m_Pos))))));
                        fn_1401b7a00((CMapView*)(self->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), &mvec);
                        pShip->SetAngle(pLocus->m_byAngle);
                        fn_1401b7430((CMobileShip*)(pShip), (*(const POINT*)((const SWorldPos*)&pLocus->m_Pos)));
                    }
                }
            }
        }
    }
}

// [494]
// FUNCTION: DK4HD 0x1401affc0
void fn_1401affc0(COceanScene* self) {
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < (EMobileFleet)4; ++eMobileFleet) {
        CFleet* pFleet = (CFleet*)fn_1400f1c20(((void*)(GetFleetElement())), eMobileFleet);
        if (pFleet && pFleet->IsValid()) {
            CMobileShip* pShip = (CMobileShip*)pFleet->GetMobileShip(0);
            if (pShip && pShip->IsValid()) {
                SPoint posFleet = ((const CCrustPos*)&pFleet->GetPos())->GetWorldPos();
                SLocus sLocus = *((const SLocus*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetLocus((EMobileFleet)(eMobileFleet), 0)));
                POINT mvec = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)((const SWorldPos*)&sLocus.m_Pos)), (*(const SPoint2D*)(&posFleet))))));
                fn_1401b7a00((CMapView*)(self->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), &mvec);
                sLocus.m_byAngle = (uint8_t)((const CFleet*)pFleet)->GetCourse().Get();
                sLocus.m_Pos = *(const SWorldPos*)&posFleet;
                ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->AddLocus((EMobileFleet)(eMobileFleet), sLocus);
                pShip->SetAngle(sLocus.m_byAngle);
                fn_1401b7430((CMobileShip*)(pShip), (*(const POINT*)((const SWorldPos*)&sLocus.m_Pos)));
            }
        }
    }
}

// [495]
// FUNCTION: DK4HD 0x1401b0270
void fn_1401b0270(COceanScene* self) {
    void* pFleet = fn_1401aba10();
    CMobileShip* pShip = (CMobileShip*)((CFleet*)pFleet)->GetMobileShip(0);
    if (pShip && pShip->IsValid()) {
        if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
            fn_1401b7a00((CMapView*)(self->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), NULL);
            fn_1401b88e0((CSpeedBarSprite*)(self->m_pE8), 0);
            return;
        }
        CAngle cShipAngle = ((CMobileShip*)pShip)->GetAngle();
        int nSpeed = 0;
        int nMainLateen = ((const CShipBase*)(pShip))->GetMainLateenSpeed();
        int nMainSquare = ((const CShipBase*)(pShip))->GetMainSquareSpeed();
        int nSubLateen = ((const CShipBase*)(pShip))->GetSubLateenSpeed();
        int nSubSquare = ((const CShipBase*)(pShip))->GetSubSquareSpeed();
        CAngle cWindAngle(0);
        int iWindVelocity;
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetWind(&cWindAngle, &iWindVelocity);
        if (((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather())) != 0x18) {
            iWindVelocity += 3;
        } else {
            iWindVelocity = 0;
        }
        if (fn_1401aecc0(self, 1)) {
            fn_1401b7e50((*(const CAngle*)(&cShipAngle)), (*(const CAngle*)(&cWindAngle)));
        }
        int nAngleDiff = abs(cShipAngle.Get() - cWindAngle.Get());
        if (nAngleDiff < 0x20) {
            nSubLateen = nSubLateen * nAngleDiff / 0x20;
            nSubSquare = nSubSquare * nAngleDiff / 0x20;
        }
        int nLateen = nMainLateen + nSubLateen;
        int nSquare = nMainSquare + nSubSquare;
        CAngle cSailAngle = *((const CAngle*)(((CPlayerFleetData*)(fn_1401aba50()))->GetSailAngle()));
        CAngle cSailToWindAngle = (cSailAngle + cShipAngle.Get()) - cWindAngle.Get();
        if (cSailAngle.Get() <= 0x2a || cSailAngle.Get() >= 0xd6) {
            nSpeed = iWindVelocity * (nLateen * cSailAngle.Cos256() + nSquare * 0x80) * cSailToWindAngle.Cos256() / 0x20000;
            if (!fn_1401aecc0(self, 0)) {
                if (self->GetCurSceneDesc().GetSubType() == 0) {
                    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x11, 2, 1, 0.0f);
                }
                self->SetMode(0, 1);
            }
        } else {
            nSpeed = iWindVelocity * nSquare * cSailAngle.Cos256() * cSailToWindAngle.Cos256() / 0x20000;
            self->SetMode(0, 0);
        }
        if (nSpeed <= 0) {
            nSpeed = 0x60;
        } else {
            nSpeed += nSquare + 0xc0;
        }
        if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(0))) {
            nSpeed /= 2;
        }
        CAngle cCurrentAngle(0);
        int iCurrentVelocity;
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetStream(&cCurrentAngle, &iCurrentVelocity);
        CAngle cShipToCurrentAngle = cCurrentAngle - cShipAngle.Get();
        nSpeed = IntSqrtScaled(nSpeed * nSpeed + nSpeed * iCurrentVelocity * cShipToCurrentAngle.Cos256() / 0x100 + iCurrentVelocity * iCurrentVelocity, 1);
        if (self->GetCurSceneDesc().GetSubType() == 1 || ((const CFleet*)(pFleet))->GetFatigue() < 0x32) {
            nSpeed += ((const CShipBase*)(pShip))->GetRowSpeed();
        }
        int nCrew = pShip->GetCrew();
        int nMinCrew = ((const CShipBase*)(pShip))->GetMinCrew();
        if (nCrew < nMinCrew) {
            nSpeed *= nCrew + nMinCrew;
            nSpeed /= nMinCrew * 2;
        }
        BOOL bHasState0 = FALSE;
        BOOL bHasState7 = FALSE;
        for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < (EFleetShip)5; ++eFleetShip) {
            CShip* pSlotShip = ((CFleet*)(pFleet))->GetShip((EFleetShip)(eFleetShip));
            if (pSlotShip && pSlotShip->IsValid()) {
                switch (pSlotShip->GetFigureHead()) {
                case 0:
                    bHasState0 = TRUE;
                    break;
                case 7:
                    bHasState7 = TRUE;
                    break;
                }
            }
        }
        if (bHasState0) {
            nSpeed += nSpeed / 10;
        }
        if (bHasState7) {
            nSpeed *= 4;
            nSpeed /= 5;
        }
        fn_1401b88e0((CSpeedBarSprite*)(self->m_pE8), nSpeed);
        if (self->GetCurSceneDesc().GetSubType() == 1) {
            nSpeed /= 3;
        }
        CPoint sMagCruPnt = ((const CMobileShip*)pShip)->GetMicroPos();
        POINT sMVec = (*(const POINT*)(&(AngleToVectorWorld((*(const CAngle*)(&cShipAngle)), nSpeed))));
        AddWorldPos((SPoint2D*)((SWorldPos*)&sMagCruPnt), (*(const SPoint2D*)(&sMVec)));
        if (!self->IsLandPos((*(const POINT*)(&(((const SWorldPos*)&sMagCruPnt)->ToCrustPos()))))) {
            fn_1400fe1b0(pFleet, ((const SWorldPos*)&sMagCruPnt)->ToCrustPos());
            fn_1401b7430((CMobileShip*)(pShip), (*(const POINT*)(&sMagCruPnt)));
            SLocus sLocus;
            sLocus.m_byAngle = (uint8_t)cShipAngle.Get();
            sLocus.m_Pos = *(const SWorldPos*)&sMagCruPnt;
            ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->AddLocus((EMobileFleet)(0), sLocus);
            fn_1401bdac0((CMapView*)(self->m_pB0), -sMVec.x);
            fn_1401b7a00((CMapView*)(self->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), &sMVec);
        } else if (cShipAngle.Get() == self->m_cAngleA8.Get()) {
            for (int i = 1; i < 0x100; ++i) {
                if (i % 2 != 0) {
                    cShipAngle += i;
                } else {
                    cShipAngle -= i;
                }
                sMagCruPnt = ((const CMobileShip*)pShip)->GetMicroPos();
                AddWorldPos((SPoint2D*)((SWorldPos*)&sMagCruPnt), (*(const SPoint2D*)(&(*(const POINT*)(&(AngleToVectorWorld((*(const CAngle*)(&cShipAngle)), nSpeed)))))));
                if (!self->IsLandPos((*(const POINT*)(&(((const SWorldPos*)&sMagCruPnt)->ToCrustPos()))))) {
                    break;
                }
            }
            fn_1401ba4a0(self, (*(const CAngle*)(&cShipAngle)));
            nSpeed = 0;
            fn_1401b88e0((CSpeedBarSprite*)(self->m_pE8), 0);
            fn_1401b7a00((CMapView*)(self->m_pB0), ((int)(((const CMobileShip*)(pShip))->GetID())), NULL);
        }
        fn_1401beae0((CShipStateSprite*)(self->m_pD8), (*(const CAngle*)(&self->m_cAngleA8)));
    }
}

// [496]
// FUNCTION: DK4HD 0x1401b0ef0
BOOL fn_1401b0ef0(COceanScene* self) {
    if (fn_140190ac0(self)) {
        return FALSE;
    }
    int nMapIdx = fn_1401ab4b0(self);
    if (nMapIdx == 0x14) {
        return FALSE;
    }
    if (((COldMapManager*)(((uint8_t*)&g_OldMap)))->CanFindTreasure(nMapIdx)) {
        int nFlag = ((COldMapManager*)(((uint8_t*)&g_OldMap)))->GetMapRegionFlag(nMapIdx);
        if (nFlag == 0xd0) {
            ((COldMapManager*)(((uint8_t*)&g_OldMap)))->GiveTreasure(nMapIdx);
        } else {
            if (nFlag == 0xce) {
                fn_1401b1310(self);
                return FALSE;
            }
            self->m_n210 = nMapIdx;
            fn_1401b1000(self, nFlag);
        }
        return TRUE;
    }
    return FALSE;
}

// [497]
// FUNCTION: DK4HD 0x1401b1000
void fn_1401b1000(COceanScene* self, int nFlag) {
    int nState = 0x1b;
    int nMonsterType = 7;
    switch (nFlag) {
    case 0xca:
    case 0xcb:
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1e, 2, 1, 0.0f);
        ShowPostMessageTable(7, g_anMsg_14055eb30);
        ((CPlayerFleetData*)(fn_1401aba50()))->AddExpToFirstPost((EPost)(7), (unsigned int)(0), (unsigned int)(0x12c));
        nState = 0x0a;
        nMonsterType = 0;
        if (nFlag == 0xcb) {
            nState = 9;
            nMonsterType = 1;
        }
        break;
    case 0xcc:
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1e, 2, 1, 0.0f);
        ShowPostMessageTable(7, g_anMsg_14055ece0);
        ((CPlayerFleetData*)(fn_1401aba50()))->AddExpToFirstPost((EPost)(7), (unsigned int)(0), (unsigned int)(0x1e));
        nState = 0x19;
        nMonsterType = 2;
        break;
    case 0xcd:
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1e, 2, 1, 0.0f);
        ShowPostMessageTable(7, p2_g_1405606c0);
        nState = 0x0b;
        nMonsterType = 3;
        break;
    case 0xce:
        nState = 0x1b;
        nMonsterType = 4;
        break;
    }
    if (nState != 0x1b && nMonsterType != 7) {
        ((CPlayerFleetData*)(fn_1401aba50()))->ResetWeather();
        ((CPlayerFleetData*)(fn_1401aba50()))->SetWeather((EWeather)(nState));
        *(int*)((uint8_t*)self + 0x9c) = nState;
        fn_1400fecc0(((CFleet*)(GetFleet(0x3e))), nMonsterType);
        fn_140101490(((CFleet*)(GetFleet(0x3e))));
        fn_14018e730(((void*)(GetFleetElement())), 0x3e, 2);
        fn_14018e940(self, 0x3e, fn_1401aba90(), 0);
    } else {
        fn_1401b1310(self);
    }
}

// [498]
// FUNCTION: DK4HD 0x1401b1310
void fn_1401b1310(COceanScene* self) {
    self->m_n210 = 0x14;
}

// [499]
// FUNCTION: DK4HD 0x1401b1330
void fn_1401b1330(void* self) {
    --*(int*)((uint8_t*)self + 0x280);
}

// [500]
// FUNCTION: DK4HD 0x1401b1360
void fn_1401b1360() {
    COceanStillSprite* pSprite = new COceanStillSprite();
    fn_140198c50(pSprite, "Search.DK4", 6);
    ShowPostMessageTable(1, p2_g_140560580);
    if (((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetMoodAdjustedAbility((EAbility)(5)) / 2 >= GetCrtRandMod(100)) {
        ShowPostMessageTable(1, p2_g_1405605a8);
        fn_140189860(-5);
    } else {
        ShowPostMessageTable(1, p2_g_1405605d0);
        fn_140189860(5);
        fn_14018bae0(0x0f, 0x0a);
    }
    fn_14019cbb0(pSprite);
    delete pSprite;
}

// [501]
// FUNCTION: DK4HD 0x1401b1510
void fn_1401b1510(COceanScene* self) {
    void* pStateMgr = fn_1401aba50();
    int nElapsed = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime() - ((const CPlayerFleetData*)(pStateMgr))->GetWeatherTime();
    int nState = ((int)(((CPlayerFleetData*)(pStateMgr))->GetWeather()));
    switch (nState) {
    case 4:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x21, 1, 1, 0.0f);
        }
        break;
    case 2:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x24, 1, 1, 0.0f);
        }
        break;
    case 3:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x22, 1, 1, 0.0f);
        }
        // fall through
    case 5:
        if (nElapsed == 0) {
            fn_1401b9880((COceanScene*)self->m_pB0);
            int nMask = fn_1401bdb10(0, 2);
            nMask = fn_1401bdb10(nMask, 4);
            nMask = fn_1401bdb10(nMask, 0);
            nMask = fn_1401bdb10(nMask, 3);
        }
        break;
    case 6:
        if (nElapsed == 3) {
            fn_14018be50(fn_14018f9a0);
        }
        break;
    case 1:
        return;
    case 11:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1e, 1, 1, 0.0f);
            fn_1401b9880((COceanScene*)self->m_pB0);
            ShowPostMessageTable(7, p2_g_1405606c0);
            fn_14018bfa0(self, 0xcd);
            fn_14018e730(((void*)(GetFleetElement())), 0x3e, 5);
        } else if (nElapsed == 0xf0) {
            if (self->GetCurSceneDesc().GetSubType() != 1) {
                ((CSound*)(((uint8_t*)&g_Sound)))->StopSe(0x1e, 0);
                CItem* pItem = GetItem(0x75);
                if (pItem->GetOwner().m_eType == 6) {
                    fn_1401b9880((COceanScene*)self->m_pB0);
                    ShowPostMessageTable(7, p2_g_140560710);
                    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x31, 2, 1, 0.0f);
                    ShowItemInfo((int)(0x75), (NULL), (0x191));
                    pItem->ChangeOwner((EItemOwnerType)0, 6, 0);
                    pItem->Discover();
                }
                fn_1401b9880((COceanScene*)self->m_pB0);
                ShowPostMessageTable(7, p2_g_140560738);
                ShowPostMessageTable(7, p2_g_140560a80);
                fn_14018b8f0(0, 100);
                ((CPlayerFleetData*)(pStateMgr))->ResetWeather();
                fn_140101890(((void*)(GetFleetElement())), 0x3e);
                ((CFleet*)(((CFleet*)(GetFleet(0x3e)))))->SetFlag(0, TRUE);
            }
        } else if (nElapsed % 0x30 == 0) {
            if (self->GetCurSceneDesc().GetSubType() != 1) {
                fn_1401b9880((COceanScene*)self->m_pB0);
                ShowPostMessageTable(7, p2_g_1405606e8);
            }
        }
        break;
    case 9:
        if (nElapsed == 0) {
            fn_14018bfa0(self, 0xcb);
            fn_14018e730(((void*)(GetFleetElement())), 0x3e, 2);
            fn_14018e940(self, 0x3e, fn_1401aba90(), 0);
        }
        break;
    case 10:
        if (nElapsed == 0) {
            fn_14018bfa0(self, 0xca);
            fn_14018e730(((void*)(GetFleetElement())), 0x3e, 2);
            fn_14018e940(self, 0x3e, fn_1401aba90(), 0);
        }
        break;
    case 25:
        if (nElapsed == 0) {
            fn_14018bfa0(self, 0xcc);
            fn_14018e730(((void*)(GetFleetElement())), 0x3e, 2);
            fn_14018e940(self, 0x3e, fn_1401aba90(), 0);
        }
        break;
    case 13:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopBgm(0);
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x20, 1, 1, 0.0f);
            fn_1401b9880((COceanScene*)self->m_pB0);
            fn_14018bd10((void (*)(void*))fn_14018f930);
            ShowPostMessageTable(0x0f, p2_g_1405607d0);
        }
        break;
    case 8:
        if (nElapsed == 0) {
            fn_1401bdd70((CMapView*)(self->m_pB0));
        }
        break;
    case 12:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1f, 1, 1, 0.0f);
            fn_1401b8760(self, 1, 9);
            fn_1401b8760(self, 1, 9);
            fn_1401b8760(self, 1, 9);
        } else if (nElapsed == 3) {
            fn_1401b9880((COceanScene*)self->m_pB0);
            ShowPostMessageTable(7, p2_g_140560760);
            ShowHeroMessageTable(p2_g_140560788);
            fn_14018bd10((void (*)(void*))fn_14018f320);
        } else if (nElapsed >= 0x78) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopSe(0x1f, 0);
            fn_1401b9880((COceanScene*)self->m_pB0);
            ShowPostMessageTable(7, p2_g_1405607a8);
            fn_14018b9b0(1, 0, 0x1e);
            ((CPlayerFleetData*)(pStateMgr))->ResetWeather();
            fn_1401b4210((CMobileShipElement*)(((void*)(GetMobileShipElement()))));
        } else if (nElapsed % 0x0f == 0) {
            fn_1401b4210((CMobileShipElement*)(((void*)(GetMobileShipElement()))));
            fn_1401b8760(self, 1, 9);
            fn_1401b8760(self, 1, 9);
            fn_1401b8760(self, 1, 9);
        }
        break;
    case 14:
        if (nElapsed == 0) {
            fn_1401b8760(self, 1, 1);
        }
        break;
    case 15:
        if (nElapsed == 0) {
            fn_1401b8760(self, GetCrtRandMod(4) + 1, 9);
        }
        break;
    case 16:
        if (nElapsed == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x15, 1, 1, 0.0f);
            fn_1401b8760(self, GetCrtRandMod(2) + 1, 9);
        }
        break;
    case 17:
        if (nElapsed == 0) {
            fn_1401b8760(self, GetCrtRandMod(2) + 2, 9);
        }
        break;
    case 18:
    case 19:
        if (nElapsed == 0) {
            fn_1401b8760(self, GetCrtRandMod(4) + 3, 9);
        }
        break;
    case 24:
        if (nElapsed == 0x60) {
            fn_1401b9880((COceanScene*)self->m_pB0);
            ShowPostMessageTable(1, p2_g_1405609b8);
            ((CPlayerFleetData*)(pStateMgr))->ResetWeather();
        }
        break;
    }
}

// [502]
// FUNCTION: DK4HD 0x1401b20f0
void fn_1401b20f0(COceanScene* self) {
    void* pStateMgr = fn_1401aba50();
    int nStartTime = ((const CPlayerFleetData*)(pStateMgr))->GetWeatherTime();
    int nCurTime = ((const CWorldData*)(((void*)(GetWorldData()))))->GetTime();
    int nState = ((int)(((CPlayerFleetData*)(pStateMgr))->GetWeather()));
    if (nCurTime == nStartTime) {
        fn_14018f3f0((COceanScene*)(self->m_pB0));
        if (*(int*)((uint8_t*)self + 0x9c) != nState) {
            ((CSound*)(((uint8_t*)&g_Sound)))->StopEnv();
            fn_1401b4210((CMobileShipElement*)(((void*)(GetMobileShipElement()))));
            switch (*(int*)((uint8_t*)self + 0x9c)) {
            case 2:
            case 4:
                ((CFleet*)(fn_1401aba10()))->SetSupplies(10, 0, 1);
                break;
            case 8:
                fn_1401a5f40((COceanScene*)self->m_pB0);
                break;
            case 13:
                fn_14018b9b0(2, 0, 0xc8);
                ((CPlayerFleetData*)(fn_1401aba50()))->ResetWeather();
                self->RestoreBgm();
                fn_1401b9880((COceanScene*)self->m_pB0);
                ShowPostMessageTable(0x0f, p2_g_1405607f8);
                break;
            }
            *(int*)((uint8_t*)self + 0x9c) = nState;
        }
    }
}

// [503]
// FUNCTION: DK4HD 0x1401b22c0
uint8_t fn_1401b22c0(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}

// [504]
// FUNCTION: DK4HD 0x1401b2310
BOOL COceanScene::OnCancel() {
    fn_1401b7d30((CPauseSprite*)(m_pF0), !fn_1401ab6f0(m_pF0));
    WaitInputRelease();
    return TRUE;
}

// [505]
// FUNCTION: DK4HD 0x1401b23a0
BOOL COceanScene::OnKey(const DWORD* pKey) {
    BOOL bRet = FALSE;
    bRet = fn_1401b2c30(this, pKey);
    return bRet;
}

// ============================================================================
// Part 3 ([506..648], 0x1401b24a0..0x1401c6cd0)
// ============================================================================

// === P3_DECLS_BEGIN ===

struct __declspec(align(16)) SP3Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct SP3Mat44 {
    union {
        SP3Vec4 r[4];
        struct {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
            float _41, _42, _43, _44;
        };
    };
};

struct SP3LVertex {
    float x;
    float y;
    float z;
    DWORD color;
    float u;
    float v;

    SP3Vec4 GetPos() const; // 0x1401c6cd0
};

struct SP3ColorTex0 {
    DWORD color;
    float u;
    float v;
};

struct SP3VertElem {
    uint16_t stream;
    uint16_t offset;
    uint8_t type;
    uint8_t method;
    uint8_t usage;
    uint8_t usageIdx;
};


// External globals

static const SMesId p3_msg_140560248 = { { 2077, 2078, 2079, 2080, 2081, 2082, 2083, 2084, 2085, 0 } };
static const SMesId p3_msg_140560270 = { { 2086, 2087, 2088, 2089, 2090, 2091, 2092, 2093, 2094, 0 } };
static const SMesId p3_msg_140560130 = { { 2017, 2018, 2019, 2020, 2021, 2022, 2023, 2024, 2025, 0 } };
static const SMesId p3_msg_1405602c0 = { { 2104, 2105, -1, -1, 2106, 2107, 2108, -1, 2109, 0 } };
static const SMesId p3_msg_140560490 = { { 2188, 2189, 2190, 2191, 2192, 2193, 2194, 2195, 2196, 0 } };
static const SMesId p3_msg_140560508 = { { 2209, 2210, 2211, -1, 2212, 2213, 2214, -1, 2215, 0 } };
static const SMesId p3_msg_140560670 = { { 2278, 2279, 2280, 2281, 2282, 2283, 2284, 2285, -1, 0 } };
static const SMesId p3_msg_140560648 = { { 2269, 2270, 2271, 2272, 2273, 2274, 2275, 2276, 2277, 0 } };
static const SMesId p3_msg_1405603c8 = { { 2157, 2158, 2159, -1, 2160, 2161, 2162, 2163, 2164, 0 } };
static const SMesId p3_msg_1405603f0 = { { 2165, -1, 2166, -1, 2167, 2168, 2169, -1, -1, 0 } };
static const SMesId p3_msg_1405603a0 = { { 2151, -1, 2152, -1, -1, 2153, 2154, 2155, 2156, 0 } };
static const SMesId p3_msg_14055f880 = { { 1521, -1, 1522, 1523, 1524, 1525, 1526, 1527, -1, 0 } };
static const SMesId p3_msg_14055f8f8 = { { 1544, 1545, 1546, 1547, 1548, 1549, 1550, 1551, -1, 0 } };

// External / cross-part functions
extern CAngle p3_1400ea710(const CAngle* pAng, int nSub);


























extern CAngle p3_1401a9ca0(void* pShip);


extern CPoint p3_1401ab0b0(void* pShip);




















// Forward declarations of Part 3 internal functions called from earlier Part 3 functions
int fn_1401b3dd0(const POINT* pPos);
void fn_1401b4140(CMapView* self);
int fn_1401b4650(uint8_t* self, int nBit);
void fn_1401b46d0();
void fn_1401b4850();
void fn_1401b4d90(COceanScene* self, int nRadius);
BOOL fn_1401b6d20(CInfoSurface* self, CMobileShip* pShip);
void fn_1401b70e0(CMobileShipInfo* self, int nDmg);
void fn_1401b7140(CDamageDisplay* self, int nDmg);
void fn_1401b71c0(CMapView* pMgr, int nIdx, int nDmg);
void fn_1401b7230(CMobileShipInfo* self, int nDmg);
void fn_1401b7a70(CMobileShipInfo* self, const POINT* pVec);
void fn_1401b7c90(uint8_t* self, int nBit, BOOL bSet);
void fn_1401b7f50(void* pMap, int nRadius);
void fn_1401b80d0(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nType, int nDir, int bFlip);
void fn_1401b81a0(CDrawShipManager* self, int nIdx, CMapView* pMapView);
void fn_1401b8220(CMapView* self, int nIdx);
void fn_1401b8280(CMobileShipInfo* self, int nIdx, CMapView* pMapView, CShipSurfaceManager* pSurfMgr);
void fn_1401b8680(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nType, int nFrame, int bFlip);
void fn_1401b8e00(CDrawShipManager* self, int nDmg);
void fn_1401b9880(void* pObj);
void fn_1401b99b0(SP3LVertex* self, float x, float y, float z, float u, float v);
BOOL fn_1401b9f90(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nIdx, int nDir, BOOL bFlip);
void fn_1401ba4a0(COceanScene* self, const CAngle& ang);
void fn_1401ba5c0(CWheelSprite* self, const CAngle& ang);
void fn_1401bb380(CIntoBattleViewButton* self, void* pObj, const POINT& pt);
void fn_1401bde30(COceanScene* self, const DWORD* pKey);
void fn_1401be330(int nDays);
void fn_1401be470(CIntoBattleViewButton* self, void* pObj, const POINT& pt);
void fn_1401be930(COceanScene* self, const CAngle& ang);
void fn_1401c23e0(CMapView* pMap);
SP3Vec4* fn_1401c4300(SP3Vec4* pOut, const SP3Mat44* pMat, const SP3Vec4* pIn);
void fn_1401c5800();
void fn_1401c5c00();


extern int p3_1401b38a0(int nBit);


BOOL fn_1401c69c0(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nType, int nDir, int bFlip);
















extern int fn_1401b38a0(int nBit);


static const SMesId p3_msg_140560698 = { { 2286, 2287, 2288, 2289, -1, 2290, 2291, -1, -1, 0 } };
static const SMesId p3_msg_14055fca8 = { { 1764, -1, 1765, 1766, 1767, 1768, 1769, 1770, -1, 0 } };
static const SMesId p3_msg_1405600b8 = { { 1993, 1994, 1995, 1996, 1997, 1998, 1999, 2000, -1, 0 } };
static const SMesId p3_msg_140560090 = { { 1984, 1985, 1986, 1987, 1988, 1989, 1990, 1991, 1992, 0 } };
static const SMesId p3_msg_140560820 = { { 2364, -1, 2365, 2366, 2367, 2368, 2369, -1, 2370, 0 } };
static const SMesId p3_msg_140560898 = { { 2381, -1, 2382, 2383, -1, 2384, 2385, -1, 2386, 0 } };
static const SMesId p3_msg_1405608c0 = { { 2387, -1, 2388, -1, -1, 2389, 2390, -1, 2391, 0 } };
static const SMesId p3_msg_140560ad0 = { { 2502, 2503, 2504, 2505, 2506, 2507, 2508, 2509, -1, 0 } };
static const SMesId p3_msg_1405608e8 = { { 2392, 2393, 2394, 2395, -1, 2396, 2397, -1, 2398, 0 } };
static const SMesId p3_msg_140560af8 = { { 2510, 2511, 2512, 2513, 2514, 2515, 2516, 2517, -1, 0 } };
static const SMesId p3_msg_140560910 = { { 2399, -1, 2400, 2401, -1, 2402, 2403, 2404, 2405, 0 } };
static const SMesId p3_msg_140560848 = { { 2371, -1, -1, -1, -1, -1, 2372, -1, -1, 0 } };






















void fn_1401be9d0(CShipStateSprite* self, int nDelta);
void fn_1401bed40(CCloudData* self, const RECT& rc, const POINT& vec);
void fn_1401c3b60(CShipSurfaceManager* self, COceanScene* pScene);
void fn_1401c3e10(CSkySprite* self, int nDx);
void fn_1401c4ae0(COceanScene* self, int nType);


static const SMesId p3_msg_140560018 = { { 1961, 1962, -1, -1, 1963, 1964, 1965, 1966, -1, 0 } };
static const SMesId p3_msg_14055f920 = { { 1552, 1553, 1554, 1555, 1556, 1557, 1558, 1559, -1, 0 } };
static const SMesId p3_msg_14055f998 = { { 1574, -1, 1575, 1576, 1577, 1578, 1579, 1580, -1, 0 } };
static const SMesId p3_msg_14055f9c0 = { { 1581, -1, 1582, 1583, 1584, 1585, 1586, 1587, -1, 0 } };
static const SMesId p3_msg_14055f970 = { { 1567, -1, 1568, 1569, 1570, 1571, 1572, 1573, -1, 0 } };
static const SMesId p3_msg_14055f948 = { { 1560, -1, 1561, 1562, 1563, 1564, 1565, 1566, -1, 0 } };
static const SMesId p3_msg_14055ff28 = { { 1915, -1, 1916, -1, -1, 1917, 1918, 1919, -1, 0 } };
static const SMesId p3_msg_14055fed8 = { { 1902, 1903, -1, -1, 1904, 1905, 1906, 1907, 1908, 0 } };
static const SMesId p3_msg_14055fff0 = { { 1954, 1955, -1, -1, 1956, 1957, 1958, 1959, 1960, 0 } };
static const SMesId p3_msg_1405601a8 = { { 2042, 2043, 2044, 2045, 2046, 2047, 2048, 2049, 2050, 0 } };
static const SMesId p3_msg_14055feb0 = { { 1896, -1, 1897, -1, 1898, 1899, 1900, 1901, -1, 0 } };
static const int p3_msg_140560938[8] = { 2407, 2408, 2410, 2409, 2411, 2412, 2413, 0 };
static const int p3_msg_140560958[8] = { 2415, 2416, 2417, 2418, 2419, 2420, 2421, 0 };
static const int p3_msg_140560998[8] = { 2434, 2435, 2436, 2437, 2438, 2439, 2440, 0 };
static const int p3_msg_140560978[8] = { 2424, 2425, 2426, 2427, 2428, 2429, 2430, 0 };
static const SMesId p3_msg_140560aa8 = { { 2495, 2496, 2497, 2498, 2499, 2500, 2501, -1, -1, 0 } };














void fn_1401c19d0(void* self);
void fn_1401c2170(CMapSolidSprite* self);
void fn_1401c27e0(void* self);
void fn_1401c2b40(CSkySprite* self, C3DMapData* pMapData);
BOOL fn_1401c3c10(CDamageDisplay* self);
BOOL fn_1401c3d50(CMobileShipInfo* self);
void fn_1401c3df0(C3DMapData* self);
BOOL fn_1401c3f70(CDrawShipManager* self);
void fn_1401c4e90(COceanScene* self, void** ppEnemyFleet, int* piCaptureCrew);

// === P3_DECLS_END ===

// [506]
// FUNCTION: DK4HD 0x1401b2410
BOOL CMapView::OnLButtonDown(const POINT& pt) {
    COceanScene* pScene = dynamic_cast<COceanScene*>(GetParent());
    RECT rc = { 0x4b7, 0x37, 0x773, 0x91 };
    rc = ScaleRect(rc, 1);
    if (Ocean_IsPointInRect(*(&pt), *(&rc))) {
        return TRUE;
    }
    rc = RECT{ 0x56c, 0x8b, 0x77a, 0xf3 };
    rc = ScaleRect(rc, 1);
    if (Ocean_IsPointInRect(*(&pt), *(&rc))) {
        return TRUE;
    }
    rc = RECT{ 0x595, 0xbe, 0x753, 0x433 };
    rc = ScaleRect(rc, 1);
    if (Ocean_IsPointInRect(*(&pt), *(&rc))) {
        return TRUE;
    }
    void* pShip = fn_1401abb20(m_p98);
    if (pShip) {
        fn_140193a20(pScene, (CMobileShip*)(pShip));
        return TRUE;
    }
    int nTown = fn_1401abdd0(m_p98);
    if (nTown != 0x62) {
        fn_140193ef0((CInfoSurface*)(pScene), nTown);
    }
    int nVil = fn_1401ac1a0(m_p98);
    if (nVil != 0x19) {
        fn_140193f30((CInfoSurface*)(pScene), nVil);
    }
    if (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
        POINT ptPlayer = { 0xc4, 0xc0 };
        CPoint posView = GetPos();
        POINT ptMouse;
        ptMouse.x = posView.x + pt.x;
        ptMouse.y = posView.y + pt.y;
        if (fn_14019e370((C3DMapData*)(m_p98), (POINT*)(&ptMouse)) && ((*(&ptPlayer)) != (*(&ptMouse)))) {
            POINT vector;
            vector.x = ptMouse.x - ptPlayer.x;
            vector.y = ptMouse.y - ptPlayer.y;
            if (pScene) {
                fn_1401ba4a0(pScene, VectorToAngleExact((*(const SPoint2D*)(&vector))));
            }
        }
    }
    return TRUE;
}

// [507]
// FUNCTION: DK4HD 0x1401b29d0
BOOL CWheelView::OnLButtonDown(const POINT& pt) {
    if (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
        fn_1401afb90(this, &pt);
    }
    return TRUE;
}

// [509] (vtordisp thunk [508] 0x1401b2a38 is compiler-generated)
// FUNCTION: DK4HD 0x1401b2a50
void CIntoBattleViewButton::OnMouseOver(BOOL bOver) {
    CButton::OnMouseOver(bOver);
    if (bOver) {
        CObject* pObj = (CObject*)GetId();
        if (pObj->GetObjectType() == 0xe) {
            fn_1401bb380(this, pObj, GetScreenPos());
        } else {
            fn_1401be470(this, pObj, GetScreenPos());
        }
    } else {
        ((CBalloon*)(((void*)(GetBalloon()))))->Hide();
    }
}

// [510]
// FUNCTION: DK4HD 0x1401b2bb0
BOOL COceanScene::OnChar(DWORD dwChar) {
    if (!m_p150) {
        fn_1401be930(this, (int)dwChar);
    }
    return TRUE;
}

// [511]
// FUNCTION: DK4HD 0x1401b2c30
BOOL fn_1401b2c30(COceanScene* self, const DWORD* pKey) {
    if (!self->m_p150) {
        fn_1401bde30(self, pKey);
    }
    return self->CView::OnKey(pKey);
}

// [512]
// FUNCTION: DK4HD 0x1401b2cb0
BOOL fn_1401b2cb0(COceanScene* self, BOOL bArg) {
    void* pMgr = fn_1401aba50();
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    CMobileShip* pFlagship = (CMobileShip*)pFleet->GetMobileShip(0);
    if (((const CWorldData*)(((void*)(GetWorldData()))))->GetTime() == ((const CPlayerFleetData*)(pMgr))->GetSeaAreaTime()) {
        *(int*)((uint8_t*)self + 0xa0) = ((int)(((CPlayerFleetData*)(pMgr))->GetSeaArea()));
        CTown* pTown = ((CTown*)Ocean_GetTown(*(int*)((uint8_t*)self + 0xa0)));
        SPoint posTown = pTown->GetPos();
        int nOff = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x18 : 0x10;
        posTown.x += nOff;
        posTown.y += nOff;
        CAngle cAngle = VectorToAngleExact((*(const SPoint2D*)(&(*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posTown)), (*(const SPoint2D*)(&pFleet->GetPos())))))))));
        ((CPlayerFleetData*)(pMgr))->SetSailAngle(0);
        pFlagship->SetAngle(cAngle);
        fn_1401ba4a0(self, cAngle);
        pFlagship = (CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0);
        SLocus sLocus;
        sLocus.m_byAngle = (uint8_t)((const CMobileShip*)pFlagship)->GetAngle().Get();
        sLocus.m_Pos = (*(const SWorldPos*)&((const CMobileShip*)pFlagship)->GetMicroPos());
        ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->SetAllLocus((EMobileFleet)(0), sLocus);
        if (!bArg && !((CScene*)(self))->OnSceneStart()) {
            return FALSE;
        }
        if (self->GetCurSceneDesc().GetSubType() == 1) {
            ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(3), 1);
            fn_14018e940(self, self->GetCurSceneDesc().GetFleet(), fn_1401aba90(), 0);
        } else {
            fn_140192470(self);
            if (!self->GetCurSceneDesc().GetSubType() && !((const SSceneDesc*)(&self->GetCurSceneDesc()))->GetOceanMode()) {
                void* pWorld = ((void*)(GetWorldData()));
                int nMonth;
                int nDay;
                int nTime;
                ((const CWorldData*)(pWorld))->GetMonthDayTick(&nMonth, &nDay, &nTime);
                ShowNarrationMessageId(0x5d, ((const char*)(LongToString(nMonth + 1))), ((const char*)(LongToString(nDay + 1))), fn_1401ad480(), ((CTown*)Ocean_GetTown(((int)(((CPlayerFleetData*)(pMgr))->GetSeaArea()))))->GetName());
            }
        }
    } else {
        fn_1401ba4a0(self, ((const CMobileShip*)pFlagship)->GetAngle());
        if (!bArg && !((CScene*)(self))->OnSceneStart()) {
            return FALSE;
        }
        fn_1401ad9c0(self);
        self->RestoreBgm();
    }
    return TRUE;
}

// [513]
// FUNCTION: DK4HD 0x1401b3250
BOOL fn_1401b3250(COceanScene* self) {
    if (++self->m_n20C >= 3) {
        self->m_n20C = 0;
        return TRUE;
    }
    return FALSE;
}

// [514]
// FUNCTION: DK4HD 0x1401b32d0
uint8_t fn_1401b32d0(const uint8_t* self) {
    return *self;
}

// [515]
// FUNCTION: DK4HD 0x1401b32f0
void COceanScene::RestoreBgm() {
    if (((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather())) == 0xd) {
        ((CSound*)(((uint8_t*)&g_Sound)))->StopBgm(0);
    } else if (GetCurSceneDesc().GetSubType() == 1) {
        if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(3))) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlayBgm(0x15, 0, 1, 0.0f);
        } else {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlayBgm(0x14, 0, 1, 0.0f);
        }
    } else {
        ((CSound*)(((uint8_t*)&g_Sound)))->PlayBgm(m_n208, 0, 1, 0.0f);
    }
}

// [516]
// FUNCTION: DK4HD 0x1401b3420
void fn_1401b3420(COceanScene* self) {
    int nType;
    int nRand = GetCrtRandMod(100);
    if (nRand < 5) {
        nType = 0xc;
    } else if (nRand < 0xa) {
        nType = 0xd;
    } else if (nRand < 0xf) {
        nType = 0xe;
    } else if (nRand < 0x14) {
        nType = 0xf;
    } else if (nRand < 0x19) {
        nType = 0x10;
    } else if (nRand < 0x1e) {
        nType = 0x11;
    } else if (nRand < 0x23) {
        nType = 0x12;
    } else if (nRand < 0x28) {
        nType = 0x13;
    } else if (nRand < 0x2d) {
        nType = 0x14;
    } else if (nRand < 0x32) {
        nType = 5;
    } else if (nRand < 0x37) {
        nType = 6;
    } else if (nRand < 0x3c) {
        nType = 4;
    } else if (nRand < 0x41) {
        nType = 3;
    } else if (nRand < 0x46) {
        nType = 1;
    } else if (nRand < 0x50) {
        nType = 0;
    } else if (nRand < 0x55) {
        nType = 7;
    } else if (nRand < 0x5a) {
        nType = 8;
    } else {
        nType = 2;
    }
    int aePerson[0x1f];
    int nCount = ((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPersons((ECabinKind)(nType), (EPerson*)(aePerson));
    if (nCount > 0) {
        void* pPerson = ((void*)(GetPerson(aePerson[GetCrtRandMod(nCount)])));
        if (pPerson) {
            if (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(2))) {
                ((CPlayerFleetData*)(fn_1401aba50()))->SetFlag((EFleetFlag)(2), 1);
                if (((const CPerson*)(pPerson))->GetMentalLevel() <= GetCrtRandMod(0x65)) {
                    ((CPerson*)(pPerson))->SetMood((EMood)(5));
                    ((CPerson*)(pPerson))->AddHP(-10 - GetCrtRandMod(5));
                    fn_1401b9880(self->m_pB0);
                    ShowPersonMessageTable((CPerson*)(pPerson), (const int*)(&p3_msg_140560248));
                    return;
                }
            }
            if (((const CPerson*)(pPerson))->GetAbility((EAbility)(5)) / 10 <= GetCrtRandMod(0xb)) {
                ((CPerson*)(pPerson))->AddHP(-10 - GetCrtRandMod(5));
                fn_1401b9880(self->m_pB0);
                ShowPersonMessageTable((CPerson*)(pPerson), (const int*)(&p3_msg_140560270));
                switch (((int)(((const CPerson*)(pPerson))->GetCondition()))) {
                case 0:
                    ((CPerson*)(pPerson))->SetCondition((ECondition)(2));
                    break;
                case 2:
                    ((CPerson*)(pPerson))->SetCondition((ECondition)(3));
                    break;
                }
            }
        }
    }
}

// [517]
// FUNCTION: DK4HD 0x1401b38a0
int fn_1401b38a0(int nBit) {
    return 1 << nBit;
}

// [518]
// FUNCTION: DK4HD 0x1401b38f0
DWORD fn_1401b38f0(uint8_t r, uint8_t g, uint8_t b) {
    SKtglColor col;
    return col.Set(r, g, b, 0xff).dw;
}

// [519]
// FUNCTION: DK4HD 0x1401b3970
BOOL fn_1401b3970(COceanScene* self, CMobileShip* pShipA, CMobileShip* pShipB) {
    CAngle cContactAngle = (VectorToAngle((*(const SPoint2D*)(&(*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CMobileShip*)pShipA)->GetMicroPos())), (*(const SPoint2D*)(&((const CMobileShip*)pShipB)->GetMicroPos()))))))))) - ((const CMobileShip*)pShipA)->GetAngle().Get());
    if ((cContactAngle.Get() <= 0x20 || cContactAngle.Get() >= 0xe0)
        && ((const CShipBase*)(pShipA))->HasEquip(8)
        && ((const CMobileShip*)(pShipA))->IsFlag(1)) {
        ((CMobileShip*)(pShipA))->SetFlag(1, 0);
        CAngle cAbsAngle = (((const CMobileShip*)pShipB)->GetAngle() - ((const CMobileShip*)pShipA)->GetAngle().Get());
        if ((cAbsAngle.Get() <= 0x60 || cAbsAngle.Get() >= 0xa0)
            && !GetCrtRandMod(10)) {
            if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x1b)) {
                ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1b, 2, 1, 0.0f);
            }
            fn_1401b9880(self->m_pB0);
            ShowPersonMessageTable((CPerson*)(((void*)(((const CMobileShip*)(pShipA))->GetPostPerson(6)))), (const int*)(&p3_msg_140560130));
            int nDmg = pShipA->GetDurability();
            nDmg -= nDmg / 5;
            DeckMinInt(pShipB->GetDurability(), nDmg);
            ((CShipObject*)pShipB)->SubDurability(nDmg);
            fn_1401b71c0((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(pShipB))->GetID())), nDmg);
            int nSelfDmg = pShipA->GetDurability() / 5;
            ((CShipObject*)pShipA)->SubDurability(nSelfDmg);
            fn_1401b71c0((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(pShipA))->GetID())), nSelfDmg);
        }
    }
    return pShipA->GetDurability() > 0 || pShipB->GetDurability() > 0;
}

// [520]
// FUNCTION: DK4HD 0x1401b3dd0
int fn_1401b3dd0(const POINT* pPos) {
    int nLongitude;
    int nLatitude;
    CrustPosToLatLon((*(const SPoint2D*)(pPos)), &nLongitude, &nLatitude);
    if (nLatitude >= -15 && nLatitude <= 15) {
        if (nLongitude >= -90 && nLongitude <= 30) {
            return 4;
        }
        if (nLongitude >= 90 && nLongitude <= 150) {
            return 4;
        }
    }
    if (nLatitude >= -45 && nLatitude <= -15 && nLongitude >= 105 && nLongitude <= 150) {
        return 3;
    }
    if (nLatitude >= 15 && nLatitude <= 45 && nLongitude >= -60 && nLongitude <= -30) {
        return 3;
    }
    if (nLatitude >= -45 && nLatitude <= -30 && nLongitude >= -105 && nLongitude <= -60) {
        return 3;
    }
    if (nLatitude >= 15 && nLatitude <= 30 && nLongitude >= 30 && nLongitude <= 60) {
        return 2;
    }
    if (nLatitude >= -15 && nLatitude <= 0 && nLongitude >= 60 && nLongitude <= 90) {
        return 2;
    }
    if (nLatitude >= -60 && nLatitude <= -45 && nLongitude >= -30 && nLongitude <= 30) {
        return 2;
    }
    if (nLatitude >= -30 && nLatitude <= -15 && nLongitude >= -30 && nLongitude <= 60) {
        return 0;
    }
    if (nLatitude >= -45 && nLatitude <= -30 && nLongitude >= -120 && nLongitude <= -90) {
        return 0;
    }
    if (nLatitude >= 15 && nLatitude <= 30 && nLongitude >= 90 && nLongitude <= 150) {
        return 0;
    }
    if (nLatitude >= -90 && nLatitude <= -60) {
        if (nLongitude >= -180 && nLongitude <= 0) {
            return 0;
        }
        if (nLongitude >= 30 && nLongitude <= 180) {
            return 0;
        }
    }
    return 1;
}

// [521]
// FUNCTION: DK4HD 0x1401b4070
void CScene::OnTick(int nVal) {
    (void)nVal;
}

// [522]
// FUNCTION: DK4HD 0x1401b4080
uint8_t fn_1401b4080(const uint8_t* self) {
    return *self;
}

// [523]
// FUNCTION: DK4HD 0x1401b40a0
void fn_1401b40a0(CSkySprite* self) {
    self->m_bNight = 0;
}

// [524]
// FUNCTION: DK4HD 0x1401b40c0
void fn_1401b40c0(COceanSurface* self) {
    self->m_n90 = 0;
}

// [525]
// FUNCTION: DK4HD 0x1401b40e0
void fn_1401b40e0(CMobileShipElement* self) {
    self->m_byTargetFleet = fn_1401a7920(0x46);
}

// [526]
// FUNCTION: DK4HD 0x1401b4140
void fn_1401b4140(CMapView* self) {
    if (self->m_pA8) {
        fn_14019d0a0((CSearchCircleSolidSprite*)(self->m_pA8));
        delete (CSearchCircleSolidSprite*)self->m_pA8;
        self->m_pA8 = NULL;
    }
    fn_1401b9880(self);
}

// [527]
// FUNCTION: DK4HD 0x1401b4210
void fn_1401b4210(CMobileShipElement* self) {
    self->m_byItemFlags = 0;
}

// [528]
// FUNCTION: DK4HD 0x1401b4230
void fn_1401b4230(COceanScene* self, int nResult, int bFlag) {
    ((CSound*)(((uint8_t*)&g_Sound)))->StopBgm(0);
    void* pEnemyFleet = ((void*)(GetFleet(0x3e)));
    CMobileShip* pFlagship = (CMobileShip*)((CFleet*)pEnemyFleet)->GetMobileShip(0);
    fn_1401b9880(self->m_pB0);
    switch (nResult) {
    case 0:
        ShowPostMessageTable(1, (const int*)(&p3_msg_1405602c0), pFlagship->GetName());
        break;
    case 1:
        ShowPostMessageTable(1, bFlag ? p2_g_14055ff00 : p2_g_14055ff50);
        ShowPostMessageTable(1, p2_g_1405601d0);
        break;
    default:
        ShowPostMessageTable(1, p2_g_140560158);
        break;
    }
    if (nResult == 0) {
        switch (pFlagship->GetShipTypeID()) {
        case 0x22:
            fn_14018bba0(0x5a, 0);
            break;
        case 0x23:
            fn_14018bba0(0x50, 0);
            break;
        case 0x24:
            fn_1401c5800();
            fn_14018bba0(0x46, 0);
            break;
        case 0x25:
            fn_1401c5c00();
            fn_14018bba0(0x64, 0);
            break;
        }
    }
    if (fn_140190ac0(self)) {
        if (nResult == 0) {
            ((COldMapManager*)(((uint8_t*)&g_OldMap)))->GiveTreasure(self->m_n210);
        }
        fn_1401b1310(self);
    }
    ((CPlayerFleetData*)(fn_1401aba50()))->ResetWeather();
    fn_140101890(((void*)(GetFleetElement())), 0x3e);
    ((CFleet*)(((void*)(GetFleet(0x3e)))))->SetFlag(0, 1);
    CAfterBattleSituation cAfterBattleSituation(nResult, GetPlayerForceIdHelper());
    CCatchedShipArray cCatchedShipArray;
    if (fn_14018a1d0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray, 0)) {
        fn_140189af0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray);
        fn_14018f540(self, nResult);
    }
}

// [529]
// FUNCTION: DK4HD 0x1401b4600
int fn_1401b4600(COceanScene* self, int nBit) {
    return fn_1401b4650((uint8_t*)self + 0x98, nBit);
}

// [530]
// FUNCTION: DK4HD 0x1401b4650
int fn_1401b4650(uint8_t* self, int nBit) {
    *self ^= fn_1401b22c0(nBit);
    return *self & fn_1401b22c0(nBit);
}

// [531]
// FUNCTION: DK4HD 0x1401b46d0
void fn_1401b46d0() {
    COceanStillSprite* pSpr = new COceanStillSprite();
    fn_140198c50(pSpr, "Search.DK4", 2);
    ShowPostMessageTable(1, (const int*)(&p3_msg_140560490));
    fn_1401be330(11 - ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetSkill((ESkill)(1)) / 50 + GetCrtRandMod(3));
    fn_14018bae0(15, 10);
    fn_14019cbb0(pSpr);
    delete pSpr;
}

// [532]
// FUNCTION: DK4HD 0x1401b4850
void fn_1401b4850() {
    COceanStillSprite* pSpr = new COceanStillSprite();
    fn_140198c50(pSpr, "Search.DK4", 4);
    ShowPostMessageTable(1, (const int*)(&p3_msg_140560508));
    fn_1401be330(5);
    fn_14018bae0(15, 10);
    fn_14019cbb0(pSpr);
    delete pSpr;
}

// [533]
// FUNCTION: DK4HD 0x1401b4990
void fn_1401b4990(CLandTextureSurface* self, const POINT* pDelta) {
    RECT rcDest = ((CSurfaceBase*)(self->m_p08))->GetRect();
    RECT rcSrc = ((CSurfaceBase*)(self->m_p10))->GetRect();
    if (AbsCrt(pDelta->x) * 16 * 2 < GetRectWidth(rcSrc)
        && AbsCrt(pDelta->y) * 16 * 2 < GetRectHeight(rcSrc)) {
        void* pTmp = self->m_p08;
        self->m_p08 = self->m_p10;
        self->m_p10 = pTmp;
        if (((const CSystemData*)(((uint8_t*)&g_SystemData)))->GetMessageSpeed() != 2) {
            ((CTextureSurface*)self->m_p08)->SetColorKey(self->m_n18);
            ((CTextureSurface*)self->m_p10)->ClearColorKey();
        }
        if (pDelta->x > 0) {
            rcDest.left += pDelta->x * 16 * 2;
            rcSrc.right -= pDelta->x * 16 * 2;
        } else if (pDelta->x < 0) {
            rcDest.right += pDelta->x * 16 * 2;
            rcSrc.left -= pDelta->x * 16 * 2;
        }
        if (pDelta->y > 0) {
            rcDest.top += pDelta->y * 16 * 2;
            rcSrc.bottom -= pDelta->y * 16 * 2;
        } else if (pDelta->y < 0) {
            rcDest.bottom += pDelta->y * 16 * 2;
            rcSrc.top -= pDelta->y * 16 * 2;
        }
        ((CSurface*)(self->m_p08))->FillRect((const RECT*)(0), (unsigned long)(self->m_n18));
        fn_1401ab000((CSurface*)(self->m_p08), (CSurfaceBase*)(self->m_p10), &rcDest, &rcSrc);
    }
}

// [534]
// FUNCTION: DK4HD 0x1401b4d10
void fn_1401b4d10(COceanScene* self) {
    int nRadius = fn_14019ddd0();
    fn_1401b7f50(self->m_pB0, nRadius);
    fn_1401b4d90(self, nRadius);
    fn_1401b4140((CMapView*)self->m_pB0);
}

// [535]
// FUNCTION: DK4HD 0x1401b4d90
void fn_1401b4d90(COceanScene* self, int nRadius) {
    fn_1401b9880(self->m_pB0);
    if (ShowYesNoPostTable(7, (const int*)(&p3_msg_140560670))) {
        CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
        SPoint posPlayerFleet = pFleet->GetPos();
        for (EItem eItem = (EItem)0; eItem < (EItem)0xe7; ++eItem) {
            CItem* pItem = ((CItem*)(((CItemElement*)(((void*)(GetItemElement()))))->GetItem(eItem)));
            if (((const CItem*)(pItem))->CanDiscover() && !((const CItem*)(pItem))->IsDiscovered()) {
                SPoint cptItem = pItem->GetPos();
                if (cptItem.x >= 0 && cptItem.y >= 0) {
                    if (((unsigned int)(VecLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&cptItem))))))))))) <= (unsigned int)(nRadius * nRadius)) {
                        if (((const CItem*)(pItem))->GetKind() == 8) {
                            int nTitle = fn_1401a8a30(((void*)Ocean_GetPlayerPerson()), eItem);
                            ShowPostMessageTable(7, (const int*)(&p3_msg_140560648), GetSeaAreaData(nTitle)->GetName(), pItem->GetName());
                            ShowDiscoverTitle(nTitle);
                            fn_14018b8f0(200, 200);
                        } else {
                            ShowPostMessageTable(7, (const int*)(&p3_msg_1405603c8));
                            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x31, 2, 1, 0.0f);
                            ShowItemInfo((int)(eItem), (const POINT*)(intptr_t)(0), (0x191));
                            fn_14018b8f0(10, 5);
                            fn_14018b9b0(1, 0x5a, 0x5f);
                        }
                        ((CItem*)(pItem))->Discover();
                        ((CItem*)(pItem))->SetFlag5(0);
                        g_Event.Trigger((EEventSeaArea)eItem);
                        fn_1401ad9c0(self);
                        self->RestoreBgm();
                        if (((int)(((const CPlayerPerson*)(((void*)Ocean_GetPlayerPerson())))->GetTreasureMapItem())) == eItem) {
                            ((CPlayerPerson*)(((void*)Ocean_GetPlayerPerson())))->SetTreasureMapItem((EItem)(0xe8));
                            ((CItem*)(((void*)(GetItem(0xbf)))))->ChangeOwner((EItemOwnerType)6, 6, 0);
                        }
                        return;
                    }
                }
            }
        }
        if (((COceanMapData*)((COceanMapData*)((uint8_t*)self + 0x88)))->IsNearCoastPos((*(const POINT*)(&posPlayerFleet)))) {
            if (!GetCrtRandMod(4)) {
                void (*apfnSearchEvent[6][2])() = {
                    { (void (*)(void))fn_1401af890, (void (*)(void))fn_14018e5f0 },
                    { (void (*)(void))fn_1401af890, (void (*)(void))fn_14018e3b0 },
                    { (void (*)(void))fn_1401af890, (void (*)(void))fn_1401ad750 },
                    { (void (*)(void))fn_1401ad750, (void (*)(void))fn_14018e3b0 },
                    { (void (*)(void))fn_1401b1360, fn_1401b4850 },
                    { (void (*)(void))fn_14019dee0, fn_1401b46d0 },
                };
                apfnSearchEvent[fn_1401ac640((const POINT*)&posPlayerFleet)][GetCrtRandMod(2)]();
                return;
            }
            int nArea = fn_1401b3dd0((const POINT*)&posPlayerFleet);
            if (GetCrtRandMod(100) <= nArea * 10 + ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetSkill((ESkill)(9)) / 50) {
                COceanStillSprite* pSpr = new COceanStillSprite();
                fn_140198c50(pSpr, "Search.DK4", 9);
                int nShips = fn_1400f0ca0(pFleet, 9);
                int nFood = (GetCrtRandMod(nArea + 2) + 1) * 5 * nShips;
                int nWater = (GetCrtRandMod(nArea + 1) + 1) * 5 * nShips;
                ShowPostMessageTable(7, (const int*)(&p3_msg_1405603f0), ((const char*)(LongToString(nFood))), ((const char*)(LongToString(nWater))));
                pFleet->SetSupplies(nFood, nWater, 1);
                fn_14018bae0(10, 5);
                fn_14019cbb0(pSpr);
                delete pSpr;
                return;
            }
        }
        ShowPostMessageTable(1, (const int*)(&p3_msg_1405603a0));
        fn_1400ea860(pFleet, 3);
        ShowNarrationMessageId(0x147, ((const char*)(LongToString(3))));
        fn_14018bae0(15, 10);
    }
}

// [536]
// FUNCTION: DK4HD 0x1401b5680
int fn_1401b5680(COceanScene* self, BOOL bCheckEnter) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    int nRadius = fn_14019ddd0();
    int eFound = 0x62;
    for (ETown eTown = (ETown)0; eTown < (ETown)0x61; ++eTown) {
        CTown* pTown = ((CTown*)Ocean_GetTown(eTown));
        if (pTown->IsValid()) {
            SPoint posTown = pTown->GetPos();
            int nHalf = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x18 : 0x10;
            posTown.x += nHalf;
            posTown.y += nHalf;
            if (!((const CTown*)(pTown))->IsDiscovered()) {
                int nDist = nRadius + nHalf;
                if (((unsigned int)(VecLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&posTown))))))))))) <= (unsigned int)(nDist * nDist)) {
                    ((CTown*)(pTown))->SetDiscovered(1);
                    fn_1401c23e0((CMapView*)self->m_pB0);
                    ShowPostMessageTable(7, (const int*)(&p3_msg_14055f880));
                    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x31, 2, 1, 0.0f);
                    ShowNarrationMessageId(0x138, pTown->GetName());
                    fn_14018b9b0(1, 0x1e, 0x1e);
                }
            } else if (bCheckEnter) {
                int nDist = nHalf + 0x10;
                if (((unsigned int)(VecLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&((CFleet*)(fn_1401aba10()))->GetPos())), (*(const SPoint2D*)(&posTown))))))))))) <= (unsigned int)(nDist * nDist)) {
                    eFound = eTown;
                }
            }
        }
    }
    return eFound;
}

// [537]
// FUNCTION: DK4HD 0x1401b5a10
int fn_1401b5a10(BOOL bCheckEnter) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    int nRadius = fn_14019ddd0();
    int eFound = 0x19;
    for (EVillage eVillage = (EVillage)0; eVillage < (EVillage)0x18; ++eVillage) {
        CVillage* pVil = ((CVillage*)Ocean_GetVillage(eVillage));
        if (pVil->IsValid()) {
            SPoint posVillage = pVil->GetPos();
            int nHalf = 0x10;
            posVillage.x += nHalf;
            posVillage.y += nHalf;
            if (!((const CVillage*)(pVil))->IsDiscovered()) {
                int nDist = nRadius + nHalf;
                if (((unsigned int)(VecLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&posVillage))))))))))) <= (unsigned int)(nDist * nDist)) {
                    ((CVillage*)(pVil))->SetDiscovered(1);
                    CRequest* pObj = ((CRequest*)(GetRequest(0x45)));
                    if (pObj->IsValid()
                        && ((int)(((const CRequest*)(pObj))->GetKind())) == 0xb
                        && ((int)(((const CRequest*)(pObj))->GetVillageID())) == eVillage
                        && !((const CPlayerPerson*)(((void*)Ocean_GetPlayerPerson())))->IsTreasureMapFlag()) {
                        ((CPlayerPerson*)(((void*)Ocean_GetPlayerPerson())))->SetTreasureMapFlag(1);
                    }
                    ShowPostMessageTable(7, (const int*)(&p3_msg_14055f8f8));
                    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x31, 2, 1, 0.0f);
                    ShowNarrationMessageId(0x138, pVil->GetName());
                    fn_14018b9b0(1, 0, 0x32);
                }
            } else if (bCheckEnter) {
                int nDist = nHalf + 0x10;
                if (((unsigned int)(VecLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&((CFleet*)(fn_1401aba10()))->GetPos())), (*(const SPoint2D*)(&posVillage))))))))))) <= (unsigned int)(nDist * nDist)) {
                    eFound = eVillage;
                }
            }
        }
    }
    return eFound;
}

// [538]
// FUNCTION: DK4HD 0x1401b5dd0
int fn_1401b5dd0(const uint8_t* self) {
    return *self;
}

// Preserve the runtime division of the two float constants in the vertex step.
#pragma fenv_access(on)
// [539]
// FUNCTION: DK4HD 0x1401b5df0
BOOL fn_1401b5df0(C3DMapData* self, int nAngle) {
    self->m_old = self->m_cur;
    float fy = -0.54f;
    float fz = -(float)nAngle / 48.0f;
    CAngle cAngle(0x38 - nAngle);
    float fStep = 2.0f / 16.0f;
    SP3LVertex asLVertex[0x22];
    const int nBend = 8;
    self->m_cur.nPrimCount = 0x22;
    for (int i = 0x10; i >= 0; --i) {
        float fv = (float)i / 16.0f;
        fn_1401b99b0(&asLVertex[i * 2], -1.0f, fy, fz, 0.0f, fv);
        fn_1401b99b0(&asLVertex[i * 2 + 1], 1.0f, fy, fz, 1.0f, fv);
        if (i < nBend) {
            cAngle -= 10;
        } else {
            cAngle -= 1;
        }
        fy += fStep * (float)cAngle.Sin256() / 256.0f;
        fz += fStep * (float)cAngle.Cos256() / 256.0f;
        asLVertex[i * 2].color = 0;
        asLVertex[i * 2 + 1].color = 0;
    }
    int isBuf[0x22];
    SP3Vec4 vPos[0x22];
    SP3ColorTex0 vColorTex0[0x22];
    float fW = (float)GetRectWidth(self->m_rcView);
    float fH = (float)GetRectHeight(self->m_rcView);
    SP3Mat44 matW2V = (*(const SP3Mat44*)(&(KtglMakePerspective(0.1f, 3.0f, 90.0f))));
    SP3Vec4 vecFrom;
    vecFrom.x = 0.0f;
    vecFrom.y = 0.0f;
    vecFrom.z = -0.5f;
    vecFrom.w = 1.0f;
    SP3Vec4 vecAt;
    vecAt.x = 0.0f;
    vecAt.y = 0.0f;
    vecAt.z = 0.0f;
    vecAt.w = 1.0f;
    SP3Vec4 vecUp;
    vecUp.x = 0.0f;
    vecUp.y = 1.0f;
    vecUp.z = 0.0f;
    vecUp.w = 0.0f;
    SP3Mat44 matV2C = (*(const SP3Mat44*)(&(KtglMakeLookAt((const SKtglVector4*)(&vecFrom), (const SKtglVector4*)(&vecAt), (const SKtglVector4*)(&vecUp)))));
    SP3Mat44 matL2C;
    fn_1401af760((SOceanMatrix*)(&matL2C), (SOceanMatrix*)(&matW2V), (SOceanMatrix*)(&matV2C));
    *(SP3Mat44*)self->m_cur.mWorld = matL2C;
    for (int i = 0; i < self->m_cur.nPrimCount; ++i) {
        isBuf[i] = i;
        vPos[i] = asLVertex[i].GetPos();
        vColorTex0[i] = SP3ColorTex0{ asLVertex[i].color, asLVertex[i].u, asLVertex[i].v };
        SP3Vec4 vec = asLVertex[i].GetPos();
        fn_1401c4300(&vec, &matL2C, &vec);
        self->m_aVerts[i].x = (vec.x / vec.w) * (fW / 2.0f) + (fW / 2.0f) + (float)self->m_rcView.left;
        self->m_aVerts[i].y = (vec.y / vec.w) * (-fH / 2.0f) + (fH / 2.0f) + (float)self->m_rcView.top;
        self->m_aVerts[i].z = vec.z / vec.w;
        self->m_aVerts[i].color = asLVertex[i].color;
        self->m_aVerts[i].u = asLVertex[i].u;
        self->m_aVerts[i].v = asLVertex[i].v;
    }
    void* pDev = GetKtglContext(0);
    self->m_cur.pVertexShader = ((void*)(((KtDx11Device*)(pDev))->CreateIndexBuffer(isBuf, (unsigned __int64)(sizeof(isBuf)), 2, (unsigned int)(0))));
    self->m_cur.pVB0 = ((CKtglVertexBuffer*)(((KtDx11Device*)(pDev))->CreateVertexBufferSimple(vPos, (unsigned __int64)(sizeof(vPos)), (unsigned int)(0))));
    self->m_cur.pVB1 = ((CKtglVertexBuffer*)(((KtDx11Device*)(pDev))->CreateVertexBufferSimple(vColorTex0, (unsigned __int64)(sizeof(vColorTex0)), (unsigned int)(0))));
    SP3VertElem elem[3] = {
        { 0, 0, 3, 0, 0, 0 },
        { 1, 0, 0xd, 0, 0xa, 0 },
        { 1, 4, 1, 0, 5, 0 },
    };
    self->m_cur.pPixelShader = ((void*)(((KtDx11Device*)(pDev))->CreateVertexDecl((const KtDx11VertexElem*)(elem), (unsigned int)(3))));
    self->m_nGridSize = 0x20;
    for (;;) {
        if (self->m_aVerts[self->m_nGridSize - 2].y >= self->m_aVerts[self->m_nGridSize].y) {
            break;
        }
        self->m_nGridSize -= 2;
        if (self->m_nGridSize == 0) {
            break;
        }
    }
    self->m_nRowCount = 0;
    if (self->m_pRows) {
        delete[] self->m_pRows;
    }
    self->m_pRows = new SP3ScanRow[0x100 - fn_1401aa930(self)];
    for (int y = fn_1401aa930(self); y < 0x100; ++y) {
        RECT rc;
        POINT pt;
        pt.x = 0;
        pt.y = y;
        fn_1401af610((C3DMapData*)self, &pt);
        rc.left = pt.x;
        rc.top = pt.y;
        pt.x = 0x1e0;
        pt.y = y + 1;
        fn_1401af610((C3DMapData*)self, &pt);
        rc.right = pt.x;
        rc.bottom = pt.y;
        if (IsValidRect((*(const RECT*)(&rc)))) {
            self->m_pRows[self->m_nRowCount].y = y;
            self->m_pRows[self->m_nRowCount].h = rc.bottom - rc.top;
            self->m_pRows[self->m_nRowCount].x0 = rc.left;
            self->m_pRows[self->m_nRowCount].x1 = rc.right;
            self->m_nRowCount++;
        }
    }
    self->ReleaseTexArray(&self->m_old);
    return TRUE;
}

#pragma fenv_access(off)

// [540]
// FUNCTION: DK4HD 0x1401b6cb0
void fn_1401b6cb0(CFrameInfoSprite* self, CMobileShip* pShip) {
    if (fn_1401b6d20(self->m_pSurface, pShip)) {
        self->Invalidate();
    }
}

// [541]
// FUNCTION: DK4HD 0x1401b6d20
BOOL fn_1401b6d20(CInfoSurface* self, CMobileShip* pShip) {
    if (!pShip) {
        pShip = (CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0);
    }
    if (!self->m_p98 || ((CMobileShip*)self->m_p98)->GetShipID() != pShip->GetShipID()) {
        self->m_p98 = pShip;
        self->m_n90 = 1;
        return TRUE;
    }
    return FALSE;
}

// [542]
// FUNCTION: DK4HD 0x1401b6e20
void fn_1401b6e20(CRightFrameSprite* self, int nVal) {
    if (self->m_n38 != nVal) {
        self->m_n38 = nVal;
        self->Invalidate();
    }
}

// [543]
// FUNCTION: DK4HD 0x1401b6e90
void fn_1401b6e90(CEffectSprite* self) {
    self->m_n38 = 1;
}

// [544]
// FUNCTION: DK4HD 0x1401b6eb0
void fn_1401b6eb0(SMobileFleet* self, int nVal) {
    self->m_byUnk02 = fn_14018c890((const uint8_t*)(&(nVal)));
}

// [545]
// FUNCTION: DK4HD 0x1401b6f00
void fn_1401b6f00(void* self) {
    ((CMobileShip*)(self))->SetFlag(2, 1);
}

// [546]
// FUNCTION: DK4HD 0x1401b6f50
void fn_1401b6f50(CCatchedShipArray* self, void* pFleet, EFleetShip eStart) {
    if (self->m_nCount > 0) {
        int nIdx = 0;
        for (EFleetShip eFleetShip = eStart; eFleetShip < NUM_FLEETSHIP && nIdx < self->m_nCount; ++eFleetShip) {
            int nShip = self->m_aShips[nIdx];
            ((CFleet*)pFleet)->AddShip(nShip, eFleetShip);
            nIdx++;
        }
    }
}

// [547]
// FUNCTION: DK4HD 0x1401b7030
void fn_1401b7030(POINT* self, int x, int y) {
    self->x = x;
    self->y = y;
}

// [548]
// FUNCTION: DK4HD 0x1401b7070
void fn_1401b7070(CMapView* self, int nIdx, int nDmg) {
    fn_1401b9880(self);
    fn_1401b70e0(fn_1401ab210((CDrawShipManager*)(self->m_pD0), nIdx), nDmg);
}

// [549]
// FUNCTION: DK4HD 0x1401b70e0
void fn_1401b70e0(CMobileShipInfo* self, int nDmg) {
    fn_1401b7140(&self->m_aDamage[0], nDmg);
}

// [550]
// FUNCTION: DK4HD 0x1401b7140
void fn_1401b7140(CDamageDisplay* self, int nDmg) {
    self->m_n0C = nDmg;
    self->m_n08 = 0xb;
}

// [551]
// FUNCTION: DK4HD 0x1401b7170
void CMobileShip::SetAngle(CAngle cAng) {
    m_byAngle = (uint8_t)cAng.Get();
}

// [552]
// FUNCTION: DK4HD 0x1401b71c0
void fn_1401b71c0(CMapView* self, int nIdx, int nDmg) {
    fn_1401b9880(self);
    fn_1401b7230(fn_1401ab210((CDrawShipManager*)(self->m_pD0), nIdx), nDmg);
}

// [553]
// FUNCTION: DK4HD 0x1401b7230
void fn_1401b7230(CMobileShipInfo* self, int nDmg) {
    fn_1401b7140(&self->m_aDamage[1], nDmg);
}

// [554]
// FUNCTION: DK4HD 0x1401b7290
void fn_1401b7290(CMobileShipElement* self, int nVal) {
    self->m_byTargetFleet = fn_1401a7920(nVal);
}

// [555]
// FUNCTION: DK4HD 0x1401b72e0
void fn_1401b72e0(uint8_t* self, int nBit, BOOL bSet) {
    if (bSet) {
        *self |= fn_1401a7960(nBit);
    } else {
        *self &= ~fn_1401a7960(nBit);
    }
}

// [556]
// FUNCTION: DK4HD 0x1401b7380
BOOL fn_1401b7380(C3DMapData* self, int nVal) {
    if (!((const CSystemData*)(((uint8_t*)&g_SystemData)))->GetMessageSpeed()) {
        self->m_nPrevSeaColor = (self->m_nPrevSeaColor == 4) ? nVal : self->m_nSeaColor;
        self->m_nSeaColor = nVal;
        self->m_nSeaFade = 0;
    }
    return TRUE;
}

// [557]
// FUNCTION: DK4HD 0x1401b7430
void fn_1401b7430(CMobileShip* self, const POINT& pt) {
    *(POINT*)&self->m_Pos = pt;
}

// [558]
// FUNCTION: DK4HD 0x1401b7460
void fn_1401b7460(CMapView* self, BOOL bShow) {
    if (self->m_pA0) {
        if (bShow) {
            ((CSprite*)(self->m_pA0))->Attach((unsigned long)(((int)((CSprite*)(self->m_pA0))->GetPriority())));
        } else {
            ((CSprite*)(self->m_pA0))->Detach();
        }
    }
    if (bShow) {
        ((CSprite*)(self->m_pB0))->Attach((unsigned long)(((int)((CSprite*)(self->m_pB0))->GetPriority())));
    } else {
        ((CSprite*)(self->m_pB0))->Detach();
    }
    if (bShow) {
        ((CSprite*)(self->m_pB8))->Attach((unsigned long)(((int)((CSprite*)(self->m_pB8))->GetPriority())));
    } else {
        ((CSprite*)(self->m_pB8))->Detach();
    }
    if (bShow) {
        ((CSprite*)(self->m_pC0))->Attach((unsigned long)(((int)((CSprite*)(self->m_pC0))->GetPriority())));
    } else {
        ((CSprite*)(self->m_pC0))->Detach();
    }
    if (bShow) {
        ((CSprite*)(self->m_pC8))->Attach((unsigned long)(((int)((CSprite*)(self->m_pC8))->GetPriority())));
    } else {
        ((CSprite*)(self->m_pC8))->Detach();
    }
}

// [559]
// FUNCTION: DK4HD 0x1401b7630
void fn_1401b7630(uint8_t* self, int nBit, BOOL bSet) {
    if (bSet) {
        *self |= fn_1401afb00(nBit);
    } else {
        *self &= ~fn_1401afb00(nBit);
    }
}

// [560]
// FUNCTION: DK4HD 0x1401b76d0
BOOL fn_1401b76d0(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, EShipType eType, BOOL bFlag) {
    if (bFlag) {
        if (!self->m_apShipB[eType]) {
            self->m_apShipB[eType] = new CSurface();
            if (!((CSurfaceBase*)(self->m_apShipB[eType]))->LoadFromFile("ship.dk4", eType, 1, 0)) {
                return FALSE;
            }
            if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(self->m_apShipB[eType]), &POS_ZERO, -1)) {
                return FALSE;
            }
        }
        return ((CSurface*)(pDst))->CopyFrom(self->m_apShipB[eType], &rcDst, &rcSrc);
    } else {
        if (!self->m_apShipA[eType]) {
            self->m_apShipA[eType] = new CSurface();
            if (!((CSurfaceBase*)(self->m_apShipA[eType]))->LoadFromFile("ship.dk4", eType, 0, 0)) {
                return FALSE;
            }
            if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(self->m_apShipA[eType]), &POS_ZERO, -1)) {
                return FALSE;
            }
        }
        return ((CSurface*)(pDst))->CopyFrom(self->m_apShipA[eType], &rcDst, &rcSrc);
    }
}

// [561]
// FUNCTION: DK4HD 0x1401b7a00
void fn_1401b7a00(CMapView* self, int nIdx, const POINT* pVec) {
    fn_1401b9880(self);
    fn_1401b7a70(fn_1401ab210((CDrawShipManager*)(self->m_pD0), nIdx), pVec);
}

// [562]
// FUNCTION: DK4HD 0x1401b7a70
void fn_1401b7a70(CMobileShipInfo* self, const POINT* pVec) {
    if (!pVec) {
        self->m_n24 = 0;
        return;
    }
    POINT mvec = *pVec;
    if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
        mvec.x *= 2;
        mvec.y *= 2;
    }
    if (AbsCrt(mvec.x) > 0x140 || AbsCrt(mvec.y) > 0x140) {
        self->m_n24 = 1;
        return;
    }
    int nLen2 = mvec.x * mvec.x + mvec.y * mvec.y;
    if (nLen2 > 0x19000) {
        self->m_n24 = 1;
    } else if (nLen2 < 0x10000) {
        self->m_n24 = 0;
    }
}

// [563]
// FUNCTION: DK4HD 0x1401b7bb0
void fn_1401b7bb0(CCatchedShipArray* self, CMobileShip* pShip) {
    self->m_aShips[self->m_nCount] = pShip->GetShipTypeID() + 100;
    self->m_nCount++;
}

// [564]
// FUNCTION: DK4HD 0x1401b7c30
void COceanScene::SetMode(int nMode, int nArg) {
    fn_1401b7c90((uint8_t*)this + 0x98, nMode, nArg);
}

// [565]
// FUNCTION: DK4HD 0x1401b7c90
void fn_1401b7c90(uint8_t* self, int nBit, BOOL bSet) {
    if (bSet) {
        *self |= fn_1401b22c0(nBit);
    } else {
        *self &= ~fn_1401b22c0(nBit);
    }
}

// [566]
// FUNCTION: DK4HD 0x1401b7d30
void fn_1401b7d30(CPauseSprite* self, int nVal) {
    self->m_n38 = nVal;
    self->Invalidate();
}

// [567]
// FUNCTION: DK4HD 0x1401b7d90
void fn_1401b7d90(uint32_t* self, int nBit, BOOL bSet) {
    if (bSet) {
        *self |= fn_1401b38a0(nBit);
    } else {
        *self &= ~fn_1401b38a0(nBit);
    }
}

// [568]
// FUNCTION: DK4HD 0x1401b7e20
void fn_1401b7e20(CInfoSurface* self, const POINT& pt) {
    self->m_ptE8 = pt;
}

// [569]
// FUNCTION: DK4HD 0x1401b7e50
void fn_1401b7e50(const CAngle& cShipAngle, const CAngle& cWindAngle) {
    CAngle cAngle = (cWindAngle - cShipAngle.Get());
    if (cAngle.Get() <= 0x80) {
        cAngle = cAngle / 2;
    } else {
        ((CAngle*)(&cAngle))->Set(0x100 - (0x100 - cAngle.Get()) / 2);
    }
    ((CPlayerFleetData*)(fn_1401aba50()))->SetSailAngle(cAngle);
}

// [570]
// FUNCTION: DK4HD 0x1401b7f50
void fn_1401b7f50(void* pMap, int nRadius) {
    ((CMapView*)pMap)->m_pA8 = new CSearchCircleSolidSprite((C3DMapData*)((CMapView*)pMap)->m_p98, nRadius);
    RECT rcArea = ((const C3DMapData*)((CMapView*)pMap)->m_p98)->GetRect();
    rcArea.top = fn_1401ad190((const C3DMapData*)(((CMapView*)pMap)->m_p98));
    if (!fn_14019a400((CSearchCircleSolidSprite*)(((CMapView*)pMap)->m_pA8), rcArea)) {
        return;
    }
    fn_1401b9880(pMap);
}

// [571]
// FUNCTION: DK4HD 0x1401b80d0
void fn_1401b80d0(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nType, int nDir, int bFlip) {
    fn_1401c69c0(self, pDst, rcDst, rcSrc, nType, nDir, bFlip);
}

// [572]
// FUNCTION: DK4HD 0x1401b81a0
void fn_1401b81a0(CDrawShipManager* self, int nIdx, CMapView* pMapView) {
    fn_1401b8280(&self->m_aShipInfo[nIdx], nIdx, pMapView, &self->m_SurfMgr);
}

// [573]
// FUNCTION: DK4HD 0x1401b8220
void fn_1401b8220(CMapView* self, int nIdx) {
    fn_1401b81a0((CDrawShipManager*)self->m_pD0, nIdx, self);
}

// [574]
// FUNCTION: DK4HD 0x1401b8280
void fn_1401b8280(CMobileShipInfo* self, int nIdx, CMapView* pMapView, CShipSurfaceManager* pSurfMgr) {
    CMobileShip* pShip = ((CMobileShip*)(GetMobileShip(nIdx)));
    if (pShip != NULL && pShip->IsValid()) {
        *(int*)(self->m_data48 + 0) = pShip->GetShipTypeID();
        *(int*)(self->m_data48 + 4) = pShip->GetMode();
        *(int*)(self->m_data48 + 8) = pShip->GetDurability();
        *(int*)(self->m_data48 + 0xC) = ((const CShipBase*)(pShip))->GetMaxDurability();
        *(int*)(self->m_data48 + 0x10) = pShip->GetCrew();
        *(int*)(self->m_data48 + 0x14) = ((const CShipBase*)(pShip))->GetMaxCrew();
        if (fn_1401aec00(*(int*)(self->m_data48 + 0)) || fn_1401ae950(*(int*)(self->m_data48 + 0))) {
            fn_1401968e0(self);
            self->m_n14 = fn_1401aca20(pShip);
            RECT rcDest;
            RECT rcSrc;
            rcDest = self->m_pSurf->GetRect();
            for (int i = 0; i < 3; ++i) {
                self->m_pSurf->FillRect(&rcDest, self->m_n10);
                Ocean_SetRectValues(*(&rcSrc), 0, 0, 0x80, 0x80);
                fn_1401b8680(pSurfMgr, self->m_pSurf, rcDest, rcSrc, *(int*)(self->m_data48 + 0), i, (((const CMobileShip*)pShip)->GetAngle().Get() < 0x80) ? 1 : 0);
                for (int j = 0; j < 8; ++j) {
                    fn_1401b9880(pMapView);
                    ((CViewManager*)(((uint8_t*)&g_ViewManager)))->PumpMessage();
                }
            }
        }
    }
    self->Destroy();
}

// [575]
// FUNCTION: DK4HD 0x1401b8680
void fn_1401b8680(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nType, int nFrame, int bFlip) {
    fn_1401c69c0(self, pDst, rcDst, rcSrc, nType, nFrame + 9, bFlip);
}

// [576]
// FUNCTION: DK4HD 0x1401b8760
void fn_1401b8760(COceanScene* self, int nCount, int nDir) {
    for (int i = 0; i < nCount; ++i) {
        CCrustPos cpt;
        ((COceanMapData*)((COceanMapData*)((uint8_t*)self + 0x88)))->SearchOceanPos((*(const POINT*)&((CFleet*)(fn_1401aba10()))->GetPos()), (*(POINT*)(&(cpt))), (nDir != 9) ? nDir : GetCrtRandMod(8), GetCrtRandMod(3) + 2);
        ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->AddFloatPos((*(const SWorldPos*)(&(cpt.GetWorldPos()))));
    }
}

// [577]
// FUNCTION: DK4HD 0x1401b88e0
void fn_1401b88e0(CSpeedBarSprite* self, int nSpeed) {
    self->m_n38 = nSpeed / 8;
    self->Invalidate();
}

// [578]
// FUNCTION: DK4HD 0x1401b8940
void fn_1401b8940(CMapSolidSprite* self) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    for (ETown eTown = (ETown)0; eTown < 0x61; ++eTown) {
        CTown* pTown = ((CTown*)Ocean_GetTown(eTown));
        if (pTown->IsValid() && ((const CTown*)(pTown))->IsDiscovered()) {
            CSurfaceBase* pSurf = (((const CTown*)(pTown))->IsCapital() == 1) ? (CSurfaceBase*)self->m_p58 : (CSurfaceBase*)self->m_p60;
            RECT rcSrc = pSurf->GetRect();
            POINT vecTown = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&pTown->GetPos()))))));
            vecTown.x += 0xC4;
            vecTown.y += 0xC0;
            vecTown.x *= 2;
            vecTown.y *= 2;
            if (vecTown.x > 0 - GetRectWidth(rcSrc) && vecTown.x < 0x3C0 && vecTown.y > 0 - GetRectHeight(rcSrc) && vecTown.y < 0x200) {
                RECT rcDest;
                rcDest.left = vecTown.x;
                rcDest.top = vecTown.y;
                SetRectSize(rcDest, GetRectSize(rcSrc));
                if (rcDest.left < 0) {
                    rcSrc.left += 0 - rcDest.left;
                    rcDest.left = 0;
                } else if (rcDest.right > 0x3C0) {
                    rcSrc.right -= rcDest.right - 0x3C0;
                    rcDest.right = 0x3C0;
                }
                if (rcDest.top < 0) {
                    rcSrc.top += 0 - rcDest.top;
                    rcDest.top = 0;
                } else if (rcDest.bottom > 0x200) {
                    rcSrc.bottom -= rcDest.bottom - 0x200;
                    rcDest.bottom = 0x200;
                }
                int nMargin = 0x10;
                rcDest.left += nMargin;
                rcDest.right += nMargin;
                rcDest.top += nMargin;
                rcDest.bottom += nMargin;
                fn_1401ab000((CSurface*)(self->m_p40), (CSurfaceBase*)(pSurf), &rcDest, &rcSrc);
            }
        }
    }
}

// [579]
// FUNCTION: DK4HD 0x1401b8e00
void fn_1401b8e00(CDrawShipManager* self, int nDmg) {
    fn_1401b7140(&self->m_DamageDisplay, nDmg);
}

// [580]
// FUNCTION: DK4HD 0x1401b8e50
void fn_1401b8e50(CMapView* self, int nDmg) {
    fn_1401b9880(self);
    fn_1401b8e00((CDrawShipManager*)self->m_pD0, nDmg);
}

// [581]
// FUNCTION: DK4HD 0x1401b8eb0
void fn_1401b8eb0(CSkySprite* self) {
    CSurface* pSrc = NULL;
    int nSeaArea = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()));
    switch (nSeaArea) {
    case 7:
        self->m_p48 = new CSurface();
        {
            POINT size = ScalePoint(POINT{ 0x780, 0x438 }, TRUE);
            ((CSurface*)self->m_p48)->Create((const CSize*)&size);
            ((CSurface*)self->m_p48)->LoadG1TEx("Weather.dk4", 0, NULL, NULL, 0, 1);
            ((CSurface*)self->m_p48)->SetColorKey(((CSurface*)self->m_p48)->vfunc_28((void*)&POS_ZERO, 0xFF00FF));
        }
        break;
    case 6:
        self->m_n40 = 0;
        self->m_p50 = new CSurface();
        ((CSurface*)self->m_p50)->LoadFromFile("Weather.dk4", 4, 0, 0);
        self->m_p48 = new CSurface();
        ((CSurface*)self->m_p48)->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(*(const RECT*)&self->m_rcDest))));
        ((CSurface*)self->m_p48)->FillRect(NULL, 0);
        break;
    case 4:
        pSrc = new CSurface();
        pSrc->LoadFromFile("Weather.dk4", 1, 0, 0);
        break;
    case 3:
    case 5:
        pSrc = new CSurface();
        pSrc->LoadFromFile("Weather.dk4", 3, 0, 0);
        break;
    case 2:
        pSrc = new CSurface();
        pSrc->LoadFromFile("Weather.dk4", 2, 0, 0);
        break;
    }
    if (pSrc != NULL) {
        POINT pt;
        pt.x = 0xC00;
        pt.y = 0x6C0;
        self->m_p48 = new CSurface();
        ((CSurface*)self->m_p48)->Create((const CSize*)&pt);
        RECT rc;
        for (rc.top = 0; rc.top < pt.y; rc.top += 0x60) {
            for (rc.left = 0; rc.left < pt.x; rc.left += 0x60) {
                SetRectWidth(rc, 0x60);
                SetRectHeight(rc, 0x60);
                RECT rc2 = ScaleRect(rc, 1);
                ((CSurface*)self->m_p48)->CopyFrom(pSrc, &rc2, NULL);
            }
        }
        ((CSurface*)self->m_p48)->SetColorKey(((CSurface*)self->m_p48)->vfunc_28((void*)&POS_ZERO, 0xFF00FF));
        if (pSrc != NULL) {
            pSrc->Release();
            delete pSrc;
            pSrc = NULL;
        }
    }
}

// [582]
// FUNCTION: DK4HD 0x1401b9880
void fn_1401b9880(void* pObj) {
    ((CSprite*)((CMapView*)pObj)->m_pC8)->Invalidate();
}

// [583]
// FUNCTION: DK4HD 0x1401b98e0
void fn_1401b98e0(SSimpleVertex* self, float x, float y, float u, float v) {
    self->x = x;
    self->y = y;
    self->z = 1.0f;
    self->color = MakeColor(0xFF, 0xFF, 0xFF, 0xFF);
    self->u = u;
    self->v = v;
}

// [584]
// FUNCTION: DK4HD 0x1401b99b0
void fn_1401b99b0(SP3LVertex* self, float x, float y, float z, float u, float v) {
    self->x = x;
    self->y = y;
    self->z = z;
    self->color = MakeColor(0xFF, 0xFF, 0xFF, 0xFF);
    self->u = u;
    self->v = v;
}

// [585]
// FUNCTION: DK4HD 0x1401b9a80
void SSimpleVertex::Set(float fx, float fy, float fz, float fu, float fv, DWORD dwColor) {
    (void)fz;
    x = fx;
    y = fy;
    z = 1.0f;
    color = dwColor;
    u = fu;
    v = fv;
}

// [586]
// FUNCTION: DK4HD 0x1401b9b20
void fn_1401b9b20(CMapSolidSprite* self) {
    SPoint posPlayerFleet = ((CFleet*)(fn_1401aba10()))->GetPos();
    for (EVillage eVillage = (EVillage)0; eVillage < 0x18; ++eVillage) {
        CVillage* pVil = ((CVillage*)Ocean_GetVillage(eVillage));
        if (pVil->IsValid() && ((const CVillage*)(pVil))->IsDiscovered()) {
            RECT rcSrc = ((CSurfaceBase*)self->m_p68)->GetRect();
            POINT vecVillage = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&pVil->GetPos()))))));
            vecVillage.x += 0xC4;
            vecVillage.y += 0xC0;
            vecVillage.x *= 2;
            vecVillage.y *= 2;
            if (vecVillage.x > 0 - GetRectWidth(rcSrc) && vecVillage.x < 0x3C0 && vecVillage.y > 0 - GetRectHeight(rcSrc) && vecVillage.y < 0x200) {
                RECT rcDest;
                rcDest.left = vecVillage.x;
                rcDest.top = vecVillage.y;
                SetRectSize(rcDest, GetRectSize(rcSrc));
                if (rcDest.left < 0) {
                    rcSrc.left += 0 - rcDest.left;
                    rcDest.left = 0;
                } else if (rcDest.right > 0x3C0) {
                    rcSrc.right -= rcDest.right - 0x3C0;
                    rcDest.right = 0x3C0;
                }
                if (rcDest.top < 0) {
                    rcSrc.top += 0 - rcDest.top;
                    rcDest.top = 0;
                } else if (rcDest.bottom > 0x200) {
                    rcSrc.bottom -= rcDest.bottom - 0x200;
                    rcDest.bottom = 0x200;
                }
                int nMargin = 0x10;
                rcDest.left += nMargin;
                rcDest.right += nMargin;
                rcDest.top += nMargin;
                rcDest.bottom += nMargin;
                fn_1401ab000((CSurface*)(self->m_p40), (CSurfaceBase*)(self->m_p68), &rcDest, &rcSrc);
            }
        }
    }
}

// [587]
// FUNCTION: DK4HD 0x1401b9f90
BOOL fn_1401b9f90(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nIdx, int nDir, BOOL bFlip) {
    rcSrc.top += nDir * 0x80;
    rcSrc.bottom += nDir * 0x80;
    if (bFlip) {
        if (!self->m_apSurfI2[nIdx]) {
            self->m_apSurfI2[nIdx] = new CSurface();
            if (!((CSurfaceBase*)(self->m_apSurfI2[nIdx]))->LoadFromFile("ship.dk4", nIdx + 0x27, 1, 0)) {
                return FALSE;
            }
            if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(self->m_apSurfI2[nIdx]), &POS_ZERO, -1)) {
                return FALSE;
            }
        }
        return (BltSurfaceEx(((CDk4Mouse*)pDst)->GetMouseTexture(), &rcDst, ((CDk4Mouse*)self->m_apSurfI2[nIdx])->GetMouseTexture(), &rcSrc, (unsigned long)(0), (unsigned const long*)(&self->m_dwColor), 0, 0xFF, 0) == 0) ? TRUE : FALSE;
    } else {
        if (!self->m_apSurfI1[nIdx]) {
            self->m_apSurfI1[nIdx] = new CSurface();
            if (!((CSurfaceBase*)(self->m_apSurfI1[nIdx]))->LoadFromFile("ship.dk4", nIdx + 0x27, 0, 0)) {
                return FALSE;
            }
            if (!Ocean_SetColorKeyPoint((CSurfaceBase*)(self->m_apSurfI1[nIdx]), &POS_ZERO, -1)) {
                return FALSE;
            }
        }
        return (BltSurfaceEx(((CDk4Mouse*)pDst)->GetMouseTexture(), &rcDst, ((CDk4Mouse*)self->m_apSurfI1[nIdx])->GetMouseTexture(), &rcSrc, (unsigned long)(0), (unsigned const long*)(&self->m_dwColor), 0, 0xFF, 0) == 0) ? TRUE : FALSE;
    }
}

// [588]
// FUNCTION: DK4HD 0x1401ba4a0
void fn_1401ba4a0(COceanScene* self, const CAngle& cAngle) {
    if (!fn_1401ab6f0((const void*)(self->m_pF0)) && self->m_pE0 != NULL) {
        self->m_cAngleA8 = cAngle;
        fn_1401ba5c0((CWheelSprite*)self->m_pE0, cAngle);
        if (((const CScene*)(self))->GetCurSceneDesc().GetSubType() == 0 && !((const SSceneDesc*)(((const SSceneDesc*)(&(((const CScene*)(self))->GetCurSceneDesc())))))->GetOceanMode() && GetCrtRandMod(0x20) == 0) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x12, 2, 1, 0.0f);
        }
    }
}

// [589]
// FUNCTION: DK4HD 0x1401ba5c0
void fn_1401ba5c0(CWheelSprite* self, const CAngle& cAngle) {
    if (self->m_cAngle.Get() != cAngle.Get()) {
        self->m_cAngle = cAngle;
        self->Invalidate();
    }
}

// [590]
// FUNCTION: DK4HD 0x1401ba650
void fn_1401ba650(void* self, int nVal) {
    *(uint16_t*)((uint8_t*)self + 0xFFA) = (uint16_t)nVal;
}

// [591]
// FUNCTION: DK4HD 0x1401ba680
void fn_1401ba680(CMobileShipInfo* self, int nIdx, const POINT& posBase, CShipSurfaceManager* pSurfMgr) {
    CMobileShip* pShip = ((CMobileShip*)(GetMobileShip(nIdx)));
    if (pShip != NULL && ((const CMobileShip*)(pShip))->IsActive()) {
        *(int*)(self->m_data48 + 0) = pShip->GetShipTypeID();
        *(int*)(self->m_data48 + 4) = pShip->GetMode();
        *(int*)(self->m_data48 + 8) = pShip->GetDurability();
        *(int*)(self->m_data48 + 0xC) = ((const CShipBase*)(pShip))->GetMaxDurability();
        *(int*)(self->m_data48 + 0x10) = pShip->GetCrew();
        *(int*)(self->m_data48 + 0x14) = ((const CShipBase*)(pShip))->GetMaxCrew();
        fn_1401968e0(self);
        self->m_n14 = fn_1401aca20(pShip);
        RECT rcDest;
        RECT rcSrc;
        RECT rcDest2;
        CAngle cShipAngle = ((const CMobileShip*)pShip)->GetAngle();
        int nDir16 = (cShipAngle.Get() + 8) / 16;
        BOOL bFlip = (nDir16 > 0 && nDir16 < 8) ? TRUE : FALSE;
        int nDir = (nDir16 > 8) ? (0x10 - nDir16) : nDir16;
        *(POINT*)&self->m_n1C = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&posBase)), (*(const SPoint2D*)(&((const CMobileShip*)pShip)->GetMicroPos()))))));
        int nBob = self->m_n18 / 4;
        if (nBob == 3) {
            nBob = 1;
        }
        if (--self->m_n18 < 0) {
            self->m_n18 = 0xF;
        }
        rcDest = self->m_pSurf->GetRect();
        self->m_pSurf->FillRect(&rcDest, self->m_n10);
        if (fn_1401aec00(*(int*)(self->m_data48 + 0)) || fn_1401ae950(*(int*)(self->m_data48 + 0))) {
            rcDest.top += nBob;
            if (self->m_n24 != 0) {
                Ocean_SetRectValues(*(&rcSrc), 0, 0, 0x80, 0x80 - nBob);
                fn_1401b9f90(pSurfMgr, self->m_pSurf, rcDest, rcSrc, (self->m_n18 / 2) % 3, nDir, bFlip);
            }
            void* pGun = ((void*)(((const CMobileShip*)(pShip))->GetBattleGun()));
            CAngle cFireAngle(0);
            int nSin;
            BOOL bDrawFront = FALSE;
            if (((const CBattleGun*)(pGun))->IsActive() && fn_1401ae9a0((const void*)(pGun))) {
                cFireAngle = *((const CAngle*)(fn_1401aa220(pGun)));
                if ((cShipAngle.Get() < 0x80 && (cFireAngle.Get() < cShipAngle.Get() || cFireAngle.Get() > (cShipAngle + 0x80).Get()))
                    || (cShipAngle.Get() > 0x80 && (cFireAngle.Get() > cShipAngle.Get() || cFireAngle.Get() < (cShipAngle - 0x80).Get()))) {
                    nSin = cFireAngle.Sin256();
                    rcDest2.left = nSin / 16 + 0x10;
                    rcDest2.top = 0x10;
                    rcDest2.right = rcDest2.left + 0x20;
                    rcDest2.bottom = 0x30;
                    self->m_pSurf->CopyFrom(fn_1401aaab0(pSurfMgr, fn_1401aaa90((const void*)(pGun))), &rcDest2, NULL);
                } else {
                    bDrawFront = TRUE;
                }
            }
            Ocean_SetRectValues(*(&rcSrc), 0, 0, 0x80, 0x80 - nBob);
            fn_1401b80d0(pSurfMgr, self->m_pSurf, rcDest, rcSrc, *(int*)(self->m_data48 + 0), nDir, bFlip);
            rcDest.top -= nBob;
            if (bDrawFront) {
                nSin = cFireAngle.Sin256();
                rcDest2.left = nSin / 16 + 0x10;
                rcDest2.top = 0x10;
                rcDest2.right = rcDest2.left + 0x20;
                rcDest2.bottom = 0x30;
                self->m_pSurf->CopyFrom(fn_1401aaab0(pSurfMgr, fn_1401aaa90((const void*)(pGun))), &rcDest2, NULL);
            }
            if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
                void* pMF = GetFleetElement()->GetMobileFleet(((int)(((const CMobileShip*)(pShip))->GetMobileFleetID())));
                int nFlagIdx;
                if (((SMobileFleet*)pMF)->IsPlayerSide()) {
                    nFlagIdx = 0;
                } else {
                    void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
                    int eFlagShip = ((int)(((const CFleet*)(pFleet))->GetMobileShipID(0)));
                    if (nIdx == eFlagShip) {
                        nFlagIdx = 2;
                    } else {
                        nFlagIdx = 1;
                    }
                }
                Ocean_SetRectValues(*(&rcSrc), 0x74, 0, 0x80, 0xC);
                self->m_pSurf->CopyFrom(fn_1401aa5a0(pSurfMgr, nFlagIdx), &rcSrc, NULL);
            }
        } else {
            fn_1401ab3c0(&rcSrc, *(int*)(self->m_data48 + 0));
            fn_1401b76d0(pSurfMgr, self->m_pSurf, rcDest, rcSrc, (EShipType)(*(int*)(self->m_data48 + 0)), bFlip);
        }
    } else {
        self->Destroy();
    }
}

// [592]
// FUNCTION: DK4HD 0x1401bb200
void fn_1401bb200(CShellInfo* self, int nIdx, const POINT& posBase) {
    void* pShell = ((void*)(fn_1401ac820(((void*)(GetMobileShipElement())), nIdx)));
    if (((const CShell*)(pShell))->IsValidShell()) {
        self->m_n08 = ((const CShell*)(pShell))->IsFlying();
        self->m_n0C = fn_1401ae650((const void*)(pShell)) ? fn_1401a9160((const void*)(pShell)) : -1;
    } else {
        self->m_n08 = 0;
        self->m_n0C = -1;
    }
    if (fn_1401ae790((const void*)(self))) {
        *(POINT*)(self->m_data10 + 4) = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&posBase)), (*(const SPoint2D*)(fn_1401ab0e0(pShell)))))));
        *(int*)(self->m_data10 + 0x10) = ((const CShell*)(pShell))->IsFlying() ? ((const CShell*)(pShell))->GetHeight() : 0;
    }
}

// [593]
// FUNCTION: DK4HD 0x1401bb360
uint8_t fn_1401bb360(const uint8_t* self) {
    return *self;
}

// [594]
// FUNCTION: DK4HD 0x1401bb380
void fn_1401bb380(CIntoBattleViewButton* self, void* pObj, const POINT& pt) {
    CMobileShip* pShip = dynamic_cast<CMobileShip*>((CObject*)pObj);
    void* pMF = GetFleetElement()->GetMobileFleet(((int)(((const CMobileShip*)(pShip))->GetMobileFleetID())));
    void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
    BOOL bUnknown = !((CFleet*)pFleet)->IsPlayerForce();
    if (bUnknown && self->m_nParam != 0) {
        ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)("\x81H\x81H\x81H"), pt, 0, 0, -4, NULL);
    } else {
        char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
        if (fn_1400f8fc0(pFleet)) {
            lstrcpyA(pszBuf, pShip->GetName());
        } else {
            const char* pszForce;
            CForce* pForce = ((CForce*)(((CFleet*)pFleet)->GetForce()));
            if (pForce == NULL) {
                pszForce = "\x8a""C\x91\xaf";
            } else if (!((const CForce*)(pForce))->IsKnown()) {
                pszForce = "\x81H\x81H\x81H";
            } else {
                pszForce = pForce->GetName();
            }
            wsprintfA(pszBuf, "%s\n%s", pszForce, pShip->GetName());
        }
        ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)(pszBuf), pt, 0, 0, -4, NULL);
    }
}

// [595]
// FUNCTION: DK4HD 0x1401bb620
void fn_1401bb620(COceanScene* self) {
    CPoint posPlayerFleet = ((const CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0))->GetMicroPos();
    SP2CloseCombatSide sPlayer = { NULL, NULL };
    SP2CloseCombatSide sEnemy = { NULL, NULL };
    if (fn_1401a9380(self, &sPlayer, &sEnemy)) {
        if (!sEnemy.pShip || !sPlayer.pShip) {
            return;
        }
        if (!sEnemy.pFleet || !sPlayer.pFleet) {
            return;
        }
        if (sEnemy.pShip->GetShipTypeID() == 0x26) {
            CCrustPos cpt;
            ((COceanMapData*)((COceanMapData*)((uint8_t*)self + 0x88)))->SearchOceanPos((*(const POINT*)(&(((const SWorldPos*)&((const CMobileShip*)sPlayer.pShip)->GetMicroPos())->ToCrustPos()))), (*(POINT*)(&(cpt))), GetCrtRandMod(8), GetCrtRandMod(4) + 1);
            fn_1401b7430((CMobileShip*)sEnemy.pShip, *(const POINT*)&cpt.GetWorldPos());
            return;
        }
        if (fn_1401aea40((CMobileShip*)(sEnemy.pShip))) {
            if (sEnemy.pShip->GetShipTypeID() == 0x24 && GetCrtRandMod(3) == 0) {
                CItem* pItem = ((CItem*)(((CMobileShip*)(sPlayer.pShip))->CaptureFigureHead()));
                if (pItem) {
                    fn_1401b9880(self->m_pB0);
                    ShowPersonMessageTable((CPerson*)(((void*)(((const CMobileShip*)(sPlayer.pShip))->GetPostPerson(1)))), (const int*)(&p3_msg_140560698), pItem->GetName());
                }
            }
            int nDmg = (GetCrtRandMod(3) + 3) / 2;
            int nRate;
            switch (sEnemy.pShip->GetShipTypeID()) {
            case 0x22: nRate = 0x32; break;
            case 0x23: nRate = 0x28; break;
            case 0x24: nRate = 0x0a; break;
            default:   nRate = 0x64; break;
            }
            if (nRate / 10 > GetCrtRandMod(100)) {
                nDmg += nDmg / 2;
            }
            nDmg = DeckMinInt(nDmg, sPlayer.pShip->GetDurability());
            ((CShipObject*)sPlayer.pShip)->SubDurability(nDmg);
            fn_1401b71c0((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sPlayer.pShip))->GetID())), nDmg);
            if (sPlayer.pShip->GetDurability() == 0) {
                if (fn_14019d720(self, (CMobileShip*)(sPlayer.pShip), (CMobileShip*)(sEnemy.pShip))) {
                    return;
                }
            }
            return;
        }
        if (fn_1401b3970(self, (CMobileShip*)sPlayer.pShip, (CMobileShip*)sEnemy.pShip)) {
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(3, 2, 1, 0.0f);
            POINT pos;
            pos.x = (((const CMobileShip*)sPlayer.pShip)->GetMicroPos().x + ((const CMobileShip*)sEnemy.pShip)->GetMicroPos().x) / 2;
            pos.y = (((const CMobileShip*)sPlayer.pShip)->GetMicroPos().y + ((const CMobileShip*)sEnemy.pShip)->GetMicroPos().y) / 2;
            fn_14019ec90((COceanScene*)(self->m_pB0), (const POINT*)(&((*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&posPlayerFleet)), (*(const SPoint2D*)(&pos)))))))));
            void* pEnemyCap = ((CFleet*)sEnemy.pFleet)->GetLeaderPerson();
            if (!pEnemyCap) {
                fn_1401c4ae0(self, 1);
                return;
            }
            int nEnemyDmg, nPlayerDmg;
            if (sPlayer.nSideType == 0 && sPlayer.nShipIdx == 0) {
                BOOL bVsFlagship = (sEnemy.nSideType == 2 && sEnemy.nShipIdx == 0);
                if (bVsFlagship) {
                    int nCabin = GetPostCabin(7);
                    int nPersonId = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetFirstCabinPerson((ECabinKind)(nCabin))));
                    if (nPersonId != 0xec) {
                        void* pSniper = ((void*)(GetPerson(nPersonId)));
                        if (pSniper && ((const CPerson*)(pSniper))->CanCommandSubFleet()) {
                            int nSkill = ((const CPerson*)(pSniper))->GetSkillWithCabin((ESkill)(6), (ECabinKind)(nCabin));
                            if (nSkill > 0x96 && GetCrtRandMod(2000) <= nSkill / 10) {
                                ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(4, 2, 1, 0.0f);
                                fn_1401b9880(self->m_pB0);
                                ShowPostMessageTable(7, (const int*)(&p3_msg_14055fca8));
                                fn_1400feb90(sEnemy.pShip, 4);
                                ((CBattleGun*)(((void*)(((const CMobileShip*)(sEnemy.pShip))->GetBattleGun()))))->Clear();
                                fn_14018b9b0(2, 0xfa, 0);
                                if (!fn_1400f8fc0(sEnemy.pFleet)) {
                                    fn_1401c4ae0(self, 0);
                                } else {
                                    fn_1401b4230(self, 0, 0);
                                }
                                return;
                            }
                        }
                    }
                    void* pHero = fn_1401acba0();
                    if (((const CPerson*)(pHero))->GetHP() > 0x1e && ((const CPerson*)(pEnemyCap))->GetHP() > 0x1e &&
                        GetCrtRandMod(10 - (int)(((unsigned int)Abs(((const CPerson*)(pHero))->GetSkill((ESkill)(5)) - ((const CPerson*)(pEnemyCap))->GetSkill((ESkill)(5)))) / 100)) == 0) {
                        fn_1401b7460((CMapView*)self->m_pB0, 0);
                        if (RunCombatSingle(((int)(((const CPerson*)(pHero))->GetID())), ((int)(((const CPerson*)(pEnemyCap))->GetID())))) {
                            int nLoss = DeckMinInt(sEnemy.pShip->GetCrew(), sEnemy.pShip->GetCrew() * (500 - ((const CPerson*)(pEnemyCap))->GetSkill((ESkill)(1))) / 500);
                            ((CShipObject*)sEnemy.pShip)->SubCrew(nLoss);
                            fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sEnemy.pShip))->GetID())), nLoss);
                            fn_1400ea860(sEnemy.pFleet, 10);
                        } else {
                            int nLoss = DeckMinInt(sPlayer.pShip->GetCrew(), sPlayer.pShip->GetCrew() * (500 - ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetSkill((ESkill)(1))) / 500);
                            ((CShipObject*)sPlayer.pShip)->SubCrew(nLoss);
                            fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sPlayer.pShip))->GetID())), nLoss);
                            fn_1400ea860(sPlayer.pFleet, 10);
                        }
                        fn_1401b7460((CMapView*)self->m_pB0, 1);
                        goto L_CheckCapture;
                    }
                }
                if (GetCrtRandMod(10) == 0) {
                    fn_1401b7460((CMapView*)self->m_pB0, 0);
                    SCombatCrewResult sCombatCrewResult = bVsFlagship
                        ? RunCombatCrewBox(((int)(((const CPerson*)(pEnemyCap))->GetID())))
                        : RunCombatCrewDeck(((int)(((const CPerson*)(pEnemyCap))->GetID())));
                    nEnemyDmg = sCombatCrewResult.m_nWinCount * 5;
                    nPlayerDmg = sCombatCrewResult.m_nLoseCount * 5;
                    if (sCombatCrewResult.m_nCapturePersonId != 0xec) {
                        if (RunCombatSingle(sCombatCrewResult.m_nCapturePersonId, ((int)(((const CPerson*)(pEnemyCap))->GetID())))) {
                            nEnemyDmg += sEnemy.pShip->GetCrew() * (500 - ((const CPerson*)(pEnemyCap))->GetSkill((ESkill)(1))) / 500;
                            fn_1400ea860(sEnemy.pFleet, 10);
                        } else {
                            nPlayerDmg += sPlayer.pShip->GetCrew() * (500 - ((const CPerson*)(((void*)Ocean_GetPlayerPerson())))->GetSkill((ESkill)(1))) / 500;
                            fn_1400ea860(sPlayer.pFleet, 10);
                        }
                    }
                    nPlayerDmg = DeckMinInt(sPlayer.pShip->GetCrew(), nPlayerDmg);
                    ((CShipObject*)sPlayer.pShip)->SubCrew(nPlayerDmg);
                    fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sPlayer.pShip))->GetID())), nPlayerDmg);
                    nEnemyDmg = DeckMinInt(sEnemy.pShip->GetCrew(), nEnemyDmg);
                    ((CShipObject*)sEnemy.pShip)->SubCrew(nEnemyDmg);
                    fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sEnemy.pShip))->GetID())), nEnemyDmg);
                    fn_1401b7460((CMapView*)self->m_pB0, 1);
                    goto L_CheckCapture;
                }
                nEnemyDmg = fn_1401ab710();
            } else {
                void* pPlayerCap;
                if (sPlayer.nSideType == 0) {
                    pPlayerCap = ((void*)(sPlayer.pShip->GetShip()->GetCaptain()));
                } else {
                    pPlayerCap = ((CFleet*)sPlayer.pFleet)->GetLeaderPerson();
                }
                nEnemyDmg = ((const CPerson*)(pPlayerCap))->GetSkill((ESkill)(5)) * (200 - ((const CFleet*)(sPlayer.pFleet))->GetFatigue()) / 2000 + GetCrtRandMod(3) + 1;
            }
            if (sPlayer.pShip->GetShip()->GetFigureHead() == 8) {
                nEnemyDmg += nEnemyDmg / 5;
            }
            nPlayerDmg = ((const CPerson*)(pEnemyCap))->GetSkill((ESkill)(5)) * (200 - ((const CFleet*)(sEnemy.pFleet))->GetFatigue()) / 2000 + GetCrtRandMod(3) + 1;
            nEnemyDmg /= 2;
            nPlayerDmg /= 2;
            if (sPlayer.pShip->GetCrew() > 0 && sEnemy.pShip->GetCrew() > 0) {
                nPlayerDmg = DeckMinInt(nPlayerDmg, sPlayer.pShip->GetCrew());
                ((CShipObject*)sPlayer.pShip)->SubCrew(nPlayerDmg);
                fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sPlayer.pShip))->GetID())), nPlayerDmg);
                nEnemyDmg = DeckMinInt(nEnemyDmg, sEnemy.pShip->GetCrew());
                ((CShipObject*)sEnemy.pShip)->SubCrew(nEnemyDmg);
                fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(sEnemy.pShip))->GetID())), nEnemyDmg);
            }
            fn_140193f70((CMobileShip*)(sPlayer.pShip));
            ((CPerson*)(pEnemyCap))->AddPhysicalExp(15, FALSE);

        L_CheckCapture:
            if (sEnemy.pShip->GetCrew() == 0) {
                fn_1400feb90(sEnemy.pShip, 4);
                ((CBattleGun*)(((void*)(((const CMobileShip*)(sEnemy.pShip))->GetBattleGun()))))->Clear();
                fn_14018fa70((CFrameInfoSprite*)(self->m_pC8), (CMobileShip*)(sEnemy.pShip));
                fn_1401b9880(self->m_pB0);
                ShowPersonMessageTable((CPerson*)(((void*)(((const CMobileShip*)(sPlayer.pShip))->GetPostPerson(8)))), (const int*)(&p3_msg_1405600b8), sEnemy.pShip->GetName());
                if (!((CFleet*)sPlayer.pFleet)->IsPlayerForce()) {
                    fn_1401b6f00(sEnemy.pShip);
                }
                if (sEnemy.nShipIdx == 0 && sEnemy.nSideType == 2) {
                    fn_1401c4ae0(self, 0);
                    return;
                }
            }
            if (sPlayer.pShip->GetCrew() == 0) {
                fn_1400feb90(sPlayer.pShip, 4);
                ((CBattleGun*)(((void*)(((const CMobileShip*)(sPlayer.pShip))->GetBattleGun()))))->Clear();
                fn_14018fa70((CFrameInfoSprite*)(self->m_pC8), (CMobileShip*)(sPlayer.pShip));
                fn_1401b9880(self->m_pB0);
                ShowPostMessageTable(1, (const int*)(&p3_msg_140560090), sPlayer.pShip->GetName());
                if (sPlayer.nShipIdx == 0) {
                    if (sPlayer.nSideType == 0) {
                        fn_1401aeed0(self, 0);
                        return;
                    } else {
                        if (((CFleet*)sPlayer.pFleet)->GetID() == ((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet()))) {
                            fn_1401aeed0(self, 3);
                        }
                    }
                }
            }
        }
    }
}

// [596]
// FUNCTION: DK4HD 0x1401bcc40
void fn_1401bcc40(COceanScene* self) {
    int nHazard = fn_1401ad080(((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather())), 0);
    switch (nHazard) {
    case 0:
    case 1:
    case 8:
        return;
    case 3:
        ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->MoveFloatPos(20, NULL);
        break;
    case 5:
        ((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->MoveFloatPos(10, (COceanMapData*)self);
        break;
    }
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CMobileShip* pShip = (CMobileShip*)pFleet->GetMobileShip(eFleetShip);
        if (pShip && pShip->IsValid()) {
            for (int i = 0; i < 6; ++i) {
                if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->IsFloatPosActive(i)) {
                    unsigned int nDistSq = ((unsigned int)(VecWorldLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CMobileShip*)pShip)->GetMicroPos())), (*(const SPoint2D*)(((const POINT*)(fn_1401acc20((const void*)(((void*)(GetMobileShipElement()))), i))))))))))))));
                    if (nDistSq <= fn_1401aac30(pShip) + 0x64) {
                        fn_1401b9880(self->m_pB0);
                        void* pCap = ((void*)(((const CMobileShip*)(pShip))->GetPostPerson(1)));
                        switch (nHazard) {
                        case 2:
                            ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_140560820));
                            ((CShipObject*)pShip)->SubDurability(GetCrtRandMod(3) + 5);
                            if (eFleetShip == 0) {
                                fn_14018b9b0(4, 100, 0);
                                fn_14018b9b0(0, 100, 0);
                            } else if (((const CPerson*)(pCap))->IsPlayerForce()) {
                                ((CPerson*)(pCap))->AddPhysicalExp(100, TRUE);
                            }
                            break;
                        case 3:
                            ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_140560898));
                            ((CShipObject*)pShip)->SubDurability(GetCrtRandMod(3) + 10);
                            ((CShipObject*)pShip)->SubCrew(GetCrtRandMod(3) + 5);
                            if (eFleetShip == 0) {
                                fn_14018b9b0(4, 100, 0);
                                fn_14018b9b0(0, 100, 0);
                            } else if (((const CPerson*)(pCap))->IsPlayerForce()) {
                                ((CPerson*)(pCap))->AddPhysicalExp(100, TRUE);
                            }
                            break;
                        case 4:
                            ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_1405608c0));
                            if (eFleetShip == 0) {
                                fn_14018bd10((void (*)(void*))fn_14018f4b0);
                                fn_14018b9b0(4, 100, 0);
                                fn_14018b9b0(0, 100, 0);
                            } else if (((const CPerson*)(pCap))->IsPlayerForce()) {
                                fn_14018f4b0(pCap);
                                ((CPerson*)(pCap))->AddPhysicalExp(100, TRUE);
                            }
                            break;
                        case 6:
                            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1b, 2, 1, 0.0f);
                            if (((const CShipBase*)(pShip))->HasEquip(2)) {
                                ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_140560ad0));
                            } else {
                                ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_1405608e8));
                                ((CShipObject*)pShip)->SubDurability(((const CShipBase*)(pShip))->GetMaxDurability() / 4);
                                if (eFleetShip == 0) {
                                    fn_14018bd10((void (*)(void*))fn_14018f440);
                                    fn_14018b9b0(4, 100, 0);
                                    fn_14018b9b0(0, 100, 0);
                                } else if (((const CPerson*)(pCap))->IsPlayerForce()) {
                                    fn_14018f440(pCap);
                                    ((CPerson*)(pCap))->AddPhysicalExp(100, TRUE);
                                }
                            }
                            break;
                        case 5:
                            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x1b, 2, 1, 0.0f);
                            if (((const CShipBase*)(pShip))->HasEquip(8)) {
                                ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_140560af8));
                            } else {
                                ShowPersonMessageTable((CPerson*)(pCap), (const int*)(&p3_msg_140560910));
                                ((CShipObject*)pShip)->SubDurability(((const CShipBase*)(pShip))->GetMaxDurability() / 4);
                                if (eFleetShip == 0) {
                                    fn_14018bd10((void (*)(void*))fn_14018f440);
                                    fn_14018b9b0(4, 100, 0);
                                    fn_14018b9b0(0, 100, 0);
                                } else if (((const CPerson*)(pCap))->IsPlayerForce()) {
                                    fn_14018f440(pCap);
                                    ((CPerson*)(pCap))->AddPhysicalExp(100, TRUE);
                                }
                            }
                            break;
                        }
                        fn_14019b100(((void*)(GetMobileShipElement())), i);
                    }
                }
            }
        }
    }
}

// [597]
// FUNCTION: DK4HD 0x1401bd3a0
BOOL fn_1401bd3a0(void* pGun, CMobileShip* pShip, const CPoint& ptTarget) {
    void* pShell = ((void*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetEmptyShell()));
    if (!pShell) {
        return FALSE;
    }
    CPoint posNow = ((const CMobileShip*)pShip)->GetMicroPos();
    POINT vecTerget = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&posNow)), (*(const SPoint2D*)(&ptTarget))))));
    unsigned int nDistSq = ((unsigned int)(VecWorldLengthSq((*(const SPoint2D*)(&vecTerget)))));
    int nGunType = pShip->GetGunType();
    int nRange = GetGunRange(nGunType);
    int nSkill = ((const CMobileShip*)(pShip))->GetPostSkill(9, 6);
    if (nSkill <= 100) {
        nRange -= 12;
    } else if (nSkill <= 300) {
        nRange += nSkill / 75;
    } else {
        nRange += nSkill / 30;
    }
    if (nDistSq < 900 || nDistSq > (unsigned int)(nRange * nRange)) {
        return FALSE;
    }
    CAngle cTergetAngle(VectorToAngle((*(const SPoint2D*)(&vecTerget))).Get() - ((const CMobileShip*)pShip)->GetAngle().Get());
    int nDmg = ((const CShipBase*)(pShip))->GetGunPowerUnit();
    if (cTergetAngle.Get() < 0x20 || cTergetAngle.Get() > 0xe0) {
        if (!((const CShipBase*)(pShip))->HasEquip(6)) {
            return FALSE;
        }
    } else if (cTergetAngle.Get() > 0x60 && cTergetAngle.Get() < 0xa0) {
        if (!((const CShipBase*)(pShip))->HasEquip(7)) {
            return FALSE;
        }
    } else {
        nDmg *= ((const CShipBase*)(pShip))->GetGunCount();
    }
    nDmg = (nDmg + GetCrtRandMod(3)) / 2;
    ((CShell*)(pShell))->Create((CBattleGun*)(pGun), nDmg, (*(const SWorldPos*)(&(posNow))), (*(const SWorldPos*)(&(ptTarget))));
    return TRUE;
}

// [598]
// FUNCTION: DK4HD 0x1401bd740
void fn_1401bd740(CSkySprite* self) {
    if (!self->m_p58) {
        self->m_p58 = new CSurface();
        ((CSurface*)self->m_p58)->Create((const CSize*)&static_cast<const SIZE&>(((CSurfaceBase*)self->m_p48)->GetSize()));
        ((CSurface*)((CSurface*)self->m_p58))->CopyFrom((CSurface*)self->m_p48, NULL, NULL);
    }
    BOOL bDone = (*(int*)&self->m_n60 > 0x10);
    if (!bDone) {
        const int nInc = 1;
        *(int*)&self->m_n60 += nInc;
        ((CSurface*)((CSurface*)self->m_p48))->CopyFrom((CSurface*)self->m_p58, NULL, NULL);
        Ocean_SetAlpha((CSurfaceBase*)((CSurface*)self->m_p50), *(int*)&self->m_n60 * 0xff / 16);
        ((CSurface*)((CSurface*)self->m_p48))->CopyFrom((CSurface*)self->m_p50, NULL, NULL);
    } else {
        Ocean_SetAlpha((CSurfaceBase*)((CSurface*)self->m_p50), 0xff);
        ((CSurface*)((CSurface*)self->m_p48))->CopyFrom((CSurface*)self->m_p50, NULL, NULL);
        delete (CSurface*)self->m_p58;
        self->m_p58 = NULL;
        delete (CSurface*)self->m_p50;
        self->m_p50 = NULL;
    }
}

// [599]
// FUNCTION: DK4HD 0x1401bdac0
void fn_1401bdac0(CMapView* self, int nDx) {
    fn_1401c3e10((CSkySprite*)self->m_pB0, nDx);
}

// [600]
// FUNCTION: DK4HD 0x1401bdb10
BOOL fn_1401bdb10(BOOL bShown, int nPost) {
    int aePerson[0x1f];
    int nCount = ((CPlayerFleetData*)(fn_1401aba50()))->GetCabinPersons((ECabinKind)(nPost), (EPerson*)(aePerson));
    for (int i = 0; i < nCount; ++i) {
        void* pPerson = ((void*)(GetPerson(aePerson[i])));
        if (pPerson && ((const CPerson*)(pPerson))->GetAbility((EAbility)(5)) <= GetCrtRandMod(101)) {
            if (!bShown) {
                bShown = TRUE;
                ShowPersonMessageTable((CPerson*)(pPerson), (const int*)(&p3_msg_140560848));
            }
            switch (((int)(((const CPerson*)(pPerson))->GetCondition()))) {
            case 1:
                ((CPerson*)(pPerson))->SetCondition((ECondition)(2));
                break;
            case 0:
                ((CPerson*)(pPerson))->SetCondition((ECondition)(1));
                break;
            }
            ((CPerson*)(pPerson))->SetHP(((const CPerson*)(pPerson))->GetHP() - (GetCrtRandMod(2) + 1));
            ((CPerson*)(pPerson))->AddPhysicalExp(100, TRUE);
        }
    }
    return bShown;
}

// [601]
// FUNCTION: DK4HD 0x1401bdd70
void fn_1401bdd70(CMapView* self) {
    fn_1401b6e90((CEffectSprite*)self->m_pB0);
    for (int i = 0; i <= 0x11; ++i) {
        fn_1401b5df0((C3DMapData*)self->m_p98, i);
        fn_1401b7380((C3DMapData*)self->m_p98, 1);
        fn_1401c23e0(self);
        ((CViewManager*)(((uint8_t*)&g_ViewManager)))->PumpMessage();
    }
}

// [602]
// FUNCTION: DK4HD 0x1401bde30
void fn_1401bde30(COceanScene* self, const DWORD* pKey) {
    if (*pKey & 0xf0) {
        if (!((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(1))) {
            CAngle cKeyInputAngle(0);
            switch (*pKey & 0xf0) {
            case 0x10: ((CAngle*)(&cKeyInputAngle))->Set(0x00); break;
            case 0x30: ((CAngle*)(&cKeyInputAngle))->Set(0x20); break;
            case 0x20: ((CAngle*)(&cKeyInputAngle))->Set(0x40); break;
            case 0x60: ((CAngle*)(&cKeyInputAngle))->Set(0x60); break;
            case 0x40: ((CAngle*)(&cKeyInputAngle))->Set(0x80); break;
            case 0xc0: ((CAngle*)(&cKeyInputAngle))->Set(0xa0); break;
            case 0x80: ((CAngle*)(&cKeyInputAngle))->Set(0xc0); break;
            case 0x90: ((CAngle*)(&cKeyInputAngle))->Set(0xe0); break;
            default:
                cKeyInputAngle = ((const CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0))->GetAngle();
                break;
            }
            if (cKeyInputAngle.Get() != self->m_cAngleA8.Get()) {
                BOOL bPlus = ((cKeyInputAngle - self->m_cAngleA8.Get()).Get() <= 0x80);
                for (int i = 0; cKeyInputAngle.Get() != self->m_cAngleA8.Get() && i < *(int*)(self->m_padA9 + 3); ++i) {
                    if (bPlus) {
                        ++self->m_cAngleA8;
                    } else {
                        --self->m_cAngleA8;
                    }
                }
                if (*(int*)(self->m_padA9 + 3) < 0x20) {
                    *(int*)(self->m_padA9 + 3) *= 2;
                }
            }
            fn_1401ba5c0((CWheelSprite*)self->m_pE0, self->m_cAngleA8);
        }
    } else {
        *(int*)(self->m_padA9 + 3) = 1;
    }
    switch (static_cast<DWORD>(fn_1401ab060((const void*)(((uint8_t*)&g_DInputManager)))) & 0x300) {
    case 0x100:
        fn_1401be930(self, -4);
        break;
    case 0x200:
        fn_1401be930(self, 4);
        break;
    }
}

// [603]
// FUNCTION: DK4HD 0x1401be330
void fn_1401be330(int nLoss) {
    CMobileShip* pShip = (CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0);
    if (pShip) {
        nLoss = (nLoss < pShip->GetCrew() - 1) ? nLoss : (pShip->GetCrew() - 1);
        if (nLoss > 0) {
            ((CShipObject*)pShip)->SubCrew(nLoss);
            ShowNarrationMessageId(0x14b, ((const char*)(LongToString(nLoss))));
        }
    }
}

// [604]
// FUNCTION: DK4HD 0x1401be410
uint16_t fn_1401be410(const uint16_t* self) {
    return *self;
}

// [605]
// FUNCTION: DK4HD 0x1401be430
uint16_t fn_1401be430(const uint16_t* self) {
    return *self;
}

// [606]
// FUNCTION: DK4HD 0x1401be450
uint8_t fn_1401be450(const uint8_t* self) {
    return *self;
}

// [607]
// FUNCTION: DK4HD 0x1401be470
void fn_1401be470(CIntoBattleViewButton* self, void* pObj, const POINT& pt) {
    (void)self;
    CTown* pTown = dynamic_cast<CTown*>((CObject*)pObj);
    char* pszBuf = ((CRingStringBuffer*)(((uint8_t*)&g_RingStringBuffer)))->GetBuffer();
    wsprintfA(pszBuf, "%s  %6s\x81\x93\n\x95\x90\x91\x95\x93x %8s",
        pTown->GetName(),
        ((const char*)(LongToString(((const CTown*)(pTown))->GetShare((EForce)(GetPlayerForceIdHelper()))))),
        ((const char*)(LongToString(((const CTown*)(pTown))->GetDevelop((ETownDevelop)(1))))));
    ((CBalloon*)(((void*)(GetBalloon()))))->Show((const char*)(pszBuf), pt, 0, 0, -4, NULL);
}

// [608]
// FUNCTION: DK4HD 0x1401be5e0
BOOL fn_1401be5e0(void* pGun, const CPoint& ptTarget) {
    void* pShell = ((void*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetEmptyShell()));
    if (!pShell) {
        return FALSE;
    }
    CTown* pTown = ((CTown*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetBattleTown()));
    SPoint posTown = pTown->GetPos();
    int nOffset = (((const CTown*)(pTown))->IsCapital() == 1) ? 0x18 : 0x10;
    posTown.x += nOffset;
    posTown.y += nOffset;
    SPoint posNow = ((const CCrustPos*)&posTown)->GetWorldPos();
    int nDev = ((const CTown*)(pTown))->GetDevelop((ETownDevelop)(1));
    POINT vecTerget = (*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&posNow)), (*(const SPoint2D*)(&ptTarget))))));
    unsigned int nDistSq = ((unsigned int)(VecWorldLengthSq((*(const SPoint2D*)(&vecTerget)))));
    const int nGunType = 1;
    int nRange = GetGunRange(nGunType);
    int nSkill = nDev / 20 + 1;
    if (nSkill <= 100) {
        nRange -= 12;
    } else if (nSkill <= 300) {
        nRange += nSkill / 75;
    } else {
        nRange += nSkill / 30;
    }
    if (nDistSq < 900 || nDistSq > (unsigned int)(nRange * nRange)) {
        return FALSE;
    }
    ((CShell*)(pShell))->Create((CBattleGun*)(pGun), (GetGunUnitPower(1) * fn_1401aaa70(nDev / 3000) + GetCrtRandMod(3)) / 2, (*(const SWorldPos*)(&(posNow))), (*(const SWorldPos*)(&(ptTarget))));
    return TRUE;
}

// [609]
// FUNCTION: DK4HD 0x1401be930
void fn_1401be930(COceanScene* self, const CAngle& ang) {
    if (!fn_1401ab6f0((const void*)(self->m_pF0)) && self->m_pD8) {
        fn_1401b7d30((CPauseSprite*)self->m_pF0, 0);
        fn_1401be9d0((CShipStateSprite*)self->m_pD8, ang.Get());
    }
}

// [610]
// FUNCTION: DK4HD 0x1401be9d0
void fn_1401be9d0(CShipStateSprite* self, int nDelta) {
    if (nDelta != 0) {
        void* pMgr = fn_1401aba50();
        CAngle cSailAngle = (*((const CAngle*)(((CPlayerFleetData*)(pMgr))->GetSailAngle()))) + nDelta;
        if (cSailAngle.Get() >= 0x40 && cSailAngle.Get() <= 0xc0) {
            if (cSailAngle.Get() < 0x80) {
                cSailAngle += 0x81;
            } else {
                cSailAngle -= 0x81;
            }
        }
        ((CPlayerFleetData*)(pMgr))->SetSailAngle(cSailAngle);
        self->Invalidate();
    }
}

// [611]
// FUNCTION: DK4HD 0x1401beae0
void fn_1401beae0(CShipStateSprite* self, const CAngle& rTargetAngle) {
    CMobileShip* pShip = (CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0);
    CAngle cShipAngle = ((const CMobileShip*)pShip)->GetAngle();
    int nSailDiff = 0;
    BOOL bAutoSail = (((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(0)))) == 0x20);
    int nMaxTurn = fn_1401acb20(((const CShipBase*)(pShip))->GetGrade()) + fn_1401ac510(6, 2) / 40;
    if (cShipAngle.Get() != rTargetAngle.Get()) {
        int nStep = ((rTargetAngle - cShipAngle.Get()).Get() <= 0x80) ? 1 : -1;
        for (int i = 0; cShipAngle.Get() != rTargetAngle.Get() && i < nMaxTurn; ++i) {
            cShipAngle += nStep;
            if (bAutoSail) {
                nSailDiff -= nStep;
            }
        }
        pShip->SetAngle(cShipAngle);
        if (bAutoSail) {
            fn_1401be9d0(self, nSailDiff);
        }
        self->Invalidate();
    }
}

// [612]
// FUNCTION: DK4HD 0x1401bed40
void fn_1401bed40(CCloudData* self, const RECT& rc, const POINT& vec) {
    self->m_n08 += vec.x;
    self->m_n0C += vec.y;
    SIZE size = ((CSurfaceBase*)self->m_apSurf[0])->GetSize();
    if (self->m_n08 < rc.left - size.cx) {
        self->m_n08 = rc.right - 1;
        self->m_n0C = GetCrtRandMod(rc.bottom - rc.top - size.cy) + rc.top;
    } else if (self->m_n08 >= rc.right) {
        self->m_n08 = rc.left - size.cx + 1;
        self->m_n0C = GetCrtRandMod(rc.bottom - rc.top - size.cy) + rc.top;
    }
    if (self->m_n0C < rc.top - size.cy) {
        self->m_n0C = rc.bottom - 1;
        self->m_n08 = GetCrtRandMod(rc.right - rc.left - size.cx) + rc.left;
    } else if (self->m_n0C >= rc.bottom) {
        self->m_n0C = rc.top - size.cy + 1;
        self->m_n08 = GetCrtRandMod(rc.right - rc.left - size.cx) + rc.left;
    }
}

// FUNCTION: DK4HD 0x1401862c0
CShipSurfaceManager::CShipSurfaceManager() {
    union {
        EShipType eShipType;
        EOcSurfI    eSurfI;
        EOcSurfC    eSurfC;
        EOcSurfG    eSurfG;
        EOcSurfD    eSurfD;
        EOcSurfE    eSurfE;
        EOcSurfB    eSurfB;
        EOcSurfF    eSurfF;
        EOcSurfH    eSurfH;
        EOcSurfA    eSurfA;
    };
    for (eShipType = (EShipType)0; eShipType < NUM_SHIPTYPE; ++eShipType) {
        m_apShipA[eShipType] = NULL;
        m_apShipB[eShipType] = NULL;
    }
    for (eSurfI = (EOcSurfI)0; eSurfI < OCSURFI_MAX; ++eSurfI) {
        m_apSurfI1[eSurfI] = NULL;
        m_apSurfI2[eSurfI] = NULL;
    }
    m_pSurf2A8 = NULL;
    for (eSurfC = (EOcSurfC)0; eSurfC < OCSURFC_MAX; ++eSurfC) {
        m_apSurfC[eSurfC] = NULL;
    }
    for (eSurfG = (EOcSurfG)0; eSurfG < OCSURFG_MAX; ++eSurfG) {
        m_apSurfG1[eSurfG] = NULL;
    }
    for (eSurfG = (EOcSurfG)0; eSurfG < OCSURFG_MAX; ++eSurfG) {
        m_apSurfG2[eSurfG] = NULL;
    }
    for (eSurfD = (EOcSurfD)0; eSurfD < OCSURFD_MAX; ++eSurfD) {
        m_apSurfD[eSurfD] = NULL;
    }
    for (eSurfE = (EOcSurfE)0; eSurfE < OCSURFE_MAX; ++eSurfE) {
        m_apSurfE[eSurfE] = NULL;
    }
    for (eSurfB = (EOcSurfB)0; eSurfB < OCSURFB_MAX; ++eSurfB) {
        m_apSurfB[eSurfB] = NULL;
    }
    for (eSurfF = (EOcSurfF)0; eSurfF < OCSURFF_MAX; ++eSurfF) {
        m_apSurfF[eSurfF] = NULL;
    }
    for (eSurfH = (EOcSurfH)0; eSurfH < OCSURFH_MAX; ++eSurfH) {
        m_apSurfH[eSurfH] = NULL;
    }
    for (eSurfA = (EOcSurfA)0; eSurfA < OCSURFA_MAX; ++eSurfA) {
        m_apSurfA[eSurfA] = NULL;
    }
    m_dwColor = 0xFFFFFF;
}

// FUNCTION: DK4HD 0x140187680
CShipSurfaceManager::~CShipSurfaceManager() {
    union {
        EShipType eShipType;
        EOcSurfI    eSurfI;
        EOcSurfC    eSurfC;
        EOcSurfG    eSurfG;
        EOcSurfD    eSurfD;
        EOcSurfE    eSurfE;
        EOcSurfB    eSurfB;
        EOcSurfF    eSurfF;
        EOcSurfH    eSurfH;
        EOcSurfA    eSurfA;
    };
    for (eShipType = (EShipType)0; eShipType < NUM_SHIPTYPE; ++eShipType) {
        if (m_apShipA[eShipType] != NULL) {
            delete m_apShipA[eShipType];
        }
        if (m_apShipB[eShipType] != NULL) {
            delete m_apShipB[eShipType];
        }
    }
    for (eSurfI = (EOcSurfI)0; eSurfI < OCSURFI_MAX; ++eSurfI) {
        if (m_apSurfI1[eSurfI] != NULL) {
            delete m_apSurfI1[eSurfI];
        }
        if (m_apSurfI2[eSurfI] != NULL) {
            delete m_apSurfI2[eSurfI];
        }
    }
    if (m_pSurf2A8 != NULL) {
        delete m_pSurf2A8;
    }
    for (eSurfC = (EOcSurfC)0; eSurfC < OCSURFC_MAX; ++eSurfC) {
        if (m_apSurfC[eSurfC] != NULL) {
            delete m_apSurfC[eSurfC];
        }
    }
    for (eSurfG = (EOcSurfG)0; eSurfG < OCSURFG_MAX; ++eSurfG) {
        if (m_apSurfG1[eSurfG] != NULL) {
            delete m_apSurfG1[eSurfG];
        }
    }
    for (eSurfG = (EOcSurfG)0; eSurfG < OCSURFG_MAX; ++eSurfG) {
        if (m_apSurfG2[eSurfG] != NULL) {
            delete m_apSurfG2[eSurfG];
        }
    }
    for (eSurfD = (EOcSurfD)0; eSurfD < OCSURFD_MAX; ++eSurfD) {
        if (m_apSurfD[eSurfD] != NULL) {
            delete m_apSurfD[eSurfD];
        }
    }
    for (eSurfE = (EOcSurfE)0; eSurfE < OCSURFE_MAX; ++eSurfE) {
        if (m_apSurfE[eSurfE] != NULL) {
            delete m_apSurfE[eSurfE];
        }
    }
    for (eSurfB = (EOcSurfB)0; eSurfB < OCSURFB_MAX; ++eSurfB) {
        if (m_apSurfB[eSurfB] != NULL) {
            delete m_apSurfB[eSurfB];
        }
    }
    for (eSurfF = (EOcSurfF)0; eSurfF < OCSURFF_MAX; ++eSurfF) {
        if (m_apSurfF[eSurfF] != NULL) {
            delete m_apSurfF[eSurfF];
        }
    }
    for (eSurfH = (EOcSurfH)0; eSurfH < OCSURFH_MAX; ++eSurfH) {
        if (m_apSurfH[eSurfH] != NULL) {
            delete m_apSurfH[eSurfH];
        }
    }
    for (eSurfA = (EOcSurfA)0; eSurfA < OCSURFA_MAX; ++eSurfA) {
        if (m_apSurfA[eSurfA] != NULL) {
            delete m_apSurfA[eSurfA];
        }
    }
}

// [613]
// FUNCTION: DK4HD 0x1401befa0
void fn_1401befa0(CDrawShipManager* self) {
    CPoint posPlayerFleet = ((const CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0))->GetMicroPos();
    union {
        EMobileShip eMobileShip;
        EShell eShell;
    };
    for (eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
        fn_1401ba680(&self->m_aShipInfo[eMobileShip], eMobileShip, posPlayerFleet, &self->m_SurfMgr);
    }
    for (eShell = (EShell)0; eShell < 0x64; ++eShell) {
        fn_1401bb200(&self->m_aShellInfo[eShell], eShell, posPlayerFleet);
    }
    fn_1401c3b60(&self->m_SurfMgr, self->m_pScene);
}

// FUNCTION: DK4HD 0x1401934b0
void fn_1401934b0(CDrawShipManager* pThis) {
    fn_140193480(&pThis->m_DamageDisplay);
    union {
        EMobileShip eMobileShip;
        EShell eShell;
    };
    for (eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
        fn_1401935f0(&pThis->m_aShipInfo[eMobileShip]);
    }
    for (eShell = (EShell)0; eShell < 0x64; ++eShell) {
        fn_140193670(&pThis->m_aShellInfo[eShell]);
    }
}

// [614]
// FUNCTION: DK4HD 0x1401bf0e0
void fn_1401bf0e0(CEffectSprite* self) {
    int nSeaArea = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()));
    switch (nSeaArea) {
    case 7:
    case 0x18:
        break;
    default: {
        CAngle cWindAngle(0);
        int iWindVelocity;
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetWind(&cWindAngle, &iWindVelocity);
        POINT vecWind = (*(const POINT*)(&(AngleToVectorCrust(cWindAngle, iWindVelocity))));
        for (int i = 0; (size_t)i < 4; ++i) {
            fn_1401bed40(&self->m_aCloud[i], *(const RECT*)((const uint8_t*)self + 0x28), vecWind);
        }
        POINT vecBird = (*(const POINT*)(&(AngleToVectorCrust(cWindAngle.Get() + GetCrtRandMod(0x21) + 0x70, GetCrtRandMod(2) + 4))));
        (void)vecBird;
        break;
    }
    }
    switch (nSeaArea) {
    case 4:
        self->m_n3C -= GetCrtRandMod(3) + 3;
        self->m_n38 -= GetCrtRandMod(3) - 1;
        self->Invalidate();
        break;
    case 5:
        self->m_n3C -= GetCrtRandMod(3);
        self->m_n38 -= GetCrtRandMod(3) - 1;
        self->Invalidate();
        break;
    case 2:
    case 3:
        self->m_n3C -= GetCrtRandMod(3) + 3;
        self->m_n38 += GetCrtRandMod(3) + 3;
        self->Invalidate();
        break;
    case 6: {
        if (*(int*)&self->m_n40 == -1 && GetCrtRandMod(30) == 0) {
            *(int*)&self->m_n40 = 0;
        }
        RECT rcDest;
        rcDest.left = g_Config.m_nScreenWidth / 2 - 0x90;
        rcDest.top = 0;
        rcDest.right = g_Config.m_nScreenWidth / 2 + 0x90;
        rcDest.bottom = 0x280;
        if (*(int*)&self->m_n40 >= 0 && *(int*)&self->m_n40 < 3) {
            RECT rcSrc;
            rcSrc.left = *(int*)&self->m_n40 * 0x120;
            rcSrc.right = *(int*)&self->m_n40 * 0x120 + 0x120;
            rcSrc.top = 0;
            rcSrc.bottom = 0x280;
            ((CSurface*)((CSurface*)self->m_p48))->CopyFrom((CSurface*)self->m_p50, &rcDest, &rcSrc);
            ++(*(int*)&self->m_n40);
            self->Invalidate();
        } else if (*(int*)&self->m_n40 >= 3) {
            *(int*)&self->m_n40 = -1;
            ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x23, 2, 1, 0.0f);
            self->Invalidate();
        }
        break;
    }
    }
    self->m_n38 &= 0x1f;
    self->m_n3C &= 0x1f;
}

// [615]
// FUNCTION: DK4HD 0x1401bf710
BOOL fn_1401bf710(CInfoSurface* self) {
    RECT rc;
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    if (((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->HasFixedTargetFleet()) {
        if (!self->m_p98 || !((const CMobileShip*)(self->m_p98))->IsActive()) {
            self->m_n90 = 1;
            self->m_p98 = pFleet->GetMobileShip(0);
        }
        if (!self->m_p98 || !((CMobileShip*)self->m_p98)->IsValid()) {
            return FALSE;
        }
    } else if (self->m_p98) {
        self->m_n90 = 1;
        self->m_p98 = NULL;
    }

    if (self->m_p98) {
        int nDur = ((CMobileShip*)self->m_p98)->GetDurability();
        if (*(int*)(self->m_dataA0 + 0x00) != nDur) {
            *(int*)(self->m_dataA0 + 0x00) = nDur;
            self->m_n90 = 1;
        }
        if (((const CMobileShip*)(self->m_p98))->IsNormalShip()) {
            int nCrew = ((CMobileShip*)self->m_p98)->GetCrew();
            if (*(int*)(self->m_dataA0 + 0x04) != nCrew) {
                *(int*)(self->m_dataA0 + 0x04) = nCrew;
                self->m_n90 = 1;
            }
        }
    } else {
        void* pWorldData = ((void*)(GetWorldData()));
        int nMonth, nDay, nTime;
        ((const CWorldData*)(pWorldData))->GetMonthDayTick(&nMonth, &nDay, &nTime);
        if (*(int*)(self->m_dataA0 + 0x08) != nMonth) {
            *(int*)(self->m_dataA0 + 0x08) = nMonth;
            self->m_n90 = 1;
        }
        if (*(int*)(self->m_dataA0 + 0x0C) != nDay) {
            *(int*)(self->m_dataA0 + 0x0C) = nDay;
            self->m_n90 = 1;
        }
        BOOL bShowCoords;
        int nNavSkill = fn_1401ac510(4, 3);
        if (nNavSkill == 0) {
            bShowCoords = FALSE;
        } else if (nNavSkill <= 200) {
            if (GetSeaAreaFromPos((*(const POINT*)&pFleet->GetPos())) == 8) {
                bShowCoords = FALSE;
            } else {
                bShowCoords = TRUE;
            }
        } else {
            bShowCoords = TRUE;
        }
        if (*(int*)(self->m_dataA0 + 0x10) != bShowCoords) {
            *(int*)(self->m_dataA0 + 0x10) = bShowCoords;
            self->m_n90 = 1;
        }
        if (*(int*)(self->m_dataA0 + 0x10)) {
            int nLongitude, nLatitude;
            fn_1400f3010((CLocator*)((uint8_t*)pFleet + 8), (void*)(&nLongitude), (void*)(&nLatitude));
            if (*(int*)(self->m_dataA0 + 0x14) != nLongitude) {
                *(int*)(self->m_dataA0 + 0x14) = nLongitude;
                self->m_n90 = 1;
            }
            if (*(int*)(self->m_dataA0 + 0x18) != nLatitude) {
                *(int*)(self->m_dataA0 + 0x18) = nLatitude;
                self->m_n90 = 1;
            }
        }
        int nSeaArea = ((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()));
        if (*(int*)(self->m_dataA0 + 0x1C) != nSeaArea) {
            *(int*)(self->m_dataA0 + 0x1C) = nSeaArea;
            self->m_n90 = 1;
        }
        int nTotalCrew = 0;
        int nTotalFood = 0;
        int nTotalWater = 0;
        for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
            CShipObject* pShip = ((CFleet*)(pFleet))->GetShipObject((EFleetShip)(eFleetShip));
            if (pShip) {
                nTotalCrew += pShip->GetCrew();
                CShip* pShipObj = pShip->GetShip();
                if (pShipObj) {
                    nTotalFood += ((const CShip*)(pShipObj))->GetSupply(0);
                    nTotalWater += ((const CShip*)(pShipObj))->GetSupply(1);
                }
            }
        }
        if (*(int*)(self->m_dataA0 + 0x20) != nTotalWater) {
            *(int*)(self->m_dataA0 + 0x20) = nTotalWater;
            self->m_n90 = 1;
        }
        if (*(int*)(self->m_dataA0 + 0x24) != nTotalFood) {
            *(int*)(self->m_dataA0 + 0x24) = nTotalFood;
            self->m_n90 = 1;
        }
        if (*(int*)(self->m_dataA0 + 0x28) != nTotalCrew) {
            *(int*)(self->m_dataA0 + 0x28) = nTotalCrew;
            self->m_n90 = 1;
        }
    }

    if (!self->m_p98 || ((const CMobileShip*)(self->m_p98))->IsNormalShip()) {
        int nTired = ((const CFleet*)(pFleet))->GetFatigue();
        if (self->m_pad94 != nTired) {
            self->m_pad94 = nTired;
            self->m_n90 = 1;
        }
    }

    if (self->m_n90) {
        Ocean_FillRectColor(self, NULL, 0xff00ff);
        CSurfaceTextArea cWriter(self);
        int ox = self->m_ptE8.x;
        int oy = self->m_ptE8.y;
        if (self->m_p98) {
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
            cWriter.SetTextColor(0xffeaeaea);
            rc = MakeRectWH(0x5d8 - ox, 0x87 - oy, 0x136, 0x20);
            cWriter.SetRect(rc);
            cWriter.DrawTextCenter(((CMobileShip*)self->m_p98)->GetName(), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
            cWriter.InitArea();

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x5d1 - ox, 0xcd - oy);
            cWriter.DrawText("\x8c^", FALSE, NULL);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x641 - ox, 0xcd - oy);
            cWriter.DrawText(fn_1401aea40((CMobileShip*)(self->m_p98))
                ? "\x81H\x81H\x81H"
                : GetShipType(((CMobileShip*)self->m_p98)->GetShipTypeID())->GetName(), FALSE, NULL);

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x5d1 - ox, 0xf9 - oy);
            cWriter.DrawText("\x8a\xcd\x92\xb7", FALSE, NULL);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x641 - ox, 0xf9 - oy);
            if (((int)(((const CMobileShip*)(self->m_p98))->GetFleetID())) == fn_1401aba90()) {
                CPerson* pCap = (CPerson*)((void*)(((const CShipObject*)(self->m_p98))->GetShip()->GetCaptain()));
                if (pCap) {
                    cWriter.DrawText(pCap->GetFirstName(), FALSE, NULL);
                } else {
                    cWriter.DrawText(" \x81| ", FALSE, NULL);
                }
            } else {
                cWriter.DrawText(" \x81| ", FALSE, NULL);
            }

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x5d1 - ox, 0x127 - oy);
            cWriter.DrawText("\x95\x90\x91\x95", FALSE, NULL);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x641 - ox, 0x127 - oy);
            if (((const CMobileShip*)(self->m_p98))->IsNormalShip()) {
                int nGunType = ((CMobileShip*)self->m_p98)->GetGunType();
                if (nGunType != 7) {
                    cWriter.DrawText(GetFixGun(nGunType)->GetName(), FALSE, NULL);
                } else {
                    cWriter.DrawText(" \x81| ", FALSE, NULL);
                }
            } else {
                cWriter.DrawText(" \x81| ", FALSE, NULL);
            }

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x5d1 - ox, 0x153 - oy);
            cWriter.DrawText("\x91\xcf\x8bv\x97\xcd", FALSE, NULL);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x641 - ox, 0x153 - oy);
            cWriter.DrawText(((const char*)(LongToString(*(int*)(self->m_dataA0 + 0x00)))), FALSE, NULL);

            RECT rcSrc = self->m_pSurfD0->GetRect();
            int nBarW = (rcSrc.right - rcSrc.left) * (*(int*)(self->m_dataA0 + 0x00)) / ((const CShipBase*)(self->m_p98))->GetMaxDurability();
            if (nBarW > 0) {
                Ocean_SetRectValues(*(&rc), 0x5df - ox, 0x184 - oy, 0x5df - ox + nBarW, 0x184 - oy + (rcSrc.bottom - rcSrc.top));
                rcSrc.right = rcSrc.left + nBarW;
                int nThird = ((const CShipBase*)(self->m_p98))->GetMaxDurability() / 3;
                if (*(int*)(self->m_dataA0 + 0x00) > nThird * 2) {
                    ((CSurface*)(self))->CopyFrom(self->m_pSurfD0, &rc, &rcSrc);
                } else if (*(int*)(self->m_dataA0 + 0x00) > nThird) {
                    ((CSurface*)(self))->CopyFrom(self->m_pSurfD8, &rc, &rcSrc);
                } else {
                    ((CSurface*)(self))->CopyFrom(self->m_pSurfE0, &rc, &rcSrc);
                }
            }

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            cWriter.SetRect(MakeRectLTRB(0x616 - ox, 0x1a7 - oy, 0x67e - ox, 0x1c1 - oy));
            cWriter.DrawTextCenter("\x90\x85\x95v", FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
            cWriter.InitArea();
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x698 - ox, 0x1a5 - oy);
            if (((const CMobileShip*)(self->m_p98))->IsNormalShip()) {
                cWriter.Printf("%4d", *(int*)(self->m_dataA0 + 0x04));
            } else {
                cWriter.DrawText(" \x81| ", FALSE, NULL);
            }

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            cWriter.SetRect(MakeRectLTRB(0x616 - ox, 0x1d5 - oy, 0x67e - ox, 0x1ef - oy));
            cWriter.DrawTextCenter("\x94\xe6\x98J", FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
            cWriter.InitArea();
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x698 - ox, 0x1d3 - oy);
            if (!self->m_p98 || ((const CMobileShip*)(self->m_p98))->IsNormalShip()) {
                if (self->m_pad94 == 100) {
                    cWriter.SetTextColor(0xff0000ff);
                }
                cWriter.Printf("%4d", self->m_pad94);
            } else {
                cWriter.DrawText(" \x81| ", FALSE, NULL);
            }
        } else {
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
            cWriter.SetTextColor(0xffeaeaea);
            rc = MakeRectWH(0x5d8 - ox, 0x87 - oy, 0x136, 0x20);
            cWriter.SetRect(rc);
            CMobileShip* pFlag = (CMobileShip*)((CFleet*)(CFleet*)(fn_1401aba10()))->GetMobileShip(0);
            if (pFlag) {
                cWriter.DrawTextCenter(pFlag->GetName(), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
            }
            cWriter.InitArea();

            if (*(int*)(self->m_dataA0 + 0x10)) {
                cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
                cWriter.SetTextColor(0xff191919);
                if (*(int*)(self->m_dataA0 + 0x18) != 0) {
                    ((CTextArea*)&cWriter)->SetPosXY(0x5ec - ox, 0xd7 - oy);
                    cWriter.Printf(*(int*)(self->m_dataA0 + 0x18) < 0 ? "\x96k" : "\x93\xec");
                }
                if (*(int*)(self->m_dataA0 + 0x14) != 0) {
                    ((CTextArea*)&cWriter)->SetPosXY(0x677 - ox, 0xd7 - oy);
                    cWriter.Printf(*(int*)(self->m_dataA0 + 0x14) < 0 ? "\x90\xbc" : "\x93\x8c");
                }
                cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
                cWriter.SetTextColor(0xffeaeaea);
                ((CTextArea*)&cWriter)->SetPosXY(0x61a - ox, 0xd8 - oy);
                cWriter.Printf("%3d", abs(*(int*)(self->m_dataA0 + 0x18)));
                ((CTextArea*)&cWriter)->SetPosXY(0x6a5 - ox, 0xd8 - oy);
                cWriter.Printf("%3d", abs(*(int*)(self->m_dataA0 + 0x14)));
            } else {
                cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x10, 0x20 });
                cWriter.SetTextColor(0xffeaeaea);
                ((CTextArea*)&cWriter)->SetPosXY(0x61b - ox, 0xd8 - oy);
                cWriter.Printf("???");
                ((CTextArea*)&cWriter)->SetPosXY(0x6a6 - ox, 0xd8 - oy);
                cWriter.Printf("???");
            }

            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0x0d, 0x1a });
            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x62f - ox, 0x114 - oy);
            cWriter.DrawText(GetSupplyName(1), FALSE, NULL);
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x694 - ox, 0x114 - oy);
            cWriter.Printf("%4d", *(int*)(self->m_dataA0 + 0x20));

            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x63c - ox, 0x150 - oy);
            cWriter.DrawText(GetSupplyName(0), FALSE, NULL);
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x694 - ox, 0x150 - oy);
            cWriter.Printf("%4d", *(int*)(self->m_dataA0 + 0x24));

            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x62f - ox, 0x18c - oy);
            cWriter.DrawText("\x90\x85\x95v", FALSE, NULL);
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x694 - ox, 0x18c - oy);
            cWriter.Printf("%4d", *(int*)(self->m_dataA0 + 0x28));

            cWriter.SetTextColor(0xffeaeaea);
            ((CTextArea*)&cWriter)->SetPosXY(0x62f - ox, 0x1c8 - oy);
            cWriter.DrawText("\x94\xe6\x98J", FALSE, NULL);
            cWriter.SetTextColor(0xff191919);
            ((CTextArea*)&cWriter)->SetPosXY(0x694 - ox, 0x1c8 - oy);
            if (!self->m_p98 || ((const CMobileShip*)(self->m_p98))->IsNormalShip()) {
                if (self->m_pad94 == 100) {
                    cWriter.SetTextColor(0xff0000ff);
                }
                cWriter.Printf("%4d", self->m_pad94);
                if (self->m_pad94 == 100) {
                    cWriter.SetTextColor(0xff191919);
                }
            } else {
                cWriter.Printf(" \x81| ");
            }
        }
    }
    return self->m_n90;
}

// [616]
// FUNCTION: DK4HD 0x1401c19d0
void fn_1401c19d0(void* self) {
    int nAbs;
    int i;
    POINT ptNewTopLeftChip;
    SPoint posTopLeft = ((CFleet*)(fn_1401aba10()))->GetPos();
    posTopLeft.x -= 0xc4;
    posTopLeft.y -= 0xc0;
    if (posTopLeft.x < 0) {
        posTopLeft.x += 0x9c40;
    }
    fn_1401b7030(&ptNewTopLeftChip, posTopLeft.x / 16, posTopLeft.y / 16);
    if (*(int*)((uint8_t*)self + 0x30) != ptNewTopLeftChip.x || *(int*)((uint8_t*)self + 0x34) != ptNewTopLeftChip.y) {
        POINT vector = fn_1401ad370((const POINT*)(&(ptNewTopLeftChip)), (const POINT*)(&(*(const POINT*)((uint8_t*)self + 0x30))));
        *(POINT*)((uint8_t*)self + 0x30) = ptNewTopLeftChip;
        SIZE ptSize = ((CSurfaceBase*)(*(void**)((uint8_t*)self + 8)))->GetSize();
        POINT ptDest;
        POINT ptChip;
        if (AbsCrt(vector.x * 16 * 2) >= ptSize.cx || AbsCrt(vector.y * 16 * 2) >= ptSize.cy) {
            for (ptDest.y = 0, ptChip.y = *(int*)((uint8_t*)self + 0x34); ptDest.y < ptSize.cy; ptDest.y += 0x20, ++ptChip.y) {
                for (ptDest.x = 0, ptChip.x = *(int*)((uint8_t*)self + 0x30); ptDest.x < ptSize.cx; ptDest.x += 0x20, ++ptChip.x) {
                    if (ptChip.x >= 0x9c4) {
                        ptChip.x -= 0x9c4;
                    }
                    if (ptChip.y >= 0x4e2) {
                        ptChip.y -= 0x4e2;
                    }
                    fn_1401a8a80((CLandTextureSurface*)(self), (const POINT*)(&(ptDest)), (const POINT*)(&(ptChip)));
                }
            }
        } else {
            fn_1401b4990((CLandTextureSurface*)self, &vector);
            if (vector.x != 0) {
                nAbs = AbsCrt(vector.x);
                if (vector.x > 0) {
                    ptDest.x = 0;
                    ptChip.x = *(int*)((uint8_t*)self + 0x30);
                } else {
                    ptDest.x = ptSize.cx - nAbs * 16 * 2;
                    ptChip.x = *(int*)((uint8_t*)self + 0x30) + ptSize.cx / 32 - nAbs;
                }
                if (ptChip.x >= 0x9c4) {
                    ptChip.x -= 0x9c4;
                } else if (ptChip.x < 0) {
                    ptChip.x += 0x9c4;
                }
                for (i = 0; i < nAbs; ++i, ptDest.x += 0x20, ++ptChip.x) {
                    for (ptDest.y = 0, ptChip.y = *(int*)((uint8_t*)self + 0x34); ptDest.y < ptSize.cy; ptDest.y += 0x20, ++ptChip.y) {
                        if (ptChip.y >= 0x4e2) {
                            ptChip.y -= 0x4e2;
                        } else if (ptChip.y < 0) {
                            ptChip.y += 0x4e2;
                        }
                        fn_1401a8a80((CLandTextureSurface*)(self), (const POINT*)(&(ptDest)), (const POINT*)(&(ptChip)));
                    }
                }
            }
            if (vector.y != 0) {
                nAbs = AbsCrt(vector.y);
                if (vector.y > 0) {
                    ptDest.y = 0;
                    ptChip.y = *(int*)((uint8_t*)self + 0x34);
                } else {
                    ptDest.y = ptSize.cy - nAbs * 16 * 2;
                    ptChip.y = *(int*)((uint8_t*)self + 0x34) + ptSize.cy / 32 - nAbs;
                }
                if (ptChip.y >= 0x4e2) {
                    ptChip.y -= 0x4e2;
                } else if (ptChip.y < 0) {
                    ptChip.y += 0x4e2;
                }
                for (i = 0; i < nAbs; ++i, ptDest.y += 0x20, ++ptChip.y) {
                    for (ptDest.x = 0, ptChip.x = *(int*)((uint8_t*)self + 0x30); ptDest.x < ptSize.cx; ptDest.x += 0x20, ++ptChip.x) {
                        if (ptChip.x >= 0x9c4) {
                            ptChip.x -= 0x9c4;
                        } else if (ptChip.x < 0) {
                            ptChip.x += 0x9c4;
                        }
                        fn_1401a8a80((CLandTextureSurface*)(self), (const POINT*)(&(ptDest)), (const POINT*)(&(ptChip)));
                    }
                }
            }
        }
    }
}

// [617]
// FUNCTION: DK4HD 0x1401c2170
void fn_1401c2170(CMapSolidSprite* self) {
    RECT rcDest = { 0, 0, 0x3c0, 0x200 };
    RECT rcSrc;
    if (self->m_p48) {
        fn_1401c27e0(self->m_p48);
        fn_1401aa060((COceanTextureSurface*)(self->m_p48), &rcSrc, &rcDest);
        fn_1401ab000((CSurface*)(self->m_p40), (CSurfaceBase*)(self->m_p48), &rcDest, &rcSrc);
    }
    if (self->m_p78) {
        fn_1401a2150((CShipSprite*)(self->m_p78), (CSurfaceBase*)(self->m_p40), &rcDest);
    }
    if (self->m_p70) {
        fn_1401a2150((CShipSprite*)(self->m_p70), (CSurfaceBase*)(self->m_p40), &rcDest);
    }
    fn_1401c19d0(self->m_p50);
    fn_1401a9e70((CLandTextureSurface*)(self->m_p50), &rcSrc, &rcDest);
    fn_1401ab000((CSurface*)(self->m_p40), (CSurfaceBase*)(fn_1401ad170((const void*)(self->m_p50))), &rcDest, &rcSrc);
    fn_1401b8940(self);
    fn_1401b9b20(self);
    ((CTexture*)self->m_p40)->IsTextureReady();
    self->Invalidate();
}

// [618]
// FUNCTION: DK4HD 0x1401c23e0
void fn_1401c23e0(CMapView* self) {
    fn_1401c2b40((CSkySprite*)self->m_pB0, (C3DMapData*)self->m_p98);
    if (self->m_pA0) {
        fn_1401c2170((CMapSolidSprite*)self->m_pA0);
    }
    fn_1401befa0((CDrawShipManager*)self->m_pD0);
    fn_1401bf0e0((CEffectSprite*)self->m_pC8);
    fn_1401b9880(self);
}

// [619]
// FUNCTION: DK4HD 0x1401c2490
void fn_1401c2490(void* self) {
    CAngle cCurrentAngle(0);
    int iCurrentVelocity;
    ((const CWorldData*)(((void*)(GetWorldData()))))->GetStream(&cCurrentAngle, &iCurrentVelocity);
    CFleet* pFleet = (CFleet*)((CFleet*)(fn_1401aba10()));
    if (pFleet && pFleet->IsValid()) {
        SPoint posPlayerFleet = pFleet->GetPos();
        POINT sVector = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)((const POINT*)((uint8_t*)self + 0x90))), (*(const SPoint2D*)(&posPlayerFleet))))));
        *(int*)((uint8_t*)self + 0x98) += sVector.x * 0x80;
        *(int*)((uint8_t*)self + 0x9c) += sVector.y * 0x80;
        *(POINT*)((uint8_t*)self + 0x90) = *(const POINT*)&posPlayerFleet;
    }
    *(int*)((uint8_t*)self + 0x98) -= cCurrentAngle.Sin256() * iCurrentVelocity * 0x80 / 0x1000;
    *(int*)((uint8_t*)self + 0x9c) += cCurrentAngle.Cos256() * iCurrentVelocity * 0x80 / 0x1000;
    while (*(int*)((uint8_t*)self + 0x98) >= 0x10000) {
        *(int*)((uint8_t*)self + 0x98) -= 0x10000;
    }
    while (*(int*)((uint8_t*)self + 0x98) < 0) {
        *(int*)((uint8_t*)self + 0x98) += 0x10000;
    }
    while (*(int*)((uint8_t*)self + 0x9c) >= 0x10000) {
        *(int*)((uint8_t*)self + 0x9c) -= 0x10000;
    }
    while (*(int*)((uint8_t*)self + 0x9c) < 0) {
        *(int*)((uint8_t*)self + 0x9c) += 0x10000;
    }
}

// [620]
// FUNCTION: DK4HD 0x1401c27e0
void fn_1401c27e0(void* self) {
    CAngle cCurrentAngle(0);
    int iCurrentVelocity;
    ((const CWorldData*)(((void*)(GetWorldData()))))->GetStream(&cCurrentAngle, &iCurrentVelocity);
    CFleet* pFleet = (CFleet*)((CFleet*)(fn_1401aba10()));
    if (pFleet && pFleet->IsValid()) {
        SPoint posPlayerFleet = pFleet->GetPos();
        POINT sVector = (*(const POINT*)(&(GetCrustDelta((*(const SPoint2D*)((const POINT*)((uint8_t*)self + 0x78))), (*(const SPoint2D*)(&posPlayerFleet))))));
        *(int*)((uint8_t*)self + 0x80) += sVector.x * 0x80 * 2;
        *(int*)((uint8_t*)self + 0x84) += sVector.y * 0x80 * 2;
        *(POINT*)((uint8_t*)self + 0x78) = *(const POINT*)&posPlayerFleet;
    }
    *(int*)((uint8_t*)self + 0x80) -= cCurrentAngle.Sin256() * iCurrentVelocity * 0x80 / 0x1000 * 2;
    *(int*)((uint8_t*)self + 0x84) += cCurrentAngle.Cos256() * iCurrentVelocity * 0x80 / 0x1000 * 2;
    while (*(int*)((uint8_t*)self + 0x80) >= 0x10000) {
        *(int*)((uint8_t*)self + 0x80) -= 0x10000;
    }
    while (*(int*)((uint8_t*)self + 0x80) < 0) {
        *(int*)((uint8_t*)self + 0x80) += 0x10000;
    }
    while (*(int*)((uint8_t*)self + 0x84) >= 0x10000) {
        *(int*)((uint8_t*)self + 0x84) -= 0x10000;
    }
    while (*(int*)((uint8_t*)self + 0x84) < 0) {
        *(int*)((uint8_t*)self + 0x84) += 0x10000;
    }
}

// [621]
// FUNCTION: DK4HD 0x1401c2b40
void fn_1401c2b40(CSkySprite* self, C3DMapData* pMapData) {
    int nSkyIdx = self->m_bNight ? 0x0d : fn_1400f53a0(((void*)(GetWorldData())));
    BOOL bWasNight = (self->m_n44 == 0x0d);
    if (self->m_n44 != nSkyIdx) {
        self->m_n40 = 0x40;
        self->m_n3C = 0;
        self->m_n44 = nSkyIdx;
        switch (nSkyIdx) {
        case 2:
        case 9:
        case 10:
        case 13:
            fn_1401b7380((C3DMapData*)pMapData, 1);
            break;
        case 3:
            fn_1401b7380((C3DMapData*)pMapData, 3);
            break;
        case 7:
        case 8:
            fn_1401b7380((C3DMapData*)pMapData, 2);
            break;
        default:
            fn_1401b7380((C3DMapData*)pMapData, 0);
            break;
        }
        if (((const CSystemData*)(((uint8_t*)&g_SystemData)))->GetMessageSpeed() == 2 || bWasNight || self->m_bNight) {
            if (self->m_p48) {
                delete (CSurface*)self->m_p48;
                self->m_p48 = NULL;
            }
            if (self->m_p50) {
                delete (CSurface*)self->m_p50;
                self->m_p50 = NULL;
            }
        }
        if (!self->m_p48) {
            self->m_p48 = new CSurface();
            ((CSurfaceBase*)((CSurface*)self->m_p48))->LoadFromFile("Sky.DK4", nSkyIdx, 0, 0);
        } else {
            *(int*)&self->m_n60 = 0;
            if (self->m_p50) {
                delete (CSurface*)self->m_p50;
            }
            self->m_p50 = new CSurface();
            ((CSurfaceBase*)((CSurface*)self->m_p50))->LoadFromFile("Sky.DK4", nSkyIdx, 0, 0);
        }
    }
    if (self->m_p50) {
        fn_1401bd740(self);
        fn_1401c3df0((C3DMapData*)pMapData);
    }
    RECT rcSurface = ((CSurface*)self->m_p48)->GetRect();
    if (self->m_n44 == 0x0d) {
        if (self->m_n40 + 0x10 <= (rcSurface.right - GetRectWidth(*(const RECT*)((const uint8_t*)self + 0x28))) * 0x80) {
            self->m_n40 += 0x10;
        }
        int nX = self->m_n40 / 0x80;
        if (self->m_n3C != nX) {
            self->m_n3C = nX;
        }
    }
    int nBottom = fn_1401ad190((const C3DMapData*)(pMapData));
    if (*(int*)((uint8_t*)self + 0x34) != nBottom) {
        *(int*)((uint8_t*)self + 0x34) = nBottom;
    }
    self->Invalidate();
}

// [622]
// FUNCTION: DK4HD 0x1401c3280
void fn_1401c3280(COceanScene* self) {
    for (EBattleGun eBattleGun = (EBattleGun)0; eBattleGun < 0x15; ++eBattleGun) {
        void* pGun = ((void*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetBattleGun(eBattleGun)));
        if (((const CBattleGun*)(pGun))->IsActive()) {
            if (((const CBattleGun*)(pGun))->CanFire()) {
                if (fn_1401a72d0(pGun)) {
                    ((CBattleGun*)(pGun))->ResetReload();
                    if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(5)) {
                        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(5, 2, 1, 0.0f);
                    }
                }
            } else {
                ((CBattleGun*)(pGun))->Update();
            }
        }
    }
    for (EShell eShell = (EShell)0; eShell < 0x64; ++eShell) {
        void* pShell = ((void*)(fn_1401ac820(((void*)(GetMobileShipElement())), eShell)));
        ((CShell*)(pShell))->Update();
        if (((const CShell*)(pShell))->IsValidShell() && fn_1401ae590((const void*)(pShell))) {
            CTown* pHitTown = ((CTown*)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetBattleTown()));
            CMobileShip* pHitShip = NULL;
            unsigned int nMinDistSq = 0x240;
            if (pHitTown) {
                SPoint posTown = pHitTown->GetPos();
                int nSize = (((const CTown*)(pHitTown))->IsCapital() == 1) ? 0x30 : 0x20;
                posTown.x += nSize / 2;
                posTown.y += nSize / 2;
                unsigned int nDistSq = ((unsigned int)(VecWorldLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CCrustPos*)&posTown)->GetWorldPos())), (*(const SPoint2D*)(fn_1401ab0e0(pShell))))))))))));
                if (nDistSq > nMinDistSq) {
                    pHitTown = NULL;
                } else {
                    nMinDistSq = nDistSq;
                }
            }
            for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
                CMobileShip* pShip = ((CMobileShip*)(((CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetMobileShip((EMobileShip)(eMobileShip))));
                if (pShip && ((const CMobileShip*)(pShip))->IsActive()) {
                    unsigned int nHitRadSq = fn_1401aac30(pShip);
                    unsigned int nDistSq = ((unsigned int)(VecWorldLengthSq((*(const SPoint2D*)(&(*(const POINT*)(&(GetWorldDelta((*(const SPoint2D*)(&((const CMobileShip*)pShip)->GetMicroPos())), (*(const SPoint2D*)(fn_1401ab0e0(pShell))))))))))));
                    if (nDistSq <= nHitRadSq && nHitRadSq <= nMinDistSq) {
                        nMinDistSq = nHitRadSq;
                        pHitShip = pShip;
                        pHitTown = NULL;
                    }
                }
            }
            if (pHitTown) {
                int nArm = ((const CTown*)(pHitTown))->GetDevelop((ETownDevelop)(1));
                if (nArm > 0) {
                    int nDmg = DeckMinInt(fn_1401a9990(pShell), nArm);
                    ((CTown*)(pHitTown))->SubArmament(nDmg);
                    fn_1401b8e50((CMapView*)self->m_pB0, nDmg);
                }
            } else if (pHitShip) {
                if (pHitShip->GetDurability() > 0) {
                    int nDmg = DeckMinInt(fn_1401a9990(pShell), pHitShip->GetDurability());
                    ((CShipObject*)pHitShip)->SubDurability(nDmg);
                    fn_1401b71c0((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(pHitShip))->GetID())), nDmg);
                    if (pHitShip->GetDurability() == 0) {
                        if (fn_14019d720(self, (CMobileShip*)(pHitShip), (CMobileShip*)(((void*)(((const CShell*)(pShell))->GetMobileShip()))))) {
                            return;
                        }
                    } else if (((const CMobileShip*)(pHitShip))->IsNormalShip()) {
                        void* pMF = ((void*)(((const CMobileShip*)(pHitShip))->GetMobileFleet()));
                        void* pFleet = ((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
                        (void)pFleet;
                        if (pHitShip->GetCrew() > 0) {
                            int nCrewLoss = DeckMinInt(GetCrtRandMod(6), pHitShip->GetCrew() - 1);
                            if (nCrewLoss > 0) {
                                ((CShipObject*)pHitShip)->SubCrew(nCrewLoss);
                                fn_1401b7070((CMapView*)self->m_pB0, ((int)(((const CMobileShip*)(pHitShip))->GetID())), nCrewLoss);
                            }
                            if (((const CShipBase*)(pHitShip))->GetCabinCount(8) >= GetCrtRandMod(100)) {
                                fn_1400feb90(pHitShip, 0);
                                if (((const CMobileShip*)(pHitShip))->IsPlayerSide()) {
                                    fn_1401b9880(self->m_pB0);
                                    ShowPersonMessageTable((CPerson*)(((void*)(((const CMobileShip*)(pHitShip))->GetPostPerson(9)))), (const int*)(&p3_msg_140560018));
                                }
                            }
                            if (((int)(((const CMobileShip*)(pHitShip))->GetID())) == ((int)(((const CFleet*)(fn_1401aba10()))->GetMobileShipID(0)))) {
                                fn_1401b3420(self);
                            }
                        }
                    }
                }
            } else {
                if (!((CSound*)(((uint8_t*)&g_Sound)))->IsSePlaying(0x18)) {
                    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x18, 2, 1, 0.0f);
                }
            }
            if (((COceanMapData*)((COceanMapData*)((uint8_t*)self + 0x88)))->IsLandPos((*(const POINT*)(&(((const SWorldPos*)fn_1401ab0e0(pShell))->ToCrustPos()))))) {
                ((CShell*)(pShell))->Clear();
            }
        }
    }
}

// [623]
// FUNCTION: DK4HD 0x1401c3b60
void fn_1401c3b60(CShipSurfaceManager* self, COceanScene* pScene) {
    switch (fn_1401aa8f0((const void*)(pScene))) {
    case 1:
        self->m_dwColor = fn_1401b38f0(0xbf, 0xbf, 0xbf);
        break;
    case 3:
        self->m_dwColor = fn_1401b38f0(0xdf, 0xdf, 0xdf);
        break;
    default:
        self->m_dwColor = 0xffffff;
        break;
    }
}

// [624]
// FUNCTION: DK4HD 0x1401c3c10
BOOL fn_1401c3c10(CDamageDisplay* self) {
    if (self->m_n08 > 0) {
        --self->m_n08;
        if (self->m_n08 == 0) {
            self->m_n0C = 0;
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

// [625]
// FUNCTION: DK4HD 0x1401c3c70
BOOL fn_1401c3c70(CDrawShipManager* self) {
    BOOL bUpdated = FALSE;
    for (EMobileShip eMobileShip = (EMobileShip)0; eMobileShip < 0x14; ++eMobileShip) {
        bUpdated |= fn_1401c3d50(&self->m_aShipInfo[eMobileShip]);
    }
    return fn_1401c3f70(self) || bUpdated;
}

// [626]
// FUNCTION: DK4HD 0x1401c3d50
BOOL fn_1401c3d50(CMobileShipInfo* self) {
    BOOL b1 = fn_1401c3c10(&self->m_aDamage[1]);
    return fn_1401c3c10(&self->m_aDamage[0]) || b1;
}

// [627]
// FUNCTION: DK4HD 0x1401c3df0
void fn_1401c3df0(C3DMapData* self) {
    ++self->m_nSeaFade;
}

// [628]
// FUNCTION: DK4HD 0x1401c3e10
void fn_1401c3e10(CSkySprite* self, int nDx) {
    RECT rcSurface = ((CSurface*)self->m_p48)->GetRect();
    if (self->m_n44 != 0x0d) {
        self->m_n40 -= nDx / 0x20;
        if (self->m_n40 >= rcSurface.right * 0x80) {
            self->m_n40 -= rcSurface.right * 0x80;
        } else if (self->m_n40 < 0) {
            self->m_n40 += rcSurface.right * 0x80;
        }
        int nX = self->m_n40 / 0x80;
        if (self->m_n3C != nX) {
            self->m_n3C = nX;
        }
    }
}

// [629]
// FUNCTION: DK4HD 0x1401c3f70
BOOL fn_1401c3f70(CDrawShipManager* self) {
    return fn_1401c3c10(&self->m_DamageDisplay);
}

// [630]
// FUNCTION: DK4HD 0x1401c3fc0
void fn_1401c3fc0(CShipStateSprite* self) {
    CAngle cWindAngle(0);
    int iWindPower;
    if (((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather())) != 0x18) {
        ((const CWorldData*)(((void*)(GetWorldData()))))->GetWind(&cWindAngle, &iWindPower);
    } else {
        cWindAngle = self->m_cWindAngle;
        iWindPower = 0;
    }
    self->m_cWindAngle = cWindAngle;
    self->m_nWindVel = iWindPower;
    if (iWindPower > 0) {
        *(int*)(self->m_data48 + 0) += cWindAngle.Sin256() * iWindPower / 0x80;
        *(int*)(self->m_data48 + 4) -= cWindAngle.Cos256() * iWindPower / 0x80;
        SIZE ptSize = GetRectSize(*(const RECT*)((const uint8_t*)self + 0x28));
        if (*(int*)(self->m_data48 + 0) < ((const RECT*)((const uint8_t*)self + 0x28))->left) {
            *(int*)(self->m_data48 + 0) += ptSize.cx;
            *(int*)(self->m_data48 + 4) = GetCrtRandMod(ptSize.cy) + ((const RECT*)((const uint8_t*)self + 0x28))->top;
        } else if (*(int*)(self->m_data48 + 0) >= ((const RECT*)((const uint8_t*)self + 0x28))->right) {
            *(int*)(self->m_data48 + 0) -= ptSize.cx;
            *(int*)(self->m_data48 + 4) = GetCrtRandMod(ptSize.cy) + ((const RECT*)((const uint8_t*)self + 0x28))->top;
        }
        if (*(int*)(self->m_data48 + 4) < ((const RECT*)((const uint8_t*)self + 0x28))->top) {
            *(int*)(self->m_data48 + 4) += ptSize.cy;
            *(int*)(self->m_data48 + 0) = GetCrtRandMod(ptSize.cx) + ((const RECT*)((const uint8_t*)self + 0x28))->left;
        } else if (*(int*)(self->m_data48 + 4) >= ((const RECT*)((const uint8_t*)self + 0x28))->bottom) {
            *(int*)(self->m_data48 + 4) -= ptSize.cy;
            *(int*)(self->m_data48 + 0) = GetCrtRandMod(ptSize.cx) + ((const RECT*)((const uint8_t*)self + 0x28))->left;
        }
    }
    self->Invalidate();
}

// [631]
// FUNCTION: DK4HD 0x1401c4300
SP3Vec4* fn_1401c4300(SP3Vec4* pOut, const SP3Mat44* pMat, const SP3Vec4* pIn) {
    float x = pMat->_11 * pIn->x + pMat->_21 * pIn->y + pMat->_31 * pIn->z + pMat->_41 * pIn->w;
    float y = pMat->_12 * pIn->x + pMat->_22 * pIn->y + pMat->_32 * pIn->z + pMat->_42 * pIn->w;
    float z = pMat->_13 * pIn->x + pMat->_23 * pIn->y + pMat->_33 * pIn->z + pMat->_43 * pIn->w;
    float w = pMat->_14 * pIn->x + pMat->_24 * pIn->y + pMat->_34 * pIn->z + pMat->_44 * pIn->w;
    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
    pOut->w = w;
    return pOut;
}

// [632]
// FUNCTION: DK4HD 0x1401c4570
void fn_1401c4570() {
}

// [633]
// FUNCTION: DK4HD 0x1401c4580
uint8_t fn_1401c4580(const uint8_t* self) {
    return *self;
}

// [634]
// FUNCTION: DK4HD 0x1401c45a0
void fn_1401c45a0() {
    ShowPostMessageTable(1, (const int*)(&p3_msg_14055f920));
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CShip* pShip = ((CFleet*)(pFleet))->GetShip((EFleetShip)(eFleetShip));
        if (pShip && pShip->IsValid()) {
            int nHalf = fn_1400f4de0(pShip) / 2;
            ((CShip*)(pShip))->SetSupply(0, nHalf);
            ((CShip*)(pShip))->SetSupply(1, nHalf);
        }
    }
}

// [635]
// FUNCTION: DK4HD 0x1401c46a0
void fn_1401c46a0() {
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    int nCurCrew = 0;
    int nMaxCrew = 0;
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CMobileShip* pShip = (CMobileShip*)pFleet->GetMobileShip(eFleetShip);
        if (pShip && pShip->IsValid()) {
            nCurCrew += pShip->GetCrew();
            nMaxCrew += ((const CShipBase*)(pShip))->GetMaxCrew();
        }
    }
    int nAdd = GetCrtRandMod(nMaxCrew - nCurCrew) + 1;
    ShowPostMessageTable(1, (const int*)(&p3_msg_14055f998), ((const char*)(LongToString(nAdd))));
    DivideCrew(nAdd, 0x191);
}

// [636]
// FUNCTION: DK4HD 0x1401c47f0
void fn_1401c47f0() {
    int nMoney = (int)((const CForce*)(((void*)GetPlayerForce())))->GetMoney();
    if (nMoney != 0) {
        int nLoss = GetCrtRandMod(5) + 1;
        if (nLoss > nMoney) {
            nLoss = nMoney;
        }
        ShowPostMessageTable(1, (const int*)(&p3_msg_14055f9c0), ((const char*)(LongToString(nLoss))));
        ((CForce*)(((void*)GetPlayerForce())))->AddMoney(-nLoss);
    }
}

// [637]
// FUNCTION: DK4HD 0x1401c48b0
void fn_1401c48b0() {
    ShowPostMessageTable(1, (const int*)(&p3_msg_14055f970));
    CFleet* pFleet = ((CFleet*)(fn_1401aba10()));
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        CMobileShip* pShip = (CMobileShip*)pFleet->GetMobileShip(eFleetShip);
        if (pShip && pShip->IsValid()) {
            pShip->SetDurability(((const CShipBase*)(pShip))->GetMaxDurability());
        }
    }
}

// [638]
// FUNCTION: DK4HD 0x1401c49a0
void fn_1401c49a0() {
    ShowPostMessageTable(1, (const int*)(&p3_msg_14055f948));
    ((CFleet*)(fn_1401aba10()))->SetFatigue(0);
    switch (((int)(((CPlayerFleetData*)(fn_1401aba50()))->GetWeather()))) {
    case 0:
    case 1:
        ((CPlayerFleetData*)(fn_1401aba50()))->ResetWeather();
        break;
    }
    for (EPerson ePerson = (EPerson)0; ePerson < 0xeb; ++ePerson) {
        CPerson* pPerson = (CPerson*)((void*)(GetPerson(ePerson)));
        if (pPerson && pPerson->IsValid() && ((const CPerson*)(pPerson))->IsInPlayerMainFleet()) {
            ((CPerson*)(pPerson))->SetHP(((const CPerson*)(pPerson))->GetMaxHP());
        }
    }
}

// [639]
// FUNCTION: DK4HD 0x1401c4ac0
uint8_t fn_1401c4ac0(const uint8_t* self) {
    return *self;
}

// [640]
// FUNCTION: DK4HD 0x1401c4ae0
void fn_1401c4ae0(COceanScene* self, int nType) {
    ((CSound*)(((uint8_t*)&g_Sound)))->StopBgm(0);
    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(8, 2, 1, 0.0f);
    fn_1401b9880(self->m_pB0);
    switch (nType) {
    case 0:
        ShowPostMessageTable(1, (const int*)(&p3_msg_14055ff28));
        break;
    case 1:
        ShowPostMessageTable(1, (const int*)(&p3_msg_14055fed8));
        break;
    default:
        ShowPostMessageTable(1, (const int*)(&p3_msg_14055fff0));
        break;
    }
    int iCaptureCrew = 0;
    void* pEnemyFleet = NULL;
    if (nType != 2) {
        fn_1401c4e90(self, &pEnemyFleet, &iCaptureCrew);
    }
    CAfterBattleSituation cAfterBattleSituation(
        (nType != 2) ? 0 : 3,
        GetFleet(((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet())))->GetForceID());
    CCatchedShipArray cCatchedShipArray;
    if (fn_14018a1d0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray, iCaptureCrew)) {
        if (pEnemyFleet) {
            CaptureFleetLoad((CFleet*)(pEnemyFleet));
            fn_1400fcd10(pEnemyFleet);
            CRequest* pReq = ((CRequest*)(GetRequest(0x45)));
            if (pReq->IsValid() && ((int)(((const CRequest*)(pReq))->GetKind())) == 0x0a && !((const CPlayerPerson*)(((void*)Ocean_GetPlayerPerson())))->IsTreasureMapFlag() &&
                ((const CFleet*)(pEnemyFleet))->GetLeaderPersonId() == ((int)(((const CRequest*)(pReq))->GetPirateID()))) {
                ((CPlayerPerson*)(((void*)Ocean_GetPlayerPerson())))->SetTreasureMapFlag(1);
                ((CFleet*)pEnemyFleet)->Dissolve(0);
            }
        }
        fn_140189af0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray);
        fn_14018f540(self, fn_1401a8e00((const void*)(&cAfterBattleSituation)));
    }
    ((CSound*)(((uint8_t*)&g_Sound)))->StopAllSe();
}

// [641]
// FUNCTION: DK4HD 0x1401c4e90
void fn_1401c4e90(COceanScene* self, void** ppEnemyFleet, int* piCaptureCrew) {
    (void)self;
    int nEnemyShipCount = 0;
    BOOL bAllSunk = TRUE;
    BOOL bAllCaptured = TRUE;
    int nCabinSum = 0;
    int nDmgSum = 0;
    int nBountySum = 0;
    CMobileShip* pEnemyFlag = NULL;
    for (EMobileFleet eMobileFleet = (EMobileFleet)1; eMobileFleet < 4; ++eMobileFleet) {
        void* pMF = GetFleetElement()->GetMobileFleet(eMobileFleet);
        if (((SMobileFleet*)pMF)->IsValid() && fn_1400f8b60(pMF)) {
            CFleet* pFleet = (CFleet*)((void*)(GetFleet(((SMobileFleet*)pMF)->GetFleetID())));
            if (pFleet && pFleet->IsValid()) {
                if (((SMobileFleet*)pMF)->GetSide() == 2) {
                    *ppEnemyFleet = pFleet;
                    pEnemyFlag = (CMobileShip*)pFleet->GetMobileShip(0);
                }
                for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                    CMobileShip* pShip = (CMobileShip*)pFleet->GetMobileShip(eFleetShip);
                    if (pShip && pShip->IsValid()) {
                        switch (pShip->GetMode()) {
                        case 4:
                            nCabinSum += ((const CShipBase*)(pShip))->GetCabinCount(9);
                            nDmgSum += ((const CShipBase*)(pShip))->GetMaxDurability() - pShip->GetDurability();
                            *piCaptureCrew += pShip->GetCrew();
                        case 5:
                            if (((const CDk4Game*)(((uint8_t*)&g_Dk4Game)))->GetScenario() == 1) {
                                nBountySum += pShip->GetPrice();
                            }
                            break;
                        }
                        if (((SMobileFleet*)pMF)->GetSide() == 2) {
                            ++nEnemyShipCount;
                            if (pShip->GetMode() != 4) {
                                bAllCaptured = FALSE;
                            }
                            if (pShip->GetMode() != 5) {
                                bAllSunk = FALSE;
                            }
                        }
                    }
                }
            }
        }
    }
    if (nEnemyShipCount == 5 && (bAllSunk || bAllCaptured)) {
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(7, 2, 1, 0.0f);
        PlayDeckCharaAnime();
    }
    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x2f, 2, 1, 0.0f);
    ShowPostMessageTable(1, (const int*)(&p3_msg_1405601a8));
    ((CSound*)(((uint8_t*)&g_Sound)))->StopSe(0x2f, 0);
    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x4b, 2, 1, 0.0f);
    if (nCabinSum > 0) {
        int nFood = nCabinSum * 20 + GetCrtRandMod(10);
        int nWater = nCabinSum * 20 + GetCrtRandMod(10);
        ShowNarrationMessageId(0x13e, ((const char*)(LongToString(nFood))), ((const char*)(LongToString(nWater))));
        ((CFleet*)(CFleet*)(fn_1401aba10()))->SetSupplies(nFood, nWater, 1);
    }
    if (*ppEnemyFleet) {
        void* pEnemyForce = ((CForce*)(((CFleet*)(*ppEnemyFleet))->GetForce()));
        if (pEnemyForce) {
            int nMoney = nDmgSum * 100;
            if (fn_1401aba90() == ((int)(((const CMobileShipElement*)(((void*)(GetMobileShipElement()))))->GetFixedTargetFleet())) && pEnemyFlag && pEnemyFlag->IsValid() && pEnemyFlag->GetMode() == 4) {
                if (!fn_1400f28f0(*ppEnemyFleet)) {
                    nMoney += (int)(((const CForce*)(pEnemyForce))->GetMoney() / 20);
                } else {
                    nMoney += (int)(((const CForce*)(pEnemyForce))->GetMoney() / 50);
                }
            }
            if (nMoney > 0) {
                ShowNarrationMessageId(0x13c, ((const char*)(LongToString(nMoney))));
                ((CForce*)(pEnemyForce))->SubMoney((unsigned int)(nMoney));
                ((CForce*)(((void*)GetPlayerForce())))->AddMoney(nMoney);
            }
        }
    }
    if (nBountySum > 10) {
        nBountySum /= 10;
        ShowNarrationMessageId(0x141, ((const char*)(LongToString(nBountySum))));
        ((CForce*)(((void*)GetPlayerForce())))->AddMoney(nBountySum);
    }
}

// [642]
// FUNCTION: DK4HD 0x1401c5610
void fn_1401c5610(COceanScene* self, CTown* pTown) {
    ((CSound*)(((uint8_t*)&g_Sound)))->StopBgm(0);
    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x2f, 2, 1, 0.0f);
    ShowPostMessageTable(1, (const int*)(&p3_msg_14055feb0), pTown->GetName());
    ((CSound*)(((uint8_t*)&g_Sound)))->StopSe(0x2f, 0);
    ((CTown*)(pTown))->DecreaseShareByCapture((EForce)(GetPlayerForceIdHelper()));
    CAfterBattleSituation cAfterBattleSituation(0, GetPlayerForceIdHelper());
    CCatchedShipArray cCatchedShipArray;
    if (fn_14018a1d0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray, 0)) {
        fn_140189af0(self, (*(const CAfterBattleSituation*)(&cAfterBattleSituation)), cCatchedShipArray);
        fn_14018f540(self, 0);
    }
}

// [643]
// FUNCTION: DK4HD 0x1401c5800
void fn_1401c5800() {
    void* pPerson1 = ((void*)(GetPerson(0x19)));
    if (((const CPerson*)(pPerson1))->IsInPlayerMainFleet()) {
        void* pPerson2 = ((void*)(GetPerson(0x14)));
        if (((const CPerson*)(pPerson2))->IsInPlayerMainFleet()) {
            CItem* pItem = (CItem*)((void*)(GetItem(4)));
            if (!((const CItem*)(pItem))->IsDiscovered()) {
                COceanStillSprite* pStill = new COceanStillSprite();
                ShowPersonMessageId((CPerson*)(pPerson2), 0x966);
                ShowNarrationMessageId(0x14c);
                ShowHeroMessageTable(p3_msg_140560938);
                ShowNarrationMessageId(0x14c);
                ShowPersonMessageId((CPerson*)(pPerson2), 0x96e);
                fn_140198a60(pStill, ((const CItem*)(pItem))->CreateSurface56());
                ShowHeroMessageTable(p3_msg_140560958);
                ShowPersonMessageId((CPerson*)(pPerson2), 0x976);
                ShowPersonMessageId((CPerson*)(pPerson1), 0x981);
                ShowHeroMessageTable(p3_msg_140560998);
                ShowPersonMessageId((CPerson*)(pPerson1), 0x989);
                ShowPersonMessageId((CPerson*)(pPerson1), 0x98a);
                ShowPersonMessageId((CPerson*)(pPerson2), 0x98b);
                ShowPersonMessageId((CPerson*)(pPerson2), 0x98c);
                fn_14019cbb0(pStill);
                const char* aszMenu[2] = { "\x8e\x94\x82\xa4", "\x8e""E\x82\xb7" };
                if (ShowStringMenu(aszMenu, 2, (const SMenuOption*)(NULL)) == 0) {
                    ShowPersonMessageId((CPerson*)(pPerson1), 0x98d);
                    ShowPersonMessageId((CPerson*)(pPerson2), 0x977);
                    ShowHeroMessageTable(p3_msg_140560978);
                    ShowPersonMessageId((CPerson*)(pPerson2), 0x97f);
                    ShowNarrationMessageId(0x14d);
                    ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x31, 2, 1, 0.0f);
                    ShowItemInfo((int)(4), (const POINT*)(intptr_t)(0), (0x191));
                    ((CItem*)(pItem))->ChangeOwner((EItemOwnerType)0, 6, 0);
                    ((CItem*)(pItem))->Discover();
                } else {
                    ShowPersonMessageId((CPerson*)(pPerson2), 0x980);
                    ShowPersonMessageId((CPerson*)(pPerson1), 0x98e);
                }
                delete pStill;
            }
        }
    }
}

// [644]
// FUNCTION: DK4HD 0x1401c5c00
void fn_1401c5c00() {
    ((CSound*)(((uint8_t*)&g_Sound)))->StopSe(0x1e, 0);
    CItem* pItem = (CItem*)((void*)(GetItem(0x75)));
    if (((CItem*)pItem)->GetOwner().m_eType == 6) {
        ShowPostMessageTable(7, (const int*)(&p3_msg_140560aa8));
        ((CSound*)(((uint8_t*)&g_Sound)))->PlaySe(0x31, 2, 1, 0.0f);
        ShowItemInfo((int)(0x75), (const POINT*)(intptr_t)(0), (0x191));
        ((CItem*)(pItem))->ChangeOwner((EItemOwnerType)0, 6, 0);
        ((CItem*)(pItem))->Discover();
    }
    fn_14018b8f0(100, 0);
}

// [645]
// FUNCTION: DK4HD 0x1401c5d80
SOceanMatrix __vectorcall fn_1401c5d80(SOceanMatrix M1, const SOceanMatrix& M2) {
    SOceanMatrix mResult;
    __m128 vW = M1.r[0];
    __m128 vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[0] = vX;

    vW = M1.r[1];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[1] = vX;

    vW = M1.r[2];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[2] = vX;

    vW = M1.r[3];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[3] = vX;

    return mResult;
}

// [646]
// FUNCTION: DK4HD 0x1401c6900
BOOL fn_1401c6900(COceanScene* self) {
    if (((const CScene*)(self))->GetCurSceneDesc().GetSubType() == 0 && ((const SSceneDesc*)(((const SSceneDesc*)(&(((const CScene*)(self))->GetCurSceneDesc())))))->GetOceanMode() == 1) {
        return TRUE;
    }
    if (((CPlayerFleetData*)(fn_1401aba50()))->TestFlag((EFleetFlag)(0))) {
        return (((int)(((CPlayerFleetData*)(fn_1401aba50()))->FindEmptyCabin((ECabinKind)(0)))) == 0x20);
    }
    return FALSE;
}

// [647]
// FUNCTION: DK4HD 0x1401c69c0
BOOL fn_1401c69c0(CShipSurfaceManager* self, CSurface* pDst, RECT rcDst, RECT rcSrc, int nType, int nDir, int bFlip) {
    rcSrc.top += nDir * 0x80;
    rcSrc.bottom += nDir * 0x80;
    if (bFlip) {
        if (!self->m_apShipB[nType]) {
            self->m_apShipB[nType] = new CSurface();
            if (!((CSurfaceBase*)(self->m_apShipB[nType]))->LoadFromFile("ship.dk4", nType, 1, 0)) {
                return FALSE;
            }
        }
        return ((CSurface*)(pDst))->CopyFrom(self->m_apShipB[nType], &rcDst, &rcSrc);
    } else {
        if (!self->m_apShipA[nType]) {
            self->m_apShipA[nType] = new CSurface();
            if (!((CSurfaceBase*)(self->m_apShipA[nType]))->LoadFromFile("ship.dk4", nType, 0, 0)) {
                return FALSE;
            }
        }
        return ((CSurface*)(pDst))->CopyFrom(self->m_apShipA[nType], &rcDst, &rcSrc);
    }
}

// [648]
// FUNCTION: DK4HD 0x1401c6cd0
SP3Vec4 SP3LVertex::GetPos() const {
    return { x, y, z, 1.0f };
}

