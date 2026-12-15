#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429f020
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "SceneManager.h"

enum ETownShare {
    TOWNSHARE_MIN = 0,
    NUM_TOWNSHARE = 3,
};

enum EEventFleet : int;
enum EEventTriggerKind : int;
enum EEventTown : int;
enum EEventMapPoint : int;
enum EInfoLevel : int;
enum EForce : int;
enum ESeaArea : int;

struct SEventTriggerParam {
    SEventTriggerParam(EEventFleet eFleet, EEventTriggerKind nTriggerKind);
    SEventTriggerParam(EEventFleet eFleet, int eForce, int ePerson, int nMonster, int eBattleResult);
    SEventTriggerParam(EEventTown nTarget, EEventTriggerKind nTriggerKind);
    SEventTriggerParam(EEventTown nSeaArea, EEventMapPoint eMapPoint);

    int32_t m_n0;
    int32_t m_n1;
    int32_t m_n2;
    int32_t m_n3;
    int32_t m_n4;
    int32_t m_n5;
};
static_assert(sizeof(SEventTriggerParam) == 0x18, "SEventTriggerParam size must be 0x18");

class CEvent {
public:
    SSceneDesc Trigger(const SEventTriggerParam& rTrigger, const SSceneDesc& rSceneDesc);
};

class CDisplayManager {
public:
    CRect GetPrimaryRect();
};

class CSound {
public:
    void StopAllSe();
};

class CDk4Game : public CSceneManager {
public:
    int IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};

class CPerson {
public:
    EInfoLevel GetInfoLevel() const;
    void SetInfoLevel(EInfoLevel nLevel, int bFlag);
};

class CForce {
public:
    CPerson* GetLeader() const;
};

struct FixTownShare {
    uint8_t force;
    uint8_t share;
    EForce GetForce() const;
};

class CTown {
public:
    FixTownShare* GetShareSlot(int eShare);
};

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    void SetFatigue(int nFatigue);
    int GetFatigue() const;
    int GetLastTown() const;
};

class CPlayerFleetData {
public:
    void ResetWeather();
};

struct SMobileFleet {
    uint8_t m_byFleet; // +0x00
    uint8_t m_bySide;  // +0x01
    uint8_t m_byUnk02; // +0x02
    uint8_t m_byUnk03; // +0x03

    int GetFleetID() const; // 0x1400f2100 (Fleet.cpp)
    int IsValid() const;    // 0x1400f88f0 (Fleet.cpp)
};

class CFleetElement {
public:
    struct SMobileFleet* GetMobileFleet(int);      // 0x1400f3360 (Fleet.cpp)
    void ResetPlayerFleetFlags();
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 (CombatCrew.cpp)
    int IsAtSea() const;
    void ClearAtSea();
    CFleet* GetPlayerFleetRaw();

    uint8_t     m_pad00[0x35F0];
    SMobileFleet m_aMobileFleet[4]; // +0x35F0
};

class CMobileShipElement {
public:
    int HasFixedTargetFleet() const;
};

class CWorldData {
public:
    ESeaArea GetCurSeaArea() const;
    void ResetWeather();

    uint8_t m_pad00[0x1C];
    uint8_t m_byWindDir; // +0x1C
    uint8_t m_byWindStrength; // +0x1D
    uint8_t m_pad1E[2];
};

extern void fn_1400eaa70(void*, int);
extern int fn_1400f3110(void*);
extern int fn_1400f9020(void*);
extern void fn_1400eef90(void*);
extern void fn_140101900(void*, int);

class COceanScene : public CScene {
public:
    COceanScene();
    virtual ~COceanScene();
    virtual void vfunc_08();
    virtual void OnEnter(int bSame, int bArg);
    uint8_t m_pad08[0x210];
};
static_assert(sizeof(COceanScene) == 0x218, "COceanScene size must be 0x218");

class CRouteMap {
public:
    virtual ~CRouteMap();
    uint8_t m_pad08[0x108];
};
static_assert(sizeof(CRouteMap) == 0x110, "CRouteMap size must be 0x110");

class CSeaAreaScene : public CRouteMap, public CScene {
public:
    CSeaAreaScene();
    virtual ~CSeaAreaScene();
    virtual void vfunc_08();
    virtual void OnEnter(int bSame, int bArg);
    uint8_t m_pad118[0x10];
};
static_assert(sizeof(CSeaAreaScene) == 0x128, "CSeaAreaScene size must be 0x128");

class CTownScene : public CScene {
public:
    CTownScene();
    virtual ~CTownScene();
    virtual void vfunc_08();
    virtual void OnEnter(int bSame, int bArg);
    uint8_t m_pad08[0x50];
};
static_assert(sizeof(CTownScene) == 0x58, "CTownScene size must be 0x58");

extern CDisplayManager g_DisplayManager;
extern CEvent g_Event;
extern CDk4Game g_Dk4Game;
extern CSound g_Sound;

extern CFleetElement* GetFleetElement();
extern CMobileShipElement* GetMobileShipElement();
extern CWorldData* GetWorldData();
extern CTown* GetTownByID(int eTown);
extern CForce* GetForce(int eForce);

static void OnArriveTown();
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerDeck();

// FUNCTION: DK4HD 0x1401ff620
CSceneManager::CSceneManager()
    : m_curDesc()
    , m_nextDesc() {
    m_pOceanScene = 0;
    m_pSeaAreaScene = 0;
    m_pTownScene = 0;
    m_pCurScene = 0;
}

// FUNCTION: DK4HD 0x1401ff6e0
CSceneManager::~CSceneManager() {
}

// FUNCTION: DK4HD 0x1401ff750
static ETownShare& operator++(ETownShare& e) {
    e = (ETownShare)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401ff7f0
void CSceneManager::CommitSceneChange() {
    if (m_curDesc.GetSceneType() != m_nextDesc.GetSceneType()) {
        switch (m_nextDesc.GetSceneType()) {
        case 0:
            switch (m_curDesc.GetSceneType()) {
            case 2:
                fn_1400eef90(GetPlayerFleet());
            case 1:
                GetFleetElement()->ResetPlayerFleetFlags();
                break;
            }
            break;
        case 1:
            switch (m_curDesc.GetSceneType()) {
            case 2:
                fn_1400eef90(GetPlayerFleet());
                break;
            }
            break;
        case 2:
            switch (m_curDesc.GetSceneType()) {
            case 0:
                GetFleetElement()->ClearAtSea();
                OnArriveTown();
            case 1:
                {
                    fn_1400eaa70(GetPlayerFleet(), m_nextDesc.GetTown());
                    CTown* pTown = GetTownByID(m_nextDesc.GetTown());
                    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
                        FixTownShare* pShare = pTown->GetShareSlot(eTownShare);
                        if (pShare) {
                            CForce* pForce = GetForce(pShare->GetForce());
                            CPerson* pLeader = pForce->GetLeader();
                            if (pLeader) {
                                if (pLeader->GetInfoLevel() <= 0) {
                                    pLeader->SetInfoLevel((EInfoLevel)1, 1);
                                }
                            }
                        }
                    }
                }
                break;
            }
            break;
        }
    }
    SSceneDesc sPrevSceneDesc(m_curDesc);
    m_curDesc = m_nextDesc;
    m_nextDesc = sPrevSceneDesc;
}

// FUNCTION: DK4HD 0x1401ffb60
int CSceneManager::OnSceneStart() {
    SSceneDesc sNextSceneDesc(m_curDesc);
    switch (m_curDesc.GetSceneType()) {
    case 0:
        {
            SEventTriggerParam sEventTrigger((EEventTown)((const CFleet*)GetPlayerFleet())->GetLastTown(), (EEventTriggerKind)6);
            sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
        }
        break;
    case 2:
        {
            SEventTriggerParam sEventTrigger((EEventTown)m_curDesc.GetTown(), (EEventTriggerKind)5);
            sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
        }
        break;
    }
    int bSame = (sNextSceneDesc.GetSceneType() == m_curDesc.GetSceneType()) ? 1 : 0;
    m_curDesc = sNextSceneDesc;
    if (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        return bSame;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401ffe20
int CSceneManager::ChangeScene(const SSceneDesc& rDesc) {
    SSceneDesc sNextSceneDesc(rDesc);
    switch (m_curDesc.GetSceneType()) {
    case 0:
        if (sNextSceneDesc.GetSceneType() == 2) {
            SEventTriggerParam sEventTrigger((EEventTown)sNextSceneDesc.GetTown(), (EEventTriggerKind)4);
            sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
        }
        break;
    }
    if (m_curDesc.GetSceneType() != sNextSceneDesc.GetSceneType()) {
        m_nextDesc = sNextSceneDesc;
        return 1;
    } else {
        m_curDesc = sNextSceneDesc;
        return 0;
    }
}

// FUNCTION: DK4HD 0x140200040
int CSceneManager::Create() {
    m_pOceanScene = new COceanScene();
    m_pSeaAreaScene = new CSeaAreaScene();
    m_pTownScene = new CTownScene();
    InitSceneDesc();
    return 1;
}

// FUNCTION: DK4HD 0x1402001b0
void CSceneManager::Destroy() {
    delete m_pOceanScene;
    m_pOceanScene = 0;
    delete m_pSeaAreaScene;
    m_pSeaAreaScene = 0;
    delete m_pTownScene;
    m_pTownScene = 0;
}

// FUNCTION: DK4HD 0x140200330
int CSceneManager::EnterScene(int bArg) {
    switch (m_curDesc.GetSceneType()) {
    case 0:
        m_pCurScene = m_pOceanScene;
        break;
    case 1:
        m_pCurScene = m_pSeaAreaScene;
        break;
    case 2:
        m_pCurScene = m_pTownScene;
        break;
    default:
        m_pCurScene = 0;
        break;
    }
    m_pCurScene->Enter(bArg);
    g_Sound.StopAllSe();
    return ((const CDk4Game*)&g_Dk4Game)->IsPlaying();
}

// FUNCTION: DK4HD 0x140200470
int SceneMgrByteFromUint8_1(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140200490
int SceneMgrByteFromUint8_2(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1402004b0
int SceneMgrByteFromUint8_3(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1402004d0
int SceneMgrByteFromUint8_4(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1402004f0
static void OnArriveTown() {
    GetPlayerDeck()->ResetWeather();
    CFleet* pFleet = GetPlayerFleet();
    int nFatigue = ((const CFleet*)pFleet)->GetFatigue() * 80 / 100;
    pFleet->SetFatigue(nFatigue);
    GetWorldData()->ResetWeather();
}

// FUNCTION: DK4HD 0x140200570
int SSceneOption::GetBattleResult() const {
    return m_eBattleReason;
}

// FUNCTION: DK4HD 0x140200590
int SSceneDesc::GetForce() const {
    return m_nParam1;
}

// FUNCTION: DK4HD 0x1402005b0
int SSceneDesc::GetMonsterKind() const {
    return m_nParam3;
}

// FUNCTION: DK4HD 0x1402005d0
int SSceneDesc::GetPerson() const {
    return m_nParam2;
}

// FUNCTION: DK4HD 0x1402005f0
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140200630
static CPlayerFleetData* GetPlayerDeck() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140200670
CRect CSceneManager::GetDisplayRect() const {
    if (m_pCurScene) {
        return m_pCurScene->GetDisplayRect();
    } else {
        return g_DisplayManager.GetPrimaryRect();
    }
}

// FUNCTION: DK4HD 0x140200700
void CSceneManager::InitSceneDesc() {
    if (GetFleetElement()->IsAtSea()) {
        if (GetMobileShipElement()->HasFixedTargetFleet()) {
            int nIdx = fn_1400f3110(GetFleetElement());
            if (nIdx != 5) {
                m_curDesc = (ESceneFleet)GetFleetElement()->GetMobileFleet(nIdx)->GetFleetID();
            } else {
                m_curDesc = SCENEFLEET_INVALID;
            }
        } else {
            if (fn_1400f9020(GetPlayerFleet())) {
                m_curDesc = OCEANMODE_TOWN;
            } else {
                m_curDesc = OCEANMODE_NORMAL;
            }
        }
    } else {
        if ((ESceneTown)GetPlayerFleet()->GetTownID() != INVALID_SCENETOWN) {
            m_curDesc = (ESceneTown)GetPlayerFleet()->GetTownID();
        } else {
            m_curDesc = (ESceneSeaArea)GetWorldData()->GetCurSeaArea();
        }
    }
    m_nextDesc = m_curDesc;
}

// FUNCTION: DK4HD 0x1402009c0
int CFleetElement::IsAtSea() const {
    return m_aMobileFleet[0].IsValid();
}

// FUNCTION: DK4HD 0x140200a20
int CSceneManager::RequestSubScene(CScene* pScene, const SSceneDesc& rDesc, const SSceneOption& rOpt) {
    (void)pScene;
    SSceneDesc sNextSceneDesc(rDesc);
    switch (sNextSceneDesc.GetSceneType()) {
    case 0:
        switch (sNextSceneDesc.GetSubType()) {
        case 0:
            if (m_curDesc.GetSubType() == 1 && m_curDesc.GetFleet() != SCENEFLEET_INVALID) {
                SEventTriggerParam sEventTrigger(
                    (EEventFleet)m_curDesc.GetFleet(),
                    m_curDesc.GetForce(),
                    m_curDesc.GetPerson(),
                    m_curDesc.GetMonsterKind(),
                    rOpt.GetBattleResult());
                sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
            }
            break;
        case 1:
            if (sNextSceneDesc.GetFleet() != SCENEFLEET_INVALID) {
                SEventTriggerParam sEventTrigger((EEventFleet)sNextSceneDesc.GetFleet(), (EEventTriggerKind)1);
                sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
            }
            break;
        }
        break;
    case 2:
        if (sNextSceneDesc.GetMapPoint() != SCENEMAPPOINT_STREET) {
            SEventTriggerParam sEventTrigger((EEventTown)((const CFleet*)GetPlayerFleet())->GetLastTown(), (EEventMapPoint)sNextSceneDesc.GetMapPoint());
            sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
        } else {
            SEventTriggerParam sEventTrigger((EEventTown)((const CFleet*)GetPlayerFleet())->GetLastTown(), (EEventTriggerKind)5);
            sNextSceneDesc = g_Event.Trigger(sEventTrigger, sNextSceneDesc);
        }
        break;
    }
    m_curDesc = sNextSceneDesc;
    return ((const CDk4Game*)&g_Dk4Game)->IsPlaying();
}

// FUNCTION: DK4HD 0x140200eb0
void CSceneManager::RestoreBgm() {
    if (m_pCurScene) {
        m_pCurScene->RestoreBgm();
    }
}

// FUNCTION: DK4HD 0x140200f10
void CSceneManager::OnTick(int nVal) {
    if (m_pCurScene) {
        m_pCurScene->OnTick(nVal);
    }
}

// FUNCTION: DK4HD 0x140200f80
void CWorldData::ResetWeather() {
    m_byWindDir = 0x0A;
    m_byWindStrength = 0;
}

// FUNCTION: DK4HD 0x140200fa0
int SceneMgrByteFromUint8_5(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140200fc0
int SceneMgrByteFromUint8_6(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140200fe0
void CFleetElement::ClearAtSea() {
    fn_140101900(this, 0);
}
