#include "SaveDataFile.h"

#include <string.h>
#include <time.h>
#include "Base/Config.h"

enum EScenario {
    SCENARIO_MIN = 0,
    NUM_SCENARIO = 7,
};

class CMainWindow {
public:
    bool GetSaveDataPath(char* pszBuf);
};

class CSound {
public:
    int GetBgmVolume(int nMax);
    int GetSeVolume(int nMax);
};

extern CMainWindow g_MainWindow;
extern CConfig g_Config;
extern CSound g_Sound;

extern int GetScenarioEventDataVersion(int eScenario);
extern void ShowNarrationMessage(const char* pszMsg, ...);

static EScenario& operator++(EScenario& e);
static BOOL CheckSaveHeader(const SSaveDataHeader* pHeader, BOOL bCheckVersion);
static BOOL CompareHeaderMagic(const void* p1, const void* p2, int nLen);

// GLOBAL: DK4HD 0x140556580
static const CSystemData c_sDefaultSystemData = {
    { 'D','A','I','K','O','U','K','A','I','4','P','K','W','9',' ','1' },
    0x100,
    { 0 },
    { 0 },
    0,
    0,
    0,
    0,
    0,
    0,
    { 0 },
    { 0x80, 0xC6, 0xFF, 0x77, 0x80, 0xFF, 0x7E, 0x50, 0x01, 0x00 },
    { 0 }
};

// GLOBAL: DK4HD 0x140556690
static const SSaveDataHeader c_sDefaultSaveHeader = {
    { 'D','A','I','K','O','U','K','A','I','4','P','K','W','9',' ','1' },
    0,
    0,
    0,
    1,
    0,
    0x100,
    0,
    8,
    0x62,
    { 0 },
    { 0 },
    { 0 },
    0,
    0,
    0,
    0,
    { 0 }
};

// FUNCTION: DK4HD 0x1401215b0
CSaveDataFile::CSaveDataFile() {
    m_nMode = 3;
}

// FUNCTION: DK4HD 0x140121620
CSaveDataFile::~CSaveDataFile() {
}

// FUNCTION: DK4HD 0x140121670
static EScenario& operator++(EScenario& e) {
    e = (EScenario)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140121710
void CSystemData::AddUnk40(uint16_t wVal) {
    m_wUnk40 = (uint16_t)(m_wUnk40 + wVal);
}

// FUNCTION: DK4HD 0x140121740
static BOOL CheckSaveHeader(const SSaveDataHeader* pHeader, BOOL bCheckVersion) {
    if (CompareHeaderMagic(pHeader->m_szMagic, c_sDefaultSaveHeader.m_szMagic, 16)) {
        if (bCheckVersion) {
            if (pHeader->m_dwVersion == c_sDefaultSaveHeader.m_dwVersion) {
                return pHeader->m_nEventDataVersion == GetScenarioEventDataVersion(pHeader->m_eScenario);
            }
        } else {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140121800
void CSaveDataFile::CloseHeader() {
    m_nMode = 3;
    Close();
}

// FUNCTION: DK4HD 0x140121850
void CSaveDataFile::CloseRead() {
    m_nMode = 3;
    Close();
}

// FUNCTION: DK4HD 0x1401218a0
void CSaveDataFile::CloseWrite() {
    m_sHeader.m_dwFileSize = (uint32_t)(m_dwDataSize + sizeof(SSaveDataHeader));
    m_sHeader.m_dwChecksum = m_dwChecksum;
    WriteHeader();
    m_nMode = 3;
    Close();
}

// FUNCTION: DK4HD 0x140121930
int CSystemData::GetBgmVolume() const {
    return 7 - (m_byBgm & 7);
}

// FUNCTION: DK4HD 0x140121960
int CSystemData::GetMessageSpeed() const {
    return m_wMessageSpeed;
}

// FUNCTION: DK4HD 0x140121980
int CSystemData::GetSeVolume() const {
    return 7 - (m_bySe & 7);
}

// FUNCTION: DK4HD 0x1401219b0
BOOL CSystemData::IsAllOpen() const {
    for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
        if (!IsScenarioOpen(eScenario)) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x140121a40
BOOL CSystemData::IsAllClear() const {
    for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
        if (!IsScenarioClear(eScenario)) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x140121ad0
BOOL CSystemData::IsAnyOpen() const {
    for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
        if (IsScenarioOpen(eScenario)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140121b60
BOOL CSystemData::IsAnyClear() const {
    for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
        if (IsScenarioClear(eScenario)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140121bf0
BOOL CSystemData::IsBgmEnable() const {
    return (m_byBgm & 0x80) == 0;
}

// FUNCTION: DK4HD 0x140121c50
BOOL CSystemData::IsScenarioOpen(int eScenario) const {
    return m_wOpenFlag & (1 << eScenario);
}

// FUNCTION: DK4HD 0x140121c80
BOOL CSaveDataFile::IsOpen() const {
    return m_hFile != INVALID_HANDLE_VALUE;
}

// FUNCTION: DK4HD 0x140121ce0
static BOOL CompareHeaderMagic(const void* p1, const void* p2, int nLen) {
    const uint8_t* pb1 = (const uint8_t*)p1;
    const uint8_t* pb2 = (const uint8_t*)p2;
    for (int i = 0; i < nLen; ++i) {
        if (i < 14) {
            int c1 = *pb1;
            int c2 = *pb2;
            ++pb2;
            ++pb1;
            if (c1 != c2) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x140121dc0
BOOL CSaveDataFile::IsValidChecksum() const {
    return (m_dwDataSize + sizeof(SSaveDataHeader) == m_sHeader.m_dwFileSize) &&
           (m_dwChecksum == m_sHeader.m_dwChecksum);
}

// FUNCTION: DK4HD 0x140121e40
BOOL CSystemData::IsSeEnable() const {
    return (m_bySe & 0x80) == 0;
}

// FUNCTION: DK4HD 0x140121ea0
void CSystemData::Load() {
    Reset();
    char szSavePath[1024];
    if ((char)g_MainWindow.GetSaveDataPath(szSavePath)) {
        strcat_s(szSavePath, "savedata.dk4");
    }
    CFile cFile;
    if (cFile.OpenReadDirect(szSavePath)) {
        CSystemData sTmpData;
        DWORD dwResult = 0;
        if ((BOOL)cFile.Read(&sTmpData, sizeof(sTmpData), &dwResult)) {
            if (dwResult == sizeof(sTmpData)) {
                if (CompareHeaderMagic(&sTmpData, &c_sDefaultSystemData, 16)) {
                    *this = sTmpData;
                }
            }
        }
        cFile.Close();
    } else {
        Reset();
        Save();
        Load();
    }
}

// FUNCTION: DK4HD 0x140122090
BOOL CSaveDataFile::OpenHeader(const char* pszFileName) {
    m_nMode = 3;
    m_dwDataSize = 0;
    m_dwChecksum = 0;
    BOOL bOpen = OpenReadDirect(pszFileName);
    if (bOpen) {
        memset(&m_sHeader, 0, sizeof(m_sHeader));
        Read(&m_sHeader, sizeof(m_sHeader));
        BOOL bValid = CheckSaveHeader(&m_sHeader, 0);
        if (bValid) {
            m_nMode = 2;
            return 1;
        } else {
            Close();
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401221b0
BOOL CSaveDataFile::OpenRead(const char* pszFileName) {
    m_nMode = 3;
    m_dwDataSize = 0;
    m_dwChecksum = 0;
    BOOL bOpen = OpenReadDirect(pszFileName);
    if (bOpen) {
        memset(&m_sHeader, 0, sizeof(m_sHeader));
        Read(&m_sHeader, sizeof(m_sHeader));
        BOOL bValid = CheckSaveHeader(&m_sHeader, 1);
        if (bValid) {
            m_nMode = 0;
            return 1;
        } else {
            if (!CompareHeaderMagic(&m_sHeader, &c_sDefaultSaveHeader, 16)) {
                ShowNarrationMessage(
                    "\x81\x77\x91\xe5\x8d\x71\x8a\x43\x8e\x9e\x91\xe3\x87\x57"
                    " with "
                    "\x83\x70\x83\x8f\x81\x5b\x83\x41\x83\x62\x83\x76\x83\x4c\x83\x62\x83\x67"
                    " HD Version"
                    "\x81\x78\x82\xcc\x83\x5a\x81\x5b\x83\x75\x83\x66\x81\x5b\x83\x5e\x82\xc5\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42");
            }
            Close();
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140122310
BOOL CSaveDataFile::OpenWrite(const char* pszFileName) {
    m_nMode = 3;
    m_sHeader = c_sDefaultSaveHeader;
    m_dwDataSize = 0;
    m_dwChecksum = 0;
    BOOL bOpen = OpenWriteDirect(pszFileName);
    if (bOpen) {
        SeekDataStart();
        m_nMode = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401223f0
void CSystemData::Reset() {
    *this = c_sDefaultSystemData;
}

// FUNCTION: DK4HD 0x140122420
void CSystemData::Save() {
    CFile cFile;
    char szSavePath[1024];
    if ((char)g_MainWindow.GetSaveDataPath(szSavePath)) {
        strcat_s(szSavePath, "savedata.dk4");
    }
    if (cFile.OpenWriteDirect(szSavePath)) {
        cFile.Write(this, sizeof(CSystemData));
        cFile.Close();
    }
}

// FUNCTION: DK4HD 0x140122540
void CSystemData::SetBgmEnable(BOOL bEnable) {
    if (!bEnable) {
        m_byBgm |= 0x80;
    } else {
        m_byBgm &= ~0x80;
    }
    if (g_Config.m_nBgmMode != (bEnable ? 1 : 0)) {
        g_Config.m_nBgmMode = (bEnable ? 1 : 0);
        g_Config.SaveRegistry();
    }
}

// FUNCTION: DK4HD 0x140122620
void CSystemData::SetBgmVolume(int nVol) {
    m_byBgm = (uint8_t)((m_byBgm & ~7) | (7 - nVol));
}

// FUNCTION: DK4HD 0x140122660
void CSystemData::SetMessageSpeed(int nSpeed) {
    m_wMessageSpeed = (uint16_t)nSpeed;
}

// FUNCTION: DK4HD 0x140122680
void CSystemData::SetSeEnable(BOOL bEnable) {
    if (!bEnable) {
        m_bySe |= 0x80;
    } else {
        m_bySe &= ~0x80;
    }
    if (g_Config.m_nSeMode != (bEnable ? 1 : 0)) {
        g_Config.m_nSeMode = (bEnable ? 1 : 0);
        g_Config.SaveRegistry();
    }
}

// FUNCTION: DK4HD 0x140122760
void CSystemData::SetSeVolume(int nVol) {
    m_bySe = (uint8_t)((m_bySe & ~7) | (7 - nVol));
}

// FUNCTION: DK4HD 0x1401227a0
void CSaveDataFile::SetHeaderInfo(
    int eScenario,
    int nEventDataVersion,
    int nPower,
    int eSeaArea,
    int eTown,
    const char* pszName1,
    const char* pszName2,
    const char* pszName3,
    int nSaveCount,
    int nFaceId)
{
    m_sHeader.m_eScenario = eScenario;
    m_sHeader.m_nEventDataVersion = nEventDataVersion;
    m_sHeader.m_nPower = nPower;
    m_sHeader.m_wSeaArea = (uint16_t)eSeaArea;
    m_sHeader.m_wTown = (uint16_t)eTown;
    if (pszName1) {
        lstrcpyA(m_sHeader.m_szName1, pszName1);
    } else {
        m_sHeader.m_szName1[0] = '\0';
    }
    if (pszName2) {
        lstrcpyA(m_sHeader.m_szName2, pszName2);
    } else {
        m_sHeader.m_szName2[0] = '\0';
    }
    if (pszName3) {
        lstrcpyA(m_sHeader.m_szName3, pszName3);
    } else {
        m_sHeader.m_szName3[0] = '\0';
    }
    m_sHeader.m_nSaveCount = nSaveCount;
    m_sHeader.m_nFaceId = nFaceId;
    m_sHeader.m_tSaveTime = time(0);
}

extern void CSystemData_SetPortraitFlag(CSystemData* pThis, int nIdx); // 0x14011f6b0

// FUNCTION: DK4HD 0x140122940
void CSystemData::UnlockScenarioPortraits(int eScenario) {
    const int nMax = 6;
    int aeScenarioPortrait[7][6] = {
        { 0x08, 0x0B, 0x3B, 0x3F, 0x47, 0x47 },
        { 0x1B, 0x3D, 0x47, 0x47, 0x47, 0x47 },
        { 0x0C, 0x47, 0x47, 0x47, 0x47, 0x47 },
        { 0x0D, 0x3A, 0x45, 0x47, 0x47, 0x47 },
        { 0x1F, 0x26, 0x41, 0x42, 0x43, 0x44 },
        { 0x20, 0x21, 0x22, 0x23, 0x42, 0x47 },
        { 0x19, 0x24, 0x38, 0x39, 0x41, 0x43 },
    };
    for (int i = 0; i < nMax; ++i) {
        int nPortrait = aeScenarioPortrait[eScenario][i];
        if (nPortrait != 0x47) {
            CSystemData_SetPortraitFlag(this, nPortrait);
        }
    }
    CSystemData_SetPortraitFlag(this, eScenario);
}

// FUNCTION: DK4HD 0x140122c70
void CSaveDataFile::SeekDataStart() {
    Seek(sizeof(SSaveDataHeader));
}

// FUNCTION: DK4HD 0x140122cb0
void CSystemData::SyncSoundVolume() {
    if ((m_byBgm & 0x40) == 0) {
        int nVol = g_Sound.GetBgmVolume(7);
        SetBgmVolume(nVol);
        nVol = g_Sound.GetSeVolume(7);
        SetSeVolume(nVol);
        m_byBgm |= 0x40;
    }
}

// FUNCTION: DK4HD 0x140122d70
void CSystemData::SubUnk40(uint16_t wVal) {
    if (m_wUnk40 < wVal) {
        m_wUnk40 = 0;
    } else {
        m_wUnk40 = (uint16_t)(m_wUnk40 - wVal);
    }
}

// FUNCTION: DK4HD 0x140122dd0
BOOL CSaveDataFile::WriteHeader() {
    if (IsOpen()) {
        Seek(0);
        Write(&m_sHeader, sizeof(m_sHeader));
        return 1;
    }
    return 0;
}
