#pragma once

#include "SurfaceSpriteView.h"
#include "Base/DisplayManager.h"
#include "Character.h"
#include "Town.h"

#pragma warning(push)
#pragma warning(disable: 4250)

class CTownScene;
class CTradingItem;
class CPlazaView;
class CPlazaScreen;
class CPlazaSylphid;
struct SShipLoad;

class CCharacterPushButton : public CPushButton, public CCharacter {
public:
    CCharacterPushButton();
    virtual ~CCharacterPushButton();

    virtual void Release();
    virtual void Move(const POINT& pos);

    BOOL Create(const POINT& pos, int nCharId, int nPriority, intptr_t nId, CView* pParent);
    BOOL Create(const RECT& rc, int nCharId, int nPriority, intptr_t nId, CView* pParent);

    using CRectView::GetPos;

    POINT m_posOffset; // +0xA8
};
static_assert(sizeof(CCharacterPushButton) == 0x168, "CCharacterPushButton size");
static_assert(offsetof(CCharacterPushButton, m_posOffset) == 0xA8, "CCharacterPushButton::m_posOffset");

struct SPlazaCitizen {
    int m_nDir;       // +0x00
    POINT m_ptTarget; // +0x04
    int m_nWait;      // +0x0C
};
static_assert(sizeof(SPlazaCitizen) == 0x10, "SPlazaCitizen size");

struct SPlazaSpecialNpc {
    int m_nPersonId;  // +0x00
    int m_nDir;       // +0x04
    BOOL m_bTalked;   // +0x08
};
static_assert(sizeof(SPlazaSpecialNpc) == 0x0C, "SPlazaSpecialNpc size");

class CDummyTopView : public CView {
public:
    virtual BOOL IsModalBarrier(); // 0x14016a2e0
};
static_assert(sizeof(CDummyTopView) == 0x80, "CDummyTopView size");

class CPlazaButton : public CStandardGraphicalButton {
public:
    CPlazaButton(const char* pszName); // 0x140163430
    virtual ~CPlazaButton();           // 0x140163b70

    virtual void OnMouseOver(BOOL bOver); // 0x14016a8a0

    char m_szName[16]; // +0x148
};
static_assert(sizeof(CPlazaButton) == 0x270, "CPlazaButton size");
static_assert(offsetof(CPlazaButton, m_szName) == 0x148, "CPlazaButton::m_szName");

class CShopButton : public CSurfaceSprite, public CPushButton {
public:
    CShopButton();          // 0x140163880
    virtual ~CShopButton(); // 0x140163de0

    virtual void Release();               // 0x140168070
    virtual void OnClose();               // 0x14016a800
    virtual void OnMouseOver(BOOL bOver); // 0x14016aa00
    virtual void OnOpen();                // 0x14016ab70

    BOOL Create(int nCultureStyle, ETradingItem eItem, const RECT& rc, int nPriority, intptr_t nId, CView* pParent); // 0x140167e00
    void SetTradingItem(ETradingItem eItem); // 0x14016bd60
    void Talk();                             // 0x14016c200
    void TalkFashion(CTradingItem* pItem);   // 0x14016c000
    int GetCultureMessageId(CTown* pTown);   // 0x140168b40
    int GetTownStateMessageId(CTown* pTown); // 0x140169e80

    ETradingItem m_eTradingItem; // +0xA8
};
static_assert(sizeof(CShopButton) == 0x1C0, "CShopButton size");
static_assert(offsetof(CShopButton, m_eTradingItem) == 0xA8, "CShopButton::m_eTradingItem");

class CPlazaScreen {
public:
    CPlazaScreen();          // 0x14016cd50
    virtual ~CPlazaScreen(); // 0x14016cf70

    BOOL Create(CPlazaView* pPlazaView, int nPriority);                                              // 0x14016dd70
    void Release();                                                                                  // 0x14016f900
    void SortPriority();                                                                             // 0x14016d500
    void LoadHeroWalkSurface(int nFlip);                                                             // 0x14016d930
    void MoveCharacter(CCharacter* pChara, const POINT& start, const POINT& end, int nSteps);        // 0x14016d0e0
    void MoveButton(CCharacterPushButton* pBtn, const POINT& start, const POINT& end, int nSteps);   // 0x14016d1d0
    void MoveHero(const POINT& start, const POINT& end, int nSteps);                                 // 0x140171950
    void MoveHeroToCenter();                                                                         // 0x140171710
    void MoveHeroToShop(int nShopIdx);                                                               // 0x140171f30
    void MoveHeroToNpc(CCharacterPushButton* pBtn);                                                  // 0x140171a30
    void MoveHeroOut();                                                                              // 0x140171c10
    void MoveDuelCharacters(CCharacter* pChara, CCharacterPushButton* pBtn);                         // 0x140171330
    CCharacterPushButton* GetNpcButton() const;                                                      // 0x140170f00

    POINT m_ptPos[2];                   // +0x08
    SIZE m_size[2];                     // +0x18
    int m_nPriority;                    // +0x28
    int m_pad2C;                        // +0x2C
    CSurfaceSprite* m_pBgSprite;        // +0x30
    CSurfaceSprite* m_pFrameSprite;     // +0x38
    CSurfaceSprite* m_pFgSprite;        // +0x40
    CPlazaSylphid* m_pSylphid;          // +0x48
    CCharacter* m_pHeroChara;           // +0x50
    CCharacter* m_pAdmanChara;          // +0x58
    CCharacterPushButton* m_pNpcButton; // +0x60
};
static_assert(sizeof(CPlazaScreen) == 0x68, "CPlazaScreen size");
static_assert(offsetof(CPlazaScreen, m_pNpcButton) == 0x60, "CPlazaScreen::m_pNpcButton");

class CPlazaSylphid : public CSylphid {
public:
    CPlazaSylphid(CPlazaView* pPlazaView, CPlazaScreen* pPlazaScreen); // 0x14016ce50
    virtual ~CPlazaSylphid();                                          // 0x14016cf90

    virtual void Update(); // 0x1401701b0

    void Create();                                                // 0x140171140
    void Release();                                               // 0x1401728e0
    void InitCitizen(int nIndex);                                 // 0x14016f5f0
    void InitSickCitizen(int nIndex);                             // 0x14016f2e0
    void SpawnSpecialNpc();                                       // 0x14016f010
    void UpdateSpecialNpc();                                      // 0x14016ff50
    void PlayStateReaction(BOOL bPlaySound);                      // 0x14016d300
    void GatherCitizens(const POINT* pTargets, BOOL bIncludeAll); // 0x1401707a0
    void GatherAll();                                             // 0x140171890
    void GatherHalf();                                            // 0x1401718f0
    void GatherForDuel();                                         // 0x1401721d0
    void GatherForAdman();                                        // 0x140172520
    void DisperseCitizens();                                      // 0x140171d80

    void SetAllowNpc(BOOL bAllow);                  // 0x14016bc50
    SPlazaSpecialNpc* GetSpecialNpc();              // 0x140168bc0
    CCharacterManager* GetCharacterManager();       // 0x140170f20
    int GetNpcCount() const;                        // 0x140170f40
    static const POINT* GetGatherPositions();       // 0x140170ba0

    CPlazaView* m_pPlazaView;       // +0x18
    CPlazaScreen* m_pPlazaScreen;   // +0x20
    BOOL m_bWalkable;               // +0x28
    BOOL m_bAllowNpc;               // +0x2C
    CCharacterManager m_CharaManager; // +0x30
    int m_nNpcCount;                // +0x2D0
    SPlazaCitizen m_aCitizen[10];   // +0x2D4
    SPlazaSpecialNpc m_SpecialNpc;  // +0x374
};
static_assert(sizeof(CPlazaSylphid) == 0x380, "CPlazaSylphid size");
static_assert(offsetof(CPlazaSylphid, m_CharaManager) == 0x30, "CPlazaSylphid::m_CharaManager");
static_assert(offsetof(CPlazaSylphid, m_nNpcCount) == 0x2D0, "CPlazaSylphid::m_nNpcCount");
static_assert(offsetof(CPlazaSylphid, m_aCitizen) == 0x2D4, "CPlazaSylphid::m_aCitizen");
static_assert(offsetof(CPlazaSylphid, m_SpecialNpc) == 0x374, "CPlazaSylphid::m_SpecialNpc");

class CPlazaView : public CView, public CPlazaScreen {
public:
    CPlazaView();          // 0x140163740
    virtual ~CPlazaView(); // 0x140163d50

    virtual CView* GetFirstFocusView();                              // 0x140168be0
    virtual BOOL IsModalBarrier();                                   // 0x14016a2f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401685d0
    virtual CView* GetCancelView();                                  // 0x140168b00
    virtual void Release();                                          // 0x140167fe0

    void Enter(CTownScene* pTownScene);                              // 0x14016b1c0
    BOOL Create(int nPriority);                                      // 0x1401671c0
    void CreateTownInfo(int nPriority);                              // 0x14016abe0
    void DestroyTownInfo();                                          // 0x1401668e0
    void UpdateShops();                                              // 0x14016b6f0
    void CheckAllowNpc();                                            // 0x14016a120
    int GetShopCount() const;                                        // 0x140171120

    void RunAdmanEvent();                                            // 0x140164360
    void OnClickNpc();                                               // 0x1401647a0
    void CheckRequestNpc();                                          // 0x140164910
    void TransformNpcToPirate();                                     // 0x140164d90
    BOOL DoAppeal();                                                 // 0x140165240
    void DoDuel();                                                   // 0x1401656c0
    BOOL DoDistribute();                                             // 0x140168120
    void ApplyDistributePrice(const SShipLoad* pLoads, int nCount);  // 0x140166190
    void CheckStateRecovery(const SShipLoad* pLoads, int nCount);    // 0x14016b380
    BOOL CheckDistributeFashion(const SShipLoad* pLoads, int nCount);// 0x14016a320
    void TalkNpc(int nPersonId);                                     // 0x140168470

    CTownScene* m_pTownScene;          // +0xE8
    CShopButton* m_apShopButton[5];    // +0xF0
    int m_nShopCount;                  // +0x118
    int m_pad11C;                      // +0x11C
    CPlazaButton* m_pAppealButton;     // +0x120
    CPlazaButton* m_pDistributeButton; // +0x128
    CSurfaceSprite* m_pTownBgSprite;   // +0x130
    CSurfaceSprite* m_pTownInfoSprite; // +0x138
    CSurfaceSprite* m_pTownStatusSprite; // +0x140
};
static_assert(sizeof(CPlazaView) == 0x148, "CPlazaView size");
static_assert(offsetof(CPlazaView, m_pTownScene) == 0xE8, "CPlazaView::m_pTownScene");
static_assert(offsetof(CPlazaView, m_apShopButton) == 0xF0, "CPlazaView::m_apShopButton");
static_assert(offsetof(CPlazaView, m_nShopCount) == 0x118, "CPlazaView::m_nShopCount");
static_assert(offsetof(CPlazaView, m_pAppealButton) == 0x120, "CPlazaView::m_pAppealButton");
static_assert(offsetof(CPlazaView, m_pTownStatusSprite) == 0x140, "CPlazaView::m_pTownStatusSprite");

#pragma warning(pop)
