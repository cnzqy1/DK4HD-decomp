#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"

enum ESceneFleet {
    SCENEFLEET_INVALID = 0x46,
};

enum EOceanMode {
    OCEANMODE_NORMAL = 0,
    OCEANMODE_TOWN   = 1,
};

enum ESceneSeaArea {
    SCENESEAAREA_COUNT = 7,
};

enum ESceneTown {
    INVALID_SCENETOWN = 0x62,
};

enum ESceneMapPoint {
    SCENEMAPPOINT_STREET = 0x0D,
};

enum EBattleEndReason {
    BATTLEEND_NONE = 5,
};

enum ESceneChangeReason {
    SCENECHANGE_MAPPOINT_ENTER  = 0,
    SCENECHANGE_MAPPOINT_STREET = 1,
    SCENECHANGE_BATTLE_END      = 2,
    SCENECHANGE_BATTLE_START    = 3,
    SCENECHANGE_NONE            = 4,
};

struct SSceneOption {
    SSceneOption(EBattleEndReason eBattleReason);
    SSceneOption(ESceneChangeReason eSceneReason);

    int GetBattleResult() const;

    int32_t m_eSceneReason;  // +0x00
    int32_t m_eBattleReason; // +0x04
};
static_assert(sizeof(SSceneOption) == 0x08, "SSceneOption size must be 0x08");

struct SSceneDesc {
    SSceneDesc(ESceneFleet eFleet);
    SSceneDesc(EOceanMode eMode);
    SSceneDesc(ESceneSeaArea eSeaArea);
    SSceneDesc(ESceneTown eTown, ESceneMapPoint eMapPoint = SCENEMAPPOINT_STREET);
    SSceneDesc();
    virtual ~SSceneDesc();

    int operator==(const SSceneDesc& rOther) const;

    int GetSceneType() const;          // 0x140093ef0 (DeckCharaAnime.cpp)
    int GetSubType() const;            // 0x140092f50 (DeckCharaAnime.cpp)
    int GetOceanMode() const;          // 0x1400f3550 (Fleet.cpp)
    ESceneTown GetTown() const;
    ESceneMapPoint GetMapPoint() const; // 0x1400a7e90 (DeckRemodel.cpp)
    ESceneFleet GetFleet() const;      // 0x1401a9360 (OceanScene.cpp)
    int GetForce() const;
    int GetMonsterKind() const;
    int GetPerson() const;

    int32_t m_eScene;   // +0x08
    union {             // +0x0C, by m_eScene: 0 ocean, 1 sea area, 2 town
        int32_t m_nSubType;   // ocean: 0 sailing, 1 battle
        int32_t m_eSeaArea;   // sea area
        int32_t m_eTown;      // town
    };
    union {             // +0x10
        int32_t m_nParam0;    // ocean, sailing: EOceanMode
        int32_t m_eFleet;     // ocean, battle: the enemy fleet
        int32_t m_eMapPoint;  // town: the map point
    };
    int32_t m_nParam1;  // +0x14 battle: force (GetForce)
    int32_t m_nParam2;  // +0x18 battle: leader person (GetPerson)
    int32_t m_nParam3;  // +0x1C battle: monster kind (GetMonsterKind)
    int32_t m_bFromEvent;   // +0x20
};
static_assert(sizeof(SSceneDesc) == 0x28, "SSceneDesc size must be 0x28");

class CScene {
public:
    CScene();
    virtual ~CScene();

    virtual void vfunc_08() = 0;
    virtual void OnEnter(int bSame, int bArg) = 0;
    virtual CRect GetDisplayRect() const;
    virtual void OnTick(int nVal);  // 0x1401b4070 (OceanScene.cpp)
    virtual void RestoreBgm();

    void Enter(int bArg);
    int OnSceneStart();
    int ChangeScene(const SSceneDesc& rDesc);
    const SSceneDesc& GetCurSceneDesc() const;
    int RequestSubScene(const SSceneDesc& rDesc, const SSceneOption& rOpt);
    int StartBattle(ESceneFleet eFleet);
    int EnterMapPoint(ESceneMapPoint eMapPoint);
    int EndBattle(EOceanMode eMode, EBattleEndReason eResult);
};
static_assert(sizeof(CScene) == 0x08, "CScene size must be 0x08");
