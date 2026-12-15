#pragma once

#include "SurfaceSpriteView.h"
#include "OceanMapData.h"
#include "Base/Texture.h"

#include <xmmintrin.h>

#pragma warning(push)
#pragma warning(disable: 4250) // dominance in virtual inheritance

enum ESceneTown : int;
enum ESceneMapPoint : int;
enum ESceneFleet : int;
enum EOceanMode : int;
enum EBattleEndReason : int;

// Canonical SSceneDesc / CScene declarations (matching Scene.cpp)
struct SSceneDesc {
    SSceneDesc();
    SSceneDesc(ESceneTown eTown, ESceneMapPoint eMapPoint = (ESceneMapPoint)0x0d);
    virtual ~SSceneDesc();
    int GetSubType() const;       // 0x140092f50 (DeckCharaAnime.cpp)
    int GetOceanMode() const;     // 0x1400f3550 (Fleet.cpp)
    ESceneFleet GetFleet() const; // 0x1401a9360 (OceanScene.cpp)
    int32_t m_eScene;   // +0x08
    int32_t m_nSubType; // +0x0C
    int32_t m_nParam0;  // +0x10
    int32_t m_nParam1;  // +0x14
    int32_t m_nParam2;  // +0x18
    int32_t m_nParam3;  // +0x1C
    int32_t m_bFromEvent;   // +0x20
    int32_t m_pad24;    // +0x24
};
static_assert(sizeof(SSceneDesc) == 0x28, "SSceneDesc size");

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
    const SSceneDesc& GetCurSceneDesc() const;
    int StartBattle(ESceneFleet eFleet);
    int EndBattle(EOceanMode eMode, EBattleEndReason eReason);
};
static_assert(sizeof(CScene) == 0x08, "CScene size");

// Forward declarations of external game types
class CFleet;
class CFleetShip;
class CForce;
class CMobileShip;
class CMobileShipElement;
class CPerson;
class CRouteMap;
class CShell;
class CTown;
class CVillage;
class CWorld;
class CWorldData;
class COceanScene;

// Small helper structs used across OceanScene.cpp
struct SOceanFloat2 {
    float x;
    float y;
};
static_assert(sizeof(SOceanFloat2) == 0x08, "SOceanFloat2 size");

struct SOceanMatrixBase {
    __m128 r[4];
    SOceanMatrixBase& operator=(const SOceanMatrixBase& rhs); // 0x140188320
};
static_assert(sizeof(SOceanMatrixBase) == 0x40, "SOceanMatrixBase size");

struct SOceanMatrix : public SOceanMatrixBase {
    SOceanMatrix();                                       // 0x140186b80
    SOceanMatrix& operator=(const SOceanMatrix& rhs);     // 0x1401882d0
    SOceanMatrix& AsBase();                               // 0x1401883f0
};
static_assert(sizeof(SOceanMatrix) == 0x40, "SOceanMatrix size");

struct SSimpleVertex {
    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    DWORD color;   // +0x0C
    float u;       // +0x10
    float v;       // +0x14

    void Set(float fx, float fy, float fz, float fu, float fv, DWORD dwColor); // 0x1401b9a80
};
static_assert(sizeof(SSimpleVertex) == 0x18, "SSimpleVertex size");

class CAngle {
public:
    CAngle();
    CAngle(int nVal);                // 0x140078660
    int Get() const;                 // 0x1400b2b70
    void Set(int nVal);              // 0x1400786e0
    void operator+=(int nDelta);     // 0x1400b2bf0
    int Sin256() const;              // 0x140140c90
    int Cos256() const;              // 0x1401409c0

    void operator++();               // 0x140188850
    void operator--();               // 0x140188870
    CAngle operator+(int nDelta) const; // 0x140188890
    CAngle operator-(int nDelta) const; // 0x1400ea710
    CAngle operator/(int nDiv) const;   // 0x1401888f0
    void operator-=(int nDelta);     // 0x140188950

    uint8_t m_ucAngle;
};
static_assert(sizeof(CAngle) == 0x01, "CAngle size");

class CAfterBattleSituation {
public:
    CAfterBattleSituation(int nA, int nB); // 0x140184df0
    int m_n00;
    int m_n04;
};
static_assert(sizeof(CAfterBattleSituation) == 0x08, "CAfterBattleSituation size");

class CCatchedShipArray {
public:
    CCatchedShipArray(); // 0x140184e30
    int m_aShips[5];     // +0x00..+0x13
    int m_nCount;        // +0x14
};
static_assert(sizeof(CCatchedShipArray) == 0x18, "CCatchedShipArray size");

// Enums with operator++ in OceanScene.cpp ([66..88])
enum EOcSurfA       { OCSURFA_MAX = 2 };     // 0x140188400
enum EBattleGun     { NUM_BATTLEGUN = 0x15 }; // 0x140188430
enum EOcSurfB       { OCSURFB_MAX = 4 };     // 0x140188460
enum EOcSurfC       { OCSURFC_MAX = 4 };     // 0x140188490
enum EOcSurfD       { OCSURFD_MAX = 2 };     // 0x1401884c0
enum EOcSurfE       { OCSURFE_MAX = 3 };     // 0x1401884f0
enum EFleet         { NUM_FLEET = 0x45 };    // 0x140188520
enum EFleetShip     { NUM_FLEETSHIP = 5 };   // 0x140188550
enum EForce         { NUM_FORCE = 0x19 };    // 0x140188580
enum EOcSurfF       { OCSURFF_MAX = 3 };     // 0x1401885b0
enum EOcSurfG       { OCSURFG_MAX = 2 };     // 0x1401885e0
enum EItem          { NUM_ITEM = 0xE7 };     // 0x140188610
enum EMobileFleet { OCMFLEET_MAX = 16 };   // 0x140188640
enum EMobileShip  { NUM_MOBILESHIP = 20 };    // 0x140188670
enum EOcSceneBtn    { OCSCENEBTN_MAX = 16 }; // 0x1401886a0
enum EPerson      { OCPERSON_MAX = 256 };  // 0x1401886d0
enum EShell       { NUM_SHELL = 100 };   // 0x140188700
enum EShipCabin   { OCCABIN_MAX = 24 };    // 0x140188730
enum EShipType      { NUM_SHIPTYPE = 0x27 }; // 0x140188760
enum EOcSurfH       { OCSURFH_MAX = 7 };     // 0x140188790
enum ETown          { NUM_TOWN = 0x61 };     // 0x1401887c0
enum EVillage     { OCVILLAGE_MAX = 256 }; // 0x1401887f0
enum EOcSurfI       { OCSURFI_MAX = 3 };     // 0x140188820

EOcSurfA&       operator++(EOcSurfA& e);       // 0x140188400
static EBattleGun& operator++(EBattleGun& e);  // 0x140188430
EOcSurfB&       operator++(EOcSurfB& e);       // 0x140188460
EOcSurfC&       operator++(EOcSurfC& e);       // 0x140188490
EOcSurfD&       operator++(EOcSurfD& e);       // 0x1401884c0
EOcSurfE&       operator++(EOcSurfE& e);       // 0x1401884f0
static EFleet& operator++(EFleet& e);          // 0x140188520
static EFleetShip& operator++(EFleetShip& e);  // 0x140188550
static EForce& operator++(EForce& e);          // 0x140188580
EOcSurfF&       operator++(EOcSurfF& e);       // 0x1401885b0
EOcSurfG&       operator++(EOcSurfG& e);       // 0x1401885e0
static EItem& operator++(EItem& e);            // 0x140188610
EMobileFleet& operator++(EMobileFleet& e); // 0x140188640
EMobileShip&  operator++(EMobileShip& e);  // 0x140188670
EOcSceneBtn&    operator++(EOcSceneBtn& e);    // 0x1401886a0
EPerson&      operator++(EPerson& e);      // 0x1401886d0
EShell&       operator++(EShell& e);       // 0x140188700
EShipCabin&   operator++(EShipCabin& e);   // 0x140188730
static EShipType& operator++(EShipType& e);    // 0x140188760
EOcSurfH&       operator++(EOcSurfH& e);       // 0x140188790
static ETown& operator++(ETown& e);            // 0x1401887c0
EVillage&     operator++(EVillage& e);     // 0x1401887f0
EOcSurfI&       operator++(EOcSurfI& e);       // 0x140188820

// ============================================================================
// 30 Classes in OceanScene.cpp
// ============================================================================

struct SP3ScanRow {
    int y;
    int h;
    int x0;
    int x1;
};

class C3DMapData {
public:
    C3DMapData(const RECT& rc);                    // 0x140184d00
    virtual ~C3DMapData();                         // 0x140186b90

    void ReleaseTexArray(SMeshDrawParam* pMesh);   // 0x140189930
    RECT GetRect() const;                          // 0x1401ac5a0
    SMeshDrawParam GetMeshParam();                 // 0x1401ad440
    int ProjectPoint(SOceanFloat2* pPt, float* pRhw, float* pScale); // 0x1401af1f0

    uint8_t m_pad08[0x08];       // +0x08
    RECT m_rcView;               // +0x10
    int m_nGridSize;             // +0x20 (= 0x20)
    int m_nSeaColor;             // +0x24 (= 4, none) the sky's sea tint 0..3 (fn_1401b7380, read by fn_1401aa8f0)
    int m_nPrevSeaColor;         // +0x28 (= 4, none) the tint being faded out
    int m_nSeaFade;              // +0x2C the fade's frame count (fn_1401c3df0)
    SSimpleVertex m_aVerts[0x22]; // +0x30..+0x35F
    SMeshDrawParam m_cur;        // +0x360 the sea mesh (fn_1401b5df0)
    SMeshDrawParam m_old;        // +0x3D0 the previous one, released when the next is built
    int m_nRowCount;             // +0x440
    int m_pad444;                // +0x444
    SP3ScanRow* m_pRows;         // +0x448 the visible sea's scanlines (fn_1401b5df0)
};
static_assert(sizeof(C3DMapData) == 0x450, "C3DMapData size");

class CCloudData {
public:
    CCloudData();                                  // 0x140184e50
    virtual ~CCloudData();                         // 0x140186c50

    int m_n08;                   // +0x08
    int m_n0C;                   // +0x0C
    CSurface* m_apSurf[2];       // +0x10
};
static_assert(sizeof(CCloudData) == 0x20, "CCloudData size");

class CDamageDisplay {
public:
    CDamageDisplay();                              // 0x140184ed0
    virtual ~CDamageDisplay();                     // 0x140186c70

    int m_n08;                   // +0x08
    int m_n0C;                   // +0x0C
};
static_assert(sizeof(CDamageDisplay) == 0x10, "CDamageDisplay size");

class CShipSurfaceManager {
public:
    CShipSurfaceManager();                         // 0x1401862c0
    virtual ~CShipSurfaceManager();                // 0x140187680

    CSurface* m_apShipA[0x27];   // +0x008
    CSurface* m_apShipB[0x27];   // +0x140
    CSurface* m_apSurfI1[3];     // +0x278
    CSurface* m_apSurfI2[3];     // +0x290
    CSurface* m_pSurf2A8;        // +0x2A8
    CSurface* m_apSurfC[4];      // +0x2B0
    CSurface* m_apSurfG1[2];     // +0x2D0
    CSurface* m_apSurfG2[2];     // +0x2E0
    CSurface* m_apSurfD[2];      // +0x2F0
    CSurface* m_apSurfE[3];      // +0x300
    CSurface* m_apSurfB[4];      // +0x318
    CSurface* m_apSurfF[3];      // +0x338
    CSurface* m_apSurfH[7];      // +0x350
    CSurface* m_apSurfA[2];      // +0x388
    DWORD m_dwColor;             // +0x398
    int m_pad39C;                // +0x39C
};
static_assert(sizeof(CShipSurfaceManager) == 0x3A0, "CShipSurfaceManager size");

class CMobileShipInfo {
public:
    CMobileShipInfo();                             // 0x140185790
    virtual ~CMobileShipInfo();                    // 0x1401872a0

    void Destroy();                                // 0x14019af90

    CSurface* m_pSurf;           // +0x08
    int m_n10;                   // +0x10
    int m_n14;                   // +0x14
    int m_n18;                   // +0x18
    int m_n1C;                   // +0x1C
    int m_n20;                   // +0x20
    int m_n24;                   // +0x24
    CDamageDisplay m_aDamage[2]; // +0x28
    uint8_t m_data48[0x18];      // +0x48
};
static_assert(sizeof(CMobileShipInfo) == 0x60, "CMobileShipInfo size");

class CShellInfo {
public:
    CShellInfo();                                  // 0x140186100
    virtual ~CShellInfo();                         // 0x1401875c0

    int m_n08;                   // +0x08
    int m_n0C;                   // +0x0C
    uint8_t m_data10[0x18];      // +0x10
};
static_assert(sizeof(CShellInfo) == 0x28, "CShellInfo size");

class CDrawShipManager {
public:
    CDrawShipManager(COceanScene* pScene);         // 0x140184f20
    virtual ~CDrawShipManager();                   // 0x140186c90

    COceanScene* m_pScene;               // +0x0008
    CShipSurfaceManager m_SurfMgr;       // +0x0010
    CMobileShipInfo m_aShipInfo[0x14];   // +0x03B0
    CShellInfo m_aShellInfo[0x64];       // +0x0B30
    CDamageDisplay m_DamageDisplay;      // +0x1AD0
    int m_n1AE0;                         // +0x1AE0
    int m_n1AE4;                         // +0x1AE4
    int m_n1AE8;                         // +0x1AE8
    int m_pad1AEC;                       // +0x1AEC
};
static_assert(sizeof(CDrawShipManager) == 0x1AF0, "CDrawShipManager size");

class CEffectSprite : public CFlatSimpleSprite {
public:
    CEffectSprite();                               // 0x140185050
    virtual ~CEffectSprite();                      // 0x140186d70
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a3fb0

    int m_n38;                   // +0x38
    int m_n3C;                   // +0x3C
    int64_t m_n40;               // +0x40
    void* m_p48;                 // +0x48
    void* m_p50;                 // +0x50
    CCloudData m_aCloud[4];      // +0x58
};
static_assert(sizeof(CEffectSprite) == 0xD8, "CEffectSprite size");

class CInfoSurface : public CSurface {
public:
    CInfoSurface();                                // 0x140185210
    virtual ~CInfoSurface();                       // 0x140186e90
    virtual BOOL Create(const CSize* pSize);       // 0x140194870

    int m_n90;                   // +0x90
    int m_pad94;                 // +0x94
    void* m_p98;                 // +0x98
    uint8_t m_dataA0[0x30];      // +0xA0
    CSurface* m_pSurfD0;         // +0xD0
    CSurface* m_pSurfD8;         // +0xD8
    CSurface* m_pSurfE0;         // +0xE0
    POINT m_ptE8;                // +0xE8
};
static_assert(sizeof(CInfoSurface) == 0xF0, "CInfoSurface size");

class CFrameInfoSprite : public CFlatSimpleSprite {
public:
    CFrameInfoSprite();                            // 0x140185130
    virtual ~CFrameInfoSprite();                   // 0x140186e00
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4330
    virtual void Update();                         // 0x1401a79b0

    CInfoSurface* m_pSurface;    // +0x38
};
static_assert(sizeof(CFrameInfoSprite) == 0x40, "CFrameInfoSprite size");

class CFrameSprite : public CFlatSimpleSprite {
public:
    CFrameSprite();                                // 0x1401851a0
    // implicit ~CFrameSprite()                    // 0x140186e50
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4460

    CSurface* m_pSurface;        // +0x38
};
static_assert(sizeof(CFrameSprite) == 0x40, "CFrameSprite size");

class CIntoBattleView : public CView {
public:
    CIntoBattleView();                             // 0x1401852d0
    // implicit ~CIntoBattleView()                 // 0x140187140
    virtual CView* GetFirstFocusView();            // 0x1401aa460
    virtual BOOL IsModalBarrier();                 // 0x1401aea20
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401a66c0
    virtual CView* GetCancelView();                // 0x1401a88f0
    virtual void Release();                        // 0x14019b4b0

    void* m_p80;                 // +0x80
    void* m_p88;                 // +0x88
};
static_assert(sizeof(CIntoBattleView) == 0x90, "CIntoBattleView size");

class CIntoBattleViewButton : public CPushButton {
public:
    CIntoBattleViewButton(int nParam);             // 0x140185350
    // implicit ~CIntoBattleViewButton()           // 0x140187180 / vbase 0x140188980
    virtual void OnMouseOver(BOOL bOver);          // 0x1401b2a50 (vtordisp 0x1401b2a38)

    int m_nParam;                // +0x10
};
static_assert(sizeof(CIntoBattleViewButton) == 0xD0, "CIntoBattleViewButton size");

class CLandTextureSurface {
public:
    CLandTextureSurface();                         // 0x140185500
    virtual ~CLandTextureSurface();                // 0x1401871d0
    virtual void Destroy();                        // 0x14019b510

    void* m_p08;                 // +0x08
    void* m_p10;                 // +0x10
    int m_n18;                   // +0x18
    int m_pad1C;                 // +0x1C
    void* m_p20;                 // +0x20
    void* m_p28;                 // +0x28
    int m_n30;                   // +0x30
    int m_n34;                   // +0x34
};
static_assert(sizeof(CLandTextureSurface) == 0x38, "CLandTextureSurface size");

class CMapSolidSprite : public CSolidSprite {
public:
    CMapSolidSprite(C3DMapData* pMapData);         // 0x140185580
    virtual ~CMapSolidSprite();                    // 0x1401871f0
    virtual BOOL DrawSolid(CRenderTarget* pTgt);   // 0x1401a09a0

    C3DMapData* m_pMapData;      // +0x38
    void* m_p40;                 // +0x40
    void* m_p48;                 // +0x48
    void* m_p50;                 // +0x50
    void* m_p58;                 // +0x58
    void* m_p60;                 // +0x60
    void* m_p68;                 // +0x68
    void* m_p70;                 // +0x70
    void* m_p78;                 // +0x78
    void* m_p80;                 // +0x80
};
static_assert(sizeof(CMapSolidSprite) == 0x88, "CMapSolidSprite size");

class CMapView : public CRectView {
public:
    CMapView();                                    // 0x140185680
    virtual ~CMapView();                           // 0x140187240
    virtual BOOL CanFocus();                       // 0x1401ae550
    virtual BOOL OnLButtonDown(const POINT& pt);   // 0x1401b2410
    virtual void Release();                        // 0x14019bc60

    void* m_p98;                 // +0x98
    void* m_pA0;                 // +0xA0
    void* m_pA8;                 // +0xA8
    void* m_pB0;                 // +0xB0
    void* m_pB8;                 // +0xB8
    void* m_pC0;                 // +0xC0
    void* m_pC8;                 // +0xC8
    void* m_pD0;                 // +0xD0
};
static_assert(sizeof(CMapView) == 0xD8, "CMapView size");

class COceanStillSprite : public CFlatSimpleSprite {
public:
    COceanStillSprite();                           // 0x140185c10
    // implicit ~COceanStillSprite()               // 0x1401873f0
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4610

    CSurface* m_pSurface;        // +0x38
};
static_assert(sizeof(COceanStillSprite) == 0x40, "COceanStillSprite size");

class COceanSurface : public CSurface {
public:
    COceanSurface();                               // 0x140185c80
    virtual ~COceanSurface();                      // 0x140187430
    virtual BOOL Create(const CSize* pSize);       // 0x140198f00

    int m_n90;                   // +0x90
    int m_n94;                   // +0x94
    int m_n98;                   // +0x98
    int m_n9C;                   // +0x9C
};
static_assert(sizeof(COceanSurface) == 0xA0, "COceanSurface size");

class COceanTextureSurface : public CTextureSurface {
public:
    COceanTextureSurface();                        // 0x140185d20
    virtual ~COceanTextureSurface();               // 0x140187480
    virtual BOOL Create(const CSize* pSize);       // 0x140199350

    int m_n78;                   // +0x78
    int m_n7C;                   // +0x7C
    int m_n80;                   // +0x80
    int m_n84;                   // +0x84
};
static_assert(sizeof(COceanTextureSurface) == 0x88, "COceanTextureSurface size");

class CPauseSprite : public CFlatSimpleSprite {
public:
    CPauseSprite();                                // 0x140185dc0
    virtual ~CPauseSprite();                       // 0x1401874d0
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4730

    int m_n38;                   // +0x38
    int m_pad3C;                 // +0x3C
    CSurface* m_pSurf;           // +0x40
};
static_assert(sizeof(CPauseSprite) == 0x48, "CPauseSprite size");

class CRightFrameSprite : public CFlatSimpleSprite {
public:
    CRightFrameSprite();                           // 0x140185e40
    virtual ~CRightFrameSprite();                  // 0x140187520
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4900
    virtual void Update();                         // 0x1401a7a10

    int m_n38;                   // +0x38
    int m_pad3C;                 // +0x3C
    void* m_p40;                 // +0x40
    void* m_p48;                 // +0x48
    void* m_p50;                 // +0x50
    void* m_p58;                 // +0x58
    uint8_t m_data60[0x18];      // +0x60
};
static_assert(sizeof(CRightFrameSprite) == 0x78, "CRightFrameSprite size");

class CSearchCircleSolidSprite : public CSolidSprite {
public:
    CSearchCircleSolidSprite(C3DMapData* pMapData, int nRadius); // 0x140185ef0
    virtual ~CSearchCircleSolidSprite();                         // 0x140187570
    virtual BOOL DrawSolid(CRenderTarget* pTgt);                 // 0x1401a1360

    SSimpleVertex m_aVerts[0x40]; // +0x38..+0x637
};
static_assert(sizeof(CSearchCircleSolidSprite) == 0x638, "CSearchCircleSolidSprite size");

class CShipSprite : public CFlatSimpleSprite {
public:
    CShipSprite(int nA, void* pB);                 // 0x140186150
    virtual ~CShipSprite();                        // 0x1401875e0
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4cd0
    virtual void Update();                         // 0x1401a8310

    int m_n38;                   // +0x38
    int m_pad3C;                 // +0x3C
    void* m_p40;                 // +0x40
    void* m_p48;                 // +0x48
    int m_n50;                   // +0x50
    uint8_t m_data54[0x0C];      // +0x54
};
static_assert(sizeof(CShipSprite) == 0x60, "CShipSprite size");

class CShipStateSprite : public CSolidSprite {
public:
    CShipStateSprite();                            // 0x1401861f0
    virtual ~CShipStateSprite();                   // 0x140187630
    virtual BOOL DrawSolid(CRenderTarget* pTgt);   // 0x1401a14c0

    void* m_p38;                 // +0x38
    CAngle m_cWindAngle;         // +0x40
    uint8_t m_pad41[3];          // +0x41
    int m_nWindVel;              // +0x44
    uint8_t m_data48[0x128];     // +0x48
};
static_assert(sizeof(CShipStateSprite) == 0x170, "CShipStateSprite size");

class CSkySprite : public CFlatSimpleSprite {
public:
    CSkySprite();                                  // 0x140186640
    virtual ~CSkySprite();                         // 0x140188140
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a4f40

    int m_bNight;                // +0x38
    int m_n3C;                   // +0x3C
    int m_n40;                   // +0x40
    int m_n44;                   // +0x44
    void* m_p48;                 // +0x48
    void* m_p50;                 // +0x50
    void* m_p58;                 // +0x58
    int64_t m_n60;               // +0x60
};
static_assert(sizeof(CSkySprite) == 0x68, "CSkySprite size");

class CSpeedBarSprite : public CFlatSimpleSprite {
public:
    CSpeedBarSprite();                             // 0x140186740
    virtual ~CSpeedBarSprite();                    // 0x140188190
    virtual BOOL Draw(CRenderTarget* pTgt);        // 0x1401a5310
    virtual BOOL Create(const RECT& rc);           // 0x14019a930 (slot 7)

    int m_n38;                   // +0x38
    int m_pad3C;                 // +0x3C
    CSurface* m_pSurf;           // +0x40
};
static_assert(sizeof(CSpeedBarSprite) == 0x48, "CSpeedBarSprite size");

class CSurfaceSpriteNonFocusButton : public CSurfaceSpritePushButton {
public:
    // implicit CSurfaceSpriteNonFocusButton()     // 0x1401867c0
    // implicit ~CSurfaceSpriteNonFocusButton()    // 0x1401881e0 / vbase 0x1401889f0
    virtual BOOL CanFocus();                       // 0x1401ae570 (vtordisp 0x1401ae55c)
};
static_assert(sizeof(CSurfaceSpriteNonFocusButton) == 0x208, "CSurfaceSpriteNonFocusButton size");

class CWheelSprite : public CSolidSprite {
public:
    CWheelSprite();                                // 0x140186a60
    virtual ~CWheelSprite();                       // 0x140188220
    virtual BOOL DrawSolid(CRenderTarget* pTgt);   // 0x1401a1d20

    int m_n38;                   // +0x38
    CAngle m_cAngle;             // +0x3C
    uint8_t m_pad3D[3];          // +0x3D
    void* m_p40;                 // +0x40
    void* m_p48;                 // +0x48
    uint8_t m_data50[0x60];      // +0x50
};
static_assert(sizeof(CWheelSprite) == 0xB0, "CWheelSprite size");

class CWheelView : public CRectView {
public:
    CWheelView();                                  // 0x140186b10
    virtual ~CWheelView();                         // 0x140188270
    virtual BOOL CanFocus();                       // 0x1401ae580
    virtual BOOL OnLButtonDown(const POINT& pt);   // 0x1401b29d0
    virtual void Release();                        // 0x14019d6e0
};
static_assert(sizeof(CWheelView) == 0x98, "CWheelView size");

class COceanScene : public CScene, public CView, public COceanMapData {
public:
    COceanScene();                                                 // 0x140185870
    virtual ~COceanScene();                                        // 0x140187330

    // CScene overrides
    virtual int GetSceneType() const;                              // 0x1401ac5e0
    virtual void OnEnter(int bSame, int bArg);                     // 0x1401a6000
    // OnTick: CScene's (0x1401b4070)
    virtual void RestoreBgm();                                     // 0x1401b32f0

    // CView overrides
    virtual BOOL OnDirKey(const DWORD* pKey);                              // 0x1401afcc0
    virtual CView* GetFirstFocusView();                                    // 0x1401aa4f0
    virtual BOOL IsModalBarrier();                                         // 0x1401aea30
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401a6770
    virtual CView* GetFunctionKeyView(EFunctionKey eKey);                  // 0x1401aa9b0
    virtual BOOL OnChar(DWORD dwChar);                                     // 0x1401b2bb0
    virtual BOOL OnKey(const DWORD* pKey);                                 // 0x1401b23a0
    virtual CView* GetCancelView();                                        // 0x1401a8980
    virtual BOOL OnCancel();                                               // 0x1401b2310
    virtual void Release();                                                // 0x14019c210

    void SetMode(int nMode, int nArg);                             // 0x1401b7c30

    uint8_t m_data98[0x10];      // +0x098
    CAngle m_cAngleA8;           // +0x0A8
    uint8_t m_padA9[7];          // +0x0A9
    void* m_pB0;                 // +0x0B0
    void* m_pB8;                 // +0x0B8
    void* m_pC0;                 // +0x0C0
    void* m_pC8;                 // +0x0C8
    void* m_pD0;                 // +0x0D0
    void* m_pD8;                 // +0x0D8
    void* m_pE0;                 // +0x0E0
    void* m_pE8;                 // +0x0E8
    void* m_pF0;                 // +0x0F0
    void* m_apF8[5];             // +0x0F8
    void* m_ap120[2];            // +0x120
    void* m_ap130[4];            // +0x130
    void* m_p150;                // +0x150
    void* m_p158;                // +0x158
    void* m_p160;                // +0x160
    void* m_ap168[2][2];         // +0x168
    void* m_ap188[4][2][2];      // +0x188
    int m_n208;                  // +0x208
    int m_n20C;                  // +0x20C
    int m_n210;                  // +0x210
    int m_n214;                  // +0x214
};
static_assert(sizeof(COceanScene) == 0x218, "COceanScene size");

#pragma warning(pop)
