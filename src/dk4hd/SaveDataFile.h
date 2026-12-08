#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/File.h"

struct SSaveDataHeader {
    char     m_szMagic[16];       // +0x00
    uint32_t m_dwVersion;         // +0x10
    uint32_t m_dwFileSize;        // +0x14
    uint32_t m_dwChecksum;        // +0x18
    int32_t  m_bFlag;             // +0x1C
    int32_t  m_eScenario;         // +0x20
    int32_t  m_nEventDataVersion; // +0x24
    int32_t  m_nPower;            // +0x28
    uint16_t m_wSeaArea;          // +0x2C
    uint16_t m_wTown;             // +0x2E
    char     m_szName1[20];       // +0x30
    char     m_szName2[20];       // +0x44
    char     m_szName3[20];       // +0x58
    int32_t  m_nSaveCount;        // +0x6C
    int32_t  m_nFaceId;           // +0x70
    int32_t  m_pad74;             // +0x74
    int64_t  m_tSaveTime;         // +0x78
    uint8_t  m_abReserved[0x80];  // +0x80
};
static_assert(sizeof(SSaveDataHeader) == 0x100, "SSaveDataHeader size must be 0x100");

class CSaveDataFile : public CFile {
public:
    CSaveDataFile();
    virtual ~CSaveDataFile();

    void CloseHeader();
    void CloseRead();
    void CloseWrite();
    BOOL IsOpen() const;
    BOOL IsValidChecksum() const;
    BOOL OpenHeader(const char* pszFileName);
    BOOL OpenRead(const char* pszFileName);
    BOOL OpenWrite(const char* pszFileName);
    void SetHeaderInfo(
        int eScenario,
        int nEventDataVersion,
        int nPower,
        int eSeaArea,
        int eTown,
        const char* pszName1,
        const char* pszName2,
        const char* pszName3,
        int nSaveCount,
        int nFaceId);
    void SeekDataStart();
    BOOL WriteHeader();

    void SetFlag(int bFlag);
    const SSaveDataHeader* GetHeader() const;
    int GetScenario() const;
    int GetSaveCount() const;

    uint32_t        m_dwDataSize; // +0x10
    uint32_t        m_dwChecksum; // +0x14
    SSaveDataHeader m_sHeader;    // +0x18
    int32_t         m_nMode;      // +0x118
    int32_t         m_pad11C;     // +0x11C
};
static_assert(sizeof(CSaveDataFile) == 0x120, "CSaveDataFile size must be 0x120");
static_assert(offsetof(CSaveDataFile, m_sHeader) == 0x18, "m_sHeader offset");
static_assert(offsetof(CSaveDataFile, m_nMode) == 0x118, "m_nMode offset");

class CSystemData {
public:
    void AddUnk40(uint16_t wVal);
    int GetBgmVolume() const;
    int GetMessageSpeed() const;
    int GetSeVolume() const;
    BOOL IsAllOpen() const;
    BOOL IsAllClear() const;
    BOOL IsAnyOpen() const;
    BOOL IsAnyClear() const;
    BOOL IsBgmEnable() const;
    BOOL IsScenarioOpen(int eScenario) const;
    BOOL IsScenarioClear(int eScenario) const;
    BOOL IsSeEnable() const;
    void Load();
    void Reset();
    void Save();
    void SetBgmEnable(BOOL bEnable);
    void SetBgmVolume(int nVol);
    void SetMessageSpeed(int nSpeed);
    void SetSeEnable(BOOL bEnable);
    void SetSeVolume(int nVol);
    void UnlockScenarioPortraits(int eScenario);
    void SyncSoundVolume();
    void SubUnk40(uint16_t wVal);

    BOOL HasItem(int eItem) const;
    void SetScenarioClear(int eScenario);
    void SetPortraitFlag(int nPortrait);
    void SyncFromWorld();
    void UpdateDiscoveries();    // 0x1402ab060 (World.cpp)

    char     m_szMagic[16];      // +0x00
    uint32_t m_dwSize;           // +0x10
    uint8_t  m_abItemFlags[32];  // +0x14 (231 items)
    uint8_t  m_abRemainsFlags[4];// +0x34 (25 remains)
    uint16_t m_wClearFlag;       // +0x38
    uint16_t m_wOpenFlag;        // +0x3A
    uint8_t  m_byBgm;            // +0x3C
    uint8_t  m_bySe;             // +0x3D
    uint16_t m_wMessageSpeed;    // +0x3E
    uint16_t m_wUnk40;           // +0x40
    uint8_t  m_abPad42[12];      // +0x42
    uint8_t  m_abPortrait[10];   // +0x4E
    uint8_t  m_abReserved[0xA8]; // +0x58
};
static_assert(sizeof(CSystemData) == 0x100, "CSystemData size must be 0x100");
static_assert(offsetof(CSystemData, m_wClearFlag) == 0x38, "m_wClearFlag offset");
static_assert(offsetof(CSystemData, m_byBgm) == 0x3C, "m_byBgm offset");
static_assert(offsetof(CSystemData, m_wUnk40) == 0x40, "m_wUnk40 offset");
static_assert(offsetof(CSystemData, m_abPortrait) == 0x4E, "m_abPortrait offset");
