#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "Base/KtglWrapper.h"

struct SKtSoundInitParam {
    void*    m_pExternalEngine; // +0x00
    uint32_t m_dwField08;       // +0x08
    uint32_t m_dwField0C;       // +0x0C
    uint32_t m_dwHeapSize0;     // +0x10
    uint32_t m_dwHeapSize1;     // +0x14
    uint32_t m_dwHeapSize2;     // +0x18
    uint32_t m_dwHeapSize3;     // +0x1C
    uint32_t m_dwField20;       // +0x20
    uint32_t m_dwField24;       // +0x24
    void*    m_pExtension;      // +0x28
    uint32_t m_dwField30;       // +0x30
    uint32_t m_dwField34;       // +0x34
    void*    m_pExistingSystem; // +0x38

    SKtSoundInitParam(
        void* pExternalEngine,
        uint32_t dwField08,
        uint32_t dwField0C,
        uint32_t dwHeapSize0,
        uint32_t dwHeapSize1,
        uint32_t dwHeapSize2,
        uint32_t dwHeapSize3,
        uint32_t dwField20,
        uint32_t dwField24,
        void* pExtension,
        uint32_t dwField30,
        uint32_t dwField34,
        void* pExistingSystem); // 0x140032770
};
static_assert(sizeof(SKtSoundInitParam) == 0x40, "SKtSoundInitParam size must be 0x40");

struct SKtsl2PlayParamsRaw {
    uint32_t m_dwFlags;    // +0x00
    uint32_t m_dwSoundId;  // +0x04
    uint32_t m_dwUnk08;    // +0x08
    float    m_fStartPos;  // +0x0C
    float    m_fFadeIn;    // +0x10
    float    m_fUnk14;     // +0x14
    float    m_fUnk18;     // +0x18
    float    m_fUnk1C;     // +0x1C
    int32_t  m_nUnk20;     // +0x20
    int32_t  m_nUnk24;     // +0x24
    uint32_t m_dwGroupId;  // +0x28
    uint32_t m_dwPad2C;    // +0x2C
    void*    m_pUnk30;     // +0x30
    uint64_t m_qPad38;     // +0x38
    uint64_t m_qPad40;     // +0x40
    uint64_t m_qPad48;     // +0x48
    uint64_t m_qPad50;     // +0x50
    float    m_fUnk58;     // +0x58
    uint32_t m_dwPad5C;    // +0x5C
    uint64_t m_qPad60;     // +0x60
    uint64_t m_qPad68;     // +0x68
    uint64_t m_qPad70;     // +0x70
};
struct SKtsl2PlayParams {
    union {
        SKtsl2PlayParamsRaw m_raw;
        struct {
            uint32_t m_dwFlags;    // +0x00
            uint32_t m_dwSoundId;  // +0x04
            uint32_t m_dwUnk08;    // +0x08
            float    m_fStartPos;  // +0x0C
            float    m_fFadeIn;    // +0x10
            float    m_fUnk14;     // +0x14
            float    m_fUnk18;     // +0x18
            float    m_fUnk1C;     // +0x1C
            int32_t  m_nUnk20;     // +0x20
            int32_t  m_nUnk24;     // +0x24
            uint32_t m_dwGroupId;  // +0x28
            uint32_t m_dwPad2C;    // +0x2C
            void*    m_pUnk30;     // +0x30
            uint64_t m_qPad38;     // +0x38
            uint64_t m_qPad40;     // +0x40
            uint64_t m_qPad48;     // +0x48
            uint64_t m_qPad50;     // +0x50
            float    m_fUnk58;     // +0x58
            uint32_t m_dwPad5C;    // +0x5C
            uint64_t m_qPad60;     // +0x60
            uint64_t m_qPad68;     // +0x68
            uint64_t m_qPad70;     // +0x70
        };
    };
};
static_assert(sizeof(SKtsl2PlayParams) == 0x78, "SKtsl2PlayParams size must be 0x78");
static_assert(offsetof(SKtsl2PlayParams, m_pUnk30) == 0x30, "m_pUnk30 offset");
static_assert(offsetof(SKtsl2PlayParams, m_fUnk58) == 0x58, "m_fUnk58 offset");

struct SKtsl2SoundStatusRaw {
    uint32_t m_dwFlags;     // +0x00
    uint32_t m_dwAssetId;   // +0x04
    void*    m_pPad08;      // +0x08
    uint32_t m_dwPad10;     // +0x10
    float    m_fTotalTime;  // +0x14
    float    m_fPlayTime;   // +0x18
    uint32_t m_dwPad1C;     // +0x1C
    void*    m_pPad20;      // +0x20
    void*    m_pPad28;      // +0x28
    void*    m_pPad30;      // +0x30
    void*    m_pPad38;      // +0x38
    void*    m_pPad40;      // +0x40
    void*    m_pPad48;      // +0x48
    void*    m_pPad50;      // +0x50
};
struct SKtsl2SoundStatus {
    union {
        SKtsl2SoundStatusRaw m_raw;
        struct {
            uint32_t m_dwFlags;     // +0x00
            uint32_t m_dwAssetId;   // +0x04
            void*    m_pPad08;      // +0x08
            uint32_t m_dwPad10;     // +0x10
            float    m_fTotalTime;  // +0x14
            float    m_fPlayTime;   // +0x18
            uint32_t m_dwPad1C;     // +0x1C
            void*    m_pPad20;      // +0x20
            void*    m_pPad28;      // +0x28
            void*    m_pPad30;      // +0x30
            void*    m_pPad38;      // +0x38
            void*    m_pPad40;      // +0x40
            void*    m_pPad48;      // +0x48
            void*    m_pPad50;      // +0x50
        };
    };
};
static_assert(sizeof(SKtsl2SoundStatus) == 0x58, "SKtsl2SoundStatus size must be 0x58");
static_assert(offsetof(SKtsl2SoundStatus, m_fTotalTime) == 0x14, "m_fTotalTime offset");
static_assert(offsetof(SKtsl2SoundStatus, m_fPlayTime) == 0x18, "m_fPlayTime offset");

struct SKtsl2GlobalConfig {
    uint32_t m_aData[16];
};

class CKtSoundBank {
public:
    uint32_t Release(); // 0x14003e960 (KtRefObject::Release)
};

class CKtSoundStream {
public:
    uint32_t Release(); // 0x1400420e0 (KtSyncRefObject::Release)
};

class IKtsl2Engine;

class CKtSoundSystem {
public:
    uint32_t Release(); // 0x1400420e0 (KtSyncRefObject::Release)

    static CKtSoundSystem* Create(
        int32_t nIndex,
        const SKtSoundInitParam* pParam,
        void* pAlloc,
        void* pStreamAlloc); // 0x1403026a0
    CKtSoundBank* LoadBankFromFile(SKtglFileStream* pStream, void* pAlloc); // 0x140302ae0
    CKtSoundStream* OpenStreamFromFile(const char* pszPath, uint32_t dwFlag, void* pArg, void* pAlloc); // 0x140302d90
    ktgl_bool InitFromGlobalConfigFile(SKtglFileStream* pStream, void* pAlloc); // 0x140303b30
    ktgl_bool ActivateBank(CKtSoundBank* pBank); // 0x140304080
    ktgl_bool BindStreamToBank(CKtSoundBank* pBank, CKtSoundStream* pStream); // 0x1403040e0

    // Wrapper methods defined in Sound.cpp
    ktgl_bool CreateGroup(int nMaxSounds, uint32_t* pOutGroupId); // 0x140240940
    ktgl_bool GetGlobalConfig(void* pOutConfig); // 0x1402409e0
    ktgl_bool GetGroupSound(int nIndex, uint32_t* pOutHandle, SKtsl2SoundStatus* pOutStatus); // 0x140240a70
    ktgl_bool GetSoundStatus(uint32_t hSound, SKtsl2SoundStatus* pOutStatus); // 0x140240c00
    ktgl_bool PauseGroup(uint32_t dwGroupId, float fFadeSec); // 0x140241ae0
    ktgl_bool PlaySound(const SKtsl2PlayParams* pParams, uint32_t* pOutHandle); // 0x140242620
    ktgl_bool ReleaseSound(uint32_t hSound, uint8_t bFlag); // 0x1402426e0
    ktgl_bool ResumeGroup(uint32_t dwGroupId, float fFadeSec); // 0x140242bc0
    ktgl_bool SetGroupVolume(uint32_t dwGroupId, float fVol, float fFadeSec); // 0x140242e60
    ktgl_bool StopGroup(uint32_t dwGroupId, int nMode, float fFadeSec); // 0x140243440
    ktgl_bool StopSound(uint32_t hSound, int nMode, float fFadeSec); // 0x1402436b0

    uint32_t      m_aPad00[14]; // +0x00..+0x37
    IKtsl2Engine* m_pEngine;    // +0x38
};
static_assert(offsetof(CKtSoundSystem, m_pEngine) == 0x38, "CKtSoundSystem::m_pEngine offset");

struct SSoundVolumeSlot {
    int32_t m_nVolume; // +0x00
    int32_t m_nUnk04;  // +0x04

    void Init(); // 0x140241440
};
static_assert(sizeof(SSoundVolumeSlot) == 8, "SSoundVolumeSlot size must be 8");

struct SSeChannel {
    uint32_t m_hSound;  // +0x00
    int32_t  m_nWaveId; // +0x04

    void Init(); // 0x140240cc0
};
static_assert(sizeof(SSeChannel) == 8, "SSeChannel size must be 8");

class CSound {
public:
    CSound();  // 0x140240720
    ~CSound(); // 0x140240930

    int GetBgmVolume(int nScale); // 0x140240b30
    int GetSeVolume(int nScale);  // 0x140240b70
    int GetUnkBB0(void* pA, void* pB, void* pC); // 0x140240bb0
    ktgl_bool InitBank(
        const char* pszBgmAsbin,
        const char* pszBgmStbin,
        const char* pszSfxAsbin,
        const char* pszSfxStbin); // 0x140240cf0
    int Init(const SKtSoundInitParam* pParam, const char* pszGlobalConfig); // 0x140241120
    int IsUnk1470(); // 0x140241470
    int GetUnk54();  // 0x1402414e0
    BOOL IsBgmPlaying(); // 0x140241500
    BOOL IsSePlaying(int nSeId); // 0x140241540
    ktgl_bool IsSoundHandlePlaying(uint32_t hSound); // 0x140241590
    ktgl_bool IsAnySePlaying(); // 0x140241630
    ktgl_bool IsAnyNonLoopSePlaying(); // 0x140241750
    ktgl_bool IsWavePlaying(int nSeId); // 0x140241890
    int IsUnk19E0(); // 0x1402419e0
    ktgl_bool PauseBgmInternal(float fFadeSec); // 0x1402419f0
    int PauseBgm(); // 0x140241a70
    ktgl_bool PauseEnvInternal(float fFadeSec); // 0x140241b80
    void PauseEnv(); // 0x140241c00
    ktgl_bool PauseSeInternal(float fFadeSec); // 0x140241c40
    void PlayBgm(int nBgmId, int bForce, int bLoop, float fStartPos); // 0x140241cc0
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
    ktgl_bool PlayBgmInternal(int nBgmId, uint8_t bLoop, float fStartPos); // 0x140241e50
    ktgl_bool PlaySeInternal(int nSeId, int nType, float fStartPos); // 0x140241ff0
    void Reload(); // 0x140242780
    ktgl_bool ResumeBgmInternal(float fFadeSec); // 0x140242ad0
    int ResumeBgm(); // 0x140242b50
    ktgl_bool ResumeEnvInternal(float fFadeSec); // 0x140242c60
    void ResumeEnv(); // 0x140242ce0
    ktgl_bool ResumeSeInternal(float fFadeSec); // 0x140242d20
    void SetBgmVolume(); // 0x140242da0
    void SetEnvVolume(); // 0x140242f10
    void SetSeVolume(); // 0x140242fd0
    void StopBgm(int nFadeMs); // 0x140243090
    void StopSe(int nSeId, int nFadeMs); // 0x140243100
    ktgl_bool StopEnvInternal(float fFadeMs); // 0x140243160
    ktgl_bool StopAllSeInternal(float fFadeMs); // 0x140243240
    void StopAllSe(); // 0x140243320
    ktgl_bool StopBgmInternal(float fFadeMs); // 0x140243360
    void StopEnv(); // 0x1402434f0
    ktgl_bool StopSeInternal(int nSeId, float fFadeMs); // 0x140243530
    void Terminate(); // 0x140243760
    void Update(); // 0x140243950
    ktgl_bool IsBgmPlayingInternal(); // 0x140243960

    int GetCurBgm() const { return m_nCurBgm; }
    int GetCurrentBgm() const;  // 0x1400bef30 (Event.cpp)

    int32_t           m_nCurBgm;         // +0x00
    int32_t           m_nNextBgm;        // +0x04
    int32_t           m_nBgmPauseCount;  // +0x08
    int32_t           m_nPad0C;          // +0x0C
    SKtSoundInitParam m_sInitParam;      // +0x10..+0x4F
    int32_t           m_nUnk50;          // +0x50
    int32_t           m_nUnk54;          // +0x54
    SSoundVolumeSlot  m_sBgmVol;         // +0x58..+0x5F
    SSoundVolumeSlot  m_sSeVol;          // +0x60..+0x67
    CKtSoundSystem*   m_pSoundSys;       // +0x68
    CKtSoundBank*     m_pBgmBank;        // +0x70
    CKtSoundStream*   m_pBgmStream;      // +0x78
    CKtSoundBank*     m_pSfxBank;        // +0x80
    CKtSoundStream*   m_pSfxStream;      // +0x88
    uint32_t          m_dwBgmGroup;      // +0x90
    uint32_t          m_dwSeGroup;       // +0x94
    uint32_t          m_dwEnvGroup;      // +0x98
    SSeChannel        m_aSeChan[8];      // +0x9C..+0xDB
    SKtsl2GlobalConfig m_sGlobalConfig;  // +0xDC
};
static_assert(offsetof(CSound, m_sInitParam) == 0x10, "m_sInitParam offset");
static_assert(offsetof(CSound, m_nUnk50) == 0x50, "m_nUnk50 offset");
static_assert(offsetof(CSound, m_sBgmVol) == 0x58, "m_sBgmVol offset");
static_assert(offsetof(CSound, m_pSoundSys) == 0x68, "m_pSoundSys offset");
static_assert(offsetof(CSound, m_dwBgmGroup) == 0x90, "m_dwBgmGroup offset");
static_assert(offsetof(CSound, m_aSeChan) == 0x9C, "m_aSeChan offset");
static_assert(offsetof(CSound, m_sGlobalConfig) == 0xDC, "m_sGlobalConfig offset");

extern CSound g_Sound; // 0x14429f990

BOOL IsEnvWave(int nWaveId); // 0x140241480
