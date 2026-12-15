#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "EventUpdate.h"
#include "Event.h"

enum EEventExecute {
    EVENTEXECUTE_NONE = 0,
    EVENTEXECUTE_END  = 0x3FFF,
};

struct SEventDataElementExecute : public SMemorySeeker {
    SEventDataElementExecute(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    int GetId() const;
    int GetKind() const;
    BOOL HasContinue() const;
    BOOL HasUpdateDisplay() const;
};
static_assert(sizeof(SEventDataElementExecute) == 0x10, "SEventDataElementExecute size must be 0x10");

struct SEventDataScriptTable : public SMemorySeeker {
    SEventDataScriptTable(const uint8_t* pData);

    uint32_t GetScriptOffset(int nIdx) const;
    SEventScript GetScript(int nIdx) const;
};
static_assert(sizeof(SEventDataScriptTable) == 0x10, "SEventDataScriptTable size must be 0x10");

void ShowEventMessageByObj(SEventDataElementMessage sMsg);
void DisplayEventMessage(int nSpeaker, int nPos, int nFace, const char* pszText);
