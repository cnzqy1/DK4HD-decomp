#pragma once

#include "RouteMap.h"

// Local CScene declaration: Scene.h currently declares vfunc_08() as void,
// whereas COceanScene (0x1401ac5e0 -> 0) and CSeaAreaScene (0x140214540 -> 1)
// return int. Keep local declaration until Scene.h is reconciled.
enum ESeaAreaSceneMode {
    SEAAREAMODE_COMMAND  = 0,
    SEAAREAMODE_AUTOMOVE = 1,
    SEAAREAMODE_PATROL   = 2,
};

enum EOceanMode {
    OCEANMODE_NORMAL = 0,
    OCEANMODE_TOWN   = 1,
};

enum ESceneTown {
    INVALID_SCENETOWN = 0x62,
};

enum ESceneMapPoint {
    SCENEMAPPOINT_STREET = 0x0D,
};

struct SSceneDesc {
    SSceneDesc(EOceanMode eMode);
    SSceneDesc(ESceneTown eTown, ESceneMapPoint eMapPoint = SCENEMAPPOINT_STREET);
    virtual ~SSceneDesc();

    int GetSeaArea() const; // 0x1402145c0

    int32_t m_eScene;   // +0x08
    int32_t m_nSubType; // +0x0C
    int32_t m_nParam0;  // +0x10
    int32_t m_nParam1;  // +0x14
    int32_t m_nParam2;  // +0x18
    int32_t m_nParam3;  // +0x1C
    int32_t m_bFromEvent;   // +0x20
    int32_t m_pad24;    // +0x24
};
static_assert(sizeof(SSceneDesc) == 0x28, "SSceneDesc size must be 0x28");

class CScene {
public:
    CScene();
    virtual ~CScene();

    virtual int GetSceneType() const = 0;
    virtual void OnEnter(int bSame, int bArg) = 0;
    virtual CRect GetDisplayRect() const;
    virtual void OnTick(int nVal);  // 0x1401b4070 (OceanScene.cpp)
    virtual void RestoreBgm();

    int ChangeScene(const SSceneDesc& rDesc);
    const SSceneDesc& GetCurSceneDesc() const;
};
static_assert(sizeof(CScene) == 0x08, "CScene size must be 0x08");

class CSeaAreaScene : public CRouteMap, public CScene {
public:
    CSeaAreaScene();                                            // 0x140213b10
    virtual ~CSeaAreaScene();                                   // 0x140213bd0

    // CView / CRouteMap overrides
    virtual BOOL OnFunctionKey(EFunctionKey eKey);              // 0x1402146c0
    virtual void UpdateOperator(CGeneralCommandView* pOp);        // 0x140213f60
    virtual BOOL OnStartOcean();                                // 0x140215540
    virtual BOOL OnReturnTown();                                // 0x140214750
    virtual BOOL OnSelectTown(int eTown);                       // 0x140214890

    // CScene overrides
    virtual int GetSceneType() const;                           // 0x140214540
    virtual void OnEnter(int bSame, int bArg);                  // 0x1402140b0
    virtual void OnTick(int nVal);                              // 0x1402155e0

    int CheckAutoMove(int eStartTown, int eDestTown);           // 0x140213d10
    const char* GetModeName();                                  // 0x140214550
    BOOL IsAutoModeActive();                                    // 0x140214670
    void SetMode(int nMode);                                    // 0x140215640
    int UpdateAutoMove();                                       // 0x1402156e0
    void UpdatePatrol();                                        // 0x140215920

    int m_nMode;        // +0x118
    DWORD m_dwLastTick; // +0x11C
    BOOL m_bCancel;     // +0x120
    int m_pad124;       // +0x124
};
static_assert(sizeof(CSeaAreaScene) == 0x128, "CSeaAreaScene size must be 0x128");
static_assert(offsetof(CSeaAreaScene, m_nMode) == 0x118, "CSeaAreaScene::m_nMode");
static_assert(offsetof(CSeaAreaScene, m_dwLastTick) == 0x11C, "CSeaAreaScene::m_dwLastTick");
static_assert(offsetof(CSeaAreaScene, m_bCancel) == 0x120, "CSeaAreaScene::m_bCancel");
