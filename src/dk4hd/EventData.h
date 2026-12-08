#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"

class CSaveDataFile;

enum EEventTriggerKind {
    EVENTTRIGGERKIND_MIN   = 0,
    EVENTTRIGGERKIND_COUNT = 9,
};

struct SDwordFlags {
    SDwordFlags(uint32_t dwVal);

    uint32_t m_dwVal; // +0x00
};
static_assert(sizeof(SDwordFlags) == 4, "SDwordFlags size must be 4");

struct SEventFlags {
    SEventFlags(const SDwordFlags& rFlags);
    SEventFlags(const uint32_t* pdwFlags);
    SEventFlags();
    virtual ~SEventFlags();

    BOOL operator==(const SEventFlags& rOther) const;
    BOOL operator!=(const SEventFlags& rOther) const;
    SEventFlags operator&(const SEventFlags& rOther) const;

    BOOL GetFlag(int nFlag) const;
    BOOL IsZero() const;
    void Clear();
    void SetFlag(int nFlag, BOOL bOn);

    uint32_t m_adwFlags[8]; // +0x08
};
static_assert(sizeof(SEventFlags) == 0x28, "SEventFlags size must be 0x28");

struct SEventReserve {
    void ClearSlot(int nIdx);
    uint16_t GetSlot(int nIdx) const; // 0x1400c4da0 (EventScript.cpp)
    BOOL IsSet(int nIdx) const;       // 0x1400c8cd0 (EventScript.cpp)

    uint16_t m_awSlot[4]; // +0x00
};
static_assert(sizeof(SEventReserve) == 8, "SEventReserve size must be 8");

struct SEventDataHeader {
    uint16_t m_wMagic;              // +0x00 ('WE' = 0x4557)
    uint16_t m_wVersion;            // +0x02
    uint32_t m_dwUnk04;             // +0x04
    uint16_t m_wScriptCount;        // +0x08
    uint16_t m_awTriggerCount[9];   // +0x0A
    uint8_t  m_abPad1C[12];         // +0x1C
    uint32_t m_adwTriggerOffset[9]; // +0x28
    uint32_t m_adwSectionOffset[5]; // +0x4C
};
static_assert(sizeof(SEventDataHeader) == 0x60, "SEventDataHeader size must be 0x60");
static_assert(offsetof(SEventDataHeader, m_adwTriggerOffset) == 0x28, "m_adwTriggerOffset offset");
static_assert(offsetof(SEventDataHeader, m_adwSectionOffset) == 0x4C, "m_adwSectionOffset offset");

struct SEventTrigger {
    SEventTrigger(uint32_t* pdw);

    const uint8_t* GetBodyPtr() const;
    size_t GetHeaderSize() const;
    uint32_t GetDword(int nIdx) const;
    uint32_t* GetPtr(int nIdx);
    const uint32_t* GetConstPtr(int nIdx) const;
    BOOL IsExecuted() const;
    SEventTrigger Next() const;

    int GetDwordLength() const;
    int GetTrueScriptId() const;
    int GetFalseScriptId() const;
    BOOL IsLatched() const;
    BOOL IsDisabled() const;

    int GetFleetCondType() const;
    int GetTownCondType() const;
    int GetCultureId() const;
    int GetForceId() const;
    int GetSeaAreaId() const;
    int GetMapPointId() const;
    int GetShipTypeId() const;
    int GetPersonId() const;
    int GetTownSeaAreaId() const;
    int GetTownId() const;
    int GetTimeCondType() const;
    int GetRemainId() const;

    BOOL HasEventOutcome() const;
    BOOL HasReference() const;
    BOOL HasFlagNotAll() const;
    BOOL HasFlagNotAny() const;
    BOOL HasFlagAndAny() const;
    BOOL HasFlagAndAll() const;
    BOOL IsOneShotLatch() const;
    BOOL IsOneShotDisable() const;

    void SetLatched(BOOL bVal);
    void SetDisabled(BOOL bVal);
    void SetExecuted(BOOL bVal);
    void SetFlagBit(int nBit, BOOL bVal);
    void SetTrueScriptId(int nScriptId);
    void SetFalseScriptId(int nScriptId);
    void SetHeaderBits(int nStart, int nEnd, uint32_t dwVal);

    uint32_t* m_pdw; // +0x00
};
static_assert(sizeof(SEventTrigger) == 8, "SEventTrigger size must be 8");

class CEventData {
public:
    CEventData();
    virtual ~CEventData();

    int GetScriptCount() const;
    uint32_t GetSectionOffset(int nIdx) const;
    int GetTriggerCountAlt(EEventTriggerKind eKind) const;
    const SEventDataHeader* GetHeader() const;
    SEventTrigger GetEventTriggerById(int nEventId) const;
    SEventTrigger GetEventTrigger(EEventTriggerKind eKind, int nIndex) const;
    int GetTriggerOffsetCount(EEventTriggerKind eMaxKind) const;
    uint32_t GetTriggerOffset(EEventTriggerKind eKind) const;
    int GetTriggerCount(EEventTriggerKind eKind) const;
    BOOL LoadFile(int eScenario);
    BOOL IsEventExecuted(int nEventId) const;
    BOOL GetEventFlag(int nFlag) const; // 0x14009bbd0 (DeckPersonnel.cpp)
    BOOL Load(CSaveDataFile* pSaveFile);
    BOOL Save(CSaveDataFile* pSaveFile);
    void Release();

    SEventFlags   m_sFlags;   // +0x08
    SEventReserve m_sReserve; // +0x30
    uint8_t*      m_pData;    // +0x38
};
static_assert(sizeof(CEventData) == 0x40, "CEventData size must be 0x40");
static_assert(offsetof(CEventData, m_sFlags) == 0x08, "m_sFlags offset");
static_assert(offsetof(CEventData, m_sReserve) == 0x30, "m_sReserve offset");
static_assert(offsetof(CEventData, m_pData) == 0x38, "m_pData offset");

const char* GetEventFileName(int eScenario);
int GetScenarioEventDataVersion(int eScenario);
void InitEventDataVersions();
uint32_t GetDwordBit(const uint32_t& rVal, int nBit);
uint32_t GetDwordBits(const uint32_t& rVal, int nStart, int nEnd);
BOOL ToBoolInt(int nVal);
