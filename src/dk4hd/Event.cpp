#include "Base/UiLayout.h"

#include "Event.h"

#include "Base/DisplayManager.h"
#include "Base/File.h"
#include "Base/Surface.h"
#include "Base/SurfaceSprite.h"
#include "View.h"

// External minimal class declarations (avoiding cross-header clashes)

struct SGameSeed {
    uint8_t m_abPad00[0x0C];
    int32_t m_eScenario; // +0x0C
};

class CObject {
public:
    CObject() noexcept;
    virtual int GetSaveId() const = 0;
    virtual int GetSaveFlags() const = 0;
    virtual const char* GetClassName() const = 0;
    virtual int GetClassNameLen() const = 0;
    virtual BOOL IsValid() const = 0;
};
static_assert(sizeof(CObject) == 8, "CObject size must be 8");

class CSaveObject : public CObject {
public:
    CSaveObject() noexcept;
    virtual void Init(SGameSeed* pInfo) = 0;
    virtual BOOL Save(CSaveDataFile* pFile) const = 0;
    virtual BOOL Load(CSaveDataFile* pFile) = 0;
};
static_assert(sizeof(CSaveObject) == 8, "CSaveObject size must be 8");

// FUNCTION: DK4HD 0x14009f4f0
CSaveObject::CSaveObject() noexcept {
}

enum ETown : int;
enum ESeaArea : int;
enum EEventExecute : int;
enum ESceneTown : int;
enum ESceneMapPoint : int;

struct SSceneDesc {
    SSceneDesc();
    virtual ~SSceneDesc();

    int GetSceneType() const; // 0x140093ef0 (DeckCharaAnime.cpp)
    ESceneTown GetTown() const;
    ESceneMapPoint GetMapPoint() const; // 0x1400a7e90 (DeckRemodel.cpp)
    void SetFromEvent();

    int32_t m_eScene; // +0x08
    union {
        int32_t m_nSubType;
        int32_t m_eSeaArea;
        int32_t m_eTown;
    }; // +0x0C
    union {
        int32_t m_nParam0;
        int32_t m_eFleet;
        int32_t m_eMapPoint;
    }; // +0x10
    int32_t m_nParam1;    // +0x14
    int32_t m_nParam2;    // +0x18
    int32_t m_nParam3;    // +0x1C
    int32_t m_bFromEvent; // +0x20
};
static_assert(sizeof(SSceneDesc) == 0x28, "SSceneDesc size must be 0x28");

struct SDate {
    SDate(int nYear, int nMonth, int nDay, int nTick);
    virtual ~SDate();

    int m_nYear;  // +0x08
    int m_nMonth; // +0x0C
    int m_nDay;   // +0x10
    int m_nTick;  // +0x14
};
static_assert(sizeof(SDate) == 0x18, "SDate size must be 0x18");

struct SCalendar : public SDate {
    virtual ~SCalendar();

    int32_t m_nTotalTicks; // +0x18
    int32_t m_nMonthPhase; // +0x1C
    int32_t m_nPad20; // +0x20
    int32_t m_nPad24; // +0x24
};
static_assert(sizeof(SCalendar) == 0x28, "SCalendar size must be 0x28");

class CWorldData {
public:
    SCalendar GetCalendar() const;
};
extern CWorldData* GetWorldData();

class CPerson {
};
class CPlayerPerson {
public:
    int GetBirthMonth() const;
    int GetBirthDay() const;
};
extern CPerson* GetPlayerPersonLocal();

class CFleetShip {
public:
    int GetShipId() const;

    uint8_t m_abPad00[0x08]; // +0x00
    uint8_t m_byShip;        // +0x08
    uint8_t m_abPad09[0x07]; // +0x09
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size must be 0x10");

class CFleet {
public:
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetLeaderPersonId() const;
    int GetFlagshipId() const;

    uint8_t        m_abPad00[0x10]; // +0x00
    uint8_t        m_byCommander;    // +0x10
    uint8_t        m_abPad11[0x07]; // +0x11
    CFleetShip     m_aShip[5];     // +0x18
};
extern CFleet* GetFleet(int eFleet);

class CShip {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual int GetShipTypeID() const;
};
extern CShip* GetShipByID(int nShipId);

class CTown {
public:
    ETown GetID() const;
    int GetCultureID() const;
    ESeaArea GetSeaArea() const;
};
extern CTown* GetTownByID(int eTown);

class CDk4Game {
public:
    int GetCurSceneType() const;
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)

    uint8_t    m_abPad00[0x08]; // +0x00
    SSceneDesc m_curDesc;     // +0x08
};
extern CDk4Game* GetDk4Game();
extern CDk4Game g_Dk4Game;

class CSound {
public:
    void PlayBgm(int nBgmId, int bForce, int bLoop, float fStartPos);
    void StopAllSe();
    void StopEnv();
    int GetCurrentBgm() const;

    int32_t m_nCurBgm; // +0x00
};
extern CSound g_Sound;

class CScreenEffect {
public:
    void Unmask(void* pSrcTexture);
    CSurfaceSprite* GetSprite() const;

    uint8_t         m_abPad00[0x690]; // +0x000
    CSurfaceSprite* m_pCaptionSprite;        // +0x690
};
extern CScreenEffect g_ScreenEffect;

extern CDisplayManager g_DisplayManager;

struct SDispState {
    int32_t m_n0;
    int32_t m_n1;
    int32_t m_n2;
};
static_assert(sizeof(SDispState) == 0x0C, "SDispState size must be 0x0C");

struct SSaveDataHeader {
    char     m_szMagic[16]; // +0x00
    uint32_t m_dwVersion;   // +0x10
    uint8_t  m_abRest[0xEC];
};
static_assert(sizeof(SSaveDataHeader) == 0x100, "SSaveDataHeader size must be 0x100");

class CSaveDataFile : public CFile {
public:
    virtual ~CSaveDataFile();

    BOOL ReadDword(uint32_t* pVal, uint32_t dwVer);
    BOOL WriteDword(const uint32_t* pVal, uint32_t dwVer);

    uint32_t        m_dwDataSize; // +0x10
    uint32_t        m_dwChecksum; // +0x14
    SSaveDataHeader m_sHeader;    // +0x18
    int32_t         m_nMode;      // +0x118
    int32_t         m_pad11C;     // +0x11C
};
static_assert(sizeof(CSaveDataFile) == 0x120, "CSaveDataFile size must be 0x120");

extern void LoadTownBackground(CSurfaceBase* pDst, ETown eTown, int eMapPoint, const RECT* pDstRect, const RECT* pSrcRect);
extern RECT ScaleRect(RECT rc, BOOL bScale);
extern BOOL CheckCompareResult(int nRefResult, int eRefKind);

// Inline/free helper declarations
static uint32_t GetDwordBitLocal(const uint32_t& rVal, int nBit);
static uint32_t GetDwordBitsLocal(const uint32_t& rVal, int nStart, int nEnd);
static int ToPersonId(const uint8_t& rVal);
static int ToShipId(const uint8_t& rVal);
static int ToTownId(const uint8_t& rVal);
static size_t Align4(size_t nSize);
static BOOL operator==(const SDate& a, const SDate& b);
static BOOL operator<=(const SDate& a, const SDate& b);
static BOOL operator>=(const SDate& a, const SDate& b);
static EEventRefSubIndex& operator++(EEventRefSubIndex& e);
static EEventRefKind& operator++(EEventRefKind& e);
CSurfaceSprite* GetScreenEffectSprite();
static void DetachSpriteHelper(CSurfaceSprite* pSprite);

// Static data
// GLOBAL: DK4HD 0x140542f40
static const SIZE s_szEventScreen = { 1920, 1080 };

// GLOBAL: DK4HD 0x140542f48
static const RECT s_rcEventScreen = { 0, 0, 1920, 1080 };

// GLOBAL: DK4HD 0x140684b60
static int s_nSavedBgm = 27;

// Class definitions

class CEventBackView : public CView {
public:
    CEventBackView();
    virtual BOOL IsModalBarrier();
};
static_assert(sizeof(CEventBackView) == 0x80, "CEventBackView size must be 0x80");

class CEvent : public CSaveObject, public CEventSeeker, public CEventStillManager {
public:
    CEvent();
    virtual ~CEvent();

    virtual int GetSaveId() const;
    virtual int GetSaveFlags() const;
    virtual const char* GetClassName() const;
    virtual int GetClassNameLen() const;
    virtual BOOL IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual BOOL Save(CSaveDataFile* pFile) const;
    virtual BOOL Load(CSaveDataFile* pFile);

    BOOL CreateSurfaces();
    void DestroySurfaces();
    void RefreshBackSprite();
    void ScanTriggers();
    BOOL CheckTrigger(SEventTrigger sTrigger, const SDate& rDate);
    SSceneDesc Trigger(const SEventTriggerParam& rParam);
    SSceneDesc Trigger(const SEventTriggerParam& rParam, const SSceneDesc& rScene);
    void SetNextScene(const SSceneDesc& rDesc);
    void BeginEventScreen(BOOL bAlreadyActive);
    void EndEventScreen();
    void Release();

    // External methods in EventScript.cpp / EventAnimation.cpp
    void ExecuteScript(EEventExecute nScriptId, SEventTrigger sTrigger, BOOL bNormal);
    void ShowBackTown(int eTown, int eMapPoint, const SDispState* pDispState);

    SSceneDesc         m_sNextScene;       // +0x60
    SEventTriggerParam m_sTriggerParam;    // +0x88
    CEventScriptBuffer m_cScriptBuf;       // +0xA0
    BOOL               m_bRunning;         // +0xB8
    BOOL               m_bStopTriggerScan; // +0xBC
    CEventBackView*    m_pBackView;        // +0xC0
    BOOL               m_bScreenActive;    // +0xC8
    int32_t            m_padCC;            // +0xCC
    CSurface*          m_pBackSurface;     // +0xD0
    CSurfaceSprite*    m_pBackSprite;      // +0xD8
    CSurfaceSprite*    m_pTownStatusSprite;  // +0xE0
};
// GLOBAL: DK4HD 0x144297880
CEvent g_Event;

static_assert(sizeof(CEvent) == 0xE8, "CEvent size must be 0xE8");
static_assert(offsetof(CEvent, m_sNextScene) == 0x60, "m_sNextScene offset");
static_assert(offsetof(CEvent, m_sTriggerParam) == 0x88, "m_sTriggerParam offset");
static_assert(offsetof(CEvent, m_cScriptBuf) == 0xA0, "m_cScriptBuf offset");
static_assert(offsetof(CEvent, m_bRunning) == 0xB8, "m_bRunning offset");
static_assert(offsetof(CEvent, m_pBackView) == 0xC0, "m_pBackView offset");
static_assert(offsetof(CEvent, m_pBackSurface) == 0xD0, "m_pBackSurface offset");
static_assert(offsetof(CEvent, m_pBackSprite) == 0xD8, "m_pBackSprite offset");
static_assert(offsetof(CEvent, m_pTownStatusSprite) == 0xE0, "m_pTownStatusSprite offset");

// ============================================================================
// Implementations
// ============================================================================

// FUNCTION: DK4HD 0x1400bca00
CEvent::CEvent() {
    m_bRunning = FALSE;
    m_pBackView = NULL;
    m_bScreenActive = FALSE;
    m_pBackSurface = NULL;
    m_pBackSprite = NULL;
    m_pTownStatusSprite = NULL;
}

// FUNCTION: DK4HD 0x1400bcb70
CEventBackView::CEventBackView() {
}

// FUNCTION: DK4HD 0x1400bcc30
SEventReferenceData::SEventReferenceData(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bcc90
SEventTrigger::SEventTrigger(uint32_t* pdw) {
    m_pdw = pdw;
}

// FUNCTION: DK4HD 0x1400bccc0
SEventTriggerCloseBattle::SEventTriggerCloseBattle(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bcd20
SEventTriggerParam::SEventTriggerParam(EEventFleet eFleet, EEventTriggerKind eKind) {
    m_eKind = eKind;
    m_nParam1 = eFleet;
    m_nParam4 = 0x1A;
    if (eFleet != EVENTFLEET_INVALID) {
        m_nParam3 = GetFleet(eFleet)->GetLeaderPersonId();
        m_nParam4 = GetFleet(eFleet)->GetForceID();
        if (m_nParam3 == 0xC5) {
            int nShipId = GetFleet(m_nParam1)->GetFlagshipId();
            if (nShipId != 0xD0) {
                int nShipType;
                CShip* pShip = GetShipByID(nShipId);
                nShipType = pShip->GetShipTypeID();
                m_nParam5 = nShipType - 0x22;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400bce60
SEventTriggerParam::SEventTriggerParam(EEventFleet eFleet, int nForce, int nPerson, int nShipType, int nBattleResult) {
    m_eKind = 2;
    m_nParam1 = eFleet;
    m_nParam2 = nBattleResult;
    m_nParam3 = nPerson;
    m_nParam4 = nForce;
    m_nParam5 = nShipType;
}

// FUNCTION: DK4HD 0x1400bcee0
SEventTriggerParam::SEventTriggerParam(EEventSeaArea eSeaArea) {
    m_eKind = 0;
    m_nParam1 = eSeaArea;
}

// FUNCTION: DK4HD 0x1400bcf20
SEventTriggerParam::SEventTriggerParam(EEventTown eTown, EEventTriggerKind eKind) {
    m_eKind = eKind;
    m_nParam1 = eTown;
}

// FUNCTION: DK4HD 0x1400bcf60
SEventTriggerParam::SEventTriggerParam(EEventTown eTown, EEventMapPoint eMapPoint) {
    m_eKind = 7;
    m_nParam1 = eTown;
    m_nParam2 = eMapPoint;
}

// FUNCTION: DK4HD 0x1400bcfb0
SEventTriggerParam::SEventTriggerParam(EEventRemain eRemain) {
    m_eKind = 8;
    m_nParam1 = eRemain;
}

// FUNCTION: DK4HD 0x1400bcff0
SEventTriggerParam::SEventTriggerParam() {
    m_eKind = 10;
}

// FUNCTION: DK4HD 0x1400bd010
SEventTriggerEventFlag::SEventTriggerEventFlag(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bd070
SEventTriggerEventOutcome::SEventTriggerEventOutcome(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bd0d0
SEventTriggerMultipleTown::SEventTriggerMultipleTown(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bd130
SEventTriggerReference::SEventTriggerReference(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bd190
SEventTriggerReferenceMultiple::SEventTriggerReferenceMultiple(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bd1f0
SEventTriggerTime::SEventTriggerTime(const uint8_t* pData) : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400bd250
SMemorySeeker::SMemorySeeker(const uint8_t* pData) {
    m_pData = pData;
}

// FUNCTION: DK4HD 0x1400bd3a0
CEvent::~CEvent() {
    DestroySurfaces();
}

// FUNCTION: DK4HD 0x1400bd5c0
static BOOL operator==(const SDate& a, const SDate& b) {
    return (a.m_nYear == 0xFF || b.m_nYear == 0xFF || a.m_nYear == b.m_nYear)
        && (a.m_nMonth == 0xFF || b.m_nMonth == 0xFF || a.m_nMonth == b.m_nMonth)
        && (a.m_nDay == 0xFF || b.m_nDay == 0xFF || a.m_nDay == b.m_nDay)
        && (a.m_nTick == 0xFF || b.m_nTick == 0xFF || a.m_nTick == b.m_nTick);
}

// FUNCTION: DK4HD 0x1400bd700
static EEventRefSubIndex& operator++(EEventRefSubIndex& e) {
    e = (EEventRefSubIndex)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400bd730
static EEventRefKind& operator++(EEventRefKind& e) {
    e = (EEventRefKind)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400bd760
static BOOL operator<=(const SDate& a, const SDate& b) {
    if (a.m_nYear != 0xFF && b.m_nYear != 0xFF && a.m_nYear > b.m_nYear) {
        return FALSE;
    }
    if (a.m_nMonth != 0xFF && b.m_nMonth != 0xFF && a.m_nMonth > b.m_nMonth) {
        return FALSE;
    }
    if (a.m_nDay != 0xFF && b.m_nDay != 0xFF && a.m_nDay > b.m_nDay) {
        return FALSE;
    }
    if (a.m_nTick != 0xFF && b.m_nTick != 0xFF && a.m_nTick > b.m_nTick) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400bd880
static BOOL operator>=(const SDate& a, const SDate& b) {
    if (a.m_nYear != 0xFF && b.m_nYear != 0xFF && a.m_nYear < b.m_nYear) {
        return FALSE;
    }
    if (a.m_nMonth != 0xFF && b.m_nMonth != 0xFF && a.m_nMonth < b.m_nMonth) {
        return FALSE;
    }
    if (a.m_nDay != 0xFF && b.m_nDay != 0xFF && a.m_nDay < b.m_nDay) {
        return FALSE;
    }
    if (a.m_nTick != 0xFF && b.m_nTick != 0xFF && a.m_nTick < b.m_nTick) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400bdb80
BOOL CEvent::CreateSurfaces() {
    m_pBackSurface = new CSurface();
    m_pBackSurface->Create((const CSize*)&s_szEventScreen);

    m_pBackSprite = new CSurfaceSprite();
    m_pBackSprite->Create((const CSize*)&s_szEventScreen);

    m_pTownStatusSprite = new CSurfaceSprite();
    m_pTownStatusSprite->Create((const CSize*)&(const SIZE&)SIZE{ 700, 88 });

    return TRUE;
}

// FUNCTION: DK4HD 0x1400bddc0
void CEvent::DestroySurfaces() {
    if (m_pBackSprite != NULL) {
        m_pBackSprite->Release();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pBackSurface != NULL) {
        m_pBackSurface->Release();
        delete m_pBackSurface;
        m_pBackSurface = NULL;
    }
    if (m_pTownStatusSprite != NULL) {
        m_pTownStatusSprite->Release();
        delete m_pTownStatusSprite;
        m_pTownStatusSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x1400be030
void CEvent::RefreshBackSprite() {
    m_pBackSprite->CopyFrom(m_pBackSurface, NULL, NULL);
    m_pBackSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400be0f0
void CEvent::ScanTriggers() {
    BOOL bAlreadyActive = FALSE;
    SCalendar sCalendar = GetWorldData()->GetCalendar();
    int nCount = GetTriggerCount((EEventTriggerKind)m_sTriggerParam.m_eKind);
    SEventTrigger sTrigger = GetTriggerStart((EEventTriggerKind)m_sTriggerParam.m_eKind);
    m_bStopTriggerScan = FALSE;
    for (int i = 0; i < nCount && ((const CDk4Game*)&g_Dk4Game)->IsPlaying(); ++i) {
        if (!sTrigger.IsDisabled()) {
            BOOL bMatched = CheckTrigger(sTrigger, sCalendar);
            BOOL bRunNormal = bMatched;
            if (bMatched) {
                if (sTrigger.IsLatched()) {
                    bRunNormal = FALSE;
                }
            } else {
                sTrigger.SetLatched(FALSE);
            }

            int nScriptId = 0;
            if (bRunNormal) {
                nScriptId = sTrigger.GetTrueScriptId();
            } else {
                nScriptId = sTrigger.GetFalseScriptId();
            }

            if (nScriptId != 0) {
                BeginEventScreen(bAlreadyActive);
                bAlreadyActive = TRUE;
                m_sNextScene.SetFromEvent();
                ExecuteScript((EEventExecute)nScriptId, sTrigger, bRunNormal);
            }

            if (bRunNormal) {
                sTrigger.SetExecuted(TRUE);
                if (sTrigger.IsOneShotDisable()) {
                    sTrigger.SetDisabled(TRUE);
                }
                if (sTrigger.IsOneShotLatch()) {
                    sTrigger.SetLatched(TRUE);
                }
            }
        }
        if (m_bStopTriggerScan) {
            break;
        }
        sTrigger = sTrigger.Next();
    }
}

// FUNCTION: DK4HD 0x1400be430
const uint8_t* SEventTrigger::GetBodyPtr() const {
    return (const uint8_t*)m_pdw + GetHeaderSize();
}

// FUNCTION: DK4HD 0x1400be480
int CFleet::GetLeaderPersonId() const {
    return ToPersonId(m_byCommander);
}

// FUNCTION: DK4HD 0x1400be4d0
static uint32_t GetDwordBitLocal(const uint32_t& rVal, int nBit) {
    return (rVal >> nBit) & 1;
}

// FUNCTION: DK4HD 0x1400be530
static uint32_t GetDwordBitsLocal(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400be5b0
const uint8_t* CEventSeeker::GetBodyBase() const {
    return m_pData + 0x60;
}

// FUNCTION: DK4HD 0x1400be5d0
size_t SEventReferenceData::GetUnitSize() const {
    return 4;
}

// FUNCTION: DK4HD 0x1400be5e0
size_t SEventTrigger::GetHeaderSize() const {
    return 8;
}

// FUNCTION: DK4HD 0x1400be5f0
size_t SEventTriggerEventOutcome::GetUnitSize() const {
    return Align4((size_t)(GetDoneCount() + GetNotDoneCount()) * 2 + 2);
}

// FUNCTION: DK4HD 0x1400be660
size_t SEventTriggerMultipleTown::GetUnitSize() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1400be670
size_t SMemorySeeker::GetUnitSize() const {
    return 4;
}

// FUNCTION: DK4HD 0x1400be680
CSurfaceSprite* GetScreenEffectSprite() {
    return g_ScreenEffect.GetSprite();
}

// FUNCTION: DK4HD 0x1400be6b0
CSurfaceSprite* CScreenEffect::GetSprite() const {
    return m_pCaptionSprite;
}

// FUNCTION: DK4HD 0x1400be6d0
int SEventTrigger::GetCultureId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400be730
int SEventTrigger::GetDwordLength() const {
    return GetDwordBitsLocal(GetDword(1), 0, 7);
}

// FUNCTION: DK4HD 0x1400be790
int SEventTriggerTime::GetDay() const {
    return GetDwordBitsLocal(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400be7f0
uint32_t SEventTrigger::GetDword(int nIdx) const {
    return m_pdw[nIdx];
}

// FUNCTION: DK4HD 0x1400be820
uint32_t SMemorySeeker::GetDword(int nIdx) const {
    return ((const uint32_t*)m_pData)[nIdx];
}

// FUNCTION: DK4HD 0x1400be850
const uint8_t* CEventSeeker::GetSectionPtr(int nIdx) const {
    return GetBodyBase() + GetSectionOffset(nIdx);
}

// FUNCTION: DK4HD 0x1400be8c0
int SEventTrigger::GetTrueScriptId() const {
    return GetDwordBitsLocal(GetDword(0), 16, 29);
}

// FUNCTION: DK4HD 0x1400be920
SEventReferenceData CEventSeeker::GetReferenceData(int nIdx) const {
    return SEventReferenceData(GetSectionPtr(2) + (size_t)nIdx * 4);
}

// FUNCTION: DK4HD 0x1400be990
SEventFlags CEventSeeker::GetFlags() const {
    return m_sFlags;
}

// FUNCTION: DK4HD 0x1400bea00
int SEventTrigger::GetFleetCondType() const {
    return GetDwordBitsLocal(GetDword(1), 16, 17);
}

// FUNCTION: DK4HD 0x1400bea60
int SEventTrigger::GetTownCondType() const {
    return GetDwordBitsLocal(GetDword(1), 16, 17);
}

// FUNCTION: DK4HD 0x1400beac0
int SEventTrigger::GetFalseScriptId() const {
    return GetDwordBitsLocal(GetDword(0), 0, 13);
}

// FUNCTION: DK4HD 0x1400beb20
int CFleet::GetFlagshipId() const {
    return m_aShip[0].GetShipId();
}

// FUNCTION: DK4HD 0x1400beb70
int SEventTrigger::GetForceId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bebd0
int SEventTriggerEventOutcome::GetDoneCount() const {
    return GetDwordBitsLocal(GetWord(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400bec30
int SEventTrigger::GetSeaAreaId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bec90
int SEventTrigger::GetMapPointId() const {
    return GetDwordBitsLocal(GetDword(1), 18, 21);
}

// FUNCTION: DK4HD 0x1400becf0
int SEventTrigger::GetShipTypeId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bed50
int SEventTriggerTime::GetMonth() const {
    return GetDwordBitsLocal(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400bedb0
const char* CEvent::GetClassName() const {
    return "\x83" "C\x83x\x83\x93\x83g";
}

// FUNCTION: DK4HD 0x1400bedd0
int CEvent::GetClassNameLen() const {
    return 8;
}

// FUNCTION: DK4HD 0x1400bede0
SEventTrigger SEventTrigger::Next() const {
    return SEventTrigger(m_pdw + GetDwordLength());
}

// FUNCTION: DK4HD 0x1400bee50
int SEventTriggerEventOutcome::GetNotDoneCount() const {
    return GetDwordBitsLocal(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400beeb0
int CEvent::GetSaveFlags() const {
    return 0;
}

// FUNCTION: DK4HD 0x1400beec0
int CEvent::GetSaveId() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1400beed0
int SEventTrigger::GetPersonId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bef30
int CSound::GetCurrentBgm() const {
    return m_nCurBgm;
}

// FUNCTION: DK4HD 0x1400bef50
SDwordFlags SEventTriggerEventFlag::GetFlags() const {
    return SDwordFlags(GetDword(0));
}

// FUNCTION: DK4HD 0x1400befb0
int SEventTrigger::GetTownSeaAreaId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bf010
int CFleetShip::GetShipId() const {
    return ToShipId(m_byShip);
}

// FUNCTION: DK4HD 0x1400bf060
int SEventTriggerTime::GetTick() const {
    return GetDwordBitsLocal(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400bf0c0
int SEventTrigger::GetTownId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bf120
ESceneTown SSceneDesc::GetTown() const {
    return (ESceneTown)m_eTown;
}

// FUNCTION: DK4HD 0x1400bf140
SEventTrigger CEventSeeker::GetTriggerStart(EEventTriggerKind eKind) const {
    return SEventTrigger((uint32_t*)(m_pData + 0x60 + GetTriggerOffset(eKind)));
}

// FUNCTION: DK4HD 0x1400bf1d0
int SEventTriggerEventOutcome::GetEventId(int nIdx) const {
    return *(const uint16_t*)(m_pData + 2 + (size_t)nIdx * 2);
}

// FUNCTION: DK4HD 0x1400bf200
int SEventTrigger::GetTimeCondType() const {
    return GetDwordBitsLocal(GetDword(1), 22, 23);
}

// FUNCTION: DK4HD 0x1400bf260
int SEventTrigger::GetRemainId() const {
    return GetDwordBitsLocal(GetDword(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400bf2c0
uint32_t SMemorySeeker::GetWord(int nIdx) const {
    return ((const uint16_t*)m_pData)[nIdx];
}

// FUNCTION: DK4HD 0x1400bf2f0
int SEventTriggerTime::GetYear() const {
    return GetDwordBitsLocal(GetDword(0), 24, 31);
}

// FUNCTION: DK4HD 0x1400bf350
static void DetachSpriteHelper(CSurfaceSprite* pSprite) {
    pSprite->Detach();
}

// FUNCTION: DK4HD 0x1400bf3b0
void CEvent::Init(SGameSeed* pInfo) {
    m_bRunning = FALSE;
    m_bScreenActive = FALSE;
    m_pBackView = NULL;
    LoadFile(pInfo->m_eScenario);
}

// FUNCTION: DK4HD 0x1400bf440
BOOL SEventTrigger::IsLatched() const {
    return GetDwordBitLocal(GetDword(0), 15);
}

// FUNCTION: DK4HD 0x1400bf4a0
BOOL SEventTrigger::HasFlagAndAll() const {
    return GetDwordBitLocal(GetDword(1), 29);
}

// FUNCTION: DK4HD 0x1400bf500
BOOL SEventTrigger::HasFlagAndAny() const {
    return GetDwordBitLocal(GetDword(1), 28);
}

// FUNCTION: DK4HD 0x1400bf560
BOOL SEventTrigger::HasFlagNotAll() const {
    return GetDwordBitLocal(GetDword(1), 26);
}

// FUNCTION: DK4HD 0x1400bf5c0
BOOL SEventTrigger::HasFlagNotAny() const {
    return GetDwordBitLocal(GetDword(1), 27);
}

// FUNCTION: DK4HD 0x1400bf620
BOOL SEventTrigger::IsDisabled() const {
    return GetDwordBitLocal(GetDword(0), 31);
}

// FUNCTION: DK4HD 0x1400bf680
BOOL CEvent::IsValid() const {
    return IsLoaded();
}

// FUNCTION: DK4HD 0x1400bf6d0
BOOL CEventSeeker::IsLoaded() const {
    return m_pData != NULL;
}

// FUNCTION: DK4HD 0x1400bf730
BOOL SEventTriggerCloseBattle::IsFlag2() const {
    return GetDwordBitLocal(GetDword(0), 29);
}

// FUNCTION: DK4HD 0x1400bf790
BOOL SEventTriggerCloseBattle::IsFlag3() const {
    return GetDwordBitLocal(GetDword(0), 28);
}

// FUNCTION: DK4HD 0x1400bf7f0
BOOL CEvent::CheckTrigger(SEventTrigger sTrigger, const SDate& rDate) {
    switch (m_sTriggerParam.m_eKind) {
    case 0:
        if (sTrigger.GetSeaAreaId() != m_sTriggerParam.m_nParam1) {
            return FALSE;
        }
        break;
    case 1:
    case 2:
    case 3:
    {
        int nFleetCond = sTrigger.GetFleetCondType();
        switch (nFleetCond) {
        case 0:
            if (sTrigger.GetPersonId() != m_sTriggerParam.m_nParam3) {
                return FALSE;
            }
            break;
        case 1:
            if (sTrigger.GetForceId() != m_sTriggerParam.m_nParam4) {
                return FALSE;
            }
            break;
        case 2:
            if (sTrigger.GetShipTypeId() != m_sTriggerParam.m_nParam5) {
                return FALSE;
            }
            break;
        }
        break;
    }
    case 4:
    case 5:
    case 6:
    case 7:
    {
        if (m_sTriggerParam.m_eKind == 7) {
            if (m_sTriggerParam.m_nParam2 != sTrigger.GetMapPointId()) {
                return FALSE;
            }
        }
        int nTownCond = sTrigger.GetTownCondType();
        CTown* pTown = GetTownByID(m_sTriggerParam.m_nParam1);
        switch (nTownCond) {
        case 0:
        {
            uint8_t idTown = (uint8_t)sTrigger.GetTownId();
            if (idTown != 0xFF) {
                if (pTown->GetID() != ToTownId(idTown)) {
                    return FALSE;
                }
            }
            break;
        }
        case 1:
            if (pTown->GetCultureID() != sTrigger.GetCultureId()) {
                return FALSE;
            }
            break;
        case 2:
            if (pTown->GetSeaArea() != sTrigger.GetTownSeaAreaId()) {
                return FALSE;
            }
            break;
        }
        break;
    }
    case 8:
        if (sTrigger.GetRemainId() != m_sTriggerParam.m_nParam1) {
            return FALSE;
        }
        break;
    }

    const uint8_t* pCur = sTrigger.GetBodyPtr();

    if (sTrigger.HasEventOutcome()) {
        SEventTriggerEventOutcome sTriggerEventOutcome(pCur);
        pCur += sTriggerEventOutcome.GetUnitSize();
        int nDoneCount = sTriggerEventOutcome.GetDoneCount();
        for (int i = 0; i < nDoneCount; ++i) {
            if (!IsEventExecuted(sTriggerEventOutcome.GetEventId(i))) {
                return FALSE;
            }
        }
        int nNotDoneCount = sTriggerEventOutcome.GetNotDoneCount();
        for (int i = 0; i < nNotDoneCount; ++i) {
            if (IsEventExecuted(sTriggerEventOutcome.GetEventId(nDoneCount + i))) {
                return FALSE;
            }
        }
    }

    int nTimeCond = sTrigger.GetTimeCondType();
    if (nTimeCond != 0) {
        SEventTriggerTime sTriggerTime(pCur);
        pCur += sTriggerTime.GetUnitSize();
        SDate sTriggerDate(
            sTriggerTime.GetYear(),
            sTriggerTime.GetMonth(),
            sTriggerTime.GetDay(),
            sTriggerTime.GetTick());
        if (sTriggerDate.m_nMonth == 12) {
            sTriggerDate.m_nMonth = ((const CPlayerPerson*)GetPlayerPersonLocal())->GetBirthMonth();
        }
        if (sTriggerDate.m_nDay == 31) {
            sTriggerDate.m_nDay = ((const CPlayerPerson*)GetPlayerPersonLocal())->GetBirthDay();
        }
        switch (nTimeCond) {
        case 1:
            if (!(sTriggerDate == rDate)) {
                return FALSE;
            }
            break;
        case 2:
            if (!(sTriggerDate >= rDate)) {
                return FALSE;
            }
            break;
        case 3:
            if (!(sTriggerDate <= rDate)) {
                return FALSE;
            }
            break;
        }
    }

    if (m_sTriggerParam.m_eKind == 2) {
        SEventTriggerCloseBattle sTriggerCloseBattle(pCur);
        pCur += sTriggerCloseBattle.GetUnitSize();
        BOOL bAnyCond = FALSE;
        BOOL bMatched = FALSE;
        if (sTriggerCloseBattle.IsFlag0()) {
            bAnyCond = TRUE;
            if (m_sTriggerParam.m_nParam2 == 0) {
                bMatched = TRUE;
            }
        }
        if (sTriggerCloseBattle.IsFlag1()) {
            bAnyCond = TRUE;
            if (m_sTriggerParam.m_nParam2 == 1) {
                bMatched = TRUE;
            }
        }
        if (sTriggerCloseBattle.IsFlag2()) {
            bAnyCond = TRUE;
            if (m_sTriggerParam.m_nParam2 == 2) {
                bMatched = TRUE;
            }
        }
        if (sTriggerCloseBattle.IsFlag3()) {
            bAnyCond = TRUE;
            if (m_sTriggerParam.m_nParam2 == 3) {
                bMatched = TRUE;
            }
        }
        if (bAnyCond && !bMatched) {
            return FALSE;
        }
    }

    switch (m_sTriggerParam.m_eKind) {
    case 4:
    case 5:
    case 6:
    case 7:
    {
        int nTownCond = sTrigger.GetTownCondType();
        if (nTownCond == 3) {
            SEventTriggerMultipleTown sTriggerMultipleTown(pCur);
            pCur += sTriggerMultipleTown.GetUnitSize();
            if (!sTriggerMultipleTown.HasTown(m_sTriggerParam.m_nParam1)) {
                return FALSE;
            }
        }
        break;
    }
    }

    if (sTrigger.HasFlagAndAll()) {
        SEventTriggerEventFlag sEventTriggerEventFlag(pCur);
        pCur += sEventTriggerEventFlag.GetUnitSize();
        SEventFlags sTriggerEventFlag(sEventTriggerEventFlag.GetFlags());
        SEventFlags sResultEventFlag = GetFlags() & sTriggerEventFlag;
        if (sResultEventFlag != sTriggerEventFlag) {
            return FALSE;
        }
    }

    if (sTrigger.HasFlagAndAny()) {
        SEventTriggerEventFlag sEventTriggerEventFlag(pCur);
        pCur += sEventTriggerEventFlag.GetUnitSize();
        SEventFlags sTriggerEventFlag(sEventTriggerEventFlag.GetFlags());
        SEventFlags sResultEventFlag = GetFlags() & sTriggerEventFlag;
        if (sResultEventFlag.IsZero()) {
            return FALSE;
        }
    }

    if (sTrigger.HasFlagNotAny()) {
        SEventTriggerEventFlag sEventTriggerEventFlag(pCur);
        pCur += sEventTriggerEventFlag.GetUnitSize();
        SEventFlags sTriggerEventFlag(sEventTriggerEventFlag.GetFlags());
        SEventFlags sResultEventFlag = GetFlags() & sTriggerEventFlag;
        if (!sResultEventFlag.IsZero()) {
            return FALSE;
        }
    }

    if (sTrigger.HasFlagNotAll()) {
        SEventTriggerEventFlag sEventTriggerEventFlag(pCur);
        pCur += sEventTriggerEventFlag.GetUnitSize();
        SEventFlags sTriggerEventFlag(sEventTriggerEventFlag.GetFlags());
        SEventFlags sResultEventFlag = GetFlags() & sTriggerEventFlag;
        if (sResultEventFlag == sTriggerEventFlag) {
            return FALSE;
        }
    }

    if (sTrigger.HasReference()) {
        SEventTriggerReference sTriggerReference(pCur);
        pCur += sTriggerReference.GetUnitSize();
        int nRefIdx = 0;
        for (EEventRefKind eKind = EVENTREFKIND_MIN; eKind < NUM_EVENTREFKIND; ++eKind) {
            int nCnt = sTriggerReference.GetCount(eKind);
            if (nCnt > 0) {
                int nCondKind = eKind;
                for (int i = 0; i < nCnt; ++i) {
                    int nRefId = sTriggerReference.GetRefId(nRefIdx++);
                    SEventReferenceData sReferenceData = GetReferenceData(nRefId);
                    int nVal = sReferenceData.Evaluate();
                    if (!CheckCompareResult(nVal, nCondKind)) {
                        return FALSE;
                    }
                }
            }
        }
        int nMultiCnt = sTriggerReference.GetCount(EVENTREFKIND_MULTI);
        if (nMultiCnt > 0) {
            const uint8_t* pMulti = sTriggerReference.GetMultiPtr();
            for (int i = 0; i < nMultiCnt; ++i) {
                BOOL bOrMatched = FALSE;
                SEventTriggerReferenceMultiple sMultiple(pMulti);
                for (EEventRefSubIndex eIndex = EVENTREFSUB_MIN; eIndex < EVENTREFSUB_COUNT; ++eIndex) {
                    int nSubKind = sMultiple.GetRefKind(eIndex);
                    if (nSubKind != EVENTREFKIND_NONE) {
                        int nRefId = sMultiple.GetRefId(eIndex);
                        SEventReferenceData sReferenceData = GetReferenceData(nRefId);
                        int nVal = sReferenceData.Evaluate();
                        if (CheckCompareResult(nVal, nSubKind)) {
                            bOrMatched = TRUE;
                            break;
                        }
                    }
                }
                if (!bOrMatched) {
                    return FALSE;
                }
                pMulti += sMultiple.GetUnitSize();
            }
        }
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x1400c0bf0
BOOL SEventTrigger::HasEventOutcome() const {
    return GetDwordBitLocal(GetDword(1), 24);
}

// FUNCTION: DK4HD 0x1400c0c50
BOOL SEventTriggerCloseBattle::IsFlag1() const {
    return GetDwordBitLocal(GetDword(0), 30);
}

// FUNCTION: DK4HD 0x1400c0cb0
BOOL CEventBackView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400c0cc0
BOOL SEventTrigger::HasReference() const {
    return GetDwordBitLocal(GetDword(1), 25);
}

// FUNCTION: DK4HD 0x1400c0d20
BOOL SEventTrigger::IsOneShotLatch() const {
    return GetDwordBitLocal(GetDword(1), 30);
}

// FUNCTION: DK4HD 0x1400c0d80
BOOL SEventTrigger::IsOneShotDisable() const {
    return GetDwordBitLocal(GetDword(1), 31);
}

// FUNCTION: DK4HD 0x1400c0de0
BOOL SEventTriggerCloseBattle::IsFlag0() const {
    return GetDwordBitLocal(GetDword(0), 31);
}

// FUNCTION: DK4HD 0x1400c0e40
BOOL CEvent::Load(CSaveDataFile* pFile) {
    CEventData::Load(pFile);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400c0ea0
static int ToPersonId(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400c0ec0
SSceneDesc CEvent::Trigger(const SEventTriggerParam& rParam) {
    return Trigger(rParam, GetDk4Game()->m_curDesc);
}

// FUNCTION: DK4HD 0x1400c0f40
SSceneDesc CEvent::Trigger(const SEventTriggerParam& rParam, const SSceneDesc& rScene) {
    m_sNextScene = rScene;
    if (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        m_sTriggerParam = rParam;
        m_bRunning = TRUE;
        m_bScreenActive = FALSE;
        ScanTriggers();
        EndEventScreen();
        m_bRunning = FALSE;
    }
    return m_sNextScene;
}

// FUNCTION: DK4HD 0x1400c1060
BOOL CEvent::Save(CSaveDataFile* pFile) const {
    const_cast<CEvent*>(this)->CEventData::Save(pFile);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400c10c0
void SEventTrigger::SetLatched(BOOL bVal) {
    SetFlagBit(15, bVal);
}

// FUNCTION: DK4HD 0x1400c1110
void SEventTrigger::SetDisabled(BOOL bVal) {
    SetFlagBit(31, bVal);
}

// FUNCTION: DK4HD 0x1400c1160
void CEvent::SetNextScene(const SSceneDesc& rDesc) {
    switch (rDesc.GetSceneType()) {
    case 2:
        if (m_sNextScene.GetMapPoint() != rDesc.GetMapPoint()) {
            SDispState sDispState;
            sDispState.m_n0 = 0;
            sDispState.m_n1 = 0;
            sDispState.m_n2 = 4;
            ShowBackTown(rDesc.GetTown(), rDesc.GetMapPoint(), &sDispState);
        }
        ClearAll();
        break;
    }
    m_sNextScene = rDesc;
    m_sNextScene.SetFromEvent();
}

// FUNCTION: DK4HD 0x1400c12f0
void SSceneDesc::SetFromEvent() {
    m_bFromEvent = 1;
}

// FUNCTION: DK4HD 0x1400c1310
void SEventTrigger::SetExecuted(BOOL bVal) {
    SetFlagBit(30, bVal);
}

// FUNCTION: DK4HD 0x1400c1360
static int ToShipId(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400c1380
void CEvent::BeginEventScreen(BOOL bAlreadyActive) {
    g_Sound.StopAllSe();
    if (!m_bScreenActive) {
        s_nSavedBgm = g_Sound.GetCurrentBgm();
        m_pBackView = new CEventBackView();
        m_pBackView->Create(-1, NULL);
        m_pBackView->Open();
        CreateSurfaces();
        switch (m_sTriggerParam.m_eKind) {
        case 5:
        case 7:
            LoadTownBackground(m_pBackSurface, (ETown)m_sTriggerParam.m_nParam1, m_sTriggerParam.m_nParam2, NULL, NULL);
            break;
        default:
            g_DisplayManager.Render();
            g_DisplayManager.CopyScreenToSurface(m_pBackSurface, FALSE, NULL);
            break;
        }
        RefreshBackSprite();
        SSpriteScreenState sScreenState(FALSE, TRUE, 0);
        g_DisplayManager.PushSpriteScreen(&sScreenState);
        CRect rcPrimary = g_DisplayManager.GetPrimaryRect();
        (void)rcPrimary;
        RECT rc = ScaleRect(s_rcEventScreen, TRUE);
        m_pBackSprite->Attach(rc, 1, NULL);
        POINT pos = { 0x4B6, 0x11 };
        SIZE size = { 0x2BC, 0x58 };
        rc = MakeRectSize(pos, *(const POINT*)&size);
        m_pTownStatusSprite->Attach(ScaleRect(rc, TRUE), 2, NULL);
        m_pTownStatusSprite->SetVisible(FALSE);
        m_bScreenActive = TRUE;
    } else if (bAlreadyActive) {
        ClearAll();
        if (GetDk4Game()->GetCurSceneType() != 0
            && m_sTriggerParam.m_eKind != 6
            && m_sTriggerParam.m_eKind != 5) {
            BOOL bRestoreBgm = (s_nSavedBgm != 27);
            if (m_sNextScene.GetSceneType() == 2
                && m_sNextScene.GetMapPoint() >= 9
                && m_sNextScene.GetMapPoint() < 12) {
                bRestoreBgm = FALSE;
            }
            if (bRestoreBgm) {
                g_Sound.PlayBgm(s_nSavedBgm, FALSE, TRUE, 0.0f);
            }
        }
        RefreshBackSprite();
    }
}

// FUNCTION: DK4HD 0x1400c1a70
void CEvent::EndEventScreen() {
    if (m_bScreenActive) {
        m_bScreenActive = FALSE;
        g_Sound.StopEnv();
        BOOL bRestoreBgm = (s_nSavedBgm != 27 && s_nSavedBgm != 25);
        if (bRestoreBgm) {
            if (m_sNextScene.GetSceneType() == 2
                && m_sNextScene.GetMapPoint() >= 9
                && m_sNextScene.GetMapPoint() < 12) {
                bRestoreBgm = FALSE;
            }
        }
        if (bRestoreBgm) {
            if (m_sTriggerParam.m_eKind == 3
                || m_sTriggerParam.m_eKind == 6
                || m_sTriggerParam.m_eKind == 5
                || m_sTriggerParam.m_eKind == 1) {
                bRestoreBgm = FALSE;
            }
        }
        if (bRestoreBgm) {
            g_Sound.PlayBgm(s_nSavedBgm, FALSE, TRUE, 0.0f);
        }
        ClearAll();
        CSurfaceSprite* pEffSprite = GetScreenEffectSprite();
        if (pEffSprite != NULL) {
            DetachSpriteHelper(pEffSprite);
        }
        m_pTownStatusSprite->Detach();
        m_pBackSprite->Detach();
        g_DisplayManager.PopSpriteScreen();
        DestroySurfaces();
        if (m_pBackView != NULL) {
            m_pBackView->Close();
            m_pBackView->Release();
            delete m_pBackView;
            m_pBackView = NULL;
        }
        g_ScreenEffect.Unmask(NULL);
    }
}

// FUNCTION: DK4HD 0x1400c1e00
void CEvent::Release() {
    m_cScriptBuf.Release();
    CEventData::Release();
    m_bRunning = FALSE;
    m_bScreenActive = FALSE;
    DestroySurfaces();
}

// FUNCTION: DK4HD 0x1400c1e90
static int ToTownId(const uint8_t& rVal) {
    return rVal;
}

// FUNCTION: DK4HD 0x1400c1eb0
static size_t Align4(size_t nSize) {
    return ((nSize + 3) / 4) * 4;
}

// FUNCTION: DK4HD 0x1400c1ee0
BOOL CSaveDataFile::ReadDword(uint32_t* pVal, uint32_t dwVer) {
    if (dwVer <= m_sHeader.m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)Read(pVal, sizeof(uint32_t), &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pVal;
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400c1fb0
BOOL CSaveDataFile::WriteDword(const uint32_t* pVal, uint32_t dwVer) {
    if (dwVer <= m_sHeader.m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)Write(pVal, sizeof(uint32_t), &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pVal;
        return bRet;
    }
    return TRUE;
}
