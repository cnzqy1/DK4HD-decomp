#pragma once

#include "SurfaceSpriteView.h"
#include "Town.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// Local CScene / SSceneDesc declarations matching SeaAreaScene.h
// (Scene.h currently declares slot 1 as void, whereas CTownScene returns int = 2).
enum EOceanMode {
    OCEANMODE_NORMAL = 0,
    OCEANMODE_TOWN   = 1,
};

enum ESceneSeaArea {
    TOWN_SCENESEAAREA_MIN = 0,
};

enum ESceneMapPoint {
    TOWN_MAPPOINT_PLAZA    = 0,
    TOWN_MAPPOINT_TRADE    = 1,
    TOWN_MAPPOINT_SHIPYARD = 2,
    TOWN_MAPPOINT_PORT     = 3,
    TOWN_MAPPOINT_BAR      = 4,
    TOWN_MAPPOINT_GUILD    = 5,
    TOWN_MAPPOINT_PALACE   = 6,
    TOWN_MAPPOINT_PALACE2  = 7,
    TOWN_MAPPOINT_INN      = 8,
    TOWN_MAPPOINT_REMAINS0 = 9,
    TOWN_MAPPOINT_REMAINS1 = 10,
    TOWN_MAPPOINT_REMAINS2 = 11,
    TOWN_MAPPOINT_COUNT    = 12,
    SCENEMAPPOINT_STREET   = 13,
};

struct SSceneDesc {
    SSceneDesc(EOceanMode eMode);
    SSceneDesc(ESceneSeaArea eSeaArea);
    virtual ~SSceneDesc();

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

    int OnSceneStart();
    int ChangeScene(const SSceneDesc& rDesc);
    int EnterMapPoint(ESceneMapPoint eMapPoint);
};
static_assert(sizeof(CScene) == 0x08, "CScene size must be 0x08");

struct SGoldRoadAnimFrame {
    int nPattern; // +0x00
    int nWait;    // +0x04
};
static_assert(sizeof(SGoldRoadAnimFrame) == 0x08, "SGoldRoadAnimFrame size must be 0x08");

class CGoldRoadInfoSprite : public CFlatSimpleSprite {
public:
    CGoldRoadInfoSprite();                                        // 0x14026f4a0
    virtual ~CGoldRoadInfoSprite();                               // 0x1402700c0

    virtual BOOL Draw(CRenderTarget* pTarget);                    // 0x140272130

    void Next();                                                  // 0x1402705a0
    void DestroySprites();                                        // 0x140271a80
    BOOL IsAnimFinished() const;                                  // 0x1402721f0
    int GetCount() const;                                         // 0x140272250
    int GetCurIndex() const;                                      // 0x140272270
    void Create(int nPriority);                                   // 0x140272290
    void DrawCurrent();                                           // 0x140272e00
    void UpdateAnim();                                            // 0x140274350
    void DetachAndClear();                                        // 0x140274690

    SGoldRoadAnimFrame m_aFrames[30];     // +0x038..+0x127
    SIZE m_aSizes[5];                     // +0x128..+0x14F
    RECT m_aRects[5];                     // +0x150..+0x19F
    POINT m_aTextPos[8];                  // +0x1A0..+0x1DF
    CSurfaceSprite* m_pHeadSprite;        // +0x1E0
    CSurfaceSprite* m_pBackSprite;        // +0x1E8
    CSurfaceSprite* m_pFrameSprite;       // +0x1F0
    CSurfaceSprite* m_pIconSprite;        // +0x1F8
    CSurfaceSprite* m_pAnimSprite;        // +0x200
    int m_nPriority;                      // +0x208
    int m_anGoldRoadItem[0x69];           // +0x20C..+0x3AF
    int m_nCurIndex;                      // +0x3B0
    int m_nCount;                         // +0x3B4
    BOOL m_bAnimating;                    // +0x3B8
    int m_nAnimFrame;                     // +0x3BC
    int m_nAnimNextTick;                  // +0x3C0
    int m_nAnimTick;                      // +0x3C4
};
static_assert(sizeof(CGoldRoadInfoSprite) == 0x3C8, "CGoldRoadInfoSprite size must be 0x3C8");
static_assert(offsetof(CGoldRoadInfoSprite, m_aFrames) == 0x038, "CGoldRoadInfoSprite::m_aFrames");
static_assert(offsetof(CGoldRoadInfoSprite, m_aSizes) == 0x128, "CGoldRoadInfoSprite::m_aSizes");
static_assert(offsetof(CGoldRoadInfoSprite, m_aRects) == 0x150, "CGoldRoadInfoSprite::m_aRects");
static_assert(offsetof(CGoldRoadInfoSprite, m_aTextPos) == 0x1A0, "CGoldRoadInfoSprite::m_aTextPos");
static_assert(offsetof(CGoldRoadInfoSprite, m_pHeadSprite) == 0x1E0, "CGoldRoadInfoSprite::m_pHeadSprite");
static_assert(offsetof(CGoldRoadInfoSprite, m_nPriority) == 0x208, "CGoldRoadInfoSprite::m_nPriority");
static_assert(offsetof(CGoldRoadInfoSprite, m_nCurIndex) == 0x3B0, "CGoldRoadInfoSprite::m_nCurIndex");
static_assert(offsetof(CGoldRoadInfoSprite, m_nAnimTick) == 0x3C4, "CGoldRoadInfoSprite::m_nAnimTick");

class CMapPointView : public CSurfaceSprite, public CPushButton {
public:
    CMapPointView();                                              // 0x14026fce0
    virtual ~CMapPointView();                                     // 0x140270130

    virtual void Release();                                       // 0x140272030
    virtual void OnOpen();                                        // 0x140272c50
    virtual void OnClose();                                       // 0x140272930
    virtual void OnMouseOver(BOOL bOver);                         // 0x1402729a0
    virtual BOOL OnFocus(BOOL bFocus);                            // 0x1402726a0

    BOOL Create(int eMapPoint, int nPriority, const RECT& rc, intptr_t nId, CView* pParent); // 0x140270750

    int m_eMapPoint;  // +0xA8
    int m_nIconIndex; // +0xAC
};
static_assert(sizeof(CMapPointView) == 0x1C0, "CMapPointView size must be 0x1C0");
static_assert(offsetof(CMapPointView, m_eMapPoint) == 0xA8, "CMapPointView::m_eMapPoint");
static_assert(offsetof(CMapPointView, m_nIconIndex) == 0xAC, "CMapPointView::m_nIconIndex");

class CTownScene;

class CTownSceneView : public CView {
public:
    CTownSceneView();                                             // 0x14026ffb0
    virtual ~CTownSceneView();                                    // 0x1402702e0

    virtual BOOL IsModalBarrier();                                // 0x140272680
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x140272150
    virtual BOOL OnFunctionKey(EFunctionKey eKey);                // 0x1402728a0
    virtual void Release();                                       // 0x1402720d0

    void Close();                                                 // 0x140270620
    BOOL Create(CTownScene* pTownScene);                          // 0x140270910
    void Open();                                                  // 0x140272cb0

    CMapPointView* m_apMapPoints[TOWN_MAPPOINT_COUNT]; // +0x80..+0xDF
    CStandardGraphicalButton* m_apButtons[5];          // +0xE0..+0x107
};
static_assert(sizeof(CTownSceneView) == 0x108, "CTownSceneView size must be 0x108");
static_assert(offsetof(CTownSceneView, m_apMapPoints) == 0x80, "CTownSceneView::m_apMapPoints");
static_assert(offsetof(CTownSceneView, m_apButtons) == 0xE0, "CTownSceneView::m_apButtons");

class CTownScene : public CScene {
public:
    CTownScene();                                                 // 0x14026b750
    virtual ~CTownScene();                                        // 0x14026b840

    virtual int GetSceneType() const;                             // 0x14026ddc0
    virtual void OnEnter(int bSame, int bArg);                    // 0x14026d1c0
    virtual void RestoreBgm();                                    // 0x14026f080

    void PassDays(int nDays);                                     // 0x14026b900
    void ChangeBackground(int nMapPoint);                         // 0x14026b9c0
    void CloseView();                                             // 0x14026bc10
    void CreateView();                                            // 0x14026bcb0
    void DestroyView();                                           // 0x14026c5c0
    void UpdateHomeTownView();                                    // 0x14026cdb0
    void UpdateView();                                            // 0x14026ce60
    void RefreshView();                                           // 0x14026d030
    void LoadBackground(int nMapPoint, const RECT* pDstRect, const RECT* pSrcRect); // 0x14026d100
    int HasPendingGoldRoad();                                     // 0x14026e280
    void TalkGoldRoad();                                          // 0x14026e320
    void ShowGoldRoad();                                          // 0x14026ec20
    int CheckHostile();                                           // 0x14026eeb0
    void OpenView();                                              // 0x14026efc0
    void ResetTownView();                                         // 0x14026f150
    int SelectMapPoint();                                         // 0x14026f230

    CTownSceneView* m_pView;                 // +0x08
    CSurfaceSprite* m_pBgSprite;             // +0x10
    CSurfaceSprite* m_pSprite18;             // +0x18
    CSurfaceSprite* m_pInfoBgSprite;         // +0x20
    CSurfaceSprite* m_pInfoSprite;           // +0x28
    CSurfaceSprite* m_pBottomBarSprite;      // +0x30
    CSurfaceSprite* m_pStatusBarSprite;      // +0x38
    int m_nCurMapPoint;                      // +0x40
    int m_nCurBgIndex;                       // +0x44
    CGoldRoadInfoSprite* m_pGoldRoadSprite;  // +0x48
    BOOL m_bFirstGoldRoad;                   // +0x50
    int m_pad54;                             // +0x54
};
static_assert(sizeof(CTownScene) == 0x58, "CTownScene size must be 0x58");
static_assert(offsetof(CTownScene, m_pView) == 0x08, "CTownScene::m_pView");
static_assert(offsetof(CTownScene, m_pBgSprite) == 0x10, "CTownScene::m_pBgSprite");
static_assert(offsetof(CTownScene, m_pInfoSprite) == 0x28, "CTownScene::m_pInfoSprite");
static_assert(offsetof(CTownScene, m_pBottomBarSprite) == 0x30, "CTownScene::m_pBottomBarSprite");
static_assert(offsetof(CTownScene, m_pStatusBarSprite) == 0x38, "CTownScene::m_pStatusBarSprite");
static_assert(offsetof(CTownScene, m_nCurMapPoint) == 0x40, "CTownScene::m_nCurMapPoint");
static_assert(offsetof(CTownScene, m_nCurBgIndex) == 0x44, "CTownScene::m_nCurBgIndex");
static_assert(offsetof(CTownScene, m_pGoldRoadSprite) == 0x48, "CTownScene::m_pGoldRoadSprite");
static_assert(offsetof(CTownScene, m_bFirstGoldRoad) == 0x50, "CTownScene::m_bFirstGoldRoad");

#pragma warning(pop)

void LoadTownBackground(CSurfaceBase* pSurface, ETown eTown, int nMapPoint,
                        const RECT* pDstRect, const RECT* pSrcRect); // 0x14026dbc0
CTown* GetCurrentTown();                                             // 0x14026dc80
ETown GetCurrentTownID();                                            // 0x14026dce0
