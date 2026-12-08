#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x1442988e0
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#define RequestExit RequestQuit
#include "Dk4Game.h"
#undef RequestExit

#include <stdio.h>
#include "Base/SurfaceSprite.h"
#include "SaveDataFile.h"

enum EItem {
    ITEM_MIN = 0,
    NUM_ITEM = 0xE7,
};

enum EScenario {
    SCENARIO_MIN = 0,
    NUM_SCENARIO = 7,
};

enum ESeaArea : int;

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2);

    int32_t m_bDisableCancel; // +0x00
    int32_t m_nDefaultIndex; // +0x04
};
static_assert(sizeof(SMenuOption) == 8, "SMenuOption size must be 8");

struct SElementalMenuItem {
    const char* m_pszText; // +0x00
    BOOL        m_bVisible;// +0x08
    BOOL        m_bEnabled; // +0x0C
    int32_t     m_nFlags;  // +0x10
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size must be 0x18");

class CMainWindow {
public:
    bool GetSaveDataPath(char* pszBuf);
};

class COldMapManager {
public:
    void Init();
    int LoadCount(CSaveDataFile* pFile);
    int SaveCount(CSaveDataFile* pFile);
};

struct SEventDataHeader {
    uint16_t m_wUnk00;   // +0x00
    uint16_t m_wVersion; // +0x02
};

class CEventData {
public:
    const SEventDataHeader* GetHeader() const;
    int GetEventDataVersion() const;
};

class CSaveObject {
public:
    virtual ~CSaveObject();
};

class CEvent : public CSaveObject, public CEventData {
public:
    void Release();
    virtual void Init(SGameSeed* pSeed);
    virtual int Load(CSaveDataFile* pFile);
    virtual int Save(CSaveDataFile* pFile) const;
};

class CWorld {
public:
    virtual void Init(SGameSeed* pSeed);
    virtual int Load(CSaveDataFile* pFile);
    int SaveWorld(CSaveDataFile* pFile) const; // 0x1402aa9c0 (World.cpp), not virtual
    void UpdateIfTickZero();
};

class CLocator {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual CPoint GetWorldPos() const;
};

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    uint8_t  m_pad00[8]; // +0x00
    CLocator m_cLocator; // +0x08 (the CLocator base)
};

class CPlayerFleetData {
public:
    void ResetSeaAreaTime();
};

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet();
    void ResetPlayerFleetFlags();
    CFleet* GetPlayerFleetRaw();
};

class CForce {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual const char* GetName() const;

    int GetTotalSeaPower() const;
};

class CPerson {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual const char* GetName1() const; // +0x40
    virtual const char* GetName3() const; // +0x48
    virtual const char* GetName2() const; // +0x50

    const char* GetFullName() const;
    int GetTotalLevel() const;
};

class CPersonElement {
public:
    CPerson* GetPlayerPerson();
};

class CTown {
public:
    ESeaArea GetSeaArea() const;
};

class CTownElement;
class CTownElement {
public:
    CTown* GetTown(int eTown);
};

struct SSeaAreaData {
    const char* GetName() const; // 0x1401114f0 (ForceInformationView.cpp)
};

class CSmokeManager {
public:
    void HideAll();
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
    char* GetBuffer();
};

class CSound {
public:
    void PlayBgm(int nId, int nArg2, int nArg3, float fArg4);
    void StopBgm(int nArg);
    void StopAllSe();
    void StopEnv();
    int GetCurrentBgm() const;
};

// GLOBAL: DK4HD 0x1442988f0
CDk4Game g_Dk4Game;
extern CSystemData g_SystemData;
extern CMainWindow g_MainWindow;
extern COldMapManager g_OldMap;
extern CEvent g_Event;
extern CWorld g_World;
extern CSound g_Sound;
extern CRingStringBuffer g_RingStringBuffer;

extern CFleetElement* GetFleetElement();
extern CForce* GetPlayerForce();      // 0x14008c850
extern CPersonElement* GetPersonElement();
extern CTownElement* GetTownElement();
extern int fn_1400eb220(void* pFleetElem, int a, int b, int c);
extern const char* GetFixTownName(int eTown);
extern const SSeaAreaData* GetSeaAreaData(int eSeaArea);
extern int GetSeaAreaFromPos(const POINT& pt);
extern CSmokeManager* GetSmokeManager();
extern char* LongToString(int32_t nValue);

extern BOOL SelectScenario(SGameSeed* pSeed);
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOpt);
extern int SelectSaveData(const SSaveDataHeader* pHeaders, const int* pbExist, int nCount, int bLoad, int nPriority, int nCurSel);
extern int ShowYesNoNarration(const char* pszFmt, ...);
extern void ShowNarrationMessage(const char* pszFmt, ...);
extern void ShowNarrationMessageId(int nMsgId, ...);
extern void ShowTitleLogo();
extern void ShowGameOver();
extern void ShowOpeningMovie(int nArg);
extern void ShowSoundBoard();
extern void ShowMuseumItems(const char* pszTitle, const int* paeItems, int nCount);
extern void ShowPortraitGallery(const int* pabScenario);
extern void ShowEndingGallery(const int* pabScenario);

CPerson* GetPlayerPersonLocal();  // 0x14009bde0 (DeckPersonnel.cpp)
#define Dk4_GetPlayerPerson() GetPlayerPersonLocal()
CTown* GetTownByID(int eTown);  // 0x1400a8330 (DeckRemodel.cpp)
#define Dk4_GetTownById(e) GetTownByID(e)

static EItem& operator++(EItem& e);
static EScenario& operator++(EScenario& e);
static const char* GetSaveFileName(int nSlot);
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerCrew();

static char s_szSaveFileName[1024];
static int s_nLastRootMenu;

// FUNCTION: DK4HD 0x140111880
CDk4Game::CDk4Game() {
    m_eState = 0;
    m_nSaveCount = 0;
    m_bMuseumMode = 0;
}

// FUNCTION: DK4HD 0x140111910
SMenuOption::SMenuOption(int nArg1, int nArg2) {
    m_bDisableCancel = nArg1;
    m_nDefaultIndex = nArg2;
}

// FUNCTION: DK4HD 0x140111950
CDk4Game::~CDk4Game() {
}

// FUNCTION: DK4HD 0x1401119a0
static EItem& operator++(EItem& e) {
    e = (EItem)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401119d0
static EScenario& operator++(EScenario& e) {
    e = (EScenario)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140111a70
void CFleetElement::ResetPlayerFleetFlags() {
    fn_1400eb220(this, 0, this->GetPlayerFleetID(), 0);
}

// FUNCTION: DK4HD 0x140111ac0
int CDk4Game::ProcessTitleMenu() {
    int eAction = 1;
    BOOL bShowMenu = (m_eState == 0);
    do {
        if (bShowMenu) {
            eAction = ShowTitleMenu();
        }
        bShowMenu = 1;
        switch (eAction) {
        case 0: {
            g_OldMap.Init();
            SGameSeed sGameSeed(0);
            if (SelectScenario(&sGameSeed)) {
                InitGame(sGameSeed);
                if (m_eScenario == 4) {
                    GetFleetElement()->ResetPlayerFleetFlags();
                    GetPlayerCrew()->ResetSeaAreaTime();
                }
                return eAction;
            }
            break;
        }
        case 1:
            if (LoadGame()) {
                return eAction;
            }
            break;
        case 2:
            if (ShowYesNoNarration("\x83\x51\x81\x5b\x83\x80\x82\xf0\x8f\x49\x97\xb9\x82\xb5\x82\xc4\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48")) {
                ShowTitleLogo();
                return eAction;
            }
            break;
        case 3:
            if (ShowYesNoNarration("\x90\xdd\x92\xe8\x82\xb3\x82\xea\x82\xbd\x83\x49\x83\x76\x83\x56\x83\x87\x83\x93\x82\xc9\x95\xcf\x8d\x58\x82\xb5\x82\xdc\x82\xb7\n\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48")) {
                return eAction;
            }
            break;
        }
    } while (((const CDk4Game*)this)->IsRunning());
    return 2;
}

// FUNCTION: DK4HD 0x140111d50
void CDk4Game::CleanupGame() {
    g_Event.Release();
    Destroy();
}

// FUNCTION: DK4HD 0x140111da0
int CDk4Game::Run() {
    m_eState = 0;
    int bRestart = 0;
    do {
        bRestart = 0;
        g_Sound.PlayBgm(0x16, 0, 1, 0.0f);
        CSurfaceSprite* pTitle = new CSurfaceSprite();
        pTitle->LoadFromFile("startup.dk4", 0, 0, 0);
        static const RECT rcZero = { 0, 0, 0, 0 };
        pTitle->Attach(rcZero, 1, 0);

        int bCreated = 0;
        int bNewGame = 0;
        int eAction = ProcessTitleMenu();
        if (((const CDk4Game*)this)->IsRunning()) {
            switch (eAction) {
            case 0:
                bNewGame = 1;
            case 1:
                bCreated = Create();
                break;
            case 3:
                bRestart = 1;
                break;
            }
        }
        g_Sound.StopBgm(0);
        g_Sound.StopAllSe();
        g_Sound.StopEnv();
        pTitle->Detach();
        pTitle->Release();
        delete pTitle;

        if (bCreated) {
            StartPlaying();
            GameLoop(bNewGame);
        } else {
            RequestQuit();
        }
        CleanupGame();
    } while (((const CDk4Game*)this)->IsRunning());
    return bRestart;
}

// FUNCTION: DK4HD 0x1401120e0
static const char* GetSaveFileName(int nSlot) {
    char szSavePath[1024];
    if ((signed char)g_MainWindow.GetSaveDataPath(szSavePath)) {
        sprintf_s(s_szSaveFileName, "%ssavedat%02d.dk4", szSavePath, nSlot);
        return s_szSaveFileName;
    }
    sprintf_s(s_szSaveFileName, "savedat%02d.dk4", nSlot);
    return s_szSaveFileName;
}

// FUNCTION: DK4HD 0x1401121e0
const SSaveDataHeader* CSaveDataFile::GetHeader() const {
    return &m_sHeader;
}

// FUNCTION: DK4HD 0x140112200
BOOL CSystemData::HasItem(int eItem) const {
    return m_abItemFlags[eItem / 8] & (1 << (eItem % 8));
}

// FUNCTION: DK4HD 0x140112290
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1401122d0
static CPlayerFleetData* GetPlayerCrew() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140112310
int CSaveDataFile::GetSaveCount() const {
    return m_sHeader.m_nSaveCount;
}

// FUNCTION: DK4HD 0x140112330
int CSaveDataFile::GetScenario() const {
    return m_sHeader.m_eScenario;
}

// FUNCTION: DK4HD 0x140112350
CDk4Game* GetDk4Game() {
    return &g_Dk4Game;
}

// FUNCTION: DK4HD 0x140112360
int CEventData::GetEventDataVersion() const {
    return GetHeader()->m_wVersion;
}

// FUNCTION: DK4HD 0x1401123a0
void CDk4Game::InitGame(const SGameSeed& rSeed) {
    m_bFairData = rSeed.m_bFairData;
    m_eScenario = rSeed.m_eScenario;
    m_nSaveCount = 0;
    g_World.Init((SGameSeed*)&rSeed);
    g_Event.Init((SGameSeed*)&rSeed);
}

// FUNCTION: DK4HD 0x140112440
BOOL CDk4Game::IsPkScenario() const {
    switch (g_Dk4Game.GetScenario()) {
    case 1:
    case 4:
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401124a0
BOOL CSystemData::IsScenarioClear(int eScenario) const {
    return m_wClearFlag & (1 << eScenario);
}

// FUNCTION: DK4HD 0x1401124d0
BOOL CDk4Game::LoadGame() {
    CSaveDataFile cSaveDataFile;
    if (cSaveDataFile.OpenRead(GetSaveFileName(m_nLoadSlot))) {
        LoadFromSaveFile(&cSaveDataFile);
        if (m_bClearFlagOnLoad) {
            cSaveDataFile.SetFlag(0);
            cSaveDataFile.WriteHeader();
        } else {
            m_bFairData = 0;
        }
        cSaveDataFile.CloseRead();
        if (!cSaveDataFile.IsValidChecksum()) {
            BOOL bContinue = ShowYesNoNarration("\x83\x5a\x81\x5b\x83\x75\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xe9\x89\xc2\x94\x5c\x90\xab\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb7\n\x82\xbb\x82\xea\x82\xc5\x82\xe0\x81\x41\x91\xb1\x82\xaf\x82\xdc\x82\xb7\x82\xa9\x81\x48");
            if (!bContinue) {
                return 0;
            }
        }
        ShowNarrationMessageId(0x152);
        if (m_bFairData) {
            ShowNarrationMessageId(0x153);
        }
        return 1;
    } else {
        ShowNarrationMessage("\x8e\x63\x94\x4f\x82\xc8\x82\xaa\x82\xe7\x81\x41\x83\x5a\x81\x5b\x83\x75\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7");
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401126f0
BOOL CDk4Game::LoadFromSaveFile(CSaveDataFile* pSaveFile) {
    SGameSeed sGameSeed(0);
    sGameSeed.m_bFairData = 0;
    sGameSeed.m_eScenario = pSaveFile->GetScenario();
    InitGame(sGameSeed);
    m_nSaveCount = pSaveFile->GetSaveCount();
    g_World.Load(pSaveFile);
    g_Event.Load(pSaveFile);
    g_OldMap.LoadCount(pSaveFile);
    return 1;
}

// FUNCTION: DK4HD 0x140112860
void CDk4Game::GameLoop(BOOL bNewGame) {
    while (((const CDk4Game*)this)->IsPlaying()) {
        if (bNewGame) {
            g_World.UpdateIfTickZero();
        }
        if (EnterScene(bNewGame)) {
            CommitSceneChange();
        }
        bNewGame = 0;
    }
    g_Sound.StopBgm(0);
    g_Sound.StopAllSe();
    g_Sound.StopEnv();
    GetSmokeManager()->HideAll();
    switch (m_eState) {
    case 3:
        if (m_nGameOverReason == 1) {
            ShowNarrationMessageId(0x170, GetPlayerForce()->GetName(), Dk4_GetPlayerPerson()->GetFullName());
            ShowNarrationMessageId(0x171);
            ShowNarrationMessageId(0x172);
            ShowNarrationMessageId(0x173);
        }
        ShowGameOver();
        if (m_eState != 5) {
            m_eState = 0;
        }
        break;
    case 4:
        ShowOpeningMovie(1);
        if (m_eState != 5) {
            m_eState = 0;
        }
        g_SystemData.UpdateDiscoveries();
        {
            int eScenario = GetScenario();
            if (!g_SystemData.IsScenarioClear(eScenario)) {
                g_SystemData.AddUnk40(4);
                g_SystemData.SetScenarioClear(eScenario);
                g_SystemData.UnlockScenarioPortraits(eScenario);
            }
        }
        g_SystemData.Save();
        break;
    }
}

// FUNCTION: DK4HD 0x140112ae0
void CDk4Game::StartPlaying() {
    m_eState = 1;
}

// FUNCTION: DK4HD 0x140112b00
BOOL CDk4Game::SaveGame(int* pbUnk) {
    *pbUnk = 0;
    int nSlot = SelectSaveSlot(0);
    if (nSlot != 0x33) {
        CSaveDataFile cSaveDataFile;
        if (cSaveDataFile.OpenWrite(GetSaveFileName(nSlot))) {
            ++m_nSaveCount;
            WriteToSaveFile(&cSaveDataFile);
            ShowNarrationMessageId(0x150);
            cSaveDataFile.CloseWrite();
            g_SystemData.UpdateDiscoveries();
            g_SystemData.Save();
            return 1;
        } else {
            ShowNarrationMessage("\x83\x5a\x81\x5b\x83\x75\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x82\xc5\x82\xb5\x82\xbd\x81\x42\x93\xc7\x82\xdd\x8e\xe6\x82\xe8\x90\xea\x97\x70\x82\xcc\x91\xae\x90\xab\x82\xc9\x82\xc8\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x89\xc2\x94\x5c\x90\xab\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb7\x81\x42");
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140112cc0
int CDk4Game::WriteToSaveFile(CSaveDataFile* pSaveFile) {
    int eTown = GetPlayerFleet()->GetTownID();
    int eSeaArea = GetSeaAreaFromPos(GetPlayerFleet()->m_cLocator.GetWorldPos());
    if (eTown != 0x62) {
        eSeaArea = (int)Dk4_GetTownById(eTown)->GetSeaArea();
    }
    pSaveFile->SetFlag(m_bFairData);
    pSaveFile->SetHeaderInfo(
        m_eScenario,
        g_Event.GetEventDataVersion(),
        GetPlayerForce()->GetTotalSeaPower(),
        eSeaArea,
        eTown,
        Dk4_GetPlayerPerson()->GetName1(),
        Dk4_GetPlayerPerson()->GetName2(),
        Dk4_GetPlayerPerson()->GetName3(),
        m_nSaveCount,
        Dk4_GetPlayerPerson()->GetTotalLevel());
    g_World.SaveWorld(pSaveFile);
    g_Event.Save(pSaveFile);
    g_OldMap.SaveCount(pSaveFile);
    return 0;
}

// FUNCTION: DK4HD 0x140112f90
int CDk4Game::ShowTitleMenu() {
    SElementalMenuItem asRootMenu[7] = {
        { "\x83\x52\x83\x93\x83\x65\x83\x42\x83\x6a\x83\x85\x81\x5b", 1, 1, 0 },
        { "\x83\x6a\x83\x85\x81\x5b\x83\x51\x81\x5b\x83\x80", 1, 1, 0 },
        { "\x83\x7e\x83\x85\x81\x5b\x83\x57\x83\x62\x83\x4e\x83\x7a\x81\x5b\x83\x8b", 1, 1, 0 },
        { "\x83\x41\x83\x43\x83\x65\x83\x80\x83\x7e\x83\x85\x81\x5b\x83\x57\x83\x41\x83\x80", 1, 1, 0 },
        { "\x83\x74\x83\x48\x83\x67\x83\x58\x83\x5e\x83\x57\x83\x49", 1, 1, 0 },
        { "\x83\x43\x83\x78\x83\x93\x83\x67\x83\x4d\x83\x83\x83\x89\x83\x8a\x81\x5b", 1, 1, 0 },
        { "\x83\x51\x81\x5b\x83\x80\x8f\x49\x97\xb9", 1, 1, 0 },
    };
    asRootMenu[2].m_bVisible = g_SystemData.IsAnyClear();
    asRootMenu[3].m_bVisible = g_SystemData.IsAnyClear();
    asRootMenu[4].m_bVisible = g_SystemData.IsAnyClear();
    asRootMenu[5].m_bVisible = g_SystemData.IsAnyClear();
    SMenuOption sMenuOption(0, 0);
    while (!((const CDk4Game*)this)->IsQuit()) {
        if (g_Sound.GetCurrentBgm() != 0x16) {
            g_Sound.PlayBgm(0x16, 0, 1, 0.0f);
        }
        s_nLastRootMenu = ShowElementalMenu(asRootMenu, 7, &sMenuOption);
        switch (s_nLastRootMenu) {
        case 0:
            if (SelectLoadSlot()) {
                return 1;
            }
            break;
        case 1:
            return 0;
        case 6:
            return 2;
        case 2:
            ShowSoundBoard();
            break;
        case 3: {
            g_Sound.PlayBgm(0x0E, 0, 1, 0.0f);
            SGameSeed sGameSeed(0);
            InitGame(sGameSeed);
            int nItemCount = 0;
            int aeItem[NUM_ITEM];
            for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
                if (g_SystemData.HasItem(eItem)) {
                    aeItem[nItemCount] = eItem;
                    ++nItemCount;
                }
            }
            if (nItemCount > 0) {
                m_bMuseumMode = 1;
                ShowMuseumItems("\x93\xfc\x8e\xe8\x8d\xcf\x82\xdd\x83\x41\x83\x43\x83\x65\x83\x80", aeItem, nItemCount);
                m_bMuseumMode = 0;
            } else {
                ShowNarrationMessage("\x93\xfc\x8e\xe8\x8d\xcf\x82\xdd\x83\x41\x83\x43\x83\x65\x83\x80\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x49");
                asRootMenu[3].m_bEnabled = 0;
            }
            break;
        }
        case 4: {
            g_Sound.PlayBgm(6, 0, 1, 0.0f);
            BOOL abScenario[NUM_SCENARIO];
            for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
                abScenario[eScenario] = g_SystemData.IsScenarioClear(eScenario);
            }
            ShowPortraitGallery(abScenario);
            break;
        }
        case 5: {
            BOOL abScenario[NUM_SCENARIO];
            for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
                abScenario[eScenario] = g_SystemData.IsScenarioClear(eScenario);
            }
            ShowEndingGallery(abScenario);
            break;
        }
        }
    }
    return 2;
}

// FUNCTION: DK4HD 0x140113600
BOOL CDk4Game::SelectLoadSlot() {
    int nSlot = SelectSaveSlot(1);
    if (nSlot != 0x33) {
        m_bClearFlagOnLoad = 1;
        m_nLoadSlot = nSlot;
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140113680
int CDk4Game::SelectSaveSlot(BOOL bLoad) {
    BOOL abExistFile[52];
    SSaveDataHeader asDataHeader[52];
    for (int i = 0; i < 52; ++i) {
        abExistFile[i] = 0;
        CSaveDataFile cSaveDataFile;
        if (cSaveDataFile.OpenHeader(GetSaveFileName(i))) {
            abExistFile[i] = 1;
            asDataHeader[i] = *cSaveDataFile.GetHeader();
            cSaveDataFile.CloseHeader();
        }
    }
    int nCurSel = -1;
    do {
        int nSlot = SelectSaveData(asDataHeader, abExistFile, 50, bLoad, 0x191, nCurSel);
        nCurSel = nSlot;
        if (nSlot >= 0 && nSlot < 52) {
            SSaveDataHeader* pHeader = &asDataHeader[nSlot];
            int nUnused = 0;
            BOOL bConfirm = 1;
            if (abExistFile[nSlot]) {
                char* pszLoc = g_RingStringBuffer.GetBuffer();
                lstrcpyA(pszLoc, "\x88\xca\x92\x75\x81\x46");
                int eTown = pHeader->m_wTown;
                if (eTown >= 0 && eTown < 0x61) {
                    lstrcatA(pszLoc, GetFixTownName(eTown));
                } else {
                    int eSeaArea = pHeader->m_wSeaArea;
                    if (eSeaArea >= 0 && eSeaArea < 7) {
                        lstrcatA(pszLoc, GetSeaAreaData(eSeaArea)->GetName());
                    } else {
                        lstrcatA(pszLoc, "\x97\x6d\x8f\xe3");
                    }
                }
                char* pszInfo = g_RingStringBuffer.Format(
                    "\n\x8e\xe5\x90\x6c\x8c\xf6\x81\x46%s\x81\x45%s\n\x90\xa8\x97\xcd\x92\x6c\x81\x46%8s\x81\x40%22s",
                    pHeader->m_szName1,
                    pHeader->m_szName3,
                    LongToString(pHeader->m_nPower),
                    pszLoc);
                const char* pszPrompt = 0;
                if (bLoad) {
                    pszPrompt = "\x83\x8d\x81\x5b\x83\x68\x82\xb5\x82\xdc\x82\xb7\x81\x42\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48";
                } else {
                    pszPrompt = "\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xdc\x82\xb7\x81\x42\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48";
                }
                bConfirm = ShowYesNoNarration("%s%s", pszPrompt, pszInfo);
            }
            if (bConfirm) {
                return nSlot;
            }
        } else {
            break;
        }
    } while (((const CDk4Game*)this)->IsRunning());
    return 0x33;
}

// FUNCTION: DK4HD 0x140113b20
void CSaveDataFile::SetFlag(int bFlag) {
    m_sHeader.m_bFlag = (bFlag != 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140113b80
void CSystemData::SetScenarioClear(int eScenario) {
    m_wClearFlag |= (1 << eScenario);
}
