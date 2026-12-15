#include "Scene.h"
#include "SceneManager.h"

class CFleet {
public:
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetLeaderPersonId() const;
    int GetFlagshipId() const;
};

class CShip {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual int GetShipTypeID() const; // +0x18
};

class CDisplayManager {
public:
    CRect GetPrimaryRect();
};

class CDk4Game : public CSceneManager {
};

extern CDisplayManager g_DisplayManager;
extern CDk4Game g_Dk4Game;

extern CDk4Game* GetDk4Game();
extern CFleet* GetFleet(int eFleet);
extern CShip* GetShipByID(int eShip);

// FUNCTION: DK4HD 0x1401fea50
CScene::CScene() {
}

// FUNCTION: DK4HD 0x1401fea80
SSceneOption::SSceneOption(EBattleEndReason eBattleReason) {
    m_eSceneReason = SCENECHANGE_NONE;
    m_eBattleReason = eBattleReason;
}

// FUNCTION: DK4HD 0x1401feac0
SSceneOption::SSceneOption(ESceneChangeReason eSceneReason) {
    m_eSceneReason = eSceneReason;
    m_eBattleReason = BATTLEEND_NONE;
}

// FUNCTION: DK4HD 0x1401feb00
SSceneDesc::SSceneDesc(ESceneFleet eFleet) {
    m_eScene = 0;
    m_nSubType = 1;
    m_nParam0 = eFleet;
    m_nParam1 = 0x1A;
    m_nParam2 = 0xEC;
    m_nParam3 = 7;
    m_bFromEvent = 0;
    if (m_nParam0 != SCENEFLEET_INVALID) {
        m_nParam1 = ::GetFleet(m_nParam0)->GetForceID();
        m_nParam2 = ::GetFleet(m_nParam0)->GetLeaderPersonId();
        if (m_nParam2 == 0xC5) {
            int eShip = ::GetFleet(m_nParam0)->GetFlagshipId();
            if (eShip != 0xD0) {
                int eShipType = GetShipByID(eShip)->GetShipTypeID();
                m_nParam3 = eShipType - 0x22;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401fec90
SSceneDesc::SSceneDesc(EOceanMode eMode) {
    m_eScene = 0;
    m_nSubType = 0;
    m_nParam0 = eMode;
    m_bFromEvent = 0;
}

// FUNCTION: DK4HD 0x1401fed00
SSceneDesc::SSceneDesc(ESceneSeaArea eSeaArea) {
    m_eScene = 1;
    m_nSubType = eSeaArea;
    m_bFromEvent = 0;
}

// FUNCTION: DK4HD 0x1401fed60
SSceneDesc::SSceneDesc(ESceneTown eTown, ESceneMapPoint eMapPoint) {
    m_eScene = 2;
    m_nSubType = eTown;
    m_nParam0 = eMapPoint;
    m_bFromEvent = 0;
}

// FUNCTION: DK4HD 0x1401fedd0
SSceneDesc::SSceneDesc() {
    m_eScene = 4;
    m_bFromEvent = 0;
}

// FUNCTION: DK4HD 0x1401fee20
CScene::~CScene() {
}

// FUNCTION: DK4HD 0x1401fee40
SSceneDesc::~SSceneDesc() {
}

// FUNCTION: DK4HD 0x1401fee60
int SSceneDesc::operator==(const SSceneDesc& rOther) const {
    if (m_eScene == rOther.m_eScene) {
        switch (m_eScene) {
        case 0:
            if (m_nSubType == rOther.m_nSubType) {
                switch (m_nSubType) {
                case 0:
                    return (m_nParam0 == rOther.m_nParam0) ? 1 : 0;
                case 1:
                    return (m_nParam0 == rOther.m_nParam0 && m_nParam1 == rOther.m_nParam1) ? 1 : 0;
                default:
                    return 1;
                }
            }
            return 0;
        case 1:
            return (m_nSubType == rOther.m_nSubType) ? 1 : 0;
        case 2:
            return (m_nSubType == rOther.m_nSubType && m_nParam0 == rOther.m_nParam0) ? 1 : 0;
        default:
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401ff0b0
void CScene::Enter(int bArg) {
    int bSame = bArg ? 0 : (GetDk4Game()->m_curDesc == GetDk4Game()->m_nextDesc);
    OnEnter(bSame, bArg);
}

// FUNCTION: DK4HD 0x1401ff160
int CScene::OnSceneStart() {
    return g_Dk4Game.OnSceneStart();
}

// FUNCTION: DK4HD 0x1401ff1a0
int CScene::ChangeScene(const SSceneDesc& rDesc) {
    return g_Dk4Game.ChangeScene(rDesc);
}

// FUNCTION: DK4HD 0x1401ff1f0
CRect CScene::GetDisplayRect() const {
    return g_DisplayManager.GetPrimaryRect();
}

// FUNCTION: DK4HD 0x1401ff240
const SSceneDesc& CScene::GetCurSceneDesc() const {
    return GetDk4Game()->m_curDesc;
}

// FUNCTION: DK4HD 0x1401ff280
int CScene::RequestSubScene(const SSceneDesc& rDesc, const SSceneOption& rOpt) {
    return g_Dk4Game.RequestSubScene(this, rDesc, rOpt);
}

// FUNCTION: DK4HD 0x1401ff2e0
int CScene::StartBattle(ESceneFleet eFleet) {
    SSceneDesc sSceneDesc(eFleet);
    return RequestSubScene(sSceneDesc, SCENECHANGE_BATTLE_START);
}

// FUNCTION: DK4HD 0x1401ff3a0
int CScene::EnterMapPoint(ESceneMapPoint eMapPoint) {
    SSceneDesc sSceneDesc(GetCurSceneDesc().GetTown(), eMapPoint);
    return RequestSubScene(sSceneDesc, (eMapPoint != SCENEMAPPOINT_STREET) ? SCENECHANGE_MAPPOINT_ENTER : SCENECHANGE_MAPPOINT_STREET);
}

// FUNCTION: DK4HD 0x1401ff4a0
int CScene::EndBattle(EOceanMode eMode, EBattleEndReason eResult) {
    SSceneDesc sSceneDesc(eMode);
    if (eResult != BATTLEEND_NONE) {
        return RequestSubScene(sSceneDesc, eResult);
    } else {
        return RequestSubScene(sSceneDesc, SCENECHANGE_BATTLE_END);
    }
}

// FUNCTION: DK4HD 0x1401ff5d0
int SceneByteFromUint8_1(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1401ff5f0
void CScene::RestoreBgm() {
}

// FUNCTION: DK4HD 0x1401ff600
int SceneByteFromUint8_2(const uint8_t& val) {
    return val;
}
