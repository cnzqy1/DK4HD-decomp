#include "EventData.h"

#include "Base/File.h"

class CSaveDataFile {
public:
    int ReadDword(uint32_t* pVal, uint32_t dwVersion);
    uint64_t Read(uint16_t* pVal, uint32_t dwVersion);
    int WriteDword(const uint32_t* pVal, uint32_t dwVersion);
    uint64_t Write(const uint16_t* pVal, uint32_t dwVersion);
};

class CEventSeeker : public CEventData {
public:
    SEventTrigger GetTriggerStart(EEventTriggerKind eKind) const;
};

extern void ShowNarrationMessage(const char* pszMsg, ...);

static EEventTriggerKind& operator++(EEventTriggerKind& e);
static BOOL CompareFlagDwords(const uint32_t* p1, const uint32_t* p2);

// GLOBAL: DK4HD 0x140684b68
static int32_t s_anEventDataVersion[7] = {
    0x100, 0x100, 0x100, 0x100, 0x100, 0x100, 0x100
};

// GLOBAL: DK4HD 0x140684b90
static const char* s_apszEventFileName[7] = {
    "JP/EV0.dk4",
    "JP/EV1.dk4",
    "JP/EV2.dk4",
    "JP/EV3.dk4",
    "JP/EV4.dk4",
    "JP/EV5.dk4",
    "JP/EV6.dk4",
};

// FUNCTION: DK4HD 0x1400c2080
CEventData::CEventData() {
    m_pData = 0;
    m_sFlags.Clear();
}

// FUNCTION: DK4HD 0x1400c2110
SEventFlags::SEventFlags(const SDwordFlags& rFlags) {
    Clear();
    uint32_t dw = rFlags.m_dwVal;
    for (int i = 0; i < 4; ++i) {
        int nFlag = dw & 0xFF;
        if (nFlag != 0xFF) {
            SetFlag(nFlag, 1);
        }
        dw >>= 8;
    }
}

// FUNCTION: DK4HD 0x1400c21e0
SEventFlags::SEventFlags(const uint32_t* pdwFlags) {
    for (int i = 0; i < 8; ++i) {
        m_adwFlags[i] = pdwFlags[i];
    }
}

// FUNCTION: DK4HD 0x1400c2270
SEventFlags::SEventFlags() {
    Clear();
}

// FUNCTION: DK4HD 0x1400c22d0
SDwordFlags::SDwordFlags(uint32_t dwVal) {
    m_dwVal = dwVal;
}

// FUNCTION: DK4HD 0x1400c2300
CEventData::~CEventData() {
    Release();
}

// FUNCTION: DK4HD 0x1400c2370
SEventFlags::~SEventFlags() {
}

// FUNCTION: DK4HD 0x1400c2390
BOOL SEventFlags::operator==(const SEventFlags& rOther) const {
    return CompareFlagDwords(m_adwFlags, rOther.m_adwFlags);
}

// FUNCTION: DK4HD 0x1400c23f0
BOOL SEventFlags::operator!=(const SEventFlags& rOther) const {
    return !CompareFlagDwords(m_adwFlags, rOther.m_adwFlags);
}

// FUNCTION: DK4HD 0x1400c2470
static EEventTriggerKind& operator++(EEventTriggerKind& e) {
    e = (EEventTriggerKind)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400c24a0
SEventFlags SEventFlags::operator&(const SEventFlags& rOther) const {
    uint32_t adw[8];
    for (int i = 0; i < 8; ++i) {
        adw[i] = m_adwFlags[i] & rOther.m_adwFlags[i];
    }
    return SEventFlags(adw);
}

// FUNCTION: DK4HD 0x1400c2620
BOOL SEventFlags::GetFlag(int nFlag) const {
    int nIdx = nFlag / 32;
    uint32_t dwBit = 1 << (nFlag % 32);
    return (m_adwFlags[nIdx] & dwBit) > 0;
}

// FUNCTION: DK4HD 0x1400c26d0
int CEventData::GetScriptCount() const {
    return GetHeader()->m_wScriptCount;
}

// FUNCTION: DK4HD 0x1400c2710
uint32_t GetDwordBit(const uint32_t& rVal, int nBit) {
    return (rVal >> nBit) & 1;
}

// FUNCTION: DK4HD 0x1400c2770
uint32_t GetDwordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400c27f0
uint32_t CEventData::GetSectionOffset(int nIdx) const {
    return GetHeader()->m_adwSectionOffset[nIdx];
}

// FUNCTION: DK4HD 0x1400c2840
int CEventData::GetTriggerCountAlt(EEventTriggerKind eKind) const {
    return GetHeader()->m_awTriggerCount[eKind];
}

// FUNCTION: DK4HD 0x1400c2890
const char* GetEventFileName(int eScenario) {
    return s_apszEventFileName[eScenario];
}

// FUNCTION: DK4HD 0x1400c28b0
int GetScenarioEventDataVersion(int eScenario) {
    return s_anEventDataVersion[eScenario];
}

// FUNCTION: DK4HD 0x1400c28d0
const SEventDataHeader* CEventData::GetHeader() const {
    return (const SEventDataHeader*)m_pData;
}

// FUNCTION: DK4HD 0x1400c28f0
uint32_t* SEventTrigger::GetPtr(int nIdx) {
    return &m_pdw[nIdx];
}

// FUNCTION: DK4HD 0x1400c2920
const uint32_t* SEventTrigger::GetConstPtr(int nIdx) const {
    return &m_pdw[nIdx];
}

// FUNCTION: DK4HD 0x1400c2950
SEventTrigger CEventData::GetEventTriggerById(int nEventId) const {
    int nBase = 0;
    for (EEventTriggerKind eKind = EVENTTRIGGERKIND_MIN; eKind < EVENTTRIGGERKIND_COUNT; ++eKind) {
        int nNext = nBase + GetTriggerCount(eKind);
        if (nBase <= nEventId && nEventId < nNext) {
            return GetEventTrigger(eKind, nEventId - nBase);
        }
        nBase = nNext;
    }
    return SEventTrigger(0);
}

// FUNCTION: DK4HD 0x1400c2a60
SEventTrigger CEventData::GetEventTrigger(EEventTriggerKind eKind, int nIndex) const {
    SEventTrigger sTrigger = ((const CEventSeeker*)this)->GetTriggerStart(eKind);
    for (int i = 0; i < nIndex; ++i) {
        sTrigger = sTrigger.Next();
    }
    return sTrigger;
}

// FUNCTION: DK4HD 0x1400c2b30
int CEventData::GetTriggerOffsetCount(EEventTriggerKind eMaxKind) const {
    int nSum = 0;
    for (EEventTriggerKind eKind = EVENTTRIGGERKIND_MIN; eKind < eMaxKind; ++eKind) {
        nSum += GetTriggerCount(eKind);
    }
    return nSum;
}

// FUNCTION: DK4HD 0x1400c2be0
uint32_t CEventData::GetTriggerOffset(EEventTriggerKind eKind) const {
    return GetHeader()->m_adwTriggerOffset[eKind];
}

// FUNCTION: DK4HD 0x1400c2c30
int CEventData::GetTriggerCount(EEventTriggerKind eKind) const {
    return GetHeader()->m_awTriggerCount[eKind];
}

// FUNCTION: DK4HD 0x1400c2c80
BOOL CEventData::LoadFile(int eScenario) {
    BOOL bRet = 0;
    m_sFlags.Clear();
    for (int i = 0; i < 4; ++i) {
        m_sReserve.ClearSlot(i);
    }
    if (m_pData) {
        Release();
    }
    CFile cFile;
    if (cFile.OpenRead(GetEventFileName(eScenario), 1)) {
        DWORD dwSize = cFile.GetSize();
        m_pData = new uint8_t[dwSize];
        DWORD dwReadResult = 0;
        cFile.Read(m_pData, dwSize, &dwReadResult);
        cFile.Close();
        const SEventDataHeader* pHeader = (const SEventDataHeader*)m_pData;
        if (pHeader->m_wMagic != 0x4557) {
            char szBuf[256];
            wsprintfA(
                szBuf,
                "%s\x82\xcc\x83\x43\x83\x78\x83\x93\x83\x67\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xc5\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1",
                "\x91\xe5\x8d\x71\x8a\x43\x8e\x9e\x91\xe3\x87\x57"
                " with "
                "\x83\x70\x83\x8f\x81\x5b\x83\x41\x83\x62\x83\x76\x83\x4c\x83\x62\x83\x67"
                " HD Version");
            ShowNarrationMessage(szBuf);
        }
        bRet = 1;
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400c2ee0
BOOL CEventData::IsEventExecuted(int nEventId) const {
    if (nEventId != 0xFFFF) {
        SEventTrigger sTrigger = GetEventTriggerById(nEventId);
        return sTrigger.IsExecuted();
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c2f70
BOOL SEventTrigger::IsExecuted() const {
    return GetDwordBit(GetDword(0), 0x1E);
}

// FUNCTION: DK4HD 0x1400c2fd0
BOOL SEventFlags::IsZero() const {
    for (int i = 0; i < 8; ++i) {
        if (m_adwFlags[i] != 0) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c3040
BOOL CEventData::Load(CSaveDataFile* pSaveFile) {
    for (int i = 0; i < 8; ++i) {
        pSaveFile->ReadDword(&m_sFlags.m_adwFlags[i], 0);
    }
    for (int i = 0; i < 4; ++i) {
        pSaveFile->Read(&m_sReserve.m_awSlot[i], 0);
    }
    for (EEventTriggerKind eTriggerKind = EVENTTRIGGERKIND_MIN; eTriggerKind < EVENTTRIGGERKIND_COUNT; ++eTriggerKind) {
        int nCount = GetTriggerCount(eTriggerKind);
        SEventTrigger sTrigger = ((const CEventSeeker*)this)->GetTriggerStart(eTriggerKind);
        for (int i = 0; i < nCount; ++i) {
            pSaveFile->ReadDword(sTrigger.GetPtr(0), 0);
            sTrigger = sTrigger.Next();
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c3210
void SEventReserve::ClearSlot(int nIdx) {
    m_awSlot[nIdx] = 0xFFFF;
}

// FUNCTION: DK4HD 0x1400c3240
void SEventFlags::Clear() {
    for (int i = 0; i < 8; ++i) {
        m_adwFlags[i] = 0;
    }
}

// FUNCTION: DK4HD 0x1400c32b0
void InitEventDataVersions() {
    for (int i = 0; i < 7; ++i) {
        CFile cFile;
        if (cFile.OpenRead(GetEventFileName(i), 1)) {
            SEventDataHeader sHeader;
            DWORD dwReadResult = 0;
            cFile.Read(&sHeader, sizeof(sHeader), &dwReadResult);
            s_anEventDataVersion[i] = sHeader.m_wVersion;
            cFile.Close();
        }
    }
}

// FUNCTION: DK4HD 0x1400c33f0
BOOL CEventData::Save(CSaveDataFile* pSaveFile) {
    for (int i = 0; i < 8; ++i) {
        pSaveFile->WriteDword(&m_sFlags.m_adwFlags[i], 0);
    }
    for (int i = 0; i < 4; ++i) {
        pSaveFile->Write(&m_sReserve.m_awSlot[i], 0);
    }
    for (EEventTriggerKind eTriggerKind = EVENTTRIGGERKIND_MIN; eTriggerKind < EVENTTRIGGERKIND_COUNT; ++eTriggerKind) {
        int nCount = GetTriggerCount(eTriggerKind);
        SEventTrigger sTrigger = ((const CEventSeeker*)this)->GetTriggerStart(eTriggerKind);
        for (int i = 0; i < nCount; ++i) {
            pSaveFile->WriteDword(sTrigger.GetConstPtr(0), 0);
            sTrigger = sTrigger.Next();
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c35c0
void SEventFlags::SetFlag(int nFlag, BOOL bOn) {
    int nIdx = nFlag / 32;
    uint32_t dwBit = 1 << (nFlag % 32);
    if (bOn) {
        m_adwFlags[nIdx] |= dwBit;
    } else {
        m_adwFlags[nIdx] &= ~dwBit;
    }
}

// FUNCTION: DK4HD 0x1400c36a0
void CEventData::Release() {
    if (m_pData) {
        delete[] m_pData;
        m_pData = 0;
    }
}

// FUNCTION: DK4HD 0x1400c3710
static BOOL CompareFlagDwords(const uint32_t* p1, const uint32_t* p2) {
    for (int i = 0; i < 8; ++i) {
        if (p1[i] != p2[i]) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c3790
BOOL ToBoolInt(int nVal) {
    return (nVal != 0) ? 1 : 0;
}
