#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "Base/SimpleList.h"
#include "EventData.h"
#include "EventUpdate.h"

class CSaveDataFile;
class CSurface;
class CSurfaceSprite;
class CView;
struct SDate;
struct SGameSeed;
struct SSceneDesc;

enum EEventRefKind {
    EVENTREFKIND_MIN   = 0,
    NUM_EVENTREFKIND   = 6,
    EVENTREFKIND_MULTI = 6,
    EVENTREFKIND_NONE  = 7,
};

enum EEventRefSubIndex {
    EVENTREFSUB_MIN   = 0,
    EVENTREFSUB_COUNT = 4,
};

enum EEventFleet {
    EVENTFLEET_INVALID = 0x46,
};

enum EEventSeaArea {
    EVENTSEAAREA_INVALID = 7,
};

enum EEventTown {
    EVENTTOWN_INVALID = 0x62,
};

enum EEventMapPoint {
    EVENTMAPPOINT_STREET = 0x0D,
};

enum EEventRemain {
    EVENTREMAIN_INVALID = 0xFF,
};

// SEventTrigger is defined in EventData.h

struct SEventTriggerCloseBattle : public SMemorySeeker {
    SEventTriggerCloseBattle(const uint8_t* pData);

    BOOL IsFlag0() const;
    BOOL IsFlag1() const;
    BOOL IsFlag2() const;
    BOOL IsFlag3() const;
};
static_assert(sizeof(SEventTriggerCloseBattle) == 0x10, "SEventTriggerCloseBattle size must be 0x10");

struct SEventTriggerEventFlag : public SMemorySeeker {
    SEventTriggerEventFlag(const uint8_t* pData);

    SDwordFlags GetFlags() const;
};
static_assert(sizeof(SEventTriggerEventFlag) == 0x10, "SEventTriggerEventFlag size must be 0x10");

struct SEventTriggerEventOutcome : public SMemorySeeker {
    SEventTriggerEventOutcome(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    int GetDoneCount() const;
    int GetNotDoneCount() const;
    int GetEventId(int nIdx) const;
};
static_assert(sizeof(SEventTriggerEventOutcome) == 0x10, "SEventTriggerEventOutcome size must be 0x10");

struct SEventTriggerMultipleTown : public SMemorySeeker {
    SEventTriggerMultipleTown(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    BOOL HasTown(int nTownId) const;
};
static_assert(sizeof(SEventTriggerMultipleTown) == 0x10, "SEventTriggerMultipleTown size must be 0x10");

struct SEventTriggerReference : public SMemorySeeker {
    SEventTriggerReference(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    int GetCount(int eKind) const;
    int GetRefId(int nIdx) const;
    int GetMultiOffset() const;
    const uint8_t* GetMultiPtr() const;
    int GetTotalSingleCount() const;
};
static_assert(sizeof(SEventTriggerReference) == 0x10, "SEventTriggerReference size must be 0x10");

struct SEventTriggerReferenceMultiple : public SMemorySeeker {
    SEventTriggerReferenceMultiple(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    int GetRefId(int eIdx) const;
    int GetValidCount() const;
    int GetRefKind(int eIdx) const;
};
static_assert(sizeof(SEventTriggerReferenceMultiple) == 0x10, "SEventTriggerReferenceMultiple size must be 0x10");

struct SEventTriggerTime : public SMemorySeeker {
    SEventTriggerTime(const uint8_t* pData);

    int GetYear() const;
    int GetMonth() const;
    int GetDay() const;
    int GetTick() const;
};
static_assert(sizeof(SEventTriggerTime) == 0x10, "SEventTriggerTime size must be 0x10");

struct SEventTriggerParam {
    SEventTriggerParam(EEventFleet eFleet, EEventTriggerKind eKind);
    SEventTriggerParam(EEventFleet eFleet, int nForce, int nPerson, int nShipType, int nBattleResult);
    SEventTriggerParam(EEventSeaArea eSeaArea);
    SEventTriggerParam(EEventTown eTown, EEventTriggerKind eKind);
    SEventTriggerParam(EEventTown eTown, EEventMapPoint eMapPoint);
    SEventTriggerParam(EEventRemain eRemain);
    SEventTriggerParam();

    int32_t m_eKind;   // +0x00
    int32_t m_nParam1; // +0x04
    int32_t m_nParam2; // +0x08
    int32_t m_nParam3; // +0x0C
    int32_t m_nParam4; // +0x10
    int32_t m_nParam5; // +0x14
};
static_assert(sizeof(SEventTriggerParam) == 0x18, "SEventTriggerParam size must be 0x18");

struct SEventDataElementExecute;
struct SEventDataScriptTable;

class CEventSeeker : public CEventData {
public:
    CEventSeeker();
    virtual ~CEventSeeker();

    const uint8_t* GetBodyBase() const;
    const uint8_t* GetSectionPtr(int nIdx) const;
    SEventReferenceData GetReferenceData(int nIdx) const;
    SEventDataElementExecute GetExecuteElement(int nIdx) const;
    SEventDataScriptTable GetScriptTable() const;
    SEventFlags GetFlags() const;
    SEventTrigger GetTriggerStart(EEventTriggerKind eKind) const;
    BOOL IsLoaded() const;
    uint16_t GetCounterValue(int nSlot) const;
    BOOL IsCounterSet(int nSlot) const;
    BOOL CheckEventFlag(int nFlagId) const;
    void SetEventFlag(int nFlagId, BOOL bOn);
    void SetCounterValue(int nSlot, uint16_t wVal);
};
static_assert(sizeof(CEventSeeker) == 0x40, "CEventSeeker size must be 0x40");

class CEventStillManager : public CSimpleList {
public:
    CEventStillManager();
    virtual ~CEventStillManager();

    void ClearAll();
};
static_assert(sizeof(CEventStillManager) == 0x18, "CEventStillManager size must be 0x18");

class CEventScriptBuffer {
public:
    CEventScriptBuffer();
    virtual ~CEventScriptBuffer();

    BOOL Load(int nEventId);
    const uint8_t* GetScriptPtr() const;
    void Release();

    int32_t m_nEventId; // +0x08
    int32_t m_pad0C;    // +0x0C
    void*   m_pData;    // +0x10
};
static_assert(sizeof(CEventScriptBuffer) == 0x18, "CEventScriptBuffer size must be 0x18");
