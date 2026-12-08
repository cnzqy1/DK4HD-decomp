#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1442977c0
static const POINT s_layoutBoxSize = ScalePoint(POINT{ 114, 114 }, TRUE);

#include "DeckCharaAnime.h"
#include "ScreenEffect.h"
#include "SurfaceSpriteView.h"
#include "ViewManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// External types and declarations (avoiding cross-header clashes)
struct SSpriteScreenState;
class CShip;
class CPerson;
class CItem;

SIZE MakeSize(int cx, int cy);
POINT ScalePoint(POINT pt, int bScale);
void ShowCombatStartBanner(POINT ptPos, int nPriority);

class CDisplayManager {
public:
    BOOL PushSpriteScreen(const SSpriteScreenState* pState);
    void PopSpriteScreen();
    CRect GetPrimaryRect();
    BOOL CopyScreenToSurface(CSurfaceBase* pDst, BOOL bPrimary, const RECT* pRcSrc);

    // FUNCTION: DK4HD 0x140092900
    CSize GetPrimarySize() {
        return static_cast<const CSize&>(MakeSize(m_nWidth, m_nHeight));
    }

    uint8_t m_pad00[0x24];
    int m_nWidth;  // +0x24
    int m_nHeight; // +0x28
};
static_assert(offsetof(CDisplayManager, m_nWidth) == 0x24, "CDisplayManager::m_nWidth");
static_assert(offsetof(CDisplayManager, m_nHeight) == 0x28, "CDisplayManager::m_nHeight");

extern CDisplayManager g_DisplayManager;

class CDeckCabinButton : public CPushButton {
public:
    uint8_t m_padCabin[0x50];
};

class CDeckShipView : public CSurfaceSpriteView {
public:
    CDeckShipView();
    virtual ~CDeckShipView();

    BOOL Create(CShip* pShip, int nPriority, int bFlag, CView* pParent);

    // FUNCTION: DK4HD 0x140092840
    CDeckCabinButton* GetCabinButton(int nIdx) {
        return m_apCabinButton[nIdx];
    }

    uint8_t m_padB0[0x60];                // +0xB0..+0x10F
    CDeckCabinButton* m_apCabinButton[31]; // +0x110..+0x207
    uint8_t m_pad208[0x188];              // +0x208..+0x38F
};
static_assert(sizeof(CDeckShipView) == 0x488, "CDeckShipView size");
static_assert(offsetof(CDeckShipView, m_apCabinButton) == 0x110, "CDeckShipView::m_apCabinButton");

enum EPerson;
enum ECabinKind;
enum EShipCabin;
enum EPost;
enum ECondition;
enum EMood;
enum EPersonKind;

class CFleet;

class CPlayerFleetData {
public:
    int CollectMemberPersons(uint8_t byMask, EPerson* paePerson);
    EShipCabin FindPersonCabin(EPerson ePerson);
    CShip* GetFlagShip();
    EPost GetPersonPost(EPerson ePerson);
    ECabinKind GetPersonCabinKind(EPerson ePerson);
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();
};

CFleetElement* GetFleetElement();

struct SDispState {
    int m_nType;
    int m_nParam1;
    int m_nParam2;
};
static_assert(sizeof(SDispState) == 0x0C, "SDispState size");

class CEventBackEffect {
public:
    CEventBackEffect();
    virtual ~CEventBackEffect();

    void SetDestSprite(CSurfaceSprite* pSprite) { m_pDestSprite = pSprite; } // 0x1400d8770
    void SetSrcSurface(CSurface* pSurf);                                      // 0x1400d8800
    void DoEffect(const SDispState* pState);                                  // 0x1400cf110

    CSurfaceSprite* m_pDestSprite; // +0x08
    uint8_t m_pad10[0x30];
};
static_assert(sizeof(CEventBackEffect) == 0x40, "CEventBackEffect size");

struct SSceneDesc {
    // FUNCTION: DK4HD 0x140093ef0
    int GetSceneType() const {
        return m_eScene;
    }

    // FUNCTION: DK4HD 0x140092f50
    int GetSubType() const {
        return m_nSubType;
    }

    uint8_t m_pad00[8];
    int m_eScene;   // +0x08
    int m_nSubType; // +0x0C
};

class CDk4Game {
public:
    // FUNCTION: DK4HD 0x140093ea0
    int GetCurSceneType() const {
        return m_curDesc.GetSceneType();
    }

    // FUNCTION: DK4HD 0x140092f00
    int GetCurSceneSubType() const {
        return m_curDesc.GetSubType();
    }

    void* m_pVftable;          // +0x00
    SSceneDesc m_curDesc;      // +0x08
};

CDk4Game* GetDk4Game();

class CPerson {
public:
    ECondition GetCondition() const;
    EMood GetMood() const;
    EPerson GetID() const;
};

class CItem {
public:
    int IsOwnedByPlayer() const;
};

EPersonKind GetPersonKindByID(EPerson ePerson);
CPerson* GetPerson(int ePerson);
CItem* GetItem(int nItemID);
const char* GetMessageText(int nMsgId);
int SelectPersonMessageId(CPerson* pPerson, const int* panMsgTable);
int SelectHeroMessageIdByIdx(const int* panMsgTable, int nHeroIdx);

extern const int g_anMsgCond1[];
extern const int g_anMsgCond23[];
extern const int g_anMsgCond4[];
extern const int g_anMsgCond5[];
extern const int g_anMsgHeroCond1[];
extern const int g_anMsgHeroCond23[];
extern const int g_anMsgHeroCond4[];
extern const int g_anMsgHeroCond5[];
extern const int g_anMsgFatigue0[];
extern const int g_anMsgFatigue4[];
extern const int g_anMsgFatigue5[];
extern const int g_anMsgHeroFatigue0[];
extern const int g_anMsgHeroFatigue4[];
extern const int g_anMsgHeroFatigue5[];

extern const int g_anMsgPost0_0[], g_anMsgPost1_0[];
extern const int g_anMsgPost0_1[], g_anMsgPost1_1[];
extern const int g_anMsgPost0_2[], g_anMsgPost1_2[];
extern const int g_anMsgPost0_3[], g_anMsgPost1_3[];
extern const int g_anMsgPost0_4[], g_anMsgPost1_4[];
extern const int g_anMsgPost0_5[], g_anMsgPost1_5[];
extern const int g_anMsgPost0_6[], g_anMsgPost1_6[];
extern const int g_anMsgPost0_7[], g_anMsgPost1_7[];
extern const int g_anMsgPost0_8[], g_anMsgPost1_8[];
extern const int g_anMsgPost0_9[], g_anMsgPost1_9[];
extern const int g_anMsgPost0_10[], g_anMsgPost1_10[];
extern const int g_anMsgPost0_11[], g_anMsgPost1_11[];
extern const int g_anMsgPost0_12[], g_anMsgPost1_12[];
extern const int g_anMsgPost0_13[], g_anMsgPost1_13[];
extern const int g_anMsgPost0_14[], g_anMsgPost1_14[];

extern const int g_anMsgHeroPost0_0[], g_anMsgHeroPost1_0[];
extern const int g_anMsgHeroPost0_1[], g_anMsgHeroPost1_1[];
extern const int g_anMsgHeroPost0_2[], g_anMsgHeroPost1_2[];
extern const int g_anMsgHeroPost0_3[], g_anMsgHeroPost1_3[];
extern const int g_anMsgHeroPost0_4[], g_anMsgHeroPost1_4[];
extern const int g_anMsgHeroPost0_5[], g_anMsgHeroPost1_5[];
extern const int g_anMsgHeroPost0_6[], g_anMsgHeroPost1_6[];
extern const int g_anMsgHeroPost0_7[], g_anMsgHeroPost1_7[];
extern const int g_anMsgHeroPost0_8[], g_anMsgHeroPost1_8[];
extern const int g_anMsgHeroPost0_9[], g_anMsgHeroPost1_9[];
extern const int g_anMsgHeroPost0_10[], g_anMsgHeroPost1_10[];
extern const int g_anMsgHeroPost0_11[], g_anMsgHeroPost1_11[];
extern const int g_anMsgHeroPost0_12[], g_anMsgHeroPost1_12[];
extern const int g_anMsgHeroPost0_13[], g_anMsgHeroPost1_13[];
extern const int g_anMsgHeroPost0_14[], g_anMsgHeroPost1_14[];
extern const int g_anMsgHeroPost0_15[], g_anMsgHeroPost1_15[];

#pragma warning(pop)

// FUNCTION: DK4HD 0x1400928c0
static CPlayerFleetData* GetPlayerFleetData_Anime() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140093900
static CPlayerFleetData* GetPlayerFleetData_Msg() {
    return GetFleetElement()->GetPlayerFleet();
}

static const char* GetDeckExtraMessage_1(int ePerson);
static const char* GetDeckPostMessage_1(int ePerson);
static const char* GetDeckSpecialMessage(int ePerson);
static const char* GetDeckFatigueMessage(CPerson* pPerson);
static const char* GetDeckExtraMessage_0(int ePerson);
static const char* GetDeckPostMessage_0(int ePerson);
static const char* GetDeckConditionMessage(CPerson* pPerson);
static int GetDeckPostMessageId(int ePerson, int ePost, int nType);
static const char* GetDeckHeroPostMessage_1(int ePerson);
static const char* GetDeckHeroFatigueMessage(CPerson* pPerson);
static const char* GetDeckHeroPostMessage_0(int ePerson);
static const char* GetDeckHeroConditionMessage(CPerson* pPerson);
static int GetDeckHeroPostMessageId(int ePerson, int ePost, int nType);
static const char* GetDeckPerson27FatigueMessage(CPerson* pPerson);
static const char* GetDeckPerson27ConditionMessage(CPerson* pPerson);

// FUNCTION: DK4HD 0x140092080
CDeckCharaAnime::CDeckCharaAnime()
    : m_pDeckShipView(NULL) {
}

// FUNCTION: DK4HD 0x1400920f0
CDeckCharaAnime::~CDeckCharaAnime() {
}

// FUNCTION: DK4HD 0x1400921c0
void CDeckCharaAnime::CreateChara(int nAction) {
    CPlayerFleetData* pPlayerFleetData = GetPlayerFleetData_Anime();
    int aePerson[235];
    int nCount = pPlayerFleetData->CollectMemberPersons(15, reinterpret_cast<EPerson*>(aePerson));

    POINT posCabinChara = ScalePoint(POINT{ 1, 18 }, 1);
    m_CharaManager.Create(nCount);

    for (int i = 0; i < nCount; ++i) {
        CCharacter* pChara = m_CharaManager.CreateAt(i, PersonIDToCharaID(aePerson[i]), 3);
        int nCabinIdx = static_cast<int>(pPlayerFleetData->FindPersonCabin(static_cast<EPerson>(aePerson[i])));
        if (nCabinIdx != 32) {
            POINT pos = m_pDeckShipView->GetCabinButton(nCabinIdx)->GetScreenPos() + posCabinChara;
            pChara->ShowAt(pos);
            pChara->SetAction(nAction);
        }
    }
}

// FUNCTION: DK4HD 0x140092460
void PlayDeckCharaAnime() {
    g_DisplayManager.PushSpriteScreen(NULL);
    g_ViewManager.SetLocked(TRUE);

    CDeckCharaAnime cCharaAnime;
    if (cCharaAnime.Create()) {
        cCharaAnime.FadeIn();
        cCharaAnime.CreateChara(15);
        ShowCombatStartBanner(POINT{ -1, -1 }, 401);
    }
    cCharaAnime.Destroy();

    g_ViewManager.SetLocked(FALSE);
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x1400925b0
BOOL CDeckCharaAnime::Create() {
    m_pDeckShipView = new CDeckShipView();
    m_pDeckShipView->Create(GetPlayerFleetData_Anime()->GetFlagShip(), 3, 1, NULL);
    m_pDeckShipView->Open();
    GetFocusMarker()->Release();
    return TRUE;
}

// FUNCTION: DK4HD 0x1400926e0
void CDeckCharaAnime::Destroy() {
    m_CharaManager.Destroy();
    if (m_pDeckShipView != NULL) {
        m_pDeckShipView->Close();
        m_pDeckShipView->Release();
        delete m_pDeckShipView;
        m_pDeckShipView = NULL;
    }
}

// FUNCTION: DK4HD 0x140092970
void CDeckCharaAnime::FadeIn() {
    CSurfaceSprite* pBack = new CSurfaceSprite();
    pBack->Create(&g_DisplayManager.GetPrimarySize());
    pBack->Attach(g_DisplayManager.GetPrimaryRect(), 1, NULL);
    g_DisplayManager.CopyScreenToSurface(pBack, TRUE, NULL);

    SDispState sDisplayState;
    sDisplayState.m_nType = 9;
    sDisplayState.m_nParam1 = 1;
    sDisplayState.m_nParam2 = 1;

    CEventBackEffect cEventEffect;
    cEventEffect.SetDestSprite(pBack);
    cEventEffect.SetSrcSurface(m_pDeckShipView);
    cEventEffect.DoEffect(&sDisplayState);

    if (pBack != NULL) {
        pBack->Release();
        pBack->Detach();
        delete pBack;
        pBack = NULL;
    }
}

// FUNCTION: DK4HD 0x140092c80
const char* GetDeckCharaMessage(int ePerson, int nMode) {
    const char* pszMsg = NULL;
    switch (nMode) {
    case 2:
        pszMsg = GetDeckSpecialMessage(ePerson);
        if (pszMsg != NULL) {
            return pszMsg;
        }
    case 0: {
        int bHero = (static_cast<int>(GetPersonKindByID(static_cast<EPerson>(ePerson))) == 0) ? 1 : 0;
        CPerson* pPerson = GetPerson(ePerson);
        if (pPerson->GetCondition() >= 1) {
            if (bHero) {
                return GetDeckHeroConditionMessage(pPerson);
            }
            if (ePerson == 27) {
                return GetDeckPerson27ConditionMessage(pPerson);
            }
            return GetDeckConditionMessage(pPerson);
        }
        if (pPerson->GetMood() == 0 || pPerson->GetMood() >= 4) {
            if (bHero) {
                return GetDeckHeroFatigueMessage(pPerson);
            }
            if (ePerson == 27) {
                return GetDeckPerson27FatigueMessage(pPerson);
            }
            return GetDeckFatigueMessage(pPerson);
        }
        CDk4Game* pGame = GetDk4Game();
        if (pGame->GetCurSceneType() == 0 && pGame->GetCurSceneSubType() == 1) {
            if (bHero) {
                return GetDeckHeroPostMessage_1(ePerson);
            }
            return GetDeckPostMessage_1(ePerson);
        } else {
            if (bHero) {
                return GetDeckHeroPostMessage_0(ePerson);
            }
            return GetDeckPostMessage_0(ePerson);
        }
        break;
    }
    case 1: {
        CDk4Game* pGame = GetDk4Game();
        if (pGame->GetCurSceneType() == 0 && pGame->GetCurSceneSubType() == 1) {
            return GetDeckExtraMessage_1(ePerson);
        }
        return GetDeckExtraMessage_0(ePerson);
        break;
    }
    }
    return GetMessageText(ePerson + 0xB51);
}

// FUNCTION: DK4HD 0x140092f70
static const char* GetDeckExtraMessage_1(int ePerson) {
    int nMsgId = ePerson + 0xB79;
    if (ePerson == 30) {
        if (GetItem(20)->IsOwnedByPlayer()) {
            nMsgId = 0xBA0;
        }
    }
    return GetMessageText(nMsgId);
}

// FUNCTION: DK4HD 0x140092ff0
static const char* GetDeckPostMessage_1(int ePerson) {
    CPlayerFleetData* pData = GetPlayerFleetData_Msg();
    int ePost = static_cast<int>(pData->GetPersonPost(static_cast<EPerson>(ePerson)));
    int eCabin = static_cast<int>(pData->GetPersonCabinKind(static_cast<EPerson>(ePerson)));
    if (ePost == 17) {
        if (eCabin != 24) {
            switch (eCabin) {
            case 12:
            case 16:
                return GetDeckExtraMessage_1(ePerson);
            }
        }
    } else {
        if (ePerson == 27 && eCabin == 15) {
            return GetMessageText(0x639);
        } else {
            return GetMessageText(GetDeckPostMessageId(ePerson, ePost, 1));
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1400930e0
static const char* GetDeckSpecialMessage(int ePerson) {
    int nMsgId;
    switch (ePerson) {
    case 18:
        nMsgId = 0x6B1;
        break;
    case 17:
        nMsgId = 0x6B2;
        break;
    case 25:
        nMsgId = 0x6B3;
        break;
    case 14:
        nMsgId = 0x6B4;
        break;
    case 23:
        nMsgId = 0x6B5;
        break;
    case 9:
        nMsgId = 0x6B6;
        break;
    case 34:
        nMsgId = 0x6B8;
        break;
    case 37:
        nMsgId = 0x6B7;
        break;
    default:
        return NULL;
    }
    return GetMessageText(nMsgId);
}

// FUNCTION: DK4HD 0x140093220
static const char* GetDeckFatigueMessage(CPerson* pPerson) {
    const int* panMsg;
    switch (pPerson->GetMood()) {
    case 0:
        panMsg = g_anMsgFatigue0;
        break;
    case 4:
        panMsg = g_anMsgFatigue4;
        break;
    case 5:
        panMsg = g_anMsgFatigue5;
        break;
    default:
        return NULL;
    }
    return GetMessageText(SelectPersonMessageId(pPerson, panMsg));
}

// FUNCTION: DK4HD 0x1400932d0
static const char* GetDeckExtraMessage_0(int ePerson) {
    int nMsgId = ePerson + 0xB51;
    if (ePerson == 30) {
        if (GetItem(20)->IsOwnedByPlayer()) {
            nMsgId = 0xB78;
        }
    }
    return GetMessageText(nMsgId);
}

// FUNCTION: DK4HD 0x140093350
static const char* GetDeckPostMessage_0(int ePerson) {
    CPlayerFleetData* pData = GetPlayerFleetData_Msg();
    int ePost = static_cast<int>(pData->GetPersonPost(static_cast<EPerson>(ePerson)));
    int eCabin = static_cast<int>(pData->GetPersonCabinKind(static_cast<EPerson>(ePerson)));
    if (ePost == 17) {
        if (eCabin != 24) {
            switch (eCabin) {
            case 12:
            case 16:
                return GetDeckExtraMessage_0(ePerson);
            }
        }
    } else {
        if (ePerson == 27 && eCabin == 15) {
            return GetMessageText(0x638);
        } else {
            return GetMessageText(GetDeckPostMessageId(ePerson, ePost, 0));
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140093440
static const char* GetDeckConditionMessage(CPerson* pPerson) {
    const int* panMsg;
    switch (pPerson->GetCondition()) {
    case 1:
        panMsg = g_anMsgCond1;
        break;
    case 2:
    case 3:
        panMsg = g_anMsgCond23;
        break;
    case 4:
        panMsg = g_anMsgCond4;
        break;
    case 5:
        panMsg = g_anMsgCond5;
        break;
    default:
        return NULL;
    }
    return GetMessageText(SelectPersonMessageId(pPerson, panMsg));
}

// FUNCTION: DK4HD 0x140093520
static int GetDeckPostMessageId(int ePerson, int ePost, int nType) {
    const int* aidMessage[15][2] = {
        { g_anMsgPost0_0,  g_anMsgPost1_0  },
        { g_anMsgPost0_1,  g_anMsgPost1_1  },
        { g_anMsgPost0_2,  g_anMsgPost1_2  },
        { g_anMsgPost0_3,  g_anMsgPost1_3  },
        { g_anMsgPost0_4,  g_anMsgPost1_4  },
        { g_anMsgPost0_5,  g_anMsgPost1_5  },
        { g_anMsgPost0_6,  g_anMsgPost1_6  },
        { g_anMsgPost0_7,  g_anMsgPost1_7  },
        { g_anMsgPost0_8,  g_anMsgPost1_8  },
        { g_anMsgPost0_9,  g_anMsgPost1_9  },
        { g_anMsgPost0_10, g_anMsgPost1_10 },
        { g_anMsgPost0_11, g_anMsgPost1_11 },
        { g_anMsgPost0_12, g_anMsgPost1_12 },
        { g_anMsgPost0_13, g_anMsgPost1_13 },
        { g_anMsgPost0_14, g_anMsgPost1_14 },
    };
    return SelectPersonMessageId(GetPerson(ePerson), aidMessage[ePost - 1][nType]);
}

// FUNCTION: DK4HD 0x140093820
static const char* GetDeckHeroPostMessage_1(int ePerson) {
    CPlayerFleetData* pData = GetPlayerFleetData_Msg();
    int ePost = static_cast<int>(pData->GetPersonPost(static_cast<EPerson>(ePerson)));
    if (ePost == 17) {
        int eCabin = static_cast<int>(pData->GetPersonCabinKind(static_cast<EPerson>(ePerson)));
        if (eCabin != 24) {
            switch (eCabin) {
            case 12:
            case 16:
                return GetMessageText(ePerson + 0xB79);
            }
        }
    } else {
        return GetMessageText(GetDeckHeroPostMessageId(ePerson, ePost, 1));
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140093940
static const char* GetDeckHeroFatigueMessage(CPerson* pPerson) {
    const int* panMsg;
    switch (pPerson->GetMood()) {
    case 0:
        panMsg = g_anMsgHeroFatigue0;
        break;
    case 4:
        panMsg = g_anMsgHeroFatigue4;
        break;
    case 5:
        panMsg = g_anMsgHeroFatigue5;
        break;
    default:
        return NULL;
    }
    return GetMessageText(SelectHeroMessageIdByIdx(panMsg, static_cast<int>(pPerson->GetID())));
}

// FUNCTION: DK4HD 0x140093a00
static const char* GetDeckHeroPostMessage_0(int ePerson) {
    CPlayerFleetData* pData = GetPlayerFleetData_Msg();
    int ePost = static_cast<int>(pData->GetPersonPost(static_cast<EPerson>(ePerson)));
    if (ePost == 17) {
        int eCabin = static_cast<int>(pData->GetPersonCabinKind(static_cast<EPerson>(ePerson)));
        if (eCabin != 24) {
            switch (eCabin) {
            case 12:
            case 16:
                return GetMessageText(ePerson + 0xB51);
            }
        }
    } else {
        return GetMessageText(GetDeckHeroPostMessageId(ePerson, ePost, 0));
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140093ad0
static const char* GetDeckHeroConditionMessage(CPerson* pPerson) {
    const int* panMsg;
    switch (pPerson->GetCondition()) {
    case 1:
        panMsg = g_anMsgHeroCond1;
        break;
    case 2:
    case 3:
        panMsg = g_anMsgHeroCond23;
        break;
    case 4:
        panMsg = g_anMsgHeroCond4;
        break;
    case 5:
        panMsg = g_anMsgHeroCond5;
        break;
    default:
        return NULL;
    }
    return GetMessageText(SelectHeroMessageIdByIdx(panMsg, static_cast<int>(pPerson->GetID())));
}

// FUNCTION: DK4HD 0x140093bb0
static int GetDeckHeroPostMessageId(int ePerson, int ePost, int nType) {
    const int* aidMessage[16][2] = {
        { g_anMsgHeroPost0_0,  g_anMsgHeroPost1_0  },
        { g_anMsgHeroPost0_1,  g_anMsgHeroPost1_1  },
        { g_anMsgHeroPost0_2,  g_anMsgHeroPost1_2  },
        { g_anMsgHeroPost0_3,  g_anMsgHeroPost1_3  },
        { g_anMsgHeroPost0_4,  g_anMsgHeroPost1_4  },
        { g_anMsgHeroPost0_5,  g_anMsgHeroPost1_5  },
        { g_anMsgHeroPost0_6,  g_anMsgHeroPost1_6  },
        { g_anMsgHeroPost0_7,  g_anMsgHeroPost1_7  },
        { g_anMsgHeroPost0_8,  g_anMsgHeroPost1_8  },
        { g_anMsgHeroPost0_9,  g_anMsgHeroPost1_9  },
        { g_anMsgHeroPost0_10, g_anMsgHeroPost1_10 },
        { g_anMsgHeroPost0_11, g_anMsgHeroPost1_11 },
        { g_anMsgHeroPost0_12, g_anMsgHeroPost1_12 },
        { g_anMsgHeroPost0_13, g_anMsgHeroPost1_13 },
        { g_anMsgHeroPost0_14, g_anMsgHeroPost1_14 },
        { g_anMsgHeroPost0_15, g_anMsgHeroPost1_15 },
    };
    return SelectHeroMessageIdByIdx(aidMessage[ePost][nType], ePerson);
}

// FUNCTION: DK4HD 0x140093f10
static const char* GetDeckPerson27FatigueMessage(CPerson* pPerson) {
    int nMsgId = 0x1045;
    switch (pPerson->GetMood()) {
    case 0:
        nMsgId = 0x68E;
        break;
    case 4:
        nMsgId = 0x69F;
        break;
    case 5:
        nMsgId = 0x6B0;
        break;
    }
    return GetMessageText(nMsgId);
}

// FUNCTION: DK4HD 0x140093fb0
static const char* GetDeckPerson27ConditionMessage(CPerson* pPerson) {
    int nMsgId;
    switch (pPerson->GetCondition()) {
    case 1:
        nMsgId = 0x64A;
        break;
    case 2:
    case 3:
        nMsgId = 0x65B;
        break;
    case 4:
        nMsgId = 0x67D;
        break;
    case 5:
        nMsgId = 0x66C;
        break;
    default:
        return NULL;
    }
    return GetMessageText(nMsgId);
}

// FUNCTION: DK4HD 0x140094060
int DeckMinInt(int a, int b) {
    return (a < b) ? a : b;
}
