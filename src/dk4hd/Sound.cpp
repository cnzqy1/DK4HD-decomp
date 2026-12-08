#include "Sound.h"
#include "SaveDataFile.h"
#include "Base/File.h"
#include <string.h>

// GLOBAL: DK4HD 0x14429f990
CSound g_Sound;

extern CSystemData g_SystemData; // 0x144298eb0

extern void KtSound_Wrapper303B10(); // 0x140303b10
extern "C" void KtSoundGlobalTerm();   // 0x140303af0
extern int GetCrtRandMod(int nMax); // 0x140140ab0

struct KtFileReader {
    virtual ~KtFileReader();
    virtual void Close();
};
struct KtFsFileReader : public KtFileReader {
    KtFsFileReader();
    virtual ~KtFsFileReader();
    virtual void Close();
    bool Open(const char* pszPath, unsigned int u1, unsigned int u2, void* pArg);
    void* m_pHandle;
};
static_assert(sizeof(KtFsFileReader) == 0x10, "KtFsFileReader size");

struct KtSoundInitParam;
struct KtAllocator;
class KtSoundBank;
class KtSoundStream;
class KtSoundSystem {
public:
    static KtSoundSystem* Create(int nMode, const KtSoundInitParam* pParam, KtAllocator* pA1, KtAllocator* pA2);
    bool InitFromGlobalConfigFile(KtFileReader* pReader, KtAllocator* pAlloc);
    KtSoundBank* LoadBankFromFile(KtFileReader* pReader, KtAllocator* pAlloc);
    bool ActivateBank(KtSoundBank* pBank);
    KtSoundStream* OpenStreamFromFile(const char* pszPath, unsigned int uFlags, void* pArg, KtAllocator* pAlloc);
    bool BindStreamToBank(KtSoundBank* pBank, KtSoundStream* pStream);
};
class CKtglRefObject {
public:
    int Release(); // 0x1400420e0
};

#define KTSL2_PAD1(n) virtual void _pad_##n() = 0;
#define KTSL2_PAD2(n) KTSL2_PAD1(n##_0) KTSL2_PAD1(n##_1)
#define KTSL2_PAD4(n) KTSL2_PAD2(n##_0) KTSL2_PAD2(n##_1)
#define KTSL2_PAD8(n) KTSL2_PAD4(n##_0) KTSL2_PAD4(n##_1)
#define KTSL2_PAD16(n) KTSL2_PAD8(n##_0) KTSL2_PAD8(n##_1)
#define KTSL2_PAD32(n) KTSL2_PAD16(n##_0) KTSL2_PAD16(n##_1)

class IKtsl2Engine {
public:
    // Slots 0..33 (34 slots -> next is slot 34 = +0x110)
    KTSL2_PAD32(a)
    KTSL2_PAD2(b)
    virtual int GetGlobalConfig(void* pOutConfig) = 0; // +0x110 (slot 34)

    // Slots 35..94 (60 slots -> next is slot 95 = +0x2F8)
    KTSL2_PAD32(c)
    KTSL2_PAD16(d)
    KTSL2_PAD8(e)
    KTSL2_PAD4(f)
    virtual int PlaySound(const SKtsl2PlayParamsRaw* pParams, uint32_t* pOutHandle) = 0; // +0x2F8 (slot 95)

    // Slots 96..100 (5 slots -> next is slot 101 = +0x328)
    KTSL2_PAD4(g)
    KTSL2_PAD1(h)
    virtual int GetSoundStatus(uint32_t hSound, SKtsl2SoundStatusRaw* pOutStatus) = 0; // +0x328 (slot 101)

    // Slots 102..124 (23 slots -> next is slot 125 = +0x3E8)
    KTSL2_PAD16(i)
    KTSL2_PAD4(j)
    KTSL2_PAD2(k)
    KTSL2_PAD1(l)
    virtual int ReleaseSound(uint32_t hSound, uint8_t bFlag) = 0; // +0x3E8 (slot 125)

    // Slot 126 (1 slot -> next is slot 127 = +0x3F8)
    KTSL2_PAD1(m)
    virtual int StopSound(uint32_t hSound, int nMode, float fFadeSec) = 0; // +0x3F8 (slot 127)

    // Slots 128..172 (45 slots -> next is slot 173 = +0x568)
    KTSL2_PAD32(n)
    KTSL2_PAD8(o)
    KTSL2_PAD4(p)
    KTSL2_PAD1(q)
    virtual int CreateGroup(int nMaxSounds, uint32_t* pOutGroupId) = 0; // +0x568 (slot 173)

    // Slots 174..175 (2 slots -> next is slot 176 = +0x580)
    KTSL2_PAD2(r)
    virtual int SetGroupVolume(uint32_t dwGroupId, float fVol, float fFadeSec) = 0; // +0x580 (slot 176)

    // Slots 177..188 (12 slots -> next is slot 189 = +0x5E8)
    KTSL2_PAD8(s)
    KTSL2_PAD4(t)
    virtual int StopGroup(uint32_t dwGroupId, int nMode, float fFadeSec) = 0; // +0x5E8 (slot 189)
    virtual int PauseGroup(uint32_t dwGroupId, float fFadeSec) = 0; // +0x5F0 (slot 190)
    virtual int ResumeGroup(uint32_t dwGroupId, float fFadeSec) = 0; // +0x5F8 (slot 191)

    // Slots 192..195 (4 slots -> next is slot 196 = +0x620)
    KTSL2_PAD4(u)
    virtual int GetGroupSound(int nIndex, uint32_t* pOutHandle, SKtsl2SoundStatusRaw* pOutStatus) = 0; // +0x620 (slot 196)
};

// 0x1405978f0: Sound hash lookup table [105][3]
static const uint32_t c_anSoundHashTable[105][3] = {
    { 0x48BAFD49u, 0x00000000u, 0x00000000u },
    { 0x48BAFD49u, 0x00000000u, 0x00000000u },
    { 0x45667322u, 0x45667322u, 0x45667322u },
    { 0x666E7624u, 0x666E7624u, 0x666E7624u },
    { 0xAE1C5B7Fu, 0xAE1C5B7Fu, 0xAE1C5B7Fu },
    { 0x87B39301u, 0x87B39301u, 0x87B39301u },
    { 0x083F73F1u, 0x083F73F1u, 0x083F73F1u },
    { 0x31A5D2C3u, 0x31A5D2C3u, 0x31A5D2C3u },
    { 0x82EBD58Eu, 0x82EBD58Eu, 0x82EBD58Eu },
    { 0x1130F97Au, 0x1130F97Au, 0x1130F97Au },
    { 0x88ABE1FDu, 0x88ABE1FDu, 0x88ABE1FDu },
    { 0x016EF307u, 0x016EF307u, 0x016EF307u },
    { 0x7CFC3D1Fu, 0x7CFC3D1Fu, 0x7CFC3D1Fu },
    { 0x8D0E9C49u, 0x8D0E9C49u, 0x8D0E9C49u },
    { 0x47460DD2u, 0x47460DD2u, 0x47460DD2u },
    { 0x0DAEF822u, 0x0DAEF822u, 0x0DAEF822u },
    { 0xF9AE6919u, 0xF9AE6919u, 0xF9AE6919u },
    { 0xA28273C4u, 0xA28273C4u, 0xA28273C4u },
    { 0x685859B6u, 0x685859B6u, 0x685859B6u },
    { 0x32A55E8Fu, 0x32A55E8Fu, 0x32A55E8Fu },
    { 0x9BD5DB9Fu, 0x9BD5DB9Fu, 0x9BD5DB9Fu },
    { 0x64307FC0u, 0x64307FC0u, 0x64307FC0u },
    { 0x579DBBD8u, 0x579DBBD8u, 0x579DBBD8u },
    { 0xE3771C79u, 0xE3771C79u, 0xE3771C79u },
    { 0x74629F51u, 0x74629F51u, 0x74629F51u },
    { 0xAF43BFE3u, 0xAF43BFE3u, 0xAF43BFE3u },
    { 0xBE997C40u, 0xBE997C40u, 0xBE997C40u },
    { 0x770CD885u, 0x770CD885u, 0x770CD885u },
    { 0x6C404EDFu, 0x6C404EDFu, 0x6C404EDFu },
    { 0xFFA1B983u, 0xFFA1B983u, 0xFFA1B983u },
    { 0x2D95B799u, 0x2D95B799u, 0x2D95B799u },
    { 0x700F31EBu, 0x700F31EBu, 0x700F31EBu },
    { 0x8A03C48Cu, 0x8A03C48Cu, 0x8A03C48Cu },
    { 0x1214A1BFu, 0x1214A1BFu, 0x1214A1BFu },
    { 0x1EA7875Fu, 0x1EA7875Fu, 0x1EA7875Fu },
    { 0xFDAF21A1u, 0xFDAF21A1u, 0xFDAF21A1u },
    { 0x5FF06D21u, 0x5FF06D21u, 0x5FF06D21u },
    { 0x17174794u, 0x17174794u, 0x17174794u },
    { 0xDED02D14u, 0xDED02D14u, 0xDED02D14u },
    { 0x25988BB5u, 0x25988BB5u, 0x25988BB5u },
    { 0xE4927140u, 0xE4927140u, 0xE4927140u },
    { 0x815DB953u, 0x815DB953u, 0x815DB953u },
    { 0x4DEF2666u, 0x4DEF2666u, 0x4DEF2666u },
    { 0x40BE589Eu, 0x40BE589Eu, 0x40BE589Eu },
    { 0x8DA11C53u, 0x8DA11C53u, 0x8DA11C53u },
    { 0xD1B95B6Cu, 0xD1B95B6Cu, 0xD1B95B6Cu },
    { 0xD634AF2Cu, 0xD634AF2Cu, 0xD634AF2Cu },
    { 0x6FBA016Cu, 0x1BF82A6Fu, 0x6FBA016Cu },
    { 0xDD9AC696u, 0xDD9AC696u, 0xDD9AC696u },
    { 0xA96C440Eu, 0xA96C440Eu, 0xA96C440Eu },
    { 0x98DEC312u, 0x98DEC312u, 0x98DEC312u },
    { 0x74FAB6CDu, 0x74FAB6CDu, 0x74FAB6CDu },
    { 0x1FD91F5Eu, 0x1FD91F5Eu, 0x1FD91F5Eu },
    { 0x4A95822Eu, 0x4A95822Eu, 0x4A95822Eu },
    { 0xB08FBB30u, 0xB08FBB30u, 0xB08FBB30u },
    { 0xF32BC88Cu, 0xF32BC88Cu, 0xF32BC88Cu },
    { 0x24D9EB12u, 0x24D9EB12u, 0x24D9EB12u },
    { 0xC6770D67u, 0xC6770D67u, 0xC6770D67u },
    { 0x9B446074u, 0x9B446074u, 0x9B446074u },
    { 0x297AE5BBu, 0x95F1E6D8u, 0x297AE5BBu },
    { 0x5F62B9FCu, 0xC809E499u, 0x5F62B9FCu },
    { 0xF868B665u, 0xF868B665u, 0xF868B665u },
    { 0x02A94581u, 0x25126804u, 0x02A94581u },
    { 0x134A71A3u, 0x134A71A3u, 0x134A71A3u },
    { 0x514A376Fu, 0x514A376Fu, 0x514A376Fu },
    { 0x11B47A23u, 0x11B47A23u, 0x11B47A23u },
    { 0x4C0BC196u, 0x4C0BC196u, 0x4C0BC196u },
    { 0x7E36A171u, 0x7E36A171u, 0x7E36A171u },
    { 0x4A5E7B06u, 0x4A5E7B06u, 0x4A5E7B06u },
    { 0x93035F0Du, 0x93035F0Du, 0x93035F0Du },
    { 0x0F58440Fu, 0x0F58440Fu, 0x0F58440Fu },
    { 0xE60BE665u, 0xE60BE665u, 0xE60BE665u },
    { 0x7A9260F6u, 0x7A9260F6u, 0x7A9260F6u },
    { 0xF21DF998u, 0xF21DF998u, 0xF21DF998u },
    { 0x80ADAD72u, 0x80ADAD72u, 0x80ADAD72u },
    { 0x07CC6435u, 0x07CC6435u, 0x07CC6435u },
    { 0x6A90B41Bu, 0x6A90B41Bu, 0x6A90B41Bu },
    { 0x1196BCABu, 0x1196BCABu, 0x1196BCABu },
    { 0x4A87E0E2u, 0x4A87E0E2u, 0x4A87E0E2u },
    { 0x113CDA47u, 0x113CDA47u, 0x113CDA47u },
    { 0xB2FADA89u, 0xB2FADA89u, 0xB2FADA89u },
    { 0x99EEA568u, 0x99EEA568u, 0x99EEA568u },
    { 0x731AD028u, 0x731AD028u, 0x731AD028u },
    { 0xEC5F46EFu, 0xEC5F46EFu, 0xEC5F46EFu },
    { 0x718AD96Cu, 0x718AD96Cu, 0x718AD96Cu },
    { 0x617AAEF1u, 0x617AAEF1u, 0x617AAEF1u },
    { 0x2EF9B12Eu, 0x2EF9B12Eu, 0x2EF9B12Eu },
    { 0x62EB75D6u, 0x62EB75D6u, 0x62EB75D6u },
    { 0xDA0F75BEu, 0xDA0F75BEu, 0xDA0F75BEu },
    { 0xDCA45808u, 0xDCA45808u, 0xDCA45808u },
    { 0x75B0CC4Cu, 0x75B0CC4Cu, 0x75B0CC4Cu },
    { 0xC8572718u, 0xC8572718u, 0xC8572718u },
    { 0x42FB3E52u, 0x42FB3E52u, 0x42FB3E52u },
    { 0x460D9523u, 0x460D9523u, 0x460D9523u },
    { 0x9AAE8E1Fu, 0x9AAE8E1Fu, 0x9AAE8E1Fu },
    { 0x5F73E085u, 0x5F73E085u, 0x5F73E085u },
    { 0x5574C5B3u, 0x5574C5B3u, 0x5574C5B3u },
    { 0x8D99EC8Cu, 0x8D99EC8Cu, 0x8D99EC8Cu },
    { 0xE156F8D2u, 0xE156F8D2u, 0xE156F8D2u },
    { 0xF0F6912Fu, 0xF0F6912Fu, 0xF0F6912Fu },
    { 0x15C96A69u, 0x15C96A69u, 0x15C96A69u },
    { 0x1B2ED7FEu, 0x1B2ED7FEu, 0x1B2ED7FEu },
    { 0xE7A6E531u, 0xE7A6E531u, 0xE7A6E531u },
    { 0xC1A9B9F1u, 0xC1A9B9F1u, 0xC1A9B9F1u },
    { 0x00000000u, 0x00000000u, 0x00000000u },
};

// 0x1402406d0 is SShipAreaFlags::BitMask (ShipType.cpp)

// FUNCTION: DK4HD 0x140240720
CSound::CSound()
    : m_sInitParam(NULL, 0, 1, 0xA00000, 0x200000, 0x1400000, 0, 0, 0, NULL, 0, 2, NULL) {
    m_dwBgmGroup = 1;
    m_dwSeGroup = 2;
    m_dwEnvGroup = 3;
    m_pBgmStream = NULL;
    m_pBgmBank = NULL;
    m_pSfxStream = NULL;
    m_pSfxBank = NULL;
    m_pSoundSys = NULL;
    m_nBgmPauseCount = 0;
    m_nCurBgm = 0x1B;
    m_nNextBgm = 0x1B;
    m_nUnk50 = 0x69;
    m_nUnk54 = 0;
    m_sBgmVol.Init();
    m_sSeVol.Init();
}

// FUNCTION: DK4HD 0x140240930
CSound::~CSound() {
}

// FUNCTION: DK4HD 0x140240940
ktgl_bool CKtSoundSystem::CreateGroup(int nMaxSounds, uint32_t* pOutGroupId) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->CreateGroup(nMaxSounds, pOutGroupId) == 0;
}

// FUNCTION: DK4HD 0x1402409e0
ktgl_bool CKtSoundSystem::GetGlobalConfig(void* pOutConfig) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->GetGlobalConfig(pOutConfig) == 0;
}

// FUNCTION: DK4HD 0x140240a70
ktgl_bool CKtSoundSystem::GetGroupSound(int nIndex, uint32_t* pOutHandle, SKtsl2SoundStatus* pOutStatus) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->GetGroupSound(nIndex, pOutHandle, &pOutStatus->m_raw) == 0;
}

// FUNCTION: DK4HD 0x140240b30
int CSound::GetBgmVolume(int nScale) {
    if (nScale > 0) {
        return (m_sBgmVol.m_nVolume * nScale) / 10000;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140240b70
int CSound::GetSeVolume(int nScale) {
    if (nScale > 0) {
        return (m_sSeVol.m_nVolume * nScale) / 10000;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140240bb0
int CSound::GetUnkBB0(void* pA, void* pB, void* pC) {
    int nRet = 0;
    return nRet;
}

// FUNCTION: DK4HD 0x140240c00
ktgl_bool CKtSoundSystem::GetSoundStatus(uint32_t hSound, SKtsl2SoundStatus* pOutStatus) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->GetSoundStatus(hSound, &pOutStatus->m_raw) == 0;
}

// FUNCTION: DK4HD 0x140240cc0
void SSeChannel::Init() {
    m_hSound = 0;
    m_nWaveId = 0x69;
}

// FUNCTION: DK4HD 0x140240cf0
ktgl_bool CSound::InitBank(
    const char* pszBgmAsbin,
    const char* pszBgmStbin,
    const char* pszSfxAsbin,
    const char* pszSfxStbin) {
    if (!m_pSoundSys) {
        return 1;
    }
    KtFsFileReader sfis;
    if ((ktgl_bool)sfis.Open(ConvertFileName(pszBgmAsbin), 0, 2, NULL)) {
        m_pBgmBank = (CKtSoundBank*)((KtSoundSystem*)m_pSoundSys)->LoadBankFromFile(&sfis, NULL);
        if (m_pBgmBank) {
            if (!(ktgl_bool)((KtSoundSystem*)m_pSoundSys)->ActivateBank((KtSoundBank*)m_pBgmBank)) {
                if (m_pBgmBank) {
                    ((CKtglTexture*)m_pBgmBank)->Release();
                    m_pBgmBank = NULL;
                }
            }
        }
        sfis.KtFsFileReader::Close();
    }
    if (m_pBgmBank) {
        m_pBgmStream = (CKtSoundStream*)((KtSoundSystem*)m_pSoundSys)->OpenStreamFromFile(ConvertFileName(pszBgmStbin), 1, NULL, NULL);
        if (m_pBgmStream) {
            if (!(ktgl_bool)((KtSoundSystem*)m_pSoundSys)->BindStreamToBank((KtSoundBank*)m_pBgmBank, (KtSoundStream*)m_pBgmStream)) {
                if (m_pBgmStream) {
                    ((CKtglRefObject*)m_pBgmStream)->Release();
                    m_pBgmStream = NULL;
                }
            }
        }
    }
    if ((ktgl_bool)sfis.Open(ConvertFileName(pszSfxAsbin), 0, 2, NULL)) {
        m_pSfxBank = (CKtSoundBank*)((KtSoundSystem*)m_pSoundSys)->LoadBankFromFile(&sfis, NULL);
        if (m_pSfxBank) {
            if (!(ktgl_bool)((KtSoundSystem*)m_pSoundSys)->ActivateBank((KtSoundBank*)m_pSfxBank)) {
                if (m_pSfxBank) {
                    ((CKtglTexture*)m_pSfxBank)->Release();
                    m_pSfxBank = NULL;
                }
            }
        }
        sfis.KtFsFileReader::Close();
    }
    if (m_pSfxBank) {
        m_pSfxStream = (CKtSoundStream*)((KtSoundSystem*)m_pSoundSys)->OpenStreamFromFile(ConvertFileName(pszSfxStbin), 1, NULL, NULL);
        if (m_pSfxStream) {
            if (!(ktgl_bool)((KtSoundSystem*)m_pSoundSys)->BindStreamToBank((KtSoundBank*)m_pSfxBank, (KtSoundStream*)m_pSfxStream)) {
                if (m_pSfxStream) {
                    ((CKtglRefObject*)m_pSfxStream)->Release();
                    m_pSfxStream = NULL;
                }
            }
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x140241120
int CSound::Init(const SKtSoundInitParam* pParam, const char* pszGlobalConfig) {
    KtSound_Wrapper303B10();
    m_sInitParam = *pParam;
    m_sInitParam.m_dwHeapSize0 = 0xA00000;
    m_sInitParam.m_dwHeapSize1 = 0xA00000;
    m_sInitParam.m_dwHeapSize2 = 0xA00000;
    m_pSoundSys = (CKtSoundSystem*)KtSoundSystem::Create(0, (const KtSoundInitParam*)&m_sInitParam, NULL, NULL);
    if (!m_pSoundSys) {
        return 0;
    }
    KtFsFileReader sfis;
    if ((ktgl_bool)sfis.Open(ConvertFileName(pszGlobalConfig), 0, 2, NULL)) {
        if (!(ktgl_bool)((KtSoundSystem*)m_pSoundSys)->InitFromGlobalConfigFile(&sfis, NULL)) {
            sfis.KtFsFileReader::Close();
            return 0;
        } else {
            m_pSoundSys->GetGlobalConfig(&m_sGlobalConfig);
        }
        sfis.KtFsFileReader::Close();
    }
    m_pSoundSys->CreateGroup(1, &m_dwBgmGroup);
    m_pSoundSys->CreateGroup(10, &m_dwSeGroup);
    m_pSoundSys->CreateGroup(2, &m_dwEnvGroup);
    for (int i = 0; i < 8; ++i) {
        m_aSeChan[i].Init();
    }
    InitBank("res/bgm.ktsl2asbin", "res/bgm.ktsl2stbin", "res/SFX.ktsl2asbin", "res/SFX.ktsl2stbin");
    return 0;
}

// FUNCTION: DK4HD 0x140241440
void SSoundVolumeSlot::Init() {
    m_nVolume = 10000;
    m_nUnk04 = 0;
}

// FUNCTION: DK4HD 0x140241470
int CSound::IsUnk1470() {
    return 0;
}

// FUNCTION: DK4HD 0x140241480
BOOL IsEnvWave(int nWaveId) {
    if (nWaveId >= 0x3A) {
        switch (nWaveId) {
        case 0x47:
        case 0x4C:
            return 0;
        default:
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402414e0
int CSound::GetUnk54() {
    return m_nUnk54;
}

// FUNCTION: DK4HD 0x140241500
BOOL CSound::IsBgmPlaying() {
    return IsBgmPlayingInternal();
}

// FUNCTION: DK4HD 0x140241540
BOOL CSound::IsSePlaying(int nSeId) {
    return IsWavePlaying(nSeId);
}

// FUNCTION: DK4HD 0x140241590
ktgl_bool CSound::IsSoundHandlePlaying(uint32_t hSound) {
    SKtsl2SoundStatus SoundStatus;
    if (m_pSoundSys->GetSoundStatus(hSound, &SoundStatus)) {
        return (ktgl_bool)(SoundStatus.m_dwFlags & 2);
    }
    return 0;
}

// FUNCTION: DK4HD 0x140241630
ktgl_bool CSound::IsAnySePlaying() {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        for (int i = 0; i < 8; ++i) {
            SSeChannel* pChan = &m_aSeChan[i];
            if (pChan->m_hSound != 0) {
                SKtsl2SoundStatus SoundStatus;
                if (m_pSoundSys->GetSoundStatus(m_aSeChan[i].m_hSound, &SoundStatus)) {
                    if (SoundStatus.m_dwFlags & 2) {
                        bRet = 1;
                    }
                }
            }
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140241750
ktgl_bool CSound::IsAnyNonLoopSePlaying() {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        for (int i = 0; i < 8; ++i) {
            SSeChannel* pChan = &m_aSeChan[i];
            if (pChan->m_hSound != 0) {
                if (pChan->m_nWaveId != m_nUnk50) {
                    SKtsl2SoundStatus SoundStatus;
                    if (m_pSoundSys->GetSoundStatus(m_aSeChan[i].m_hSound, &SoundStatus)) {
                        if (SoundStatus.m_dwFlags & 2) {
                            bRet = 1;
                        }
                    }
                }
            }
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140241890
ktgl_bool CSound::IsWavePlaying(int nSeId) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        nSeId += 0x1A;
        for (int i = 0; i < 8; ++i) {
            if (m_aSeChan[i].m_nWaveId == nSeId && m_aSeChan[i].m_hSound != 0) {
                SKtsl2SoundStatus SoundStatus;
                if (m_pSoundSys->GetSoundStatus(m_aSeChan[i].m_hSound, &SoundStatus)) {
                    if (SoundStatus.m_dwFlags & 2) {
                        bRet = 1;
                    }
                }
            }
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1402419e0
int CSound::IsUnk19E0() {
    return 0;
}

// FUNCTION: DK4HD 0x1402419f0
ktgl_bool CSound::PauseBgmInternal(float fFadeSec) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        bRet = m_pSoundSys->PauseGroup(m_dwBgmGroup, fFadeSec);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140241a70
int CSound::PauseBgm() {
    ++m_nBgmPauseCount;
    if (m_nBgmPauseCount == 1) {
        PauseBgmInternal(0.0f);
    }
    return 0;
}

// FUNCTION: DK4HD 0x140241ae0
ktgl_bool CKtSoundSystem::PauseGroup(uint32_t dwGroupId, float fFadeSec) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->PauseGroup(dwGroupId, fFadeSec) == 0;
}

// FUNCTION: DK4HD 0x140241b80
ktgl_bool CSound::PauseEnvInternal(float fFadeSec) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        bRet = m_pSoundSys->PauseGroup(m_dwEnvGroup, fFadeSec);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140241c00
void CSound::PauseEnv() {
    PauseEnvInternal(0.0f);
}

// FUNCTION: DK4HD 0x140241c40
ktgl_bool CSound::PauseSeInternal(float fFadeSec) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        bRet = m_pSoundSys->PauseGroup(m_dwSeGroup, fFadeSec);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140241cc0
void CSound::PlayBgm(int nBgmId, int bForce, int bLoop, float fStartPos) {
    if (bForce || m_nCurBgm != nBgmId) {
        StopBgm(0);
        if (g_SystemData.IsBgmEnable()) {
            PlayBgmInternal(nBgmId, (uint8_t)bLoop, fStartPos);
        }
        m_nCurBgm = nBgmId;
    }
    SetBgmVolume();
}

// FUNCTION: DK4HD 0x140241d80
void CSound::PlaySe(int nSeId, int nType, int nUnk, float fStartPos) {
    if (nType != 1 && !g_SystemData.IsSeEnable()) {
        return;
    } else if (nType == 1 && !g_SystemData.IsBgmEnable()) {
        return;
    }
    PlaySeInternal(nSeId, nType, fStartPos);
    if (nType == 1) {
        SetEnvVolume();
    } else {
        SetSeVolume();
    }
}

// FUNCTION: DK4HD 0x140241e50
ktgl_bool CSound::PlayBgmInternal(int nBgmId, uint8_t bLoop, float fStartPos) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        SKtsl2PlayParams Params;
        memset(&Params, 0, sizeof(Params));
        Params.m_dwFlags = 0x20;
        Params.m_dwSoundId = c_anSoundHashTable[nBgmId][2];
        Params.m_dwUnk08 = 1;
        Params.m_fStartPos = fStartPos;
        Params.m_fFadeIn = 0.1f;
        Params.m_fUnk14 = 0.0f;
        Params.m_fUnk18 = 0.0f;
        Params.m_fUnk1C = 0.0f;
        Params.m_nUnk20 = 0;
        Params.m_nUnk24 = 0;
        Params.m_dwGroupId = m_dwBgmGroup;
        Params.m_pUnk30 = NULL;
        Params.m_fUnk58 = 1.0f;
        bRet = m_pSoundSys->PlaySound(&Params, NULL);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140241ff0
ktgl_bool CSound::PlaySeInternal(int nSeId, int nType, float fStartPos) {
    nSeId += 0x1A;
    if (m_pSoundSys) {
        int nSlot = -1;
        if (nSlot == -1) {
            for (int i = 0; i < 8; ++i) {
                if (m_aSeChan[i].m_nWaveId == nSeId) {
                    SKtsl2SoundStatus SoundStatus;
                    if (m_pSoundSys->GetSoundStatus(m_aSeChan[i].m_hSound, &SoundStatus)) {
                        if (GetUnk54() && (SoundStatus.m_dwFlags & 2) && m_nUnk50 != 0x69) {
                            return 0;
                        } else {
                            nSlot = i;
                            m_pSoundSys->StopSound(m_aSeChan[nSlot].m_hSound, 0, 0.0f);
                            m_pSoundSys->ReleaseSound(m_aSeChan[nSlot].m_hSound, 0);
                            m_aSeChan[nSlot].Init();
                            break;
                        }
                    }
                }
            }
        }
        if (nSlot == -1) {
            for (int i = 0; i < 8; ++i) {
                if (m_aSeChan[i].m_hSound == 0) {
                    nSlot = i;
                    m_aSeChan[nSlot].Init();
                    break;
                }
            }
        }
        if (nSlot == -1) {
            int nLoopSlot = -1;
            for (int i = 0; i < 8; ++i) {
                SKtsl2SoundStatus SoundStatus;
                if (m_pSoundSys->GetSoundStatus(m_aSeChan[i].m_hSound, &SoundStatus)) {
                    if (!(SoundStatus.m_dwFlags & 2)) {
                        nSlot = i;
                        break;
                    } else if (m_aSeChan[i].m_nWaveId == m_nUnk50 && m_nUnk50 != 0x69) {
                        nLoopSlot = i;
                    }
                }
            }
            while (nSlot == -1 || nSlot == nLoopSlot) {
                nSlot = GetCrtRandMod(7);
            }
            m_pSoundSys->StopSound(m_aSeChan[nSlot].m_hSound, 0, 0.0f);
            m_pSoundSys->ReleaseSound(m_aSeChan[nSlot].m_hSound, 0);
            m_aSeChan[nSlot].Init();
        }

        SKtsl2PlayParams Params;
        memset(&Params, 0, sizeof(Params));
        Params.m_dwFlags = 0x20;
        Params.m_dwSoundId = c_anSoundHashTable[nSeId][nType];
        Params.m_dwUnk08 = 1;
        Params.m_fStartPos = fStartPos;
        Params.m_fFadeIn = 0.1f;
        Params.m_fUnk14 = 0.0f;
        Params.m_fUnk18 = 0.0f;
        Params.m_fUnk1C = 0.0f;
        Params.m_nUnk20 = 0;
        if (nType == 1) {
            Params.m_dwGroupId = m_dwEnvGroup;
        } else {
            Params.m_dwGroupId = m_dwSeGroup;
        }
        Params.m_fUnk58 = 0.0f;
        ktgl_bool bRet = m_pSoundSys->PlaySound(&Params, &m_aSeChan[nSlot].m_hSound);
        if (bRet) {
            m_aSeChan[nSlot].m_nWaveId = nSeId;
        }
        return bRet;
    } else {
        return 0;
    }
}

// FUNCTION: DK4HD 0x140242620
ktgl_bool CKtSoundSystem::PlaySound(const SKtsl2PlayParams* pParams, uint32_t* pOutHandle) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->PlaySound(&pParams->m_raw, pOutHandle) == 0;
}

// FUNCTION: DK4HD 0x1402426e0
ktgl_bool CKtSoundSystem::ReleaseSound(uint32_t hSound, uint8_t bFlag) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->ReleaseSound(hSound, bFlag) == 0;
}

// FUNCTION: DK4HD 0x140242780
void CSound::Reload() {
    if (m_pSoundSys) {
        int nIndex = 0;
        uint32_t hSound = 0;
        SKtsl2SoundStatus SoundStatus;
        int eBgm = 0x1B;
        float fPosBgm = 0.0f;
        int eWave[8];
        float fPosWave[8];
        m_pSoundSys->GetGroupSound(nIndex, &hSound, &SoundStatus);
        if (SoundStatus.m_dwFlags & 2) {
            eBgm = GetCurrentBgm();
            fPosBgm = SoundStatus.m_fPlayTime / SoundStatus.m_fTotalTime;
        }

        for (int i = 0; i < 8; ++i) {
            m_pSoundSys->GetSoundStatus(m_aSeChan[i].m_hSound, &SoundStatus);
            if (SoundStatus.m_dwFlags & 2) {
                eWave[i] = m_aSeChan[i].m_nWaveId;
                fPosWave[i] = SoundStatus.m_fPlayTime / SoundStatus.m_fTotalTime;
            } else {
                eWave[i] = 0x4F;
                fPosWave[i] = 0.0f;
            }
        }

        Terminate();
        Init(&m_sInitParam, "res/GlobalConfig.ktsl2gcbin");

        if (eBgm != 0x1B) {
            PlayBgm(eBgm, 1, 1, fPosBgm);
        }
        for (int i = 0; i < 8; ++i) {
            PlaySe(eWave[i], 2, 1, fPosWave[i]);
        }
    }
}

// FUNCTION: DK4HD 0x140242ad0
ktgl_bool CSound::ResumeBgmInternal(float fFadeSec) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        bRet = m_pSoundSys->ResumeGroup(m_dwBgmGroup, fFadeSec);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140242b50
int CSound::ResumeBgm() {
    --m_nBgmPauseCount;
    if (m_nBgmPauseCount == 0) {
        ResumeBgmInternal(0.0f);
    }
    return 0;
}

// FUNCTION: DK4HD 0x140242bc0
ktgl_bool CKtSoundSystem::ResumeGroup(uint32_t dwGroupId, float fFadeSec) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->ResumeGroup(dwGroupId, fFadeSec) == 0;
}

// FUNCTION: DK4HD 0x140242c60
ktgl_bool CSound::ResumeEnvInternal(float fFadeSec) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        bRet = m_pSoundSys->ResumeGroup(m_dwEnvGroup, fFadeSec);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140242ce0
void CSound::ResumeEnv() {
    ResumeEnvInternal(0.0f);
}

// FUNCTION: DK4HD 0x140242d20
ktgl_bool CSound::ResumeSeInternal(float fFadeSec) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        bRet = m_pSoundSys->ResumeGroup(m_dwSeGroup, fFadeSec);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140242da0
void CSound::SetBgmVolume() {
    if (m_pSoundSys && g_SystemData.IsBgmEnable()) {
        float fMax = 9.0f;
        float fVol = (float)g_SystemData.GetBgmVolume() + 2.0f;
        m_pSoundSys->SetGroupVolume(m_dwBgmGroup, fVol / fMax, 0.0f);
    }
}

// FUNCTION: DK4HD 0x140242e60
ktgl_bool CKtSoundSystem::SetGroupVolume(uint32_t dwGroupId, float fVol, float fFadeSec) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->SetGroupVolume(dwGroupId, fVol, fFadeSec) == 0;
}

// FUNCTION: DK4HD 0x140242f10
void CSound::SetEnvVolume() {
    if (m_pSoundSys && g_SystemData.IsBgmEnable()) {
        float fMax = 9.0f;
        float fVol = (float)g_SystemData.GetBgmVolume() + 2.0f;
        m_pSoundSys->SetGroupVolume(m_dwEnvGroup, fVol / fMax, 0.0f);
    }
}

// FUNCTION: DK4HD 0x140242fd0
void CSound::SetSeVolume() {
    if (m_pSoundSys && g_SystemData.IsSeEnable()) {
        float fMax = 9.0f;
        float fVol = (float)g_SystemData.GetSeVolume() + 2.0f;
        m_pSoundSys->SetGroupVolume(m_dwSeGroup, fVol / fMax, 0.0f);
    }
}

// FUNCTION: DK4HD 0x140243090
void CSound::StopBgm(int nFadeMs) {
    StopBgmInternal((float)nFadeMs);
    m_nCurBgm = 0x1B;
    m_nNextBgm = 0x1B;
}

// FUNCTION: DK4HD 0x140243100
void CSound::StopSe(int nSeId, int nFadeMs) {
    StopSeInternal(nSeId, (float)nFadeMs);
}

// FUNCTION: DK4HD 0x140243160
ktgl_bool CSound::StopEnvInternal(float fFadeMs) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        if (fFadeMs != 0.0f) {
            bRet = m_pSoundSys->StopGroup(m_dwEnvGroup, 2, fFadeMs / 1000.0f);
        } else {
            bRet = m_pSoundSys->StopGroup(m_dwEnvGroup, 0, 0.0f);
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140243240
ktgl_bool CSound::StopAllSeInternal(float fFadeMs) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        if (fFadeMs != 0.0f) {
            bRet = m_pSoundSys->StopGroup(m_dwSeGroup, 2, fFadeMs / 1000.0f);
        } else {
            bRet = m_pSoundSys->StopGroup(m_dwSeGroup, 0, 0.0f);
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140243320
void CSound::StopAllSe() {
    StopAllSeInternal(0.0f);
}

// FUNCTION: DK4HD 0x140243360
ktgl_bool CSound::StopBgmInternal(float fFadeMs) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        if (fFadeMs != 0.0f) {
            bRet = m_pSoundSys->StopGroup(m_dwBgmGroup, 2, fFadeMs / 1000.0f);
        } else {
            bRet = m_pSoundSys->StopGroup(m_dwBgmGroup, 0, 0.0f);
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140243440
ktgl_bool CKtSoundSystem::StopGroup(uint32_t dwGroupId, int nMode, float fFadeSec) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->StopGroup(dwGroupId, nMode, fFadeSec) == 0;
}

// FUNCTION: DK4HD 0x1402434f0
void CSound::StopEnv() {
    StopEnvInternal(0.0f);
}

// FUNCTION: DK4HD 0x140243530
ktgl_bool CSound::StopSeInternal(int nSeId, float fFadeMs) {
    ktgl_bool bRet = 0;
    if (m_pSoundSys) {
        nSeId += 0x1A;
        for (int i = 0; i < 8; ++i) {
            SSeChannel* pChan = &m_aSeChan[i];
            if (pChan->m_hSound != 0 && pChan->m_nWaveId == nSeId) {
                if (fFadeMs != 0.0f) {
                    bRet = m_pSoundSys->StopSound(pChan->m_hSound, 2, fFadeMs / 1000.0f);
                } else {
                    bRet = m_pSoundSys->StopSound(pChan->m_hSound, 0, 0.0f);
                }
                m_pSoundSys->ReleaseSound(pChan->m_hSound, 0);
                pChan->Init();
            }
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1402436b0
ktgl_bool CKtSoundSystem::StopSound(uint32_t hSound, int nMode, float fFadeSec) {
    if (!m_pEngine) {
        return 0;
    }
    return m_pEngine->StopSound(hSound, nMode, fFadeSec) == 0;
}

// FUNCTION: DK4HD 0x140243760
void CSound::Terminate() {
    StopBgmInternal(0.0f);
    StopAllSeInternal(0.0f);
    StopEnvInternal(0.0f);
    if (m_pBgmStream) {
        ((CKtglRefObject*)m_pBgmStream)->Release();
        m_pBgmStream = NULL;
    }
    if (m_pBgmBank) {
        ((CKtglTexture*)m_pBgmBank)->Release();
        m_pBgmBank = NULL;
    }
    if (m_pSfxStream) {
        ((CKtglRefObject*)m_pSfxStream)->Release();
        m_pSfxStream = NULL;
    }
    if (m_pSfxBank) {
        ((CKtglTexture*)m_pSfxBank)->Release();
        m_pSfxBank = NULL;
    }
    for (int i = 0; i < 8; ++i) {
        m_pSoundSys->ReleaseSound(m_aSeChan[i].m_hSound, 0);
        m_aSeChan[i].Init();
    }
    if (m_pSoundSys) {
        if (m_pSoundSys) {
            ((CKtglRefObject*)m_pSoundSys)->Release();
            m_pSoundSys = NULL;
        }
    }
    KtSoundGlobalTerm();
}

// FUNCTION: DK4HD 0x140243950
void CSound::Update() {
}

// FUNCTION: DK4HD 0x140243960
ktgl_bool CSound::IsBgmPlayingInternal() {
    if (m_pSoundSys) {
        int nIndex = 0;
        uint32_t hSound = 0;
        SKtsl2SoundStatus SoundStatus;
        m_pSoundSys->GetGroupSound(nIndex, &hSound, &SoundStatus);
        return (ktgl_bool)(SoundStatus.m_dwFlags & 2);
    }
    return 0;
}
