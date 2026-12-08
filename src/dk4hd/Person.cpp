#include "Base/UiLayout.h"

#include "Person.h"
#include "ScreenEffect.h"
#include "Base/DisplayManager.h"

// External engine & game declarations (canonical build/x64 symbols)
enum EPost : int;

class CDk4Mouse {
public:
    void* GetMouseTexture();
    void SetState(int nState);
    void SetShow(int bShow);
};

class CMainWindow {
public:
    BOOL IsRunning();
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFmt, ...);
    char* GetBuffer();
};

class CSound {
public:
    void PlaySe(int nId, int nArg2, int nArg3, float fVol);
};

class CEventAnimation {
public:
    CEventAnimation();
    virtual ~CEventAnimation();
    BOOL Create(CSurfaceSprite* pSurface, int nId);
    int Play();
    void Release();

    uint8_t m_pad[0xA0];
};
static_assert(sizeof(CEventAnimation) == 0xA8, "CEventAnimation size must be 0xA8");

class CEventAnimOP : public CEventAnimation {
public:
    CEventAnimOP();
    virtual ~CEventAnimOP();

    int m_nFieldA8;
    int m_nFieldAC;
};
static_assert(sizeof(CEventAnimOP) == 0xB0, "CEventAnimOP size must be 0xB0");

class CItem : public CSaveObject {
public:
    int GetKind() const;
    ECabinKind GetCabinKind() const;
    int GetBonus() const;
};

class CItemElement {
public:
    CItem* GetItem(int eItem);
    BOOL IsPersonCaptainOrMain(EPerson ePerson);
};

class CFleet;

enum EFleetShip;
class CFleet : public CSaveObject {
public:
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    class CShip* GetShip(EFleetShip eSlot);
    int GetLeaderPersonId() const;
};

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    class CPlayerFleetData* GetPlayerFleet();
    CFleet* GetPlayerFleetRaw();
};

class CPlayerFleetData {
public:
    EPost GetPersonPost(EPerson ePerson);
    ECabinKind GetPersonCabinKind(EPerson ePerson);
    EPerson GetCabinPerson(EShipCabin eSlot);
};

class CShip : public CSaveObject {
public:
    int GetCaptainID() const;
};

class CShipElement {
public:
    int64_t FindShipByCaptain(int ePerson);
    CShip* GetShip(int eShip);
};


class CForce : public CSaveObject {
public:
    EPerson GetLeaderID() const;
};

struct SCabinKind {
    int GetSkill() const; // 0x14009bea0 (DeckPersonnel.cpp)
    int GetPrice() const; // 0x14009bcf0 (DeckPersonnel.cpp)
};

struct SPostInfo {
    const char* GetName() const; // 0x14009bcd0 (DeckPersonnel.cpp)
};

struct SZodiac {
    int GetAbility(int eAbility) const;
};

class CSceneManager {
public:
    CRect GetDisplayRect() const;
};

class CDk4Game {
public:
    int GetScenario() const;
    int GetCurSceneType() const;
    int GetCurSceneSubType() const;
};

class CSaveDataFile {
public:
    uint64_t ReadByte(unsigned char* pDst, unsigned long nFlag);
    uint64_t WriteByte(const unsigned char* pSrc, unsigned long nFlag);
    uint64_t Read(unsigned short* pDst, unsigned int nFlag);
    uint64_t Write(const unsigned short* pSrc, unsigned int nFlag);
    int ReadDword(unsigned int* pDst, unsigned int nFlag);
    int WriteDword(const unsigned int* pSrc, unsigned int nFlag);
};

extern CMainWindow g_MainWindow;
extern CScreenEffect g_ScreenEffect;
extern CRingStringBuffer g_RingStringBuffer;
extern CSound g_Sound;
extern CDk4Game g_Dk4Game;

extern BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRect, DWORD dwColor);
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pSurf, const POINT* pPt, int nFallback);
extern void WaitTimeOrTrigger(int nFrames, unsigned long* pdwStatus);
extern RECT ScaleRect(RECT rc, BOOL bScale);
extern RECT MakeRectSize(const POINT& pos, const POINT& size);

template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern unsigned int IntSqrtFixed8(unsigned int dwVal);
extern int GetCrtRandMod(int nMax);
extern char* LongToString(int32_t nValue);
extern const char* GetMessageText(int nMsgId);
extern void ShowNarrationMessageId(int nMsgId, ...);
extern void ShowNarrationMessage(const char* pszFmt, ...);

extern CItem* GetItem(int eItem);
extern CItemElement* GetItemElement();
extern CFleet* GetFleet(int eFleet);
extern CFleetElement* GetFleetElement();
extern CShipElement* GetShipElement();
extern CForce* GetForce(int eForce);  // 0x14008c7a0
extern int GetPlayerForceIdHelper();
extern CPersonElement* GetPersonElement();
extern const FixPersonName* GetFixPersonName(int ePerson);
extern SCabinKind* GetCabinKind(int eCabin);
extern const SPostInfo* GetPostInfo(int nRole);
extern const SZodiac* GetZodiac(int eZodiac);
extern BOOL IsGenericCaptain(EPerson ePerson);
extern CDk4Game* GetDk4Game();
extern CSmokeManager* GetSmokeManager();
extern int ScenarioToPerson(int nHeroIdx);
extern int fn_1400f1de0(void* pFleetElem, int ePerson);
extern void* fn_1400f2140(void* pFleet);

class CDDrawManager;
void CDDrawManager_SetMouseState(CDDrawManager* pThis, int nState);  // 0x14011f500 (GameMenu.cpp)
#define Person_SetMouseState(p, f) CDDrawManager_SetMouseState(reinterpret_cast<CDDrawManager*>(p), (f))

void CDDrawManager_ShowMouseCursor(CDDrawManager* pThis, BOOL bShow);  // 0x14011f560 (GameMenu.cpp)
#define Person_ShowMouseCursor(p, f) CDDrawManager_ShowMouseCursor(reinterpret_cast<CDDrawManager*>(p), (f))

int GetBustupIndex(BYTE byFace);  // 0x1400d6190 (EventAnimation.cpp)
#define Person_GetBustupIndex(f) GetBustupIndex(f)


CShip* GetShipByID(int eShip);  // 0x1400a8110 (DeckRemodel.cpp)
#define Person_GetShip(e) GetShipByID(e)

// Static tables
static const POINT s_ptHitAnyKeyColorKey = { 0, 0 };
static const SIZE s_szFaceSurface = { 160, 192 };

static const char* s_apszAbilityName[NUM_ABILITY] = {
    "\x91\xcc\x97\xcd",
    "\x95q\x8f\xb7",
    "\x96\xa3\x97\xcd",
    "\x92m\x97\xcd",
    "\x90\xb8\x90_",
    "\x89^\x90\xa8",
};

static const int s_anCabinTitleOffset[21] = {
    0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 1, 1, 2, 3, 4, 4, 5, 6, 7, 8, 8,
};

static POINT s_aptFaceOffset[NUM_FACELOCATION] = {
    { 48, 0 },
    { 80, 0 },
    { 112, 0 },
    { 80, 32 },
    { 80, 16 },
    { 72, 0 },
    { 104, 16 },
};

static const char* s_apszMoodName[NUM_MOOD] = {
    "\x83n\x83""C",
    "\x8c\xb3\x8b""C",
    "\x83\x8a\x83\x89\x83""b\x83N\x83X",
    "\x92\xca\x8f\xed",
    "\x95s\x8b@\x8c\x99",
    "\x8d\xac\x97\x90",
};

static const char* s_apszConditionName[NUM_CONDITION] = {
    "\x8c\x92\x8dN",
    "\x94\xe6\x98J",
    "\x8cy\x8f\x9d",
    "\x8f""d\x8f\x9d",
    "\x95m\x8e\x80",
    "\x8e\xbe\x95""a",
    "\x8e\x80\x96S",
};

static EAbility s_aeSkillAbility[NUM_SKILL][2] = {
    { ABILITY_BODY, ABILITY_SPIRIT },
    { ABILITY_CHARM, ABILITY_SPIRIT },
    { ABILITY_AGILITY, ABILITY_SPIRIT },
    { ABILITY_AGILITY, ABILITY_INTELLECT },
    { ABILITY_INTELLECT, ABILITY_SPIRIT },
    { ABILITY_BODY, ABILITY_AGILITY },
    { ABILITY_AGILITY, ABILITY_LUCK },
    { ABILITY_CHARM, ABILITY_INTELLECT },
    { ABILITY_INTELLECT, ABILITY_LUCK },
    { ABILITY_SPIRIT, ABILITY_LUCK },
};

static const char* s_apszSkillName[NUM_SKILL] = {
    "\x90\xb6\x96\xbd\x97\xcd",
    "\x93\x9d\x97\xa6\x97\xcd",
    "\x91\x80\x91""D\x8fp",
    "\x91\xaa\x97\xca\x8fp",
    "\x89\xef\x8cv\x8fp",
    "\x8c\x95\x93\xac\x8fp",
    "\x96\xbd\x92\x86\x97\xcd",
    "\x90\xe0\x93\xbe\x97\xcd",
    "\x96""d\x97\xaa\x8fp",
    "\x8a\xcf\x8e@\x97\xcd",
};

static EAbility s_aePhysicalAbilities[3] = { ABILITY_BODY, ABILITY_AGILITY, ABILITY_CHARM };
static EAbility s_aeMentalAbilities[3] = { ABILITY_INTELLECT, ABILITY_SPIRIT, ABILITY_LUCK };

extern const SPersonGrowthData g_aPersonGrowthData[];

// ============================================================================
// Part 1: Opening / Title Screen (0x1401c6d50..0x1401c7df9)
// ============================================================================

// FUNCTION: DK4HD 0x1401c6d50
CHitAnyKey::CHitAnyKey() {
    m_nFrame = 0;
}

// FUNCTION: DK4HD 0x1401c6fc0
void CHitAnyKey::Update() {
    if (++m_nFrame > 15) {
        m_nFrame = 0;
        SetVisible(IsDrawable() ? FALSE : TRUE);
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x1401c70e0
static BOOL IsOpeningAlive() {
    return g_MainWindow.IsRunning();
}

// FUNCTION: DK4HD 0x1401c7110
static void ShowOpeningLogos(char bFirst) {
    BOOL bFade = TRUE;
    BOOL bFaded = FALSE;
    DWORD dwStatus;
    CSurfaceSprite cSurfaceSprite;
    CRect rcPrimary = g_DisplayManager.GetPrimaryRect();
    CSize rcSize;
    rcSize.cx = rcPrimary.right;
    rcSize.cy = rcPrimary.bottom;
    int nFadeFrames = 15;

    if (bFade) {
        g_ScreenEffect.FadeOut(TRUE, nFadeFrames);
        bFaded = TRUE;
    }

    if (bFirst) {
        if (bFade) {
            cSurfaceSprite.Create(&rcSize);
            cSurfaceSprite.LoadG1TEx("TitleJP.dk4", 6, NULL, NULL, 0, 0);
            cSurfaceSprite.Attach(rcPrimary, 1, NULL);
        }
        if (bFade) {
            g_ScreenEffect.FadeIn(TRUE, nFadeFrames, ((CDk4Mouse*)(&cSurfaceSprite))->GetMouseTexture());
            bFaded = FALSE;
        }
        if (bFade) {
            dwStatus = 0;
            WaitTimeOrTrigger(30, &dwStatus);
        }
        if (bFade) {
            dwStatus = 15;
            WaitTimeOrTrigger(90, &dwStatus);
        }
        if (bFade) {
            g_ScreenEffect.FadeOut(TRUE, nFadeFrames);
            bFaded = TRUE;
        }
        cSurfaceSprite.Release();
    }

    if (bFade) {
        cSurfaceSprite.Create(&rcSize);
        cSurfaceSprite.LoadG1TEx("TitleJP.dk4", 7, NULL, NULL, 0, 0);
        if (!bFirst) {
            cSurfaceSprite.Attach(rcPrimary, 1, NULL);
        }
    }
    if (bFade) {
        g_ScreenEffect.FadeIn(TRUE, nFadeFrames, ((CDk4Mouse*)(&cSurfaceSprite))->GetMouseTexture());
        bFaded = FALSE;
    }
    if (bFade) {
        dwStatus = 15;
        WaitTimeOrTrigger(60, &dwStatus);
    }
    if (bFade) {
        g_ScreenEffect.FadeOut(TRUE, nFadeFrames);
        bFaded = TRUE;
    }
    cSurfaceSprite.Release();

    if (bFade) {
        cSurfaceSprite.Create(&rcSize);
        cSurfaceSprite.LoadG1TEx("TitleJP.dk4", 8, NULL, NULL, 0, 0);
    }
    if (bFade) {
        g_ScreenEffect.FadeIn(TRUE, nFadeFrames, ((CDk4Mouse*)(&cSurfaceSprite))->GetMouseTexture());
        bFaded = FALSE;
    }
    if (bFade) {
        dwStatus = 15;
        WaitTimeOrTrigger(60, &dwStatus);
    }
    if (bFade) {
        g_ScreenEffect.FadeOut(TRUE, nFadeFrames);
        bFaded = TRUE;
    }
    cSurfaceSprite.Detach();
    cSurfaceSprite.Release();

    if (bFade) {
        g_ScreenEffect.FadeIn(TRUE, 0, NULL);
        bFaded = FALSE;
    }
}

// FUNCTION: DK4HD 0x1401c76a0
static DWORD ShowTitleHitAnyKey() {
    RECT rcPrimary = { 0, 0, 1920, 1080 };
    CSurfaceSprite cSurfaceSprite;
    cSurfaceSprite.LoadFromFile("TitleJP.dk4", 2, 0, 0);
    cSurfaceSprite.Attach(ScaleRect(rcPrimary, TRUE), 1, NULL);

    POINT sizeHitAnyKey = { 400, 32 };
    POINT posHitAnyKey = { (1920 - sizeHitAnyKey.x) / 2, 905 };
    CHitAnyKey cHitAnyKey;
    cHitAnyKey.LoadFromFile("TitleJP.dk4", 3, 0, 0);
    CSurfaceBase_SetColorKeyPoint(&cHitAnyKey, &s_ptHitAnyKeyColorKey, -1);
    cHitAnyKey.Attach(ScaleRect(MakeRectSize(posHitAnyKey, sizeHitAnyKey), TRUE), 101, NULL);

    DWORD dwNoCheck = 0;
    WaitTimeOrTrigger(15, &dwNoCheck);
    DWORD dwCancel = 15;
    WaitTimeOrTrigger(900, &dwCancel);

    cHitAnyKey.Detach();
    cHitAnyKey.Release();
    cSurfaceSprite.Detach();
    cSurfaceSprite.Release();

    if (dwCancel != 0) {
        g_ScreenEffect.FadeOut(TRUE, 25);
        g_ScreenEffect.FadeIn(TRUE, 0, NULL);
    }
    return dwCancel;
}

static void PlayOpeningMovie();

// FUNCTION: DK4HD 0x1401c7ad0
void RunOpening() {
    SSpriteScreenState sScreenState(FALSE, TRUE, 0);
    g_DisplayManager.PushSpriteScreen(&sScreenState);
    char bFirst = 1;
    do {
        BOOL bSkip = FALSE;
        Person_SetMouseState(&g_DisplayManager, FALSE);
        Person_ShowMouseCursor(&g_DisplayManager, FALSE);
        if (!bSkip && IsOpeningAlive()) {
            ShowOpeningLogos(bFirst);
            bFirst = 0;
        }
        if (!bSkip && IsOpeningAlive()) {
            PlayOpeningMovie();
        }
        Person_ShowMouseCursor(&g_DisplayManager, TRUE);
        if (!IsOpeningAlive() || ShowTitleHitAnyKey()) {
            break;
        }
    } while (IsOpeningAlive());
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x1401c7c10
static void PlayOpeningMovie() {
    CSurfaceSprite cBackSurface;
    RECT rcPrimary = { 0, 0, 1920, 1080 };
    CSize sSize;
    sSize.cx = 1920;
    sSize.cy = 1080;
    cBackSurface.Create(&sSize);
    CSurface_FillRectColor(&cBackSurface, NULL, 0);
    cBackSurface.Attach(ScaleRect(rcPrimary, TRUE), 1, NULL);

    CEventAnimOP cEventAnimOP;
    if (!cEventAnimOP.Create((CSurfaceSprite*)&cBackSurface, 9)) {
        return;
    }
    cEventAnimOP.Play();
    cEventAnimOP.Release();
    cBackSurface.Detach();
    cBackSurface.Release();
}

// ============================================================================
// Part 2: Tiny helpers, EnumToByte, TByteEnumB::Get, operator++
// ============================================================================

// FUNCTION: DK4HD 0x1401c7e80
uint32_t ClampUint(uint32_t dwMin, uint32_t dwVal, uint32_t dwMax) {
    if (dwVal <= dwMin) {
        return dwMin;
    }
    if (dwMax <= dwVal) {
        return dwMax;
    }
    return dwVal;
}

// FUNCTION: DK4HD 0x1401c7f50
static uint8_t EnumToByte(const int& nVal) { return *(const uint8_t*)&nVal; }

// FUNCTION: DK4HD 0x1401c8910
static uint8_t EnumToByte(const EForce& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401caa10
static uint8_t EnumToByte(const EItem& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401cb1d0
static uint8_t EnumToByte(const EMood& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401cb490
static uint8_t EnumToByte(const EInfoLevel& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401cb4d0
static uint8_t EnumToByte(const ECondition& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401c7f70
template <>
int TByteEnumB<int>::Get() const { return m_byVal; }

// FUNCTION: DK4HD 0x1401c88d0
template <>
ECountry TByteEnumB<ECountry>::Get() const { return (ECountry)m_byVal; }

// FUNCTION: DK4HD 0x1401c88f0
template <>
EForce TByteEnumB<EForce>::Get() const { return (EForce)m_byVal; }

// FUNCTION: DK4HD 0x1401ca9f0
template <>
EItem TByteEnumB<EItem>::Get() const { return (EItem)m_byVal; }

// FUNCTION: DK4HD 0x1401cb1b0
template <>
EMood TByteEnumB<EMood>::Get() const { return (EMood)m_byVal; }

// FUNCTION: DK4HD 0x1401cb1f0
template <>
ECharacterType TByteEnumB<ECharacterType>::Get() const { return (ECharacterType)m_byVal; }

// FUNCTION: DK4HD 0x1401cb470
template <>
EInfoLevel TByteEnumB<EInfoLevel>::Get() const { return (EInfoLevel)m_byVal; }

// FUNCTION: DK4HD 0x1401cb4b0
template <>
ECondition TByteEnumB<ECondition>::Get() const { return (ECondition)m_byVal; }

// FUNCTION: DK4HD 0x1401cba90
template <>
ESex TByteEnumB<ESex>::Get() const { return (ESex)m_byVal; }

// FUNCTION: DK4HD 0x1401cbb90
template <>
EZodiac TByteEnumB<EZodiac>::Get() const { return (EZodiac)m_byVal; }

// FUNCTION: DK4HD 0x1401cc430
template <>
EPersonGrowthParam TByteEnumB<EPersonGrowthParam>::Get() const { return (EPersonGrowthParam)m_byVal; }

// Additional COMDAT getters linked from Person.obj
struct SPersonByteComdat1 { uint8_t v; int Get() const; };
struct SPersonByteComdat2 { uint8_t v; int Get() const; };
struct SPersonWordComdat1 { uint16_t v; uint16_t Get() const; };

// FUNCTION: DK4HD 0x1401cb450
int SPersonByteComdat1::Get() const { return v; }

// FUNCTION: DK4HD 0x1401cbab0
int SPersonByteComdat2::Get() const { return v; }

// FUNCTION: DK4HD 0x1401cbad0
uint16_t SPersonWordComdat1::Get() const { return v; }

// Prefix ++ operators
// FUNCTION: DK4HD 0x1401ca440
static EFleet& operator++(EFleet& eVal) {
    eVal = (EFleet)(eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x1401ca470
static EFleetShip& operator++(EFleetShip& eVal) {
    eVal = (EFleetShip)(eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x1401ca4a0
static EPersonEquip& operator++(EPersonEquip& eVal) {
    eVal = (EPersonEquip)(eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x1401ca4d0
static EShipCabin& operator++(EShipCabin& eVal) {
    eVal = (EShipCabin)(eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x1401cc220
static EPerson& operator++(EPerson& eVal) {
    eVal = (EPerson)(eVal + 1);
    return eVal;
}

enum EPersonEquipElem {
    PERSON_EQUIP_ELEM_ITEM0 = 2,
    PERSON_EQUIP_ELEM_COUNT = 5,
};

// FUNCTION: DK4HD 0x1401cc250
static EPersonEquipElem& operator++(EPersonEquipElem& eVal) {
    eVal = (EPersonEquipElem)(eVal + 1);
    return eVal;
}

// ============================================================================
// Part 3: CPerson & Person helpers (0x1401c7ed0..0x1401cbbd0)
// ============================================================================

// FUNCTION: DK4HD 0x1401c7ed0
CPerson::CPerson() {
}

// FUNCTION: DK4HD 0x1401c7f30
CPerson::~CPerson() {
}

// FUNCTION: DK4HD 0x1401c7f90
BOOL CPerson::AddAbility(EAbility eAbility, int nDelta) {
    int nOld = m_aAbility[eAbility].Get();
    int nNewAmount = Clamp<int>(0, m_aAbility[eAbility].m_byVal + nDelta, 100);
    if (nOld != nNewAmount) {
        m_aAbility[eAbility].m_byVal = EnumToByte(nNewAmount);
        return TRUE;
    }
    return FALSE;
}

static void AppendPhysicalAbilities(EAbility* aeAbility, int* pnCount);
static void AppendMentalAbilities(EAbility* aeAbility, int* pnCount);

// FUNCTION: DK4HD 0x1401c8070
void CPerson::AddExp(uint32_t dwPhysicalExp, uint32_t dwMentalExp, BOOL bShowEffect) {
    EAbility aeAbility[6];
    int nUpAbility = 0;

    if (dwPhysicalExp > 0) {
        int nOldLv = GetPhysicalLevel();
        m_dwPhysicalExp = ClampUint(0, m_dwPhysicalExp + dwPhysicalExp, 300000);
        if (nOldLv < GetPhysicalLevel()) {
            AppendPhysicalAbilities(aeAbility, &nUpAbility);
        }
    }
    if (dwMentalExp > 0) {
        int nOldLv = GetMentalLevel();
        m_dwMentalExp = ClampUint(0, m_dwMentalExp + dwMentalExp, 300000);
        if (nOldLv < GetMentalLevel()) {
            AppendMentalAbilities(aeAbility, &nUpAbility);
        }
    }
    if (nUpAbility > 0) {
        LevelUp(aeAbility, nUpAbility, bShowEffect);
    }
}

// FUNCTION: DK4HD 0x1401c8230
void CPerson::AddHP(int nDelta) {
    SetHP(Clamp<int>(0, m_wHP + nDelta, GetMaxHP()));
}

// FUNCTION: DK4HD 0x1401c82a0
void CPerson::AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect) {
    AddExp(0, dwMentalExp, bShowEffect);
}

// FUNCTION: DK4HD 0x1401c8300
void CPerson::AddMentalExpSilent(uint32_t dwMentalExp) {
    if (dwMentalExp > 0) {
        int nOldLv = GetTotalLevel();
        m_dwMentalExp = ClampUint(0, m_dwMentalExp + dwMentalExp, 300000);
        int nDiff = GetTotalLevel() - nOldLv;
        if (nDiff > 0) {
            EAbility aeAbility[6];
            int nAbility = 0;
            AppendMentalAbilities(aeAbility, &nAbility);
            for (int i = 0; i < nDiff; ++i) {
                LevelUp(aeAbility, 3, FALSE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401c8470
void CPerson::AddPhysicalExp(uint32_t dwPhysicalExp, BOOL bShowEffect) {
    AddExp(dwPhysicalExp, 0, bShowEffect);
}

// FUNCTION: DK4HD 0x1401c84d0
void CPerson::AddPhysicalExpSilent(uint32_t dwPhysicalExp) {
    if (dwPhysicalExp > 0) {
        int nOldLv = GetTotalLevel();
        m_dwPhysicalExp = ClampUint(0, m_dwPhysicalExp + dwPhysicalExp, 300000);
        int nDiff = GetTotalLevel() - nOldLv;
        if (nDiff > 0) {
            EAbility aeAbility[6];
            int nAbility = 0;
            AppendPhysicalAbilities(aeAbility, &nAbility);
            for (int i = 0; i < nDiff; ++i) {
                LevelUp(aeAbility, 3, FALSE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401c8640
BOOL CPerson::CanCommandSubFleet() const {
    switch (GetID()) {
    case 0x1B:
    case 0x20:
    case 0x22:
    case 0x26:
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401c86b0
EPersonEquip CPerson::FindEquipSlot(EItem eItem, BOOL bReplace) const {
    CItem* pItem = GetItem(eItem);
    switch (pItem->GetKind()) {
    case 2:
        if (bReplace || m_aEquip[0].m_byVal == INVALID_ITEM) {
            return PERSON_EQUIP_WEAPON;
        }
        break;
    case 3:
        if (bReplace || m_aEquip[1].m_byVal == INVALID_ITEM) {
            return PERSON_EQUIP_ARMOR;
        }
        break;
    case 4:
        for (EPersonEquip ePersonEquip = PERSON_EQUIP_ITEM0; ePersonEquip < NUM_PERSONEQUIP; ++ePersonEquip) {
            if (m_aEquip[ePersonEquip].m_byVal == INVALID_ITEM) {
                return ePersonEquip;
            }
        }
        if (bReplace) {
            return PERSON_EQUIP_ITEM2;
        }
        break;
    }
    return PERSON_EQUIP_NONE;
}

// FUNCTION: DK4HD 0x1401c8810
static int ApplyConditionModifier(int nValue, ECondition eCondition) {
    switch (eCondition) {
    case CONDITION_TIRED:
    case CONDITION_LIGHT_INJURY:
        nValue = nValue * 19 / 20;
        break;
    case CONDITION_HEAVY_INJURY:
        nValue /= 2;
        break;
    case CONDITION_DYING:
        nValue /= 10;
        break;
    case CONDITION_SICK:
        nValue = nValue * 3 / 5;
        break;
    }
    return nValue;
}

// FUNCTION: DK4HD 0x1401c8930
int CPerson::GetAbility(EAbility eAbility) const {
    return m_aAbility[eAbility].Get();
}

// FUNCTION: DK4HD 0x1401c8980
const char* GetAbilityName(EAbility eAbility) {
    if (eAbility >= 0 && eAbility < NUM_ABILITY) {
        return s_apszAbilityName[eAbility];
    }
    return "";
}

// FUNCTION: DK4HD 0x1401c89c0
EFleet GetPersonFleet(EPerson ePerson) {
    return (EFleet)fn_1400f1de0(GetFleetElement(), ePerson);
}

// FUNCTION: DK4HD 0x1401c8a00
int CPerson::GetBaseSkill(ESkill eSkill) const {
    return GetSkillRaw(eSkill, TRUE);
}

// FUNCTION: DK4HD 0x1401c8a50
POINT GetRectCenter(const RECT& rc) {
    POINT pt;
    pt.x = (rc.left + rc.right) / 2;
    pt.y = (rc.top + rc.bottom) / 2;
    return pt;
}

// FUNCTION: DK4HD 0x1401c8ae0
int GetCabinTitleMsgId(int nIdx) {
    if (nIdx >= 0 && nIdx < 21) {
        return s_anCabinTitleOffset[nIdx] + 0xA7;
    }
    return 0xA7;
}

// FUNCTION: DK4HD 0x1401c8b20
ECountry CPerson::GetCountry() const {
    return m_eCountry.Get();
}

// FUNCTION: DK4HD 0x1401c8b70
CItem* CPerson::GetEquipItem(EPersonEquip eSlot) const {
    EItem eItem = GetEquipItemID(eSlot);
    if (eItem != INVALID_ITEM) {
        return GetItem(eItem);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401c8be0
EItem CPerson::GetEquipItemID(EPersonEquip eSlot) const {
    return m_aEquip[eSlot].Get();
}

// FUNCTION: DK4HD 0x1401c8c30
uint32_t CPerson::GetTotalExp() const {
    return GetPhysicalExp() + GetMentalExp();
}

// FUNCTION: DK4HD 0x1401c8c90
POINT CPerson::GetFaceOffset() const {
    if (m_byFaceLocation >= 0 && m_byFaceLocation < NUM_FACELOCATION) {
        return s_aptFaceOffset[m_byFaceLocation];
    }
    return s_aptFaceOffset[1];
}

// FUNCTION: DK4HD 0x1401c8d20
const char* CPerson::GetFamilyName() const {
    return GetFixPersonName(GetID())->family;
}

// FUNCTION: DK4HD 0x1401c8d70
const char* CPerson::GetFirstAndLastName() const {
    return FormatPersonFullName(GetFirstName(), NULL, GetFamilyName());
}

// FUNCTION: DK4HD 0x1401c8df0
const char* CPerson::GetFirstAndMiddleName() const {
    const char* pszMiddle = GetMiddleName();
    if (pszMiddle != NULL && *pszMiddle != '\0') {
        return g_RingStringBuffer.Format("%s\x81""E%s", GetFirstName(), pszMiddle);
    } else {
        return GetFirstName();
    }
}

// FUNCTION: DK4HD 0x1401c8ea0
const char* CPerson::GetFirstName() const {
    return GetFixPersonName(GetID())->first;
}

// FUNCTION: DK4HD 0x1401c8ef0
EForce CPerson::GetForce() const {
    return m_eForce.Get();
}

// FUNCTION: DK4HD 0x1401c8f40
const char* CPerson::GetFullName() const {
    return FormatPersonFullName(GetFirstName(), GetMiddleName(), GetFamilyName());
}

// FUNCTION: DK4HD 0x1401c8ff0
int CPerson::GetHP() const {
    return m_wHP;
}

// FUNCTION: DK4HD 0x1401c9010
EPerson CPerson::GetID() const {
    return GetPersonElement()->GetID(this);
}

// FUNCTION: DK4HD 0x1401c9060
int CPerson::GetEquipSkillBonus(ESkill eSkill, ECabinKind eCabin) const {
    int nTotal = 0;
    for (EPersonEquip ePersonEquip = PERSON_EQUIP_WEAPON; ePersonEquip < NUM_PERSONEQUIP; ++ePersonEquip) {
        nTotal += GetEquipItemSkillBonus(eSkill, eCabin, ePersonEquip);
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1401c9110
int CPerson::GetEquipItemSkillBonus(ESkill eSkill, ECabinKind eCabin, EPersonEquip eSlot) const {
    EItem eItem = m_aEquip[eSlot].Get();
    if (eItem != INVALID_ITEM) {
        int nBonus = 0;
        CItem* pItem = GetItemElement()->GetItem(eItem);
        if (eSkill == SKILL_SWORDSMANSHIP && (pItem->GetKind() == 2 || pItem->GetKind() == 3)) {
            nBonus += pItem->GetBonus();
        } else {
            ECabinKind eEffectCabin = (ECabinKind)pItem->GetCabinKind();
            if (eEffectCabin != INVALID_CABINKIND && (ESkill)GetCabinKind(eEffectCabin)->GetSkill() == eSkill) {
                if (eCabin == 5 || GetItemElement()->IsPersonCaptainOrMain(GetID()) || eCabin == eEffectCabin) {
                    nBonus += pItem->GetBonus();
                }
            }
        }
        return nBonus;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401c92a0
int CPerson::GetTotalLevel() const {
    return GetPhysicalLevel() + GetMentalLevel();
}

// FUNCTION: DK4HD 0x1401c9300
uint32_t CPerson::GetMentalExp() const {
    return m_dwMentalExp;
}

// FUNCTION: DK4HD 0x1401c9320
int CPerson::GetMentalLevel() const {
    uint32_t dwLv = IntSqrtFixed8(GetMentalExp() / 30) / 256;
    return (int)ClampUint(0, dwLv, 100);
}

// FUNCTION: DK4HD 0x1401c93a0
EMood CPerson::GetMood() const {
    return m_eMood.Get();
}

// FUNCTION: DK4HD 0x1401c93f0
const char* CPerson::GetMoodName() const {
    EMood eMood = GetMood();
    if (eMood >= 0 && eMood < NUM_MOOD) {
        return s_apszMoodName[eMood];
    }
    return "";
}

// FUNCTION: DK4HD 0x1401c9460
const char* CPerson::GetDisplayName() const {
    EPerson eID = GetID();
    if (IsGenericCaptain(eID)) {
        return "\x90\x85\x95v";
    } else if (eID < 0x62) {
        return GetFirstAndLastName();
    } else {
        return GetFirstName();
    }
}

// FUNCTION: DK4HD 0x1401c94f0
ECharacterType CPerson::GetCharacterType() const {
    return m_eCharType.Get();
}

// FUNCTION: DK4HD 0x1401c9540
const char* CPerson::GetMiddleName() const {
    return GetFixPersonName(GetID())->middle;
}

// FUNCTION: DK4HD 0x1401c9590
const char* CPerson::GetName() const {
    if (GetID() < 0x62) {
        return GetFullName();
    } else {
        return GetFirstName();
    }
}

// FUNCTION: DK4HD 0x1401c9600
int CPerson::GetNameLength() const {
    return 0x34;
}

// FUNCTION: DK4HD 0x1401c9610
int CPerson::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1401c9650
int CPerson::GetObjectType() const {
    return 1;
}

// FUNCTION: DK4HD 0x1401c9660
EPersonKind GetPersonKindByID(EPerson ePerson) {
    if (ePerson == 0x59) {
        return PERSON_KIND_6;
    } else if (ePerson == 0xC5) {
        return PERSON_KIND_7;
    } else if (ePerson < 7) {
        return PERSON_KIND_0;
    } else if (ePerson < 0x4A) {
        return PERSON_KIND_1;
    } else if (ePerson < 0x57) {
        return PERSON_KIND_2;
    } else if (ePerson < 0x62) {
        return PERSON_KIND_3;
    } else if (ePerson < 0xD6) {
        return PERSON_KIND_4;
    } else {
        return PERSON_KIND_5;
    }
}

// FUNCTION: DK4HD 0x1401c9700
const char* FormatPersonFullName(const char* pszFirst, const char* pszMiddle, const char* pszFamily) {
    char* pszBuf = g_RingStringBuffer.GetBuffer();
    lstrcpyA(pszBuf, pszFirst);
    if (pszMiddle != NULL && *pszMiddle != '\0') {
        lstrcatA(pszBuf, "\x81""E");
        lstrcatA(pszBuf, pszMiddle);
    }
    if (pszFamily != NULL && *pszFamily != '\0') {
        lstrcatA(pszBuf, "\x81""E");
        lstrcatA(pszBuf, pszFamily);
    }
    return pszBuf;
}

// FUNCTION: DK4HD 0x1401c97f0
uint32_t CPerson::GetPhysicalExp() const {
    return m_dwPhysicalExp;
}

// FUNCTION: DK4HD 0x1401c9810
int CPerson::GetPhysicalLevel() const {
    uint32_t dwLv = IntSqrtFixed8(GetPhysicalExp() / 30) / 256;
    return (int)ClampUint(0, dwLv, 100);
}

// FUNCTION: DK4HD 0x1401c9890
ECondition CPerson::GetCondition() const {
    return m_eCondition.Get();
}

// FUNCTION: DK4HD 0x1401c98e0
const char* CPerson::GetConditionName() const {
    ECondition eCond = GetCondition();
    if (eCond >= 0 && eCond < NUM_CONDITION) {
        return s_apszConditionName[eCond];
    }
    return "";
}

// FUNCTION: DK4HD 0x1401c9950
static CFleet* GetPlayerMainFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1401c9990
static CShip* GetPlayerFlagShip() {
    return (CShip*)GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401c99d0
static EFleet GetPlayerMainFleetID() {
    return (EFleet)GetFleetElement()->GetPlayerFleetID();
}

// FUNCTION: DK4HD 0x1401c9a10
EInfoLevel CPerson::GetInfoLevel() const {
    return m_eInfoLevel.Get();
}

// FUNCTION: DK4HD 0x1401c9a60
const char* CPerson::GetRoleName(BOOL bDetailed) const {
    EForce eForce = GetForce();
    if (eForce != INVALID_FORCE) {
        if (::GetForce(eForce)->GetLeaderID() == GetID()) {
            return "\x91\x8d\x90\x83";
        }
        EFleet eFleet = (EFleet)fn_1400f1de0(GetFleetElement(), GetID());
        if (eFleet != INVALID_FLEET) {
            if (bDetailed) {
                return g_RingStringBuffer.Format("%s\x92\xf1\x93\xc2", (const char*)fn_1400f2140(GetFleet(eFleet)));
            } else {
                return g_RingStringBuffer.Format("%s", (const char*)fn_1400f2140(GetFleet(eFleet)));
            }
        }
        if (GetForce() == (EForce)GetPlayerForceIdHelper()) {
            int nRole = (int)((CPlayerFleetData*)GetPlayerFlagShip())->GetPersonPost(GetID());
            if (nRole != 0x11 && nRole != 0) {
                return GetPostInfo(nRole)->GetName();
            }
            EShip eShip = (EShip)GetShipElement()->FindShipByCaptain(GetID());
            if (eShip != INVALID_SHIP) {
                if (bDetailed) {
                    return g_RingStringBuffer.Format("%s\x8a\xcd\x92\xb7", Person_GetShip(eShip)->GetName());
                } else {
                    CFleet* pFleet = GetPlayerMainFleet();
                    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                        CShip* pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip((EFleetShip)eFleetShip);
                        if (pShip != NULL && (EPerson)pShip->GetCaptainID() == GetID()) {
                            return g_RingStringBuffer.Format("%s\x94\xd4\x8a\xcd", LongToString(eFleetShip + 1));
                        }
                    }
                }
            }
        }
    }
    return "";
}

static int ClampSkillValue(int nVal);

// FUNCTION: DK4HD 0x1401c9dc0
int CPerson::GetSkillRaw(ESkill eSkill, BOOL bUseMood) const {
    int nLv = GetTotalLevel();
    if (nLv > 200) {
        nLv = 200;
    }
    int nSum = 0;
    if (bUseMood) {
        nSum = GetMoodAdjustedAbility(GetSkillAbility(eSkill, 0)) + GetMoodAdjustedAbility(GetSkillAbility(eSkill, 1));
    } else {
        nSum = GetAbility(GetSkillAbility(eSkill, 0)) + GetAbility(GetSkillAbility(eSkill, 1));
    }
    nSum = nSum * (nLv + 100) / 150;
    return ClampSkillValue(nSum);
}

// FUNCTION: DK4HD 0x1401c9f10
ESex CPerson::GetSex() const {
    return m_eSex.Get();
}

// FUNCTION: DK4HD 0x1401c9f60
const char* CPerson::GetSexName() const {
    return (GetSex() == SEX_FEMALE) ? "\x8f\x97" : "\x92j";
}

// FUNCTION: DK4HD 0x1401c9fd0
int CPerson::GetSkill(ESkill eSkill) const {
    ECabinKind eCabin = INVALID_CABINKIND;
    if (GetForce() == (EForce)GetPlayerForceIdHelper()) {
        eCabin = ((CPlayerFleetData*)GetPlayerFlagShip())->GetPersonCabinKind(GetID());
    }
    return GetSkillWithCabin(eSkill, eCabin);
}

// FUNCTION: DK4HD 0x1401ca080
EAbility GetSkillAbility(ESkill eSkill, int nSlot) {
    if (eSkill >= 0 && eSkill < NUM_SKILL && nSlot >= 0 && nSlot < 2) {
        return s_aeSkillAbility[eSkill][nSlot];
    }
    return ABILITY_INVALID;
}

// FUNCTION: DK4HD 0x1401ca0e0
int CPerson::GetMoodAdjustedAbility(EAbility eAbility) const {
    int nVal = GetAbility(eAbility);
    switch (GetMood()) {
    case MOOD_HIGH:
        switch (eAbility) {
        case ABILITY_BODY:
            nVal = nVal * 11 / 10;
            break;
        case ABILITY_AGILITY:
            nVal = nVal * 105 / 100;
            break;
        case ABILITY_INTELLECT:
            nVal = nVal * 95 / 100;
            break;
        case ABILITY_SPIRIT:
            nVal = nVal * 105 / 100;
            break;
        }
        break;
    case MOOD_FINE:
        if (eAbility == ABILITY_BODY || eAbility == ABILITY_SPIRIT) {
            nVal = nVal * 105 / 100;
        }
        break;
    case MOOD_RELAX:
        if (eAbility == ABILITY_INTELLECT) {
            nVal = nVal * 105 / 100;
        }
        break;
    case MOOD_BAD:
        if (eAbility == ABILITY_SPIRIT) {
            nVal = nVal * 95 / 100;
        }
        break;
    case MOOD_CONFUSED:
        if (eAbility == ABILITY_BODY) {
            nVal = nVal * 95 / 100;
        } else if (eAbility == ABILITY_INTELLECT) {
            nVal = nVal * 9 / 10;
        }
        break;
    }
    return nVal;
}

// FUNCTION: DK4HD 0x1401ca2c0
int CPerson::GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const {
    int nVal = GetBaseSkill(eSkill) + GetEquipSkillBonus(eSkill, eCabin);
    nVal = ApplyConditionModifier(nVal, GetCondition());
    return ClampSkillValue(nVal);
}

// FUNCTION: DK4HD 0x1401ca360
const char* GetSkillName(ESkill eSkill) {
    if (eSkill >= 0 && eSkill < NUM_SKILL) {
        return s_apszSkillName[eSkill];
    }
    return "";
}

// FUNCTION: DK4HD 0x1401ca3a0
const SZodiacData* CPerson::GetZodiacData() const {
    return (const SZodiacData*)::GetZodiac(GetZodiac());
}

// FUNCTION: DK4HD 0x1401ca3f0
EZodiac CPerson::GetZodiac() const {
    return m_eZodiac.Get();
}

// FUNCTION: DK4HD 0x1401ca500
BOOL CPerson::IsInPlayerMainFleet() const {
    if (IsPlayerForce()) {
        EPerson eID = GetID();
        for (EFleet eFleet = (EFleet)0; eFleet < 0x45; ++eFleet) {
            if (eFleet == GetPlayerMainFleetID()) {
                continue;
            }
            CFleet* pFleet = GetFleet(eFleet);
            if (pFleet->IsValid() && (EForce)pFleet->GetForceID() == (EForce)GetPlayerForceIdHelper() && (EPerson)pFleet->GetLeaderPersonId() == eID) {
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401ca620
BOOL CPerson::IsPlayerForce() const {
    return (GetForce() == (EForce)GetPlayerForceIdHelper()) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401ca690
int CPerson::IsValid() const {
    return (m_eCondition.m_byVal != CONDITION_DEAD) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401ca6f0
BOOL IsPersonAssignedToPlayerFleet(EPerson ePerson) {
    CFleet* pFleet = GetPlayerMainFleet();
    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip((EFleetShip)eFleetShip);
        if (pShip != NULL && (EPerson)pShip->GetCaptainID() == ePerson) {
            return TRUE;
        }
    }
    CShip* pFlagShip = GetPlayerFlagShip();
    for (EShipCabin eShipCabin = (EShipCabin)0; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (((CPlayerFleetData*)pFlagShip)->GetCabinPerson(eShipCabin) == ePerson) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401ca810
BOOL CPerson::IsPlayer() const {
    return FALSE;
}

// FUNCTION: DK4HD 0x1401ca820
BOOL CPerson::IsQualifiedForCabin(ECabinKind eCabin) const {
    const SCabinKind* pCabin = GetCabinKind(eCabin);
    if (pCabin != NULL) {
        ESkill eSkill = (ESkill)pCabin->GetSkill();
        if (eSkill != INVALID_SKILL) {
            return (pCabin->GetPrice() <= GetSkillWithCabin(eSkill, eCabin)) ? TRUE : FALSE;
        } else {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401ca8f0
BOOL CPerson::IsQualifiedForCabinWithoutEquip(ECabinKind eCabin, EPersonEquip eSlot) const {
    const SCabinKind* pCabin = GetCabinKind(eCabin);
    if (pCabin != NULL) {
        ESkill eSkill = (ESkill)pCabin->GetSkill();
        if (eSkill != INVALID_SKILL) {
            int nBonus = GetEquipItemSkillBonus(eSkill, eCabin, eSlot);
            return (pCabin->GetPrice() + nBonus <= GetSkillWithCabin(eSkill, eCabin)) ? TRUE : FALSE;
        } else {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401caa30
void CPerson::LevelUp(const EAbility* aeAbility, int nCount, BOOL bShowEffect) {
    BOOL bShowMsg = FALSE;
    if (bShowEffect) {
        bShowEffect = (IsPlayerForce() && IsPersonAssignedToPlayerFleet(GetID())) ? TRUE : FALSE;
        if (bShowEffect) {
            switch (GetDk4Game()->GetCurSceneType()) {
            case 0:
                if (GetDk4Game()->GetCurSceneSubType() == 1) {
                    bShowEffect = FALSE;
                }
                break;
            case 2:
                bShowMsg = TRUE;
                break;
            }
        }
    }

    if (bShowEffect) {
        if (bShowMsg) {
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ShowNarrationMessageId(0x169, GetFirstName());
        } else {
            POINT pos = GetRectCenter(((const CSceneManager*)GetDk4Game())->GetDisplayRect());
            pos.x -= 52;
            pos.y -= 12;
            const char* pszMsg = g_RingStringBuffer.Format(GetMessageText(0x68), GetFirstName());
            GetSmokeManager()->Add(pszMsg, pos, 48, 301);
        }
    }

    int nOldMaxHP = GetMaxHP();
    const SZodiacData* pZodiac = GetZodiacData();
    if (pZodiac != NULL) {
        char szBuff[768];
        szBuff[0] = '\0';
        for (int i = 0; i < nCount; ++i) {
            EAbility eAbility = aeAbility[i];
            int nRate = ((const SZodiac*)pZodiac)->GetAbility(eAbility);
            int nUp = GetCrtRandMod(2) + GetCrtRandMod(nRate + 3) / 2;
            if (nUp > 0 && AddAbility(eAbility, nUp) && bShowMsg) {
                char* pszEnd = szBuff;
                while (*pszEnd != '\0') {
                    ++pszEnd;
                }
                wsprintfA(pszEnd, GetMessageText(0x16A), GetAbilityName(eAbility), LongToString(nUp));
                lstrcatA(pszEnd, "\n");
            }
        }
        if (bShowMsg && szBuff[0] != '\0') {
            ShowNarrationMessage(szBuff);
        }
    }

    int nNewMaxHP = GetMaxHP();
    if (nOldMaxHP < nNewMaxHP) {
        AddHP(nNewMaxHP - nOldMaxHP);
    }
}

// FUNCTION: DK4HD 0x1401cafe0
int CPerson::Load(CSaveDataFile* pFile) {
    pFile->ReadByte((unsigned char*)(&m_eForce), 0);
    pFile->ReadByte((unsigned char*)(&m_eInfoLevel), 0);
    if (GetID() < 0x57) {
        for (int i = 0; i < NUM_ABILITY; ++i) {
            pFile->ReadByte((unsigned char*)(&m_aAbility[i]), 0);
        }
        pFile->ReadDword((unsigned int*)(&m_dwPhysicalExp), 0);
        pFile->ReadDword((unsigned int*)(&m_dwMentalExp), 0);
        pFile->Read((unsigned short*)(&m_wHP), 0);
        pFile->ReadByte((unsigned char*)(&m_eCondition), 0);
        pFile->ReadByte((unsigned char*)(&m_eMood), 0);
        for (int i = 0; i < NUM_PERSONEQUIP; ++i) {
            pFile->ReadByte((unsigned char*)(&m_aEquip[i]), 0);
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401cb210
CSurface* CPerson::CreateFaceSurface() const {
    CSurface* pSurface = NULL;
    pSurface = new CSurface();
    if (pSurface->Create((const CSize*)&s_szFaceSurface)) {
        RECT rcSrc;
        rcSrc = MakeRectSize(GetFaceOffset(), *(const POINT*)&s_szFaceSurface);
        pSurface->LoadG1TEx("mainbox.dk4", 7, NULL, &rcSrc, 0, 0);
        pSurface->LoadG1TEx("bustup.dk4", Person_GetBustupIndex(m_byBustup), NULL, &rcSrc, 0, 0);
    }
    return pSurface;
}

// FUNCTION: DK4HD 0x1401cb4f0
int CPerson::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte((const unsigned char*)(&m_eForce), 0);
    pFile->WriteByte((const unsigned char*)(&m_eInfoLevel), 0);
    if (GetID() < 0x57) {
        for (int i = 0; i < NUM_ABILITY; ++i) {
            pFile->WriteByte((const unsigned char*)(&m_aAbility[i]), 0);
        }
        pFile->WriteDword((const unsigned int*)(&m_dwPhysicalExp), 0);
        pFile->WriteDword((const unsigned int*)(&m_dwMentalExp), 0);
        pFile->Write((const unsigned short*)(&m_wHP), 0);
        pFile->WriteByte((const unsigned char*)(&m_eCondition), 0);
        pFile->WriteByte((const unsigned char*)(&m_eMood), 0);
        for (int i = 0; i < NUM_PERSONEQUIP; ++i) {
            pFile->WriteByte((const unsigned char*)(&m_aEquip[i]), 0);
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401cb6c0
void CPerson::SetAbility(EAbility eAbility, int nVal) {
    m_aAbility[eAbility].m_byVal = EnumToByte(nVal);
}

// FUNCTION: DK4HD 0x1401cb720
void CPerson::SetEquipItem(EPersonEquip eSlot, EItem eItem) {
    m_aEquip[eSlot].m_byVal = EnumToByte(eItem);
}

// FUNCTION: DK4HD 0x1401cb780
void CPerson::SetForce(EForce eForce) {
    m_eForce.m_byVal = EnumToByte(eForce);
}

// FUNCTION: DK4HD 0x1401cb7d0
void CPerson::SetHP(int nHP) {
    if (m_wHP > 0 && nHP <= 0) {
        SetCondition(CONDITION_DYING);
        AddPhysicalExp(400, FALSE);
    }
    m_wHP = (uint16_t)nHP;
}

// FUNCTION: DK4HD 0x1401cb860
static void AppendMentalAbilities(EAbility* aeAbility, int* pnCount) {
    for (int i = 0; i < 3; ++i) {
        aeAbility[*pnCount] = s_aeMentalAbilities[i];
        ++(*pnCount);
    }
}

// FUNCTION: DK4HD 0x1401cb8f0
void CPerson::SetMood(EMood eMood) {
    m_eMood.m_byVal = EnumToByte(eMood);
}

// FUNCTION: DK4HD 0x1401cb940
static void AppendPhysicalAbilities(EAbility* aeAbility, int* pnCount) {
    for (int i = 0; i < 3; ++i) {
        aeAbility[*pnCount] = s_aePhysicalAbilities[i];
        ++(*pnCount);
    }
}

// FUNCTION: DK4HD 0x1401cb9d0
void CPerson::SetCondition(ECondition eCondition) {
    m_eCondition.m_byVal = EnumToByte(eCondition);
}

// FUNCTION: DK4HD 0x1401cba20
void CPerson::SetInfoLevel(EInfoLevel eLevel, BOOL bOnlyUpgrade) {
    if (!bOnlyUpgrade || m_eInfoLevel.m_byVal < eLevel) {
        m_eInfoLevel.m_byVal = EnumToByte(eLevel);
    }
}

// FUNCTION: DK4HD 0x1401cbaf0
EPersonEquip CPerson::FindEquippedItem(EItem eItem) const {
    for (EPersonEquip ePersonEquip = PERSON_EQUIP_WEAPON; ePersonEquip < NUM_PERSONEQUIP; ++ePersonEquip) {
        if (m_aEquip[ePersonEquip].m_byVal == eItem) {
            return ePersonEquip;
        }
    }
    return PERSON_EQUIP_NONE;
}

// FUNCTION: DK4HD 0x1401cbbb0
static int ClampSkillValue(int nVal) {
    return Clamp<int>(0, nVal, 500);
}

// ============================================================================
// Part 4: CPersonElement & SPersonGrowthData (0x1401cbbf0..0x1401cc601)
// ============================================================================

// FUNCTION: DK4HD 0x1401cbbf0
int CPersonElement::GetGrowthParamByMonth(int nIdx, int nMonth) const {
    return g_aPersonGrowthData[nIdx].GetParamByMonth(nMonth);
}

// FUNCTION: DK4HD 0x1401cbc60
int CPersonElement::GetGrowthParamRaw(int nIdx, int nParamIdx) const {
    return g_aPersonGrowthData[nIdx].GetParamRaw(nParamIdx);
}

// FUNCTION: DK4HD 0x1401cbcd0
const SPersonGrowthData* CPersonElement::GetGrowthData(int nIdx) const {
    return &g_aPersonGrowthData[nIdx];
}

// FUNCTION: DK4HD 0x1401cbd00
EPerson CPersonElement::FindItemOwner(EItem eItem) const {
    CItem* pItem = GetItem(eItem);
    int nType = pItem->GetKind();
    switch (nType) {
    case 2:
        for (EPerson ePerson = (EPerson)0; ePerson < NUM_PERSON; ++ePerson) {
            CPerson* pPerson = ((CPersonElement*)this)->GetPerson(ePerson);
            if (pPerson->GetEquipItemID(PERSON_EQUIP_WEAPON) == eItem) {
                return ePerson;
            }
        }
        break;
    case 3:
        for (EPerson ePerson = (EPerson)0; ePerson < NUM_PERSON; ++ePerson) {
            CPerson* pPerson = ((CPersonElement*)this)->GetPerson(ePerson);
            if (pPerson->GetEquipItemID(PERSON_EQUIP_ARMOR) == eItem) {
                return ePerson;
            }
        }
        break;
    case 4:
        for (EPerson ePerson = (EPerson)0; ePerson < NUM_PERSON; ++ePerson) {
            CPerson* pPerson = ((CPersonElement*)this)->GetPerson(ePerson);
            for (EPersonEquipElem ePersonEquip = PERSON_EQUIP_ELEM_ITEM0; ePersonEquip < PERSON_EQUIP_ELEM_COUNT; ++ePersonEquip) {
                if (pPerson->GetEquipItemID((EPersonEquip)ePersonEquip) == eItem) {
                    return ePerson;
                }
            }
        }
        break;
    }
    return INVALID_PERSON;
}

// FUNCTION: DK4HD 0x1401cbf50
int SPersonGrowthData::GetParamByMonth(int nMonth) const {
    int nIdx = ClampMonthIndex(nMonth);
    return m_aParam[nIdx].Get();
}

// FUNCTION: DK4HD 0x1401cbfb0
CPerson* CPersonElement::GetPersonRaw(EPerson ePerson) {
    return &m_aPerson[ePerson];
}

// FUNCTION: DK4HD 0x1401cbfe0
EPerson CPersonElement::GetID(const CPerson* pPerson) const {
    if (pPerson->IsPlayer()) {
        return GetPlayerPersonID();
    } else {
        EPerson eID = (EPerson)(pPerson - m_aPerson);
        return eID;
    }
}

// FUNCTION: DK4HD 0x1401cc070
EPersonKind CPerson::GetPersonKind() const {
    return GetPersonKindByID(GetID());
}

// FUNCTION: DK4HD 0x1401cc0c0
CPerson* CPersonElement::GetPerson(EPerson ePerson) {
    if (ePerson == GetPlayerPersonID()) {
        return GetPlayer();
    } else {
        return GetPersonRaw(ePerson);
    }
}

// FUNCTION: DK4HD 0x1401cc130
EPerson CPersonElement::GetPlayerPersonID() const {
    return (EPerson)ScenarioToPerson(g_Dk4Game.GetScenario());
}

// FUNCTION: DK4HD 0x1401cc180
CPlayerPerson* CPersonElement::GetPlayer() {
    return &m_PlayerPerson;
}

// FUNCTION: DK4HD 0x1401cc1a0
int ClampMonthIndex(int nMonth) {
    if (nMonth >= 0 && nMonth < 12) {
        return nMonth;
    }
    return 12;
}

// FUNCTION: DK4HD 0x1401cc1d0
int SPersonGrowthData::GetParamRaw(int nIdx) const {
    return m_aParam[nIdx].Get();
}

// FUNCTION: DK4HD 0x1401cc280
void CPersonElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_PERSON; ++i) {
        m_aPerson[i].Init(pInfo);
    }
    m_PlayerPerson.Init(pInfo);
}

// FUNCTION: DK4HD 0x1401cc350
int CPersonElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_PERSON; ++i) {
        m_aPerson[i].Load(pFile);
    }
    m_PlayerPerson.Load(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1401cc450
int CPersonElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_PERSON; ++i) {
        m_aPerson[i].Save(pFile);
    }
    m_PlayerPerson.Save(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1401cc530
void CPersonElement::Update(const SCalendar& rCal) {
    (void)rCal;
    for (EPerson ePerson = (EPerson)0; ePerson < NUM_PERSON; ++ePerson) {
        CPerson* pPerson = this->GetPerson((int)ePerson);
        if (pPerson->GetForce() == INVALID_FORCE) {
            switch (pPerson->GetPersonKind()) {
            case PERSON_KIND_0:
            case PERSON_KIND_1:
            case PERSON_KIND_2:
                pPerson->AddExp(GetCrtRandMod(2) + 3, GetCrtRandMod(4) + 2, TRUE);
                break;
            }
        }
    }
}
