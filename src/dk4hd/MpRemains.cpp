#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429cba8
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpRemains.h"

#include "Base/DisplayManager.h"
#include "Base/SurfaceSprite.h"
#include "Town.h"
#include "ViewManager.h"

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))

class CDk4Game;
class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class CDDrawManager;

class CWorldData {
public:
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const; // 0x1402aba20
};

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
    void StopBgm(int nFadeMs);                                    // 0x140243090
};

extern char* LongToString(int32_t nValue);                        // 0x140246370
extern CWorldData* GetWorldData();                                // 0x1402a8d50

enum EPerson {
    PERSON_MIN = 0,
    NUM_PERSON = 0xEB,
};
enum EAbility { ABILITY_BODY = 0 };
enum EMood { MOOD_HIGH = 0 };
enum ECondition { CONDITION_HEALTHY = 0 };

struct SWaveState {
    uint16_t w0;
    uint16_t w1;
    uint16_t w2;
    uint16_t w3;
    uint16_t w4;
};
static_assert(sizeof(SWaveState) == 10, "SWaveState size must be 10");

class CEventBackEffect {
public:
    CEventBackEffect();                       // 0x1400c8f80
    virtual ~CEventBackEffect();              // 0x1400c9470

    void SetDestSprite(CSurfaceSprite* pSprite); // 0x1400d8770
    void DoWave(const SWaveState* pState);    // 0x1400de890

    uint8_t m_abPad08[0x38];                   // +0x08..+0x3F
};
static_assert(sizeof(CEventBackEffect) == 0x40, "CEventBackEffect size must be 0x40");

class CRemains : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;      // slot 2 (+0x10)

    BOOL IsFlag0Set() const;                  // 0x1400c89a0
    int Discover(int eTown, int nDifficulty); // 0x1401ef030
};

class CForce {
public:
    void AddSeaPower(ESeaArea eSeaArea, int nDelta); // 0x140106580
};

class CPlayerPerson {
public:
    int CountProofItems() const; // 0x1401e09d0
};

class CPerson {
public:
    virtual ~CPerson();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual const char* GetName() const;      // slot 8 (+0x40)

    EForce GetForce() const;                  // 0x1401c8ef0
    int GetAbility(EAbility eAbility) const;  // 0x1401c8930
    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect); // 0x1401c82a0
    void AddPhysicalExp(uint32_t dwPhysicalExp, BOOL bShowEffect);       // 0x1401c8470
    void SetMood(EMood eMood);                                 // 0x1401cb8f0
    void AddExp(uint32_t dwPhysicalExp, uint32_t dwMentalExp, BOOL bShowEffect); // 0x1401c8070
    int GetHP() const;                                         // 0x1401c8ff0
    void SetHP(int nHP);                                       // 0x1401cb7d0
    void SetCondition(ECondition eCondition);                  // 0x1401cb9d0
};

class CTownScene {
public:
    void PassDays(int nDays);                 // 0x14026b900
    int CheckHostile();                       // 0x14026eeb0
};

struct SMpRemainsFlagByte {
    uint8_t m_byFlags;
    int GetFlag(int nBit) const;
};

static uint8_t BitMask8(int nBit);
static EPerson& operator++(EPerson& e);
static ETown& operator++(ETown& e);

// External globals
extern CDk4Game g_Dk4Game;                    // 0x1442988f0
extern CSound g_Sound;                        // 0x14429f990

// External helpers
extern CTown* GetCurrentTown();                                               // 0x14026dc80
extern ETown GetCurrentTownID();                                              // 0x14026dce0
extern CRemains* GetRemains(int nRemainsId);                                  // 0x1400bc350
extern void CDDrawManager_ShowMouseCursor(CDDrawManager* pThis, BOOL bShow);  // 0x14011f560
extern int GetPlayerPersonIDLocal();                                          // 0x14009be20
extern CForce* GetPlayerForce();                                              // 0x14008c850
extern CPerson* GetPlayerPersonLocal();                                       // 0x14009bde0
extern CTown* GetTownByID(int eTown);                                         // 0x1400a8330
extern CPerson* GetPerson(int nId);                                           // 0x14002fdc0
extern int GetPlayerForceIdHelper();                                          // 0x1400c6090
extern int MaxInt(int nA, int nB);                                            // 0x14008d870
extern int GetCrtRandMod(int nMod);                                           // 0x140140ab0
extern void ShowNarrationMessageId(int nMsgId, ...);                          // 0x1401472a0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);           // 0x140147810
extern void ShowHeroMessageTable(const int* panMsgTable, ...);                // 0x140147f80
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);             // 0x1401487a0
extern void DrawRemainsImage(CSurface* pSurface, int nRemainsIdx, int bDrawFrame); // 0x1401ef1c0
extern RECT ScaleRect(RECT rc, BOOL bScale);                                  // 0x14002f050

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())

static const int s_anMsg58F[7] = { 0x58F, -1, 0x590, -1, -1, -1, -1 };
static const int s_anMsg592[7] = { 0x592, -1, 0x593, -1, -1, -1, -1 };
static const int s_anMsg595[7] = { 0x595, 0x596, 0x597, 0x598, 0x599, 0x59A, 0x59B };
static const int s_anMsg59D[7] = { 0x59D, -1, 0x59E, -1, -1, -1, -1 };
static const int s_anMsg5A4[7] = { 0x5A4, -1, 0x5A5, -1, -1, -1, -1 };
static const int s_anMsg5A9[7] = { 0x5A9, -1, 0x5AA, -1, -1, -1, -1 };
static const int s_anMsg5AE[7] = { 0x5AE, 0x5AF, 0x5B0, 0x5B1, 0x5B2, 0x5B3, 0x5B4 };
static const int s_anMsg5B6[7] = { 0x5B6, 0x5B7, 0x5B8, 0x5B9, 0x5BA, 0x5BB, 0x5BC };

// FUNCTION: DK4HD 0x140173d20
CMpRemains::CMpRemains() {
    m_pSprite = NULL;
}

// FUNCTION: DK4HD 0x140173d60
CMpRemains::~CMpRemains() {
}

// FUNCTION: DK4HD 0x140173df0
void CMpRemains::DoRevisitEvent(int nType) {
    int nSightId = GetCurrentTown()->GetSightID();
    int nMonth;
    int nDay;
    int nTime;
    GetWorldData()->GetMonthDayTick(&nMonth, &nDay, &nTime);
    nDay++;
    int nTargetDay = (GetCurrentTownID() + 1) % 28 + 1;
    switch (nType) {
    case 9:
        EventType9(nDay, nTargetDay);
        break;
    case 10:
        EventType10(nDay, nTargetDay);
        break;
    case 11:
        EventType11(nDay, nTargetDay, nSightId);
        break;
    }
}

// FUNCTION: DK4HD 0x140173f50
void CMpRemains::DoDiscoverEvent(int nType) {
    int nSightId = GetCurrentTown()->GetSightID();
    CRemains* pRemains = GetRemains(nSightId);

    g_Sound.StopBgm(0);
    g_Sound.PlaySe(0x32, 2, 1, 0.0f);
    g_ViewManager.SetLocked(1);
    CDDrawManager_ShowMouseCursor(reinterpret_cast<CDDrawManager*>(&g_DisplayManager), 0);

    {
        CEventBackEffect cEventEffect;
        cEventEffect.SetDestSprite(m_pSprite);
        SWaveState sWaveState;
        sWaveState.w0 = 0xA0;
        sWaveState.w1 = 0x3C;
        sWaveState.w2 = 0x1E;
        sWaveState.w3 = 0x5A;
        sWaveState.w4 = 2;
        cEventEffect.DoWave(&sWaveState);
    }

    m_pSprite->SetVisible(1);
    CDDrawManager_ShowMouseCursor(reinterpret_cast<CDDrawManager*>(&g_DisplayManager), 1);
    g_ViewManager.SetLocked(0);
    g_Sound.PlaySe(1, 2, 1, 0.0f);
    ShowNarrationMessageId(0x129, pRemains->GetName());

    int nGain = pRemains->Discover(GetCurrentTownID(), nType);
    if (!GetPlayerPersonIDLocal()) {
        nGain *= 2;
    }
    GetPlayerForce()->AddSeaPower(GetCurrentTown()->GetSeaArea(), nGain);
    ShowNarrationMessageId(0x12A, LongToString(nGain));
    SpreadFashion(nType);
}

// FUNCTION: DK4HD 0x1401742a0
void CMpRemains::EventType10(int nDay, int nTargetDay) {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int bYes = 0;
    if (nDay == nTargetDay) {
        bYes = ShowYesNoPersonId(pPerson, 0x58A);
    }
    if (!bYes) {
        ShowPersonMessageId(pPerson, 0x59F);
    } else {
        ShowPersonMessageId(pPerson, 0x58C);
        g_Sound.PlaySe(1, 2, 1, 0.0f);
        ApplyBonusToOfficers(2);
        ShowNarrationMessageId(0x12B);
        m_pTownScene->PassDays(1);
    }
}

// FUNCTION: DK4HD 0x1401743d0
void CMpRemains::EventType11(int nDay, int nTargetDay, int nSightId) {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int bYes = 0;
    if (nDay >= nTargetDay && nDay < nTargetDay + 3) {
        bYes = ShowYesNoPersonId(pPerson, 0x5A0, GetRemains(nSightId)->GetName());
    }
    if (!bYes) {
        ShowPersonMessageId(pPerson, 0x5A2);
    } else {
        ShowPersonMessageId(pPerson, 0x5A1);
        CPerson* pPriest = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(9));
        switch ((nDay + 1) % 5) {
        case 0:
            ShowPersonMessageId(pPriest, 0x58D);
            ShowPersonMessageId(pPriest, 0x5A3);
            ShowHeroMessageTable(s_anMsg5A4);
            ShowPersonMessageId(pPriest, 0x5A6);
            ShowHeroMessageTable(s_anMsg592);
            ShowNarrationMessageId(0x12C, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(3);
            break;
        case 1:
            ShowPersonMessageId(pPriest, 0x5A7);
            ShowNarrationMessageId(0x12F, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(4);
            break;
        case 2:
            ShowPersonMessageId(pPriest, 0x5A8);
            ShowHeroMessageTable(s_anMsg5A9);
            ShowPersonMessageId(pPriest, 0x5AB);
            ShowPersonMessageId(pPriest, 0x5AC);
            ShowNarrationMessageId(0x12C, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(5);
            break;
        case 3:
            ShowPersonMessageId(pPriest, 0x5AD);
            ShowHeroMessageTable(s_anMsg5AE);
            ShowPersonMessageId(pPriest, 0x5B5);
            ShowPersonMessageId(pPriest, 0x5AB);
            ShowHeroMessageTable(s_anMsg5B6);
            ShowNarrationMessageId(0x130, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(6);
            break;
        case 4:
            ShowPersonMessageId(pPriest, 0x5BD);
            ShowHeroMessageTable(s_anMsg5AE);
            ShowPersonMessageId(pPriest, 0x5BE);
            ShowHeroMessageTable(s_anMsg59D);
            ShowPersonMessageId(pPriest, 0x5BF);
            ShowNarrationMessageId(0x131, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(7);
            break;
        }
        m_pTownScene->PassDays(4);
    }
}

// FUNCTION: DK4HD 0x140174970
void CMpRemains::EventType9(int nDay, int nTargetDay) {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int bYes = 0;
    if (nDay == nTargetDay) {
        bYes = ShowYesNoPersonId(pPerson, 0x58B);
    }
    if (!bYes) {
        ShowPersonMessageId(pPerson, 0x45);
    } else {
        if ((nDay + 1) % 2 == 0) {
            ShowPersonMessageId(pPerson, 0x58D);
            ShowPersonMessageId(pPerson, 0x58E);
            ShowHeroMessageTable(s_anMsg58F);
            ShowPersonMessageId(pPerson, 0x591);
            ShowHeroMessageTable(s_anMsg592);
            ShowNarrationMessageId(0x12C, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(0);
        } else {
            ShowPersonMessageId(pPerson, 0x594);
            ShowHeroMessageTable(s_anMsg595);
            ShowPersonMessageId(pPerson, 0x59C);
            ShowHeroMessageTable(s_anMsg59D);
            ShowNarrationMessageId(0x12D, GetPlayerPersonLocal()->GetName());
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ApplyBonusToOfficers(1);
        }
        m_pTownScene->PassDays(1);
    }
}

// FUNCTION: DK4HD 0x140174be0
int SMpRemainsFlagByte::GetFlag(int nBit) const {
    return m_byFlags & BitMask8(nBit);
}

// FUNCTION: DK4HD 0x140174c40
static EPerson& operator++(EPerson& e) {
    e = static_cast<EPerson>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140174c70
static ETown& operator++(ETown& e) {
    e = static_cast<ETown>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140174ca0
void CMpRemains::Enter(CTownScene* pTownScene, int nType) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }

    int bDiscovered = GetRemains(GetCurrentTown()->GetSightID())->IsFlag0Set();

    CSize size;
    size.cx = 0x780;
    size.cy = 0x438;
    RECT rc;
    rc = MakeRect(POS_ZERO, AS_PT(size));

    g_DisplayManager.PushSpriteScreen(NULL);
    m_pSprite = new CSurfaceSprite;
    m_pSprite->Create(&size);
    m_pSprite->Attach(ScaleRect(rc, 1), 1, NULL);
    DrawRemainsImage(m_pSprite, GetCurrentTown()->GetSightID(), 0);

    if (bDiscovered) {
        DoRevisitEvent(nType);
    } else {
        DoDiscoverEvent(nType);
    }

    if (m_pSprite != NULL) {
        m_pSprite->Release();
        m_pSprite->Detach();
        delete m_pSprite;
        m_pSprite = NULL;
    }
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x140175110
void CMpRemains::SpreadFashion(int nType) {
    ETown aeTownTable[NUM_TOWN];
    int nVal = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->CountProofItems();
    if (GetCrtRandMod((nType == 11) ? 3 : 5) <= nVal) {
        EForce eForce = static_cast<EForce>(GetPlayerForceIdHelper());
        ETown eCurTown = GetCurrentTownID();
        int nCount = 0;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (eTown != eCurTown) {
                CTown* pTown = GetTownByID(eTown);
                if (pTown->IsValid() && pTown->GetShare(eForce) > 0) {
                    aeTownTable[nCount] = eTown;
                    nCount++;
                }
            }
        }
        if (nCount > 0) {
            int nLoop = nVal + ((nType == 11) ? 2 : 1);
            ETown eFashionTown = INVALID_TOWN;
            CTown* pCurTown = GetCurrentTown();
            for (int i = 0; i < nLoop; i++) {
                ETown eTarget = aeTownTable[GetCrtRandMod(nCount)];
                CTown* pTarget = GetTownByID(eTarget);
                if (pTarget != NULL) {
                    int nSlot = GetCrtRandMod(4);
                    while (DK4GAME_IS_PLAYING()) {
                        if (nSlot != INVALID_SPECIALPRODUCT &&
                            pCurTown->IsSpecialProductAvailable(static_cast<ESpecialProduct>(nSlot))) {
                            ETradingItem eItem = pCurTown->GetSpecialProductItem(static_cast<ESpecialProduct>(nSlot), 1);
                            if (pTarget->FindFashion(eItem) == INVALID_TOWNFASHION) {
                                pTarget->SetFashionFirst(eItem, GetCrtRandMod(5) + 1);
                                eFashionTown = eTarget;
                                break;
                            }
                        }
                        if (nSlot == 0) {
                            break;
                        }
                        nSlot--;
                    }
                }
            }
            if (eFashionTown != INVALID_TOWN) {
                ShowNarrationMessageId(0x12E, GetTownByID(eFashionTown)->GetName());
            }
        }
    }
}

// FUNCTION: DK4HD 0x140175550
void CMpRemains::ApplyBonusToOfficers(int nBonusType) {
    EForce eForce = static_cast<EForce>(GetPlayerForceIdHelper());
    for (EPerson ePerson = PERSON_MIN; ePerson < NUM_PERSON; ++ePerson) {
        CPerson* pPerson = GetPerson(ePerson);
        if (pPerson != NULL && pPerson->GetForce() == eForce) {
            int nHp;
            switch (nBonusType) {
            case 0:
                if (pPerson->GetAbility((EAbility)3) % 5 == GetCurrentTownID() % 5) {
                    pPerson->AddMentalExp(400, 1);
                } else {
                    pPerson->AddMentalExp(50, 1);
                }
                break;
            case 1:
                if (pPerson->GetAbility((EAbility)1) % 5 == GetCurrentTownID() % 5) {
                    pPerson->AddPhysicalExp(200, 1);
                } else {
                    pPerson->AddPhysicalExp(100, 1);
                }
                break;
            case 2:
                if (pPerson->GetAbility((EAbility)4) % 3 == GetCurrentTownID() % 3) {
                    pPerson->SetMood((EMood)2);
                }
                break;
            case 3:
                if (pPerson->GetAbility((EAbility)5) % 4 == GetCurrentTownID() % 4) {
                    pPerson->AddMentalExp(300, 1);
                } else {
                    pPerson->AddMentalExp(100, 1);
                }
                break;
            case 4:
                pPerson->SetMood((EMood)2);
                pPerson->AddMentalExp(20, 1);
                break;
            case 5:
                if (pPerson->GetAbility((EAbility)2) % 3 == GetCurrentTownID() % 3) {
                    pPerson->SetMood((EMood)0);
                }
                pPerson->AddExp(50, 100, 1);
                break;
            case 6:
                if (pPerson->GetAbility((EAbility)0) % 4 == GetCurrentTownID() % 4) {
                    pPerson->AddMentalExp(500, 1);
                }
                pPerson->AddPhysicalExp(100, 1);
                nHp = MaxInt(pPerson->GetHP() * 9 / 10, 1);
                pPerson->SetHP(nHp);
                break;
            case 7:
                if (pPerson->GetAbility((EAbility)0) % 5 == GetCurrentTownID() % 5) {
                    pPerson->SetCondition((ECondition)1);
                }
                pPerson->AddPhysicalExp(300, 1);
                nHp = MaxInt(pPerson->GetHP() * 9 / 10, 1);
                pPerson->SetHP(nHp);
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140175a60
static uint8_t BitMask8(int nBit) {
    return static_cast<uint8_t>(1 << nBit);
}
