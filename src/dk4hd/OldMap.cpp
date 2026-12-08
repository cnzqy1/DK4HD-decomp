#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x14429cc00
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "OldMap.h"
#include "Base/DisplayManager.h"
#include "Message.h"
#include "Sound.h"
class CSaveDataFile {
public:
    uint32_t ReadDword(uint32_t* pVal, unsigned long dwVer);        // 0x140178d10
    uint32_t WriteDword(const uint32_t* pVal, unsigned long dwVer); // 0x140178de0
};

#pragma warning(disable: 4250) // inherits via dominance

// External helpers (defined in other TUs)
enum EItemOwnerType : int;
enum EPerson : int;
enum ESeaArea : int;

class CPerson {
public:
    EPerson GetID() const; // 0x1401c9010
};

enum EItem : int {
    INVALID_ITEM = 0xE8,
};

struct SItemOwner {
    SItemOwner(EItemOwnerType nType); // 0x140127080
    virtual ~SItemOwner();            // 0x1401271b0

    int m_eType;
    int m_nID;
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size");

class CItem {
public:
    SItemOwner GetOwner() const;                                                   // 0x140127d80
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip);     // 0x1401272d0
};

class CTown {
public:
    void* GetGuildPerson(int nNpcType) const; // 0x140260c00
    ESeaArea GetSeaArea() const;              // 0x140261390
};

class CDk4Game;
class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
};
extern CDk4Game g_Dk4Game; // 0x1442988f0

extern RECT ScaleRect(RECT rc, BOOL bScale);                           // 0x14002f050
extern RECT MakeRectLTRB(int nLeft, int nTop, int nRight, int nBottom); // 0x1400307c0
extern RECT MakeRectSize(const POINT& pos, const POINT& size);         // 0x1400308a0
extern BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern int GetCrtRandMod(int nRange);                                  // 0x140140ab0
extern CPerson* GetPerson(int nPersonId);                              // 0x14002fdc0
extern CItem* GetItem(int nItemId);                                    // 0x14006fe40
extern CPerson* GetPlayerPersonLocal();                                // 0x14009bde0
extern CTown* GetCurrentTown();                                        // 0x14026dc80
extern EItem DoItemMysteryHunting(const EItem* pItemList, int nCount, int nArg2, const POINT* pArg3, int nPriority); // 0x1401310a0
extern void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...); // 0x140147620

// Hint text strings (0x140688250..0x1406882f8)
static const char* s_pszHint1_0a = "\x89\x93\x82\xab\x8e\x9e\x91\xe3\x82\xc9\x92\xbe\x82\xdd\x82\xb5\n\x95\xf3\x95\xa8\x91""D\x82\xcc\x89\\\x97L\x82\xe8\x81""B\n\x89\xe4\x82\xbb\x82\xcc\x92n\x82\xf0\x8am\x90M\x82\xb5\x81""A\n\x82\xb1\x82\xb1\x82\xc9\x8bL\x82\xb7\x81""B";
static const char* s_pszHint1_0b = "\x89\xe4\x8a\xcd\x91\xe0\x82\xf0\x97\xa6\x82\xa2\x82\xc4\n\x82\xa9\x82\xcc\x92n\x82\xc9\x95\x8b\x82\xad\x82\xaa\x81""A\x90}\x82\xe7\x82\xb8\x82\xe0\n\x93P\x91\xde\x82\xf0\x97]\x8bV\x82\xc8\x82\xad\x82\xb3\x82\xea\x82\xe9\x81""B";
static const char* s_pszHint1_1a = "\x8a\x90\x82\xed\x82\xca\x88\xea\x96\xe9\x82\xcc\x96\xb2\x82\xcc\x93\xe0\x82\xc9\x8f\xc1\x82\xa6\x82\xb5\n\x93\xe4\x82\xcc\x91\xe5\x97\xa4\x81""B\x91\xb6\x8d\xdd\x82\xf0\x8e\xa6\x82\xb7\x95\xf3\x82\xaa\n\x82\xc2\x82\xa2\x82\xc9\x90l\x82\xcc\x96\xda\x82\xc9\x90G\x82\xea\x82\xe9\x81""B";
static const char* s_pszHint1_1b = "\x8d\xa1\x82\xc8\x82\xa8\x92\xc7\x90\x8f\x82\xf0\x8b\x96\x82\xb3\x82\xca\x8b\xc6\x95\xa8\x82\xcc\n\x8ds\x95\xfb\x8c\xa9\x92\xe8\x82\xdf\x82\xb1\x82\xb1\x82\xc9\x8f\x91\x82\xab\x8e""c\x82\xb7\x81""B";
static const char* s_pszHint1_2a = "\x89\x93\x82\xab\x90\xcc\x81""A\x8d\x91\x82\xf0\x92\xc7\x82\xed\x82\xea\x82\xb5\x89\xa4\x89\xc6\x82\xcc\n\x8d\xe0\x82\xcd\x91""D\x82\xc6\x8b\xa4\x82\xc9\x8d\xbb\x90o\x82\xc9\x96\x84\x82\xe0\x82\xea\x81""A\n\x94\xdf\x82\xb5\x82\xdd\x82\xc6\x8b\xa4\x82\xc9\x89\xbd\x8f\x88\x82\xa9\x82\xc9\x96\xb0\x82\xe9\x81""B";
static const char* s_pszHint1_2b = "\x82\xb1\x82\xea\x82\xf0\x8e\xe8\x82\xc9\x8e\xe6\x82\xe8\x82\xb5\x8e\xd2\x81""A\n\x96\xb3\x94O\x82\xcc\x88\xd3\x8eu\x82\xf0\x8cp\x82\xac\n\x8c\xf5\x82\xf0\x8e\xd5\x82\xe7\x82\xea\x82\xb5\x88\xc3\x82\xab\x92\xea\x82\xe6\x82\xe8\n\x89\xf0\x82\xab\x95\xfa\x82\xbd\x82\xea\x82\xf1\x81""B";
static const char* s_pszHint1_3a = "\x96\x82\x82\xcc\x90\xb1\x89\xc6\x82\xc6\x8c\xc4\x82\xce\x82\xea\x82\xb5\x8a""C\x88\xe6\x82\xc9\x81""A\n\x91\xbd\x82\xad\x82\xcc\x94\xe9\x95\xf3\x82\xaa\x96\xb0\x82\xe9\x93`\x90\xe0\x97L\x82\xe8\x81""B\n\x95\xf3\x95\xa8\x82\xc9\x8e\xe4\x82\xa9\x82\xea\x82\xbd\x82\xe9\x8e\xd2\x91\xbd\x82\xad\x81""A\n\x89\xe4\x82\xe0\x82\xdc\x82\xbd\x93\xaf\x82\xb6\x81""B";
static const char* s_pszHint1_3b = "\x91\xbd\x82\xad\x82\xcc\x91""D\x82\xf0\x8c\xfc\x82\xed\x82\xb9\x82\xe9\x82\xe0\x81""A\n\x88\xea\x90\xc7\x82\xbd\x82\xe8\x82\xc6\x82\xc4\x96\xdf\x82\xe9\x82\xb1\x82\xc6\x8a\x90\x82\xed\x82\xb8\x81""B\n\x89\xe4\x82\xaa\x91""D\x92""c\x81""A\n\x8a\xe8\x82\xa2\x82\xe0\x8b\x95\x82\xb5\x82\xad\x8a""C\x82\xc9\x89\xca\x82\xc4\x82\xe9\x81""B";
static const char* s_pszHint1_4a = "\x8e\x80\x90_\x82\xc9\x8c\xa9\x8f\x89\x82\xdf\x82\xe7\x82\xea\x82\xbd\x81""A\n\x8e\xf4\x82\xed\x82\xea\x82\xb5\x93s\x81""B\n\x91\xe5\x92n\x82\xcc\x93{\x82\xe8\x82\xc6\x8b\xa4\x82\xc9\x97\xdc\x82\xc9\x92\xbe\x82\xde\x81""B";
static const char* s_pszHint1_4b = "\x94\xc9\x89h\x82\xcc\x8f\xd8\x82\xc6\x82\xc8\x82\xe9\x95i\x81""A\n\x89\xca\x82\xc4\x82\xca\x94\xdf\x82\xb5\x82\xdd\x82\xcc\x92\xea\x81""B\n\x8e\xe8\x82\xf0\x8d\xb7\x82\xb5\x90L\x82\xd7\x82\xb5\x8e\xd2\x82\xd6\x82\xe0\n\x8e\x80\x90_\x82\xcd\x95\xbd\x93\x99\x82\xc9\x96K\x82\xea\x82\xbd\x81""B";
static const char* s_pszHint1_5a = "\x90\xa2\x82\xc9\x96\xbc\x82\xf0\x8d\x8c\x82\xa9\x82\xb9\x82\xb5\x8a""C\x91\xaf\x81""B\n\x94\xc9\x89h\x82\xa9\x82\xe7\x8a\xf4\x91\xbd\x82\xcc\x8e\x9e\x82\xf0\x89z\x82\xa6\x81""A\n\x82\xbb\x82\xcc\x8d\xad\x90\xd5\x82\xcd\x88\xc5\x82\xd6\x82\xc6\x8f\xc1\x82\xa6\x8e\xb8\x82\xb9\x82\xe9\x81""B";
static const char* s_pszHint1_5b = "\x94\xde\x82\xcc\x8e\x9d\x82\xbf\x8d\x87\x82\xed\x82\xb9\x82\xbd\x8d\xe0\x95\xf3\x82\xcd\n\x8d\xb0\x82\xc6\x8b\xa4\x82\xc9\x96\xb0\x82\xe9\x81""B\n\x82\xbb\x82\xcc\x8ds\x95\xfb\x82\xf0\x8c\xa9\x92\xe8\x82\xdf\x82\xe9\x82\xe0\x81""A\n\x8eu\x94\xbc\x82\xce\x82\xc9\x89\xca\x82\xc4\x82\xe9\x81""B";

static const char* s_pszHint2_0a = "\x8a""C\x81""B\x90\xc3\x82\xa9\x82\xc9\x82\xc8\x82\xe9\x8e\x9e\x82\xe0\n\x8dr\x82\xea\x82\xe9\x8e\x9e\x82\xe0\x8c\xc8\x82\xcc\x96\xb2\x82\xf0\x8f\xe6\x82\xb9\x82\xe6\x81""B";
static const char* s_pszHint2_0b = "\x82\xb1\x82\xcc\x92n\x90}\x82\xc6\x8b\xa4\x82\xc9\x88\xd3\x8eu\x82\xf0\x8cp\x82\xac\x81""A\n\x92T\x8b\x81\x82\xb7\x82\xe9\x8e\xd2\x82\xc9\n\x8dK\x82\xa0\x82\xe7\x82\xf1\x82\xb1\x82\xc6\x82\xf0\x8a\xe8\x82\xa4\x81""B";
static const char* s_pszHint2_1a = "\x96\xfb\x92""f\x82\xb7\x82\xe9\x8e\xd2\x82\xcd\x8fu\x82\xad\x8a\xd4\x82\xc9\n\x93\xb4\x8c""A\x82\xcc\x82\xb2\x82\xc6\x82\xab\x8c\xfb\x82\xc9\n\x88\xf9\x82\xdc\x82\xea\x82\xe9\x82\xc5\x82\xa0\x82\xeb\x82\xa4\x81""B";
static const char* s_pszHint2_1b = "\x82\xa0\x82\xea\x82\xf0\x8b\xdf\x82\xc3\x82\xaf\x82\xc4\x82\xcd\x82\xa2\x82\xaf\x82\xc8\x82\xa2\x81""B\n\x82\xb1\x82\xcc\x90\xa2\x82\xcc\x82\xe0\x82\xcc\x82\xc6\x82\xcd\x8ev\x82\xa6\x82\xc8\x82\xa2\n\x90\xb6\x82\xab\x95\xa8\x82\xf0\x81""c\x81""B";
static const char* s_pszHint2_2a = "\x96\xb3\x90\x94\x82\xcc\x91\xab\x82\xf0\x97\x8d\x82\xdd\x82\xc2\x82\xa9\x82\xb9\x81""A\n\x88\xc5\x82\xd6\x82\xc6\x88\xf8\x82\xab\x82\xb8\x82\xe8\x8d\x9e\x82\xde\x8ep\x82\xcd\n\x82\xdc\x82\xb3\x82\xc9\x88\xab\x96\x82\x81""B";
static const char* s_pszHint2_2b = "\x88\xab\x96\x82\x82\xcc\x8ep\x82\xcd\x92n\x8d\x96\x82\xc9\x82\xc4\x88\xc0\x82\xe7\x82\xac\x81""A\n\x97""E\x8e\xd2\x82\xcc\x8c\x95\x82\xc9\x82\xc4\x93\xcb\x82\xab\x96\xc5\x82\xda\x82\xb3\x82\xea\x82\xe9\x81""B";
static const char* s_pszHint2_3a = "\x8a""C\x82\xc9\x90\xf6\x82\xdd\x81""A\x94g\x82\xf0\x8a\x84\x82\xab\x81""A\n\x8b\xb0\x95|\x82\xf0\x8f\xb5\x82\xad\x81""B\x96\xfb\x92""f\x82\xb7\x82\xe9\x8e\xd2\x82\xcd\n\x89\xe5\x82\xcc\x89""a\x90H\x82\xc6\x82\xc8\x82\xeb\x82\xa4\x81""B";
static const char* s_pszHint2_3b = "\x90\x85\x82\xcd\x91S\x82\xc4\x82\xf0\x8e\xd5\x82\xe9\x82\xc6\x92m\x82\xea\x81""B\n\x97\xc7\x82\xab\x8d\xd1\x94z\x82\xcd\x97\xc7\x82\xab\x96\xa2\x97\x88\x82\xf0\n\x90\xd8\x82\xe8\x8aJ\x82\xad\x81""B";
static const char* s_pszHint2_4a = "\x93{\x82\xea\x82\xe9\x8bu\x81""A\x96\xd2\x82\xe9\x94g\x82\xc9\x82\xc4\n\x97Y\x81X\x82\xb5\x82\xa2\x91""D\x82\xe0\x8fu\x82\xad\x8a\xd4\x82\xc9\x90\xe7\x90\xd8\x82\xea\x81""A\n\x8a""C\x82\xcd\x90X\x82\xc6\x89\xbb\x82\xb7\x81""B";
static const char* s_pszHint2_4b = "\x8a\xf4\x90\xe7\x82\xcc\x90\xed\x82\xf0\x89z\x82\xa6\x82\xbd\n\x8f""C\x97\x85\x82\xcc\x97\xf3\x89\xce\x82\xc9\x82\xc4\x90o\x82\xc9\x95\xd4\x82\xb9\x82\xb5\x8e\x9e\x81""A\n\x8a""C\x82\xcc\x8fj\x95\x9f\x82\xf0\x93\xbe\x82\xe7\x82\xea\x82\xf1\x81""B";

struct SOldMapTreasureTable {
    int aItem[3];
};

static SOldMapTreasureTable s_aTreasureTable[23] = {
    { 208, 232, 232 },
    { 209, 232, 232 },
    { 210, 232, 232 },
    { 211, 232, 232 },
    { 212, 232, 232 },
    { 213, 232, 232 },
    { 214, 232, 232 },
    { 215, 232, 232 },
    { 216, 232, 232 },
    { 217, 232, 232 },
    { 218, 232, 232 },
    { 219, 232, 232 },
    { 220, 232, 232 },
    { 221, 232, 232 },
    { 222, 232, 232 },
    { 223, 232, 232 },
    { 224, 232, 232 },
    { 225, 232, 232 },
    { 226, 232, 232 },
    { 227, 232, 232 },
    { 228, 232, 232 },
    { 229, 232, 232 },
    { 230, 232, 232 },
};

static RECT s_aTreasureRect[20] = {
    { 650, 400, 749, 449 },
    { 700, 500, 799, 549 },
    { 850, 250, 949, 299 },
    { 1050, 150, 1149, 199 },
    { 1150, 175, 1249, 224 },
    { 1250, 125, 1349, 174 },
    { 1050, 375, 1149, 424 },
    { 1150, 350, 1249, 399 },
    { 1050, 475, 1149, 524 },
    { 1300, 212, 1399, 251 },
    { 1300, 350, 1399, 399 },
    { 1250, 575, 1349, 624 },
    { 1250, 725, 1349, 774 },
    { 1500, 700, 1599, 749 },
    { 1556, 525, 1655, 574 },
    { 1750, 550, 1849, 599 },
    { 1950, 575, 2049, 624 },
    { 2000, 725, 2099, 774 },
    { 2050, 625, 2149, 674 },
    { 2100, 325, 2199, 374 },
};

struct SOldMapHint1Table {
    const char* apszText[2];
};

// GLOBAL: DK4HD 0x14429cc10
COldMapManager g_OldMap;

static SOldMapHint1Table s_aHint1Table[6] = {
    { { s_pszHint1_0a, s_pszHint1_0b } },
    { { s_pszHint1_1a, s_pszHint1_1b } },
    { { s_pszHint1_2a, s_pszHint1_2b } },
    { { s_pszHint1_3a, s_pszHint1_3b } },
    { { s_pszHint1_4a, s_pszHint1_4b } },
    { { s_pszHint1_5a, s_pszHint1_5b } },
};

struct SOldMapHint2Table {
    int nRegionFlag;
    const char* apszText[2];
};

static SOldMapHint2Table s_aHint2Table[6] = {
    { 0xD0, { s_pszHint2_0a, s_pszHint2_0b } },
    { 0xCA, { s_pszHint2_1a, s_pszHint2_1b } },
    { 0xCB, { s_pszHint2_2a, s_pszHint2_2b } },
    { 0xCC, { s_pszHint2_3a, s_pszHint2_3b } },
    { 0xCD, { s_pszHint2_4a, s_pszHint2_4b } },
    { 0xD0, { s_pszHint2_0a, s_pszHint2_0b } },
};

static RECT s_rcScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);


// FUNCTION: DK4HD 0x140178eb0
CGetOldMapWindow::CGetOldMapWindow() {
}

// FUNCTION: DK4HD 0x140178f10
COldMapManager::COldMapManager() {
    Init();
}

// FUNCTION: DK4HD 0x140178f50
COldMapButton::COldMapButton() {
}

// FUNCTION: DK4HD 0x1401790f0
COldMapInfomationView::COldMapInfomationView()
    : m_aPos{
        { 0x10, 0x56 },
        { 0x6D, 0xB2 },
        { 0x5F, 0xF2 },
        { 0x5F, 0x2BF },
        { 0x5F, 0x317 },
        { 0x6A5, 0x3D6 },
    }
    , m_aSize{
        { 0x268, 0x38C },
        { 0x1AC, 0x20 },
        { 0x1C6, 0x166 },
        { 0x1C8, 0x58 },
        { 0x1C8, 0x58 },
        { 0xA8, 0x40 },
    }
{
    m_pBgSprite = NULL;
    m_pTitleSprite = NULL;
    m_pHintSprite = NULL;
    m_pPosTitleSprite = NULL;
    m_pPosValueSprite = NULL;
}

// FUNCTION: DK4HD 0x140179570
COldMapSprite::COldMapSprite()
    : m_aPos{
        { 0, 0 },
        { 0x41D, 0x16 },
        { 0x287, 0x8C },
        { 0x27C, 0x80 },
    }
    , m_aSize{
        { 0x780, 0x438 },
        { 0x192, 0x68 },
        { 0x4C0, 0x320 },
        { 0x4D6, 0x338 },
    }
{
}

// FUNCTION: DK4HD 0x1401796c0
CGetOldMapWindow::~CGetOldMapWindow() {
}

// FUNCTION: DK4HD 0x140179710
COldMapManager::~COldMapManager() {
}

// FUNCTION: DK4HD 0x140179720
COldMapButton::~COldMapButton() {
}

// FUNCTION: DK4HD 0x140179820
COldMapInfomationView::~COldMapInfomationView() {
}

// FUNCTION: DK4HD 0x1401799d0
COldMapSprite::~COldMapSprite() {
}

// FUNCTION: DK4HD 0x140179d40
BOOL COldMapManager::CanFindTreasure(int nMapIdx) {
    BOOL bResult = FALSE;
    if (m_nActiveMapIdx == nMapIdx) {
        SOldMapData* pData = &m_aMap[m_nActiveMapIdx];
        if (!pData->m_bCompleted && pData->GetPieceCount() >= 4) {
            bResult = TRUE;
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140179df0
void COldMapManager::Init() {
    ResetCooldown();
    m_bHasActiveMap = FALSE;
    m_nActiveMapIdx = -1;
    m_nPieceGetCount = 0;

    int nTreasureIndexBuf[23];
    int tmp;
    int a;
    int b;
    for (int i = 0; i < 23; i++) {
        nTreasureIndexBuf[i] = i;
    }
    for (int i = 0; i < 1000; i++) {
        a = GetCrtRandMod(23);
        b = GetCrtRandMod(23);
        tmp = nTreasureIndexBuf[b];
        nTreasureIndexBuf[b] = nTreasureIndexBuf[a];
        nTreasureIndexBuf[a] = tmp;
    }
    for (int i = 0; i < 20; i++) {
        m_aMap[i].Reset();
        int nText1 = GetCrtRandMod(6);
        int nText2 = GetCrtRandMod(6);
        m_aMap[i].SetParams(nText1, nText2, nTreasureIndexBuf[i]);
    }
}

// FUNCTION: DK4HD 0x14017a090
BOOL COldMapInfomationView::Create(int nMapIdx, const BOOL* abPiece, int nPriority, intptr_t nId, CView* pParent) {
    (void)nId;
    (void)pParent;
    m_nPriority = nPriority;
    SOldMapData* pData = &g_OldMap.m_aMap[g_OldMap.m_nActiveMapIdx];
    SetSelectedPiece(0);

    RECT rc = ScaleRect(MakeRectLTRB(0, 0, 1920, 1080), TRUE);
    if (CSurfaceSpriteView::Create(nPriority, rc, -1, NULL)) {
        m_MapSprite.Open(nPriority - 1, nMapIdx, abPiece, FALSE);

        for (int i = 0; i < 4; i++) {
            RECT rcOldMap = GetPieceRect(i);
            rcOldMap = ScaleRect(rcOldMap, TRUE);
            m_aButton[i].Create(rcOldMap, i, this);
            m_aButton[i].SetIndex(i);
            m_aButton[i].Open();
        }

        rc = MakeRectSize(m_aPos[0], *(const POINT*)&(m_aSize[0]));
        m_pBgSprite = new CSurfaceSprite;
        m_pBgSprite->Create((const CSize*)&m_aSize[0]);
        m_pBgSprite->LoadG1TEx("OldMap.dk4", 5, NULL, NULL, 0, 0);
        m_pBgSprite->Attach(ScaleRect(rc, TRUE), nPriority - 1, NULL);

        rc = MakeRectSize(m_aPos[1], *(const POINT*)&(m_aSize[1]));
        m_pTitleSprite = new CSurfaceSprite;
        m_pTitleSprite->Create((const CSize*)&m_aSize[1]);
        CSurface_FillRectColor(m_pTitleSprite, NULL, 0x00FF00FF);
        {
            CSurfaceTextArea cWriter(m_pTitleSprite);
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)(SIZE{ 16, 32 }));
            cWriter.DrawTextCenter("\x95\xb6\x8e\x9a\x82\xf0\x93\xc7\x82\xde", FALSE, *(const CPoint*)&(const POINT&)(POINT{ 0, 0 }), NULL);
        }
        m_pTitleSprite->Attach(ScaleRect(rc, TRUE), nPriority - 1, NULL);

        rc = MakeRectSize(m_aPos[2], *(const POINT*)&(m_aSize[2]));
        m_pHintSprite = new CSurfaceSprite;
        m_pHintSprite->Create((const CSize*)&m_aSize[2]);
        CSurface_FillRectColor(m_pHintSprite, NULL, 0x00FF00FF);
        {
            CSurfaceTextArea cWriter(m_pHintSprite);
            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)(SIZE{ 16, 32 }));
            if (m_MapSprite.HasPiece(m_nSelectedPiece)) {
                cWriter.DrawText(pData->GetHintText(m_nSelectedPiece), FALSE, NULL);
            } else {
                cWriter.DrawText("\x92n\x90}\x82\xf0\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1", FALSE, NULL);
            }
        }
        m_pHintSprite->Attach(ScaleRect(rc, TRUE), nPriority - 1, NULL);

        rc = MakeRectSize(m_aPos[3], *(const POINT*)&(m_aSize[3]));
        m_pPosTitleSprite = new CSurfaceSprite;
        m_pPosTitleSprite->Create((const CSize*)&m_aSize[3]);
        CSurface_FillRectColor(m_pPosTitleSprite, NULL, 0x00FF00FF);
        {
            CSurfaceTextArea cWriter(m_pPosTitleSprite);
            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)(SIZE{ 16, 32 }));
            cWriter.DrawText("\x92n\x90}\x82\xaa\x8e\xa6\x82\xb7\x88\xca\x92u", FALSE, NULL);
        }
        m_pPosTitleSprite->Attach(ScaleRect(rc, TRUE), nPriority - 1, NULL);

        rc = MakeRectSize(m_aPos[4], *(const POINT*)&(m_aSize[4]));
        m_pPosValueSprite = new CSurfaceSprite;
        m_pPosValueSprite->Create((const CSize*)&m_aSize[4]);
        CSurface_FillRectColor(m_pPosValueSprite, NULL, 0x00FF00FF);
        {
            CSurfaceTextArea cWriter(m_pPosValueSprite);
            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)(SIZE{ 16, 32 }));
            if (m_MapSprite.GetPieceCount() >= 4) {
                cWriter.DrawTextCenter(GetSeaAreaMessage(m_MapSprite.GetMapIdx()), FALSE, *(const CPoint*)&(const POINT&)(POINT{ 0, 0 }), NULL);
            } else {
                cWriter.DrawTextCenter("\x81H\x81H\x81H\x81H\x81H\x81H\x81H", FALSE, *(const CPoint*)&(const POINT&)(POINT{ 0, 0 }), NULL);
            }
        }
        m_pPosValueSprite->Attach(ScaleRect(rc, TRUE), nPriority - 1, NULL);

        rc = MakeRectSize(m_aPos[5], *(const POINT*)&(m_aSize[5]));
        CStandardGraphicalButton* pBtn = new CStandardGraphicalButton;
        pBtn->Create(nPriority, ScaleRect(rc, TRUE), 4, this, "InfoBox.dk4", 0x3B, "\x96\xdf\x82\xe9", TRUE, NULL, FALSE);
        pBtn->Open();
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14017b830
void SOldMapData::SetParams(int nText1Idx, int nText2Idx, int nTreasureIdx) {
    m_nText1Idx = nText1Idx;
    m_nText2Idx = nText2Idx;
    m_nTreasureIdx = nTreasureIdx;
}

// FUNCTION: DK4HD 0x14017b890
void COldMapInfomationView::Release() {
    CView::Release();
    m_MapSprite.Release();
    for (int i = 0; i < 4; i++) {
        m_aButton[i].Close();
        m_aButton[i].Release();
    }
    if (m_pBgSprite) {
        m_pBgSprite->Release();
        m_pBgSprite->Detach();
        delete m_pBgSprite;
        m_pBgSprite = NULL;
    }
    if (m_pTitleSprite) {
        m_pTitleSprite->Release();
        m_pTitleSprite->Detach();
        delete m_pTitleSprite;
        m_pTitleSprite = NULL;
    }
    if (m_pHintSprite) {
        m_pHintSprite->Release();
        m_pHintSprite->Detach();
        delete m_pHintSprite;
        m_pHintSprite = NULL;
    }
    if (m_pPosTitleSprite) {
        m_pPosTitleSprite->Release();
        m_pPosTitleSprite->Detach();
        delete m_pPosTitleSprite;
        m_pPosTitleSprite = NULL;
    }
    if (m_pPosValueSprite) {
        m_pPosValueSprite->Release();
        m_pPosValueSprite->Detach();
        delete m_pPosValueSprite;
        m_pPosValueSprite = NULL;
    }
    DestroyChildren();
}

// FUNCTION: DK4HD 0x14017bff0
BOOL CGetOldMapWindow::Draw(CRenderTarget* pTarget) {
    (void)pTarget;
    return TRUE;
}

// FUNCTION: DK4HD 0x14017c020
BOOL COldMapSprite::Draw(CRenderTarget* pTarget) {
    m_pMap->Draw(pTarget);
    m_pFrame->Draw(pTarget);
    return TRUE;
}

// FUNCTION: DK4HD 0x14017c150
void COldMapManager::EventGetOldMap() {
    if (m_nDaysUntilNext > 0) {
        return;
    }
    int nPieceItem = INVALID_ITEM;
    if (!m_bHasActiveMap) {
        m_nActiveMapIdx = PickRandomUncompletedMap();
        if (m_nActiveMapIdx == -1) {
            return;
        }
        SOldMapData* pData = &m_aMap[m_nActiveMapIdx];
        int nPiece = pData->PickRandomMissingPiece();
        nPieceItem = GetPieceItemIndex(nPiece);
        TalkFirstPiece();
        pData->SetPiece(nPiece, TRUE);
    } else {
        SOldMapData* pData = &m_aMap[m_nActiveMapIdx];
        if (pData->GetPieceCount() >= 4) {
            return;
        }
        int nPiece = pData->PickRandomMissingPiece();
        nPieceItem = GetPieceItemIndex(nPiece);
        pData->SetPiece(nPiece, TRUE);
        TalkFollowUpPiece();
    }
    (void)nPieceItem;
    m_nPieceGetCount++;
    m_bHasActiveMap = TRUE;

    SOldMapData* pData = &m_aMap[m_nActiveMapIdx];
    {
        CGetOldMapWindow cGetOldMapWindow;
        g_DisplayManager.PushSpriteScreen(NULL);
        cGetOldMapWindow.Open(401, m_nActiveMapIdx, pData->m_abPiece);
        RECT rc = { 0, 0, 1920, 1040 };
        rc = ScaleRect(rc, TRUE);
        WaitMessageInput(rc, 0, NULL);
        cGetOldMapWindow.Close();
        g_DisplayManager.PopSpriteScreen();
    }
    ResetCooldown();
}

// FUNCTION: DK4HD 0x14017c550
void COldMapManager::GiveTreasure(int nMapIdx) {
    int eItemList[3];
    int nCount = 0;
    for (int i = 0; i < 3; i++) {
        int eItem = s_aTreasureTable[m_aMap[nMapIdx].m_nTreasureIdx].aItem[i];
        if (eItem == INVALID_ITEM) {
            continue;
        }
        CItem* pItem = GetItem(eItem);
        SItemOwner sItemOwner = pItem->GetOwner();
        eItemList[i] = eItem;
        nCount++;
        switch (sItemOwner.m_eType) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        case 5:
        case 6:
            GetItem(eItem)->ChangeOwner((EItemOwnerType)0, 6, FALSE);
            break;
        }
    }
    DoItemMysteryHunting((const EItem*)eItemList, nCount, 0, NULL, 401);
    g_Sound.PlaySe(15, 2, 1, 0.0f);

    SOldMapData* pData = &m_aMap[nMapIdx];
    pData->m_bCompleted = TRUE;
    m_bHasActiveMap = FALSE;
    m_nActiveMapIdx = -1;
}

// FUNCTION: DK4HD 0x14017c800
void COldMapInfomationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    BOOL bKeepOpen = TRUE;
    if (nId >= 0 && nId < 6) {
        switch (nId) {
        case 0:
            SetSelectedPiece(0);
            bKeepOpen = TRUE;
            break;
        case 1:
            SetSelectedPiece(1);
            bKeepOpen = TRUE;
            break;
        case 2:
            SetSelectedPiece(2);
            bKeepOpen = TRUE;
            break;
        case 3:
            SetSelectedPiece(3);
            bKeepOpen = TRUE;
            break;
        case 4:
            bKeepOpen = FALSE;
            break;
        }
    }
    if (!bKeepOpen) {
        EndModal(nId, TRUE);
    } else {
        UpdateHintText();
    }
}

// FUNCTION: DK4HD 0x14017c9d0
CView* COldMapInfomationView::GetCancelView() {
    CView* pView = GetChild(4);
    if (pView) {
        return pView;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14017ca80
POINT COldMapManager::GetTreasureCenterPos(int nMapIdx) {
    POINT pos;
    RECT* pRect = &s_aTreasureRect[nMapIdx];
    pos.x = (pRect->left + (pRect->right - pRect->left) / 2) * 16;
    pos.y = (pRect->top + (pRect->bottom - pRect->top) / 2) * 16;
    return pos;
}

// FUNCTION: DK4HD 0x14017cb90
CView* COldMapInfomationView::GetFirstFocusView() {
    CView* pView = GetChild(4);
    if (pView) {
        return pView;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14017cc40
int COldMapSprite::GetPieceCount() {
    return m_nPieceCount;
}

// FUNCTION: DK4HD 0x14017cc60
int SOldMapData::GetPieceCount() {
    int nCount = 0;
    for (int i = 0; i < 4; i++) {
        if (!m_abPiece[i]) {
            continue;
        }
        nCount++;
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14017cce0
void COldMapManager::TalkFollowUpPiece() {
    int areaTable[7] = { 0, 0, 1, 2, 3, 4, 5 };
    (void)areaTable;
    CPerson* pNpc = (CPerson*)GetCurrentTown()->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());
    CPerson* pPlayer = GetPlayerPersonLocal();

    const char* talkTable[8] = {
        "\x82\xcd\x82\xa2\x81""A\x82\xb1\x82\xea\x82\xc9\x8e\x97\x82\xbd\x82\xe0\x82\xcc\x82\xf0\n\x8c\xa9\x82\xbd\x82\xb1\x82\xc6\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x82\xa9\x81H",
        "\x82\xa0\x82\xa0\x81""A\x82\xb1\x82\xa4\x82\xa2\x82\xc1\x82\xbd\x92n\x90}\x82\xc9\x82\xc2\x82\xa2\x82\xc4\n\x89\xbd\x82\xa9\x92m\x82\xe7\x82\xc8\x82\xa2\x82\xa9\x81H",
        "\x82\xa6\x82\xa6\x81""A\x82\xbb\x82\xa4\x82\xe6\x81""B\n\x92n\x90}\x82\xf0\x91S\x95\x94\x8fW\x82\xdf\x82\xe9\x82\xcc\x81I",
        "\x89\xbd\x82\xa9\x92m\x82\xc1\x82\xc4\x82\xa2\x82\xbd\x82\xe7\x81""A\x8f\xee\x95\xf1\x82\xa8\x8a\xe8\x82\xa2\x82\xcb\x81I",
        "\x82\xa6\x82\xa6\xa5\xa5\xa5\x89\xbd\x82\xa9\x82\xb2\x91\xb6\x92m\x81H",
        "\x82\xa0\x82\xa0\x81""A\x82\xb1\x82\xea\x82\xcc\x8f\xee\x95\xf1\x82\xf0\x8fW\x82\xdf\x82\xc4\x82\xa2\x82\xe9\x82\xf1\x82\xbe\x81""B\n\x89\xbd\x82\xa9\x92m\x82\xe7\x82\xc8\x82\xa2\x82\xa9\x81H",
        "\x82\xa0\x82\xa0\x81""A\x82\xdc\x82\xa0\x90\xd8\x82\xea\x92[\x82\xc8\x82\xf1\x82\xbe\x82\xaa\x82\xcb\x81""B\n\x82\xb1\x82\xea\x82\xc9\x82\xc2\x82\xa2\x82\xc4\x81""A\x89\xbd\x82\xa9\x92m\x82\xc1\x82\xc4\x82\xe9\x82\xa9\x82\xa2\x81H",
        "\x82\xa6\x82\xa6\x81""A\x82\xc6\x82\xa2\x82\xc1\x82\xc4\x82\xe0\x90\xd8\x82\xea\x92[\x82\xc8\x82\xcc\x82\xe6\x81""B\n\x82\xb1\x82\xa4\x82\xa2\x82\xa4\x92n\x90}\x82\xf0\x92m\x82\xe7\x82\xc8\x82\xa2\x81H\x81@\x89\\\x82\xc5\x82\xe0\x82\xa2\x82\xa2\x82\xcc\x81""B",
    };

    int messageIndexTable[7] = { 0, 1, 2, 4, 5, 6, 7 };
    int nHero = pPlayer->GetID();
    int nMsgIdx = messageIndexTable[pPlayer->GetID()];

    ShowPersonMessage(pNpc, "\x82\xa0\x82\xf1\x82\xbd\x82\xaa\x8e\xe8\x82\xc9\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x82\xbb\x82\xea\x81""A\n\x82\xe0\x82\xb5\x82\xa9\x82\xb5\x82\xc4\x92n\x90}\x82\xa9\x82\xa2\x81H");
    ShowPersonMessage(pPlayer, talkTable[nMsgIdx++]);
    if (nHero == 2) {
        ShowPersonMessage(pPlayer, talkTable[nMsgIdx++]);
    }
    ShowPersonMessage(pNpc, "\x82\xa0\x82\xa0\x81""A\x82\xbb\x82\xea\x82\xc8\x82\xe7\x81""c");
    ShowPersonMessage(pNpc, "\x82\xb1\x82\xea\x82\xbe\x82\xc8\x81""B\n\x82\xc7\x82\xb1\x82\xa9\x82\xcc\x90\xcf\x82\xdd\x89\xd7\x82\xc9\x8d\xac\x82\xb6\x82\xc1\x82\xc4\x82\xa2\x82\xbd\x82\xe6\x82\xa4\x82\xbe\x82\xaa\n\x8e\x9d\x82\xbf\x8e\xe5\x82\xaa\x82\xa2\x82\xe9\x82\xed\x82\xaf\x82\xb6\x82\xe1\x82\xc8\x82\xa2\x82\xa9\x82\xe7\x82\xc8\x81""B");
    ShowPersonMessage(pNpc, "\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xc1\x82\xc4\x82\xad\x82\xea\x82\xc4\x82\xa9\x82\xdc\x82\xed\x82\xf1\x82\xe6\x81""B");
}

// FUNCTION: DK4HD 0x14017d000
int COldMapManager::GetPieceItemIndex(int nPiece) {
    return m_nActiveMapIdx * 4 + nPiece;
}

// FUNCTION: DK4HD 0x14017d030
const char* SOldMapData::GetHintText(int nPiece) {
    const char* pszResult = NULL;
    if (nPiece < 2) {
        SOldMapHint1Table* pTbl = &s_aHint1Table[m_nText1Idx];
        pszResult = pTbl->apszText[nPiece % 2];
    } else {
        SOldMapHint2Table* pTbl = &s_aHint2Table[m_nText2Idx];
        pszResult = pTbl->apszText[nPiece % 2];
    }
    return pszResult;
}

// FUNCTION: DK4HD 0x14017d110
int COldMapSprite::GetMapIdx() {
    return m_nMapIdx;
}

// FUNCTION: DK4HD 0x14017d130
void COldMapManager::TalkFirstPiece() {
    int areaTable[7] = { 0, 0, 1, 2, 3, 4, 6 };
    CPerson* pNpc = GetPerson(areaTable[GetCurrentTown()->GetSeaArea()] + 0x9C);
    CPerson* pPlayer = GetPlayerPersonLocal();

    const char* talkTable[35] = {
        "\x82\xcd\x82\xa2\x81""A\x82\xbb\x82\xa4\x82\xc5\x82\xb7\x82\xaf\x82\xc7\x81""B",
        "\x82\xb1\x82\xea\x82\xcd\x81""c",
        "\x82\xa4\x81[\x82\xf1\x81""c\x82\xb1\x82\xea\x82\xbe\x82\xaf\x82\xb6\x82\xe1\x95\xaa\x82\xa9\x82\xe7\x82\xc8\x82\xa2\x82\xc8\x81""c",
        "\x82\xa2\x82\xa2\x82\xf1\x82\xc5\x82\xb7\x82\xa9\x81H",
        "\x82\xa0\x82\xe8\x82\xaa\x82\xc6\x82\xa4\x82\xb2\x82\xb4\x82\xa2\x82\xdc\x82\xb7\x81""B",

        "\x82\xa0\x82\xa0\x81""A\x82\xbb\x82\xa4\x82\xbe\x82\xaa\x81H",
        "\x82\xd3\x82\xde\x81""c",
        "\x8am\x82\xa9\x82\xc9\x92n\x90}\x82\xcc\x82\xe6\x82\xa4\x82\xbe\x82\xaa\n\x82\xb1\x82\xcc\x90\xd8\x82\xea\x92[\x82\xbe\x82\xaf\x82\xc5\x82\xcd\x94\xbb\x92""f\x82\xc5\x82\xab\x82\xf1\x81""B",
        "\x82\xa2\x82\xa2\x82\xcc\x82\xa9\x81H",
        "\x82\xbb\x82\xa4\x82\xa9\x81""c\n\x82\xe0\x82\xe7\x82\xc1\x82\xc4\x82\xa8\x82\xb1\x82\xa4\x81""B",

        "\x82\xa6\x82\xa6\x81""A\x82\xbb\x82\xa4\x82\xe6\x81""B",
        "\x82\xb1\x82\xea\x82\xc1\x82\xc4\x89\xbd\x81H",
        "\x92n\x90}\x82\xdd\x82\xbd\x82\xa2\x82\xbe\x82\xaf\x82\xc7\x81""A\n\x82\xb1\x82\xea\x82\xbe\x82\xaf\x82\xb6\x82\xe1\x91S\x91R\x95\xaa\x82\xa9\x82\xe7\x82\xc8\x82\xa2\x82\xed\x82\xcb\x81""B",
        "\x96{\x93\x96\x81I\x81H",
        "\x82\xb6\x82\xe1\x81""A\x82\xe0\x82\xe7\x82\xc1\x82\xc4\x82\xa8\x82\xad\x82\xed\x82\xcb\x81""B\n\x89\xbd\x82\xa9\x96\xca\x94\x92\x82\xbb\x82\xa4\x81I",

        "\x82\xa6\x82\xa6\x81""A\x82\xdc\x82\xa0\x81""c",
        "\x82\xb1\x82\xea\x82\xc1\x82\xc4\x81""c",
        "\x82\xbb\x82\xa4\x82\xcb\x81""c\x82\xc5\x82\xe0\x82\xb1\x82\xcc\x90\xd8\x82\xea\x92[\x82\xbe\x82\xaf\x82\xc5\x82\xcd\n\x82\xc8\x82\xf1\x82\xc6\x82\xe0\x8c\xbe\x82\xa6\x82\xc8\x82\xa2\x82\xed\x82\xcb\x81""B",
        "\x8e\x84\x82\xc9\x81H",
        "\x82\xbb\x82\xa4\x81""c\n\x82\xc8\x82\xe7\x82\xa2\x82\xbd\x82\xbe\x82\xad\x82\xed\x81""B",

        "\x82\xbb\x82\xa4\x82\xbe\x81""B\x82\xc7\x82\xa4\x82\xa9\x82\xb5\x82\xbd\x82\xa9\x81H",
        "\x82\xb1\x82\xea\x82\xcd\x89\xbd\x82\xbe\x81H",
        "\x92n\x90}\x82\xc9\x82\xe0\x8c\xa9\x82\xa6\x82\xe9\x82\xaa\x81""c\n\x90\xd8\x82\xea\x92[\x82\xbe\x82\xaf\x82\xc5\x82\xcd\x94\xbb\x92""f\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xc8\x81""B",
        "\x82\xe0\x82\xe7\x82\xc1\x82\xc4\x82\xa2\x82\xa2\x82\xcc\x82\xa9\x81H",
        "\x82\xbb\x82\xa4\x82\xa9\x81""c\n\x82\xbb\x82\xea\x82\xc8\x82\xe7\x82\xce\x8e\xf3\x82\xaf\x8e\xe6\x82\xc1\x82\xc4\x82\xa8\x82\xb1\x82\xa4\x81""B",

        "\x82\xa0\x82\xa0\x81""A\x82\xbb\x82\xcc\x92\xca\x82\xe8\x82\xbe\x82\xe6\x81""B",
        "\x82\xd9\x82\xa4\x81""c",
        "\x92n\x90}\x82\xcc\x82\xe6\x82\xa4\x82\xc9\x82\xe0\x8c\xa9\x82\xa6\x82\xe9\x82\xaa\x81""c\n\x82\xb1\x82\xcc\x92""f\x95\xd0\x82\xbe\x82\xaf\x82\xc5\x82\xcd\x94\xbb\x92""f\x82\xb5\x82\xa9\x82\xcb\x82\xe9\x82\xcb\x81""B",
        "\x82\xe0\x82\xe7\x82\xc1\x82\xc4\x8d\\\x82\xed\x82\xc8\x82\xa2\x82\xcc\x82\xa9\x82\xa2\x81H",
        "\x82\xc8\x82\xe9\x82\xd9\x82\xc7\x81""A\x88\xea\x97\x9d\x82\xa0\x82\xe9\x82\xa9\x81""B\n\x82\xc5\x82\xcd\x82\xa0\x82\xe8\x82\xaa\x82\xbd\x82\xad\x82\xa2\x82\xbd\x82\xbe\x82\xad\x82\xe6\x81""B",

        "\x82\xa6\x82\xa6\x81""A\x82\xc7\x82\xa4\x82\xa9\x82\xb5\x82\xbd\x82\xcc\x81H",
        "\x89\xbd\x82\xa9\x82\xb5\x82\xe7\x81H",
        "\x92n\x90}\x82\xdd\x82\xbd\x82\xa2\x82\xbe\x82\xaf\x82\xc7\x81""c\n\x90\xd8\x82\xea\x92[\x82\xbe\x82\xaf\x82\xc5\x82\xcd\x92""f\x8c\xbe\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xed\x81""B",
        "\x82\xed\x82\xbd\x82\xb5\x82\xaa\x82\xe0\x82\xe7\x82\xc1\x82\xbf\x82\xe1\x82\xc1\x82\xc4\x82\xa2\x82\xa2\x82\xcc\x81H",
        "\x82\xbb\x82\xa4\x81""c\n\x82\xb6\x82\xe1\x82\xa0\x81""A\x89\x93\x97\xb6\x82\xc8\x82\xad\x82\xe0\x82\xe7\x82\xc1\x82\xc4\x82\xa8\x82\xad\x82\xed\x82\xcb\x81""B",
    };

    int nIndex = pPlayer->GetID() * 5;
    ShowPersonMessage(pNpc, "\x82\xe0\x82\xb5\x82\xa9\x82\xb5\x82\xc4\x81""A\x82\xa0\x82\xc8\x82\xbd\x91""D\x8f\xe6\x82\xe8\x82\xa9\x82\xb5\x82\xe7\x81H");
    ShowPersonMessage(pPlayer, talkTable[nIndex++]);
    ShowPersonMessage(pNpc, "\x82\xb1\x82\xea\x82\xf0\x8c\xa9\x82\xc4\x82\xe0\x82\xe7\x82\xa6\x82\xe9\x82\xa9\x82\xb5\x82\xe7\x81H");
    ShowPersonMessage(pPlayer, talkTable[nIndex++]);
    ShowPersonMessage(pNpc, "\x89\x93\x82\xa2\x90\xcc\x81""A\n\x8a""C\x82\xc9\x92\xbe\x82\xf1\x82\xbe\x8d\xe0\x95\xf3\x82\xcc\x92n\x90}\x82\xcc\x82\xe6\x82\xa4\x82\xc8\x8b""C\x82\xaa\x82\xb7\x82\xe9\x82\xcc\x82\xe6");
    ShowPersonMessage(pPlayer, talkTable[nIndex++]);
    ShowPersonMessage(pNpc, "\x82\xe2\x82\xc1\x82\xcf\x82\xe8\x83_\x83\x81\x82\xc5\x82\xb7\x82\xa9\x81""B\n\x82\xbb\x82\xea\x81""A\x82\xa0\x82\xc8\x82\xbd\x82\xc9\x8d\xb7\x82\xb5\x8f\xe3\x82\xb0\x82\xdc\x82\xb7\x81""B");
    ShowPersonMessage(pPlayer, talkTable[nIndex++]);
    ShowPersonMessage(pNpc, "\x91""D\x8f\xe6\x82\xe8\x82\xc9\x82\xe0\x95\xaa\x82\xa9\x82\xe7\x82\xc8\x82\xa2\x92n\x90}\x82\xc8\x82\xf1\x82\xc4\n\x8e\x84\x82\xaa\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xc4\x82\xe0\x8e""d\x95\xfb\x82\xc8\x82\xa2\x82\xc5\x82\xb5\x82\xe5\x82\xa4\x81H");
    ShowPersonMessage(pPlayer, talkTable[nIndex++]);
}

// FUNCTION: DK4HD 0x14017d6b0
int COldMapManager::PickRandomUncompletedMap() {
    int nIdx = GetCrtRandMod(20);
    for (int i = 0; i < 20; i++) {
        SOldMapData* pData = &m_aMap[nIdx];
        if (!pData->m_bCompleted) {
            return nIdx;
        }
        nIdx = (nIdx + 1) % 20;
    }
    return -1;
}

// FUNCTION: DK4HD 0x14017d770
CView* COldMapInfomationView::SeekNextFocusView(CView* pStart, EFocusDir eDir) {
    CViewSeeker cViewSeeker;
    return SeekFocusView(&cViewSeeker, pStart, eDir);
}

// FUNCTION: DK4HD 0x14017d850
void COldMapManager::ResetCooldown() {
    if (m_nPieceGetCount == 0) {
        m_nDaysUntilNext = GetCrtRandMod(10) + 20;
    } else {
        m_nDaysUntilNext = GetCrtRandMod(5) + 10;
    }
}

// FUNCTION: DK4HD 0x14017d8d0
int COldMapManager::GetMapRegionFlag(int nMapIdx) {
    SOldMapData* pData = &m_aMap[nMapIdx];
    return s_aHint2Table[pData->m_nText2Idx].nRegionFlag;
}

// FUNCTION: DK4HD 0x14017d940
RECT COldMapManager::GetTreasureRect(int nMapIdx) {
    return s_aTreasureRect[nMapIdx];
}

// FUNCTION: DK4HD 0x14017d990
RECT COldMapInfomationView::GetPieceRect(int nPiece) {
    RECT rect = m_MapSprite.GetPieceRect(nPiece);
    return rect;
}

// FUNCTION: DK4HD 0x14017da60
RECT COldMapSprite::GetPieceRect(int nPiece) {
    POINT pos = { (1920 - m_aSize[2].cx) / 2, m_aPos[2].y };
    if (!m_bCenterMode) {
        pos.x = m_aPos[2].x;
    }
    SIZE size = { m_aSize[2].cx / 2, m_aSize[2].cy / 2 };
    RECT rect[4] = {
        { pos.x,           pos.y,           pos.x + size.cx,     pos.y + size.cy },
        { pos.x + size.cx, pos.y,           pos.x + size.cx * 2, pos.y + size.cy },
        { pos.x,           pos.y + size.cy, pos.x + size.cx,     pos.y + size.cy * 2 },
        { pos.x + size.cx, pos.y + size.cy, pos.x + size.cx * 2, pos.y + size.cy * 2 },
    };
    return rect[nPiece];
}

// FUNCTION: DK4HD 0x14017dd30
int SOldMapData::PickRandomMissingPiece() {
    int nIdx = GetCrtRandMod(4);
    for (int i = 0; i < 4; i++) {
        if (!m_abPiece[nIdx]) {
            return nIdx;
        }
        nIdx = (nIdx + 1) % 4;
    }
    return -1;
}

// FUNCTION: DK4HD 0x14017ddd0
const char* COldMapInfomationView::GetSeaAreaMessage(int nMapIdx) {
    const char* SeaAreaMessage[20] = {
        "\x90V\x91\xe5\x97\xa4\x8a""C\x88\xe6",
        "\x90V\x91\xe5\x97\xa4\x8a""C\x88\xe6",
        "\x90V\x91\xe5\x97\xa4\x8a""C\x88\xe6\x8e\xfc\x95\xd3",
        "\x96k\x8a""C\x8a""C\x88\xe6\x8e\xfc\x95\xd3",
        "\x96k\x8a""C\x8a""C\x88\xe6",
        "\x96k\x8a""C\x8a""C\x88\xe6\x8e\xfc\x95\xd3",
        "\x92n\x92\x86\x8a""C\x8a""C\x88\xe6\x8e\xfc\x95\xd3",
        "\x92n\x92\x86\x8a""C\x8a""C\x88\xe6",
        "\x83""A\x83t\x83\x8a\x83J\x8a""C\x88\xe6",
        "\x96k\x8a""C\x8a""C\x88\xe6",
        "\x92n\x92\x86\x8a""C\x8a""C\x88\xe6",
        "\x83""A\x83t\x83\x8a\x83J\x8a""C\x88\xe6",
        "\x83""A\x83t\x83\x8a\x83J\x8a""C\x88\xe6",
        "\x83""A\x83t\x83\x8a\x83J\x8a""C\x88\xe6",
        "\x83""A\x83t\x83\x8a\x83J\x8a""C\x88\xe6",
        "\x83""C\x83\x93\x83h\x97m\x8a""C\x88\xe6",
        "\x93\x8c\x93\xec\x83""A\x83W\x83""A\x8a""C\x88\xe6",
        "\x93\x8c\x93\xec\x83""A\x83W\x83""A\x8a""C\x88\xe6\x8e\xfc\x95\xd3",
        "\x93\x8c\x93\xec\x83""A\x83W\x83""A\x8a""C\x88\xe6",
        "\x93\x8c\x83""A\x83W\x83""A\x8a""C\x88\xe6",
    };
    return SeaAreaMessage[nMapIdx];
}

// FUNCTION: DK4HD 0x14017dfd0
BOOL COldMapSprite::HasPiece(int nPiece) {
    return m_abPiece[nPiece];
}

// FUNCTION: DK4HD 0x14017dff0
void SOldMapData::Reset() {
    m_nText1Idx = -1;
    m_nText2Idx = -1;
    m_nTreasureIdx = -1;
    for (int i = 0; i < 4; i++) {
        m_abPiece[i] = FALSE;
    }
    m_bCompleted = FALSE;
}

// FUNCTION: DK4HD 0x14017e090
void CGetOldMapWindow::Open(int nPriority, int nMapIdx, const BOOL* abPiece) {
    COldMapSprite::Open(nPriority, nMapIdx, abPiece, TRUE);
}

// FUNCTION: DK4HD 0x14017e100
void COldMapSprite::Open(int nPriority, int nMapIdx, const BOOL* abPiece, BOOL bCenter) {
    m_nMapIdx = nMapIdx;
    m_nPieceCount = 0;
    m_bCenterMode = bCenter;
    for (int i = 0; i < 4; i++) {
        m_abPiece[i] = abPiece[i];
        if (m_abPiece[i]) {
            m_nPieceCount++;
        }
    }

    m_pBg = new CSurfaceSprite;
    RECT rc = ScaleRect(MakeRectSize(m_aPos[0], *(const POINT*)&(m_aSize[0])), TRUE);
    m_pBg->LoadFromFile("InfoBox2.dk4", 8, 0, 0);
    m_pBg->Attach(rc, 1, NULL);

    if (!bCenter) {
        m_pTitle = new CSurfaceSprite;
        rc = ScaleRect(MakeRectSize(m_aPos[1], *(const POINT*)&(m_aSize[1])), TRUE);
        m_pTitle->LoadFromFile("OldMap.dk4", 4, 0, 0);
        m_pTitle->Attach(rc, 2, NULL);
        CSurfaceTextArea cWriter(m_pTitle);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)(SIZE{ 20, 40 }));
        cWriter.SetTextColor(0xFFB0E2F5);
        cWriter.DrawTextCenter("\x8c\xc3\x82\xcc\x92n\x90}", FALSE, *(const CPoint*)&(const POINT&)(POINT{ 0, 0 }), NULL);
    } else {
        m_pTitle = NULL;
    }

    POINT pos = { (1920 - m_aSize[2].cx) / 2, m_aPos[2].y };
    if (!m_bCenterMode) {
        pos.x = m_aPos[2].x;
    }
    SIZE size = { m_aSize[2].cx, m_aSize[2].cy };
    rc = ScaleRect(MakeRectSize(pos, *(const POINT*)&(size)), TRUE);
    m_pMap = new CSurfaceSprite;
    m_pMap->Create((const CSize*)&m_aSize[2]);
    for (int i = 0; i < 5; i++) {
        if (i == 0) {
            m_pMap->LoadG1TEx("OldMap.dk4", 0, NULL, NULL, 0, 0);
        } else if (m_abPiece[i - 1]) {
            m_pMap->LoadG1TEx("OldMapStill.dk4", m_nMapIdx * 5 + i, NULL, NULL, 0, 0);
        }
    }
    m_pMap->Attach(rc, nPriority, NULL);

    pos = POINT{ (1920 - m_aSize[3].cx) / 2, m_aPos[3].y };
    if (!m_bCenterMode) {
        pos.x = m_aPos[3].x;
    }
    size = SIZE{ m_aSize[3].cx, m_aSize[3].cy };
    rc = ScaleRect(MakeRectSize(pos, *(const POINT*)&(size)), TRUE);
    m_pFrame = new CSurfaceSprite;
    m_pFrame->Create((const CSize*)&m_aSize[3]);
    m_pFrame->LoadG1TEx("OldMap.dk4", 1, NULL, NULL, 0, 0);
    m_pFrame->Attach(rc, nPriority, NULL);
}

// FUNCTION: DK4HD 0x14017ef10
BOOL COldMapManager::Load(CSaveDataFile* pFile) {
    pFile->ReadDword((uint32_t*)&m_nDaysUntilNext, 0);
    pFile->ReadDword((uint32_t*)&m_bHasActiveMap, 0);
    pFile->ReadDword((uint32_t*)&m_nActiveMapIdx, 0);
    for (int i = 0; i < 20; i++) {
        SOldMapData* pData = &m_aMap[i];
        pFile->ReadDword((uint32_t*)&pData->m_nText1Idx, 0);
        pFile->ReadDword((uint32_t*)&pData->m_nText2Idx, 0);
        pFile->ReadDword((uint32_t*)&pData->m_nTreasureIdx, 0);
        pFile->ReadDword((uint32_t*)&pData->m_bCompleted, 0);
        for (int j = 0; j < 4; j++) {
            pFile->ReadDword((uint32_t*)&pData->m_abPiece[j], 0);
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14017f0c0
BOOL COldMapManager::LoadCount(CSaveDataFile* pFile) {
    pFile->ReadDword((uint32_t*)&m_nPieceGetCount, 0);
    if (m_nPieceGetCount < 0) {
        m_nPieceGetCount = 0;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14017f150
BOOL COldMapButton::OnFocus(BOOL bFocus) {
    if (bFocus) {
        COldMapInfomationView* pView = dynamic_cast<COldMapInfomationView*>(GetParent());
        if (pView) {
            pView->SetSelectedPiece(m_nIndex);
        }
    }
    CPushButton::OnFocus(bFocus);
    return TRUE;
}

// FUNCTION: DK4HD 0x14017f280
BOOL COldMapManager::Save(CSaveDataFile* pFile) {
    pFile->WriteDword((const uint32_t*)&m_nDaysUntilNext, 0);
    pFile->WriteDword((const uint32_t*)&m_bHasActiveMap, 0);
    pFile->WriteDword((const uint32_t*)&m_nActiveMapIdx, 0);
    for (int i = 0; i < 20; i++) {
        SOldMapData* pData = &m_aMap[i];
        pFile->WriteDword((const uint32_t*)&pData->m_nText1Idx, 0);
        pFile->WriteDword((const uint32_t*)&pData->m_nText2Idx, 0);
        pFile->WriteDword((const uint32_t*)&pData->m_nTreasureIdx, 0);
        pFile->WriteDword((const uint32_t*)&pData->m_bCompleted, 0);
        for (int j = 0; j < 4; j++) {
            pFile->WriteDword((const uint32_t*)&pData->m_abPiece[j], 0);
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14017f430
BOOL COldMapManager::SaveCount(CSaveDataFile* pFile) {
    pFile->WriteDword((const uint32_t*)&m_nPieceGetCount, 0);
    if (m_nPieceGetCount < 0) {
        m_nPieceGetCount = 0;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14017f4b0
void COldMapInfomationView::SetSelectedPiece(int nPiece) {
    m_nSelectedPiece = nPiece;
}

// FUNCTION: DK4HD 0x14017f4e0
void SOldMapData::SetPiece(int nPiece, BOOL bHas) {
    m_abPiece[nPiece] = bHas;
}

// FUNCTION: DK4HD 0x14017f510
void COldMapButton::SetIndex(int nIndex) {
    m_nIndex = nIndex;
}

// FUNCTION: DK4HD 0x14017f530
void CGetOldMapWindow::Close() {
    Detach();
    Release();
}

// FUNCTION: DK4HD 0x14017f580
void COldMapSprite::Release() {
    if (m_pBg) {
        m_pBg->Release();
        m_pBg->Detach();
        delete m_pBg;
        m_pBg = NULL;
    }
    if (m_pTitle) {
        m_pTitle->Release();
        m_pTitle->Detach();
        delete m_pTitle;
        m_pTitle = NULL;
    }
    if (m_pMap) {
        m_pMap->Release();
        m_pMap->Detach();
        delete m_pMap;
        m_pMap = NULL;
    }
    if (m_pFrame) {
        m_pFrame->Release();
        m_pFrame->Detach();
        delete m_pFrame;
        m_pFrame = NULL;
    }
}

// FUNCTION: DK4HD 0x14017f9f0
void COldMapInfomationView::UpdateHintText() {
    SOldMapData* pData = &g_OldMap.m_aMap[g_OldMap.m_nActiveMapIdx];
    CSurface_FillRectColor(m_pHintSprite, NULL, 0x00FF00FF);
    CSurfaceTextArea cWriter(m_pHintSprite);
    cWriter.SetTextColor(0xFFEAEAEA);
    cWriter.SetFontSize((const CSize*)&(const SIZE&)(SIZE{ 16, 32 }));
    if (m_MapSprite.HasPiece(m_nSelectedPiece)) {
        cWriter.DrawText(pData->GetHintText(m_nSelectedPiece), FALSE, NULL);
    } else {
        cWriter.DrawText("\x92n\x90}\x82\xf0\x8e\x9d\x82\xc1\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1", FALSE, NULL);
    }
}
