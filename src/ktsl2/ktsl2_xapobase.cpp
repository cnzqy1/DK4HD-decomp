#include "ktsl2_codec_buffers.h"
#include <string.h>

// ============================================================================
// CXAPOBase / CXAPOParametersBase (0x14044c520 .. 0x14044d48f)
// ============================================================================

struct Xma1StreamFormat {
    uint32_t pad0;
    uint32_t pad4;
    uint32_t pad8;
    uint32_t padC;
    uint8_t pad10;
    uint8_t pad11;
    uint8_t pad12;
    uint8_t pad13;
};

static const uint16_t s_adpcmCoef1[7] = { 256, 512, 0, 192, 240, 460, 392 };
static const uint16_t s_adpcmCoef2[7] = { 0, 0xFF00, 0, 64, 0, 0xFF30, 0xFF18 };

static GUID s_ksSubtypePcm = { 0x00000001, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 } };
static uint32_t s_channelMasks[9] = {
    0,
    SPEAKER_FRONT_CENTER,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_LOW_FREQUENCY,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_LOW_FREQUENCY | SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_FRONT_CENTER | SPEAKER_LOW_FREQUENCY | SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_FRONT_CENTER | SPEAKER_LOW_FREQUENCY | SPEAKER_BACK_CENTER | SPEAKER_SIDE_LEFT | SPEAKER_SIDE_RIGHT,
    SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT | SPEAKER_FRONT_CENTER | SPEAKER_LOW_FREQUENCY | SPEAKER_BACK_LEFT | SPEAKER_BACK_RIGHT | SPEAKER_SIDE_LEFT | SPEAKER_SIDE_RIGHT,
};

static __forceinline GUID MakeSubFormatGuid(WORD tag) {
    GUID g;
    g.Data1 = tag;
    *(uint32_t*)&g.Data2 = *(const uint32_t*)&s_ksSubtypePcm.Data2;
    *(uint32_t*)&g.Data4[0] = *(const uint32_t*)&s_ksSubtypePcm.Data4[0];
    *(uint32_t*)&g.Data4[4] = *(const uint32_t*)&s_ksSubtypePcm.Data4[4];
    return g;
}

// FUNCTION: KTSL2 0x14044ca40
static BOOL IsValidADPCMFormat(const WAVEFORMATEX* pFormat) {
    const ADPCMWAVEFORMAT* pAdpcm = (const ADPCMWAVEFORMAT*)pFormat;
    BOOL valid = TRUE;
    UINT32 nChannels = pFormat->nChannels;
    if (nChannels == 0) {
        valid = FALSE;
    }
    if (nChannels > 2) {
        valid = FALSE;
    }
    if (pFormat->wBitsPerSample != 4) {
        valid = FALSE;
    }
    if (pFormat->cbSize != 32) {
        valid = FALSE;
    }
    if (valid) {
        if (pAdpcm->wNumCoef != 7) {
            valid = FALSE;
        } else {
            for (int i = 0; i < 7; ++i) {
                if (pAdpcm->aCoef[i].iCoef1 != s_adpcmCoef1[i]) {
                    valid = FALSE;
                }
                if (pAdpcm->aCoef[i].iCoef2 != s_adpcmCoef2[i]) {
                    valid = FALSE;
                }
            }
        }
        int calcSamples = (((int)pFormat->nBlockAlign - 7 * (int)nChannels) * 8) / (4 * (int)nChannels) + 2;
        if ((int)pAdpcm->wSamplesPerBlock != calcSamples) {
            valid = FALSE;
        }
        if (pAdpcm->wSamplesPerBlock == 0) {
            valid = FALSE;
        }
    }
    return valid;
}

// FUNCTION: KTSL2 0x14044cb80
static BOOL IsValidPCMFormat(const WAVEFORMATEX* pFormat) {
    BOOL valid = TRUE;
    switch (pFormat->wBitsPerSample) {
    case 8:
    case 16:
    case 24:
    case 32:
        break;
    default:
        valid = FALSE;
        break;
    }
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
        const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
        WORD validBits = pExt->Samples.wValidBitsPerSample;
        switch (validBits) {
        case 0:
        case 8:
        case 16:
        case 20:
        case 24:
        case 32:
            break;
        default:
            valid = FALSE;
            break;
        }
        if (validBits > pFormat->wBitsPerSample) {
            valid = FALSE;
        }
    }
    if ((int)(pFormat->nChannels * pFormat->wBitsPerSample) / 8 != (int)pFormat->nBlockAlign) {
        valid = FALSE;
    }
    if (pFormat->nSamplesPerSec * pFormat->nBlockAlign != pFormat->nAvgBytesPerSec) {
        valid = FALSE;
    }
    return valid;
}

static inline WORD GetFormatTag(const WAVEFORMATEX* pFormat) {
    if (pFormat->wFormatTag != WAVE_FORMAT_EXTENSIBLE) {
        return pFormat->wFormatTag;
    }
    const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
    if (memcmp(&pExt->SubFormat, &s_ksSubtypePcm, sizeof(GUID)) == 0) {
        return WAVE_FORMAT_PCM;
    }
    return (WORD)pExt->SubFormat.Data1;
}

static __forceinline BOOL IsValidFloatWaveFormat(const WAVEFORMATEX* pFormat) {
    BOOL ok = (pFormat->wBitsPerSample == 32);
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
        const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
        UINT32 validBits = pExt->Samples.wValidBitsPerSample;
        if (validBits != 0 && validBits != 32) {
            ok = FALSE;
        }
    }
    if ((int)(pFormat->nChannels * pFormat->wBitsPerSample) / 8 != (int)pFormat->nBlockAlign) {
        ok = FALSE;
    }
    if (pFormat->nSamplesPerSec * pFormat->nBlockAlign != pFormat->nAvgBytesPerSec) {
        ok = FALSE;
    }
    return ok;
}

static __forceinline BOOL IsValidXWMAWaveFormat(const WAVEFORMATEX* pFormat) {
    BOOL ok = (pFormat->wBitsPerSample == 16);
    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
        const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
        if (pExt->Samples.wValidBitsPerSample != 16) {
            ok = FALSE;
        }
    }
    if (pFormat->nBlockAlign != 0) {
        ok = FALSE;
    }
    if (pFormat->nAvgBytesPerSec != 0) {
        ok = FALSE;
    }
    return ok;
}

static __forceinline BOOL IsValidExtensibleWaveFormat(const WAVEFORMATEX* pFormat) {
    if (pFormat->cbSize < 22) {
        return FALSE;
    }
    const WAVEFORMATEXTENSIBLE* pExt = (const WAVEFORMATEXTENSIBLE*)pFormat;
    DWORD mask = pExt->dwChannelMask;
    if (mask != 0) {
        WORD count = 0;
        while (mask != 0) {
            ++count;
            mask &= (mask - 1);
        }
        if (count != pFormat->nChannels) {
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: KTSL2 0x14044cc80
static BOOL IsValidFormat(const WAVEFORMATEX* pFormat) {
    BOOL valid = TRUE;
    if (pFormat->wFormatTag != 0x165) {
        valid = (pFormat->nChannels != 0);
        if (pFormat->nSamplesPerSec == 0) {
            valid = FALSE;
        }
    }

    switch (GetFormatTag(pFormat)) {
    case WAVE_FORMAT_PCM:
        if (!IsValidPCMFormat(pFormat)) {
            valid = FALSE;
        }
        break;
    case WAVE_FORMAT_ADPCM:
        if (!IsValidADPCMFormat(pFormat)) {
            valid = FALSE;
        }
        break;
    case WAVE_FORMAT_IEEE_FLOAT:
        if (!IsValidFloatWaveFormat(pFormat)) {
            valid = FALSE;
        }
        break;
    case WAVE_FORMAT_WMAUDIO2:
    case WAVE_FORMAT_WMAUDIO3:
        if (!IsValidXWMAWaveFormat(pFormat)) {
            valid = FALSE;
        }
        break;
    default:
        break;
    }

    if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
        if (!IsValidExtensibleWaveFormat(pFormat)) {
            valid = FALSE;
        }
    }

    return valid;
}

// FUNCTION: KTSL2 0x14044d280
static WAVEFORMATEX* AllocateWaveFormatExtensibleCopy(const WAVEFORMATEX* pFormat) {
    UINT32 allocSize;
    if (pFormat->wFormatTag == 0x165) {
        allocSize = 32;
    } else if (pFormat->wFormatTag == WAVE_FORMAT_PCM) {
        allocSize = 18;
    } else {
        allocSize = pFormat->cbSize + sizeof(WAVEFORMATEX);
        if (allocSize < 4) {
            allocSize = 4;
        }
    }

    WAVEFORMATEXTENSIBLE* pCopy = (WAVEFORMATEXTENSIBLE*)CoTaskMemAlloc(allocSize);
    if (pCopy == NULL) {
        return NULL;
    }

    UINT32 copySize;
    if (pFormat->wFormatTag == 0x165) {
        copySize = 32;
    } else if (pFormat->wFormatTag == WAVE_FORMAT_PCM) {
        copySize = 16;
    } else {
        copySize = pFormat->cbSize + sizeof(WAVEFORMATEX);
    }

    memcpy(pCopy, pFormat, copySize);
    memset((uint8_t*)pCopy + copySize, 0, allocSize - copySize);

    if (pFormat->wFormatTag != WAVE_FORMAT_EXTENSIBLE) {
        pCopy->Samples.wValidBitsPerSample = pFormat->wBitsPerSample;
        DWORD mask = 0;
        if (pFormat->wFormatTag == 0x165) {
            UINT32 numStreams = *(const WORD*)((const uint8_t*)pFormat + 8);
            const Xma1StreamFormat* pStreams = (const Xma1StreamFormat*)((const uint8_t*)pFormat + 0x1e);
            for (UINT32 i = 0; i < numStreams; ++i) {
                const uint8_t* pStream = (const uint8_t*)&pStreams[i];
                mask |= (uint32_t)pStream[0] | (uint32_t)pStream[1];
            }
        } else if (pFormat->wFormatTag == 0x166 || pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
            mask = ((const WAVEFORMATEXTENSIBLE*)pFormat)->dwChannelMask;
        } else {
            UINT32 nChannels = pFormat->nChannels;
            switch (nChannels) {
            case 1:
                mask = SPEAKER_FRONT_CENTER;
                break;
            case 2:
                mask = SPEAKER_FRONT_LEFT | SPEAKER_FRONT_RIGHT;
                break;
            default:
                if (nChannels >= 1 && nChannels <= 8) {
                    mask = s_channelMasks[nChannels];
                }
                break;
            }
        }
        pCopy->dwChannelMask = mask;
        pCopy->Format.cbSize = 22;
        pCopy->Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
        GUID g;
        g.Data1 = pFormat->wFormatTag;
        *(uint32_t*)&g.Data2 = *(const uint32_t*)&s_ksSubtypePcm.Data2;
        *(uint32_t*)&g.Data4[0] = *(const uint32_t*)&s_ksSubtypePcm.Data4[0];
        *(uint32_t*)&g.Data4[4] = *(const uint32_t*)&s_ksSubtypePcm.Data4[4];
        pCopy->SubFormat = g;
    }
    return &pCopy->Format;
}

// FUNCTION: KTSL2 0x14044c520
CXAPOBase::CXAPOBase(const XAPO_REGISTRATION_PROPERTIES* pRegistrationProperties) {
    m_pRegistrationProperties = pRegistrationProperties;
    m_pfnMatrixMixFunction = NULL;
    m_pfl32MatrixCoefficients = NULL;
    m_nSrcFormatType = 7;
    m_fIsScalarMatrix = TRUE;
    m_fIsLocked = FALSE;
    m_lReferenceCount = 1;
}

// FUNCTION: KTSL2 0x14044c560
CXAPOParametersBase::CXAPOParametersBase(const XAPO_REGISTRATION_PROPERTIES* pRegistrationProperties, BYTE* pParameterBlocks, UINT32 uParameterBlockByteSize, BOOL fProducer)
    : CXAPOBase(pRegistrationProperties)
{
    m_pParameterBlocks = pParameterBlocks;
    m_pCurrentParameters = pParameterBlocks;
    m_pCurrentParametersInternal = NULL;
    m_uCurrentParametersIndex = 0;
    m_uParameterBlockByteSize = uParameterBlockByteSize;
    m_fNewerResultsReady = FALSE;
    m_fProducer = fProducer;
}

// FUNCTION: KTSL2 0x14044c5c0
CXAPOBase::~CXAPOBase() {
    if (m_pfl32MatrixCoefficients != NULL) {
        CoTaskMemFree(m_pfl32MatrixCoefficients);
        m_pfl32MatrixCoefficients = NULL;
    }
}

// FUNCTION: KTSL2 0x14044c5f0
CXAPOParametersBase::~CXAPOParametersBase() {
}

// FUNCTION: KTSL2 0x14044c620
BYTE* CXAPOParametersBase::BeginProcess() {
    if (m_fProducer) {
        m_pCurrentParametersInternal = (BYTE*)InterlockedExchangePointer((PVOID*)&m_pCurrentParameters, (PVOID)-1);
        return m_pCurrentParametersInternal;
    }
    if (m_pCurrentParametersInternal != NULL) {
        MemoryBarrier();
        m_pCurrentParameters = m_pCurrentParametersInternal;
        m_fNewerResultsReady = TRUE;
        m_pCurrentParametersInternal = NULL;
    }
    return m_pParameterBlocks + m_uParameterBlockByteSize * 2;
}

// FUNCTION: KTSL2 0x14044c670
void CXAPOParametersBase::EndProcess() {
    if (m_fProducer) {
        MemoryBarrier();
        m_pCurrentParameters = m_pCurrentParametersInternal;
        m_fNewerResultsReady = TRUE;
        m_pCurrentParametersInternal = NULL;
    }
}

// FUNCTION: KTSL2 0x14044c6a0
void STDMETHODCALLTYPE CXAPOParametersBase::GetParameters(void* pParameters, UINT32 ParameterByteSize) {
    if (m_fNewerResultsReady) {
        BYTE* pOld;
        do {
            BYTE* pCur = m_pParameterBlocks + m_uCurrentParametersIndex * m_uParameterBlockByteSize;
            BYTE* pNew = m_pParameterBlocks + (m_uCurrentParametersIndex ^ 1) * m_uParameterBlockByteSize;
            pOld = (BYTE*)InterlockedCompareExchangePointer((PVOID*)&m_pCurrentParameters, pNew, pCur);
            if (pOld == (BYTE*)-1) {
                YieldProcessor();
            }
        } while (pOld == (BYTE*)-1);
        m_uCurrentParametersIndex ^= 1;
        m_fNewerResultsReady = FALSE;
    }
    memcpy(pParameters, m_pParameterBlocks + (m_uCurrentParametersIndex ^ 1) * m_uParameterBlockByteSize, ParameterByteSize);
}

// FUNCTION: KTSL2 0x14044c720
HRESULT STDMETHODCALLTYPE CXAPOBase::GetRegistrationProperties(XAPO_REGISTRATION_PROPERTIES** ppRegistrationProperties) {
    HRESULT hr = S_OK;
    XAPO_REGISTRATION_PROPERTIES* p = (XAPO_REGISTRATION_PROPERTIES*)CoTaskMemAlloc(sizeof(XAPO_REGISTRATION_PROPERTIES));
    if (p == NULL) {
        hr = E_OUTOFMEMORY;
    } else {
        memcpy(p, m_pRegistrationProperties, sizeof(XAPO_REGISTRATION_PROPERTIES));
        *ppRegistrationProperties = p;
    }
    return hr;
}

// FUNCTION: KTSL2 0x14044c820
HRESULT STDMETHODCALLTYPE CXAPOBase::IsInputFormatSupported(const WAVEFORMATEX* pOutputFormat, const WAVEFORMATEX* pRequestedInputFormat, WAVEFORMATEX** ppSupportedInputFormat) {
    BOOL fOverwrite = FALSE;
    HRESULT hr = ValidateFormatDefault((WAVEFORMATEX*)pRequestedInputFormat, FALSE);
    if (FAILED(hr)) {
        hr = E_INVALIDARG;
    }
    if (SUCCEEDED(hr) && !IsValidFormat(pRequestedInputFormat)) {
        hr = E_INVALIDARG;
    }
    if (SUCCEEDED(hr)) {
        WAVEFORMATEX* pCopy = (WAVEFORMATEX*)pRequestedInputFormat;
        if (ppSupportedInputFormat != NULL) {
            pCopy = AllocateWaveFormatExtensibleCopy(pRequestedInputFormat);
            fOverwrite = TRUE;
            hr = (pCopy == NULL) ? E_OUTOFMEMORY : hr;
        }
        if (SUCCEEDED(hr)) {
            hr = ValidateFormatDefault(pCopy, fOverwrite);
            if (SUCCEEDED(hr)) {
                hr = ValidateFormatPair(pOutputFormat, pCopy, fOverwrite);
            }
        }
        if (FAILED(hr)) {
            if (fOverwrite && pCopy != NULL) {
                if (hr == XAPO_E_FORMAT_UNSUPPORTED) {
                    *ppSupportedInputFormat = pCopy;
                } else {
                    CoTaskMemFree(pCopy);
                }
            }
        } else if (fOverwrite) {
            CoTaskMemFree(pCopy);
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x14044c930
HRESULT STDMETHODCALLTYPE CXAPOBase::IsOutputFormatSupported(const WAVEFORMATEX* pInputFormat, const WAVEFORMATEX* pRequestedOutputFormat, WAVEFORMATEX** ppSupportedOutputFormat) {
    BOOL fOverwrite = FALSE;
    HRESULT hr = ValidateFormatDefault((WAVEFORMATEX*)pInputFormat, FALSE);
    if (FAILED(hr)) {
        hr = E_INVALIDARG;
    }
    if (SUCCEEDED(hr) && !IsValidFormat(pRequestedOutputFormat)) {
        hr = E_INVALIDARG;
    }
    if (SUCCEEDED(hr)) {
        WAVEFORMATEX* pCopy = (WAVEFORMATEX*)pRequestedOutputFormat;
        if (ppSupportedOutputFormat != NULL) {
            pCopy = AllocateWaveFormatExtensibleCopy(pRequestedOutputFormat);
            fOverwrite = TRUE;
            hr = (pCopy == NULL) ? E_OUTOFMEMORY : hr;
        }
        if (SUCCEEDED(hr)) {
            hr = ValidateFormatDefault(pCopy, fOverwrite);
            if (SUCCEEDED(hr)) {
                hr = ValidateFormatPair(pInputFormat, pCopy, fOverwrite);
            }
        }
        if (FAILED(hr)) {
            if (fOverwrite && pCopy != NULL) {
                if (hr == XAPO_E_FORMAT_UNSUPPORTED) {
                    *ppSupportedOutputFormat = pCopy;
                } else {
                    CoTaskMemFree(pCopy);
                }
            }
        } else if (fOverwrite) {
            CoTaskMemFree(pCopy);
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x14044ce90
HRESULT STDMETHODCALLTYPE CXAPOBase::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    (void)InputLockedParameterCount;
    (void)pInputLockedParameters;
    (void)OutputLockedParameterCount;
    (void)pOutputLockedParameters;
    if (m_pfl32MatrixCoefficients != NULL) {
        CoTaskMemFree(m_pfl32MatrixCoefficients);
        m_pfl32MatrixCoefficients = NULL;
    }
    m_pfnMatrixMixFunction = NULL;
    m_nSrcFormatType = 7;
    m_fIsScalarMatrix = TRUE;
    m_fIsLocked = TRUE;
    return S_OK;
}

// FUNCTION: KTSL2 0x14044cef0
BOOL CXAPOParametersBase::ParametersChanged() {
    return m_pCurrentParametersInternal != NULL;
}

// FUNCTION: KTSL2 0x14044cf10
void STDMETHODCALLTYPE CXAPOParametersBase::SetParameters(const void* pParameters, UINT32 ParameterByteSize) {
    OnSetParameters(pParameters, ParameterByteSize);
    if (m_pCurrentParametersInternal == NULL) {
        m_pCurrentParametersInternal = (BYTE*)InterlockedExchangePointer((PVOID*)&m_pCurrentParameters, (PVOID)-1);
    }
    memcpy(m_pCurrentParametersInternal, pParameters, ParameterByteSize);
    memcpy(m_pParameterBlocks + m_uParameterBlockByteSize * 2, pParameters, ParameterByteSize);
}

// FUNCTION: KTSL2 0x14044cfa0
void STDMETHODCALLTYPE CXAPOBase::UnlockForProcess() {
    m_fIsLocked = FALSE;
    if (m_pfl32MatrixCoefficients != NULL) {
        CoTaskMemFree(m_pfl32MatrixCoefficients);
        m_pfl32MatrixCoefficients = NULL;
    }
    m_pfnMatrixMixFunction = NULL;
    m_nSrcFormatType = 7;
    m_fIsScalarMatrix = TRUE;
}

// FUNCTION: KTSL2 0x14044d000
HRESULT CXAPOBase::ValidateFormatDefault(WAVEFORMATEX* pFormat, BOOL fOverwrite) {
    HRESULT hr = IsValidFormat(pFormat) ? S_OK : E_INVALIDARG;
    if (SUCCEEDED(hr)) {
        WORD subTag = GetFormatTag(pFormat);
        if (subTag != WAVE_FORMAT_IEEE_FLOAT) {
            if (fOverwrite) {
                if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
                    WAVEFORMATEXTENSIBLE* pExt = (WAVEFORMATEXTENSIBLE*)pFormat;
                    pExt->SubFormat = MakeSubFormatGuid(WAVE_FORMAT_IEEE_FLOAT);
                } else {
                    pFormat->wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
                }
            }
            if (pFormat->nChannels < XAPOBASE_DEFAULT_FORMAT_MIN_CHANNELS) {
                if (fOverwrite) {
                    pFormat->nChannels = XAPOBASE_DEFAULT_FORMAT_MIN_CHANNELS;
                }
            } else if (pFormat->nChannels > XAPOBASE_DEFAULT_FORMAT_MAX_CHANNELS) {
                if (fOverwrite) {
                    pFormat->nChannels = XAPOBASE_DEFAULT_FORMAT_MAX_CHANNELS;
                }
            }
            if (pFormat->nSamplesPerSec < XAPOBASE_DEFAULT_FORMAT_MIN_FRAMERATE) {
                if (fOverwrite) {
                    pFormat->nSamplesPerSec = XAPOBASE_DEFAULT_FORMAT_MIN_FRAMERATE;
                }
            } else if (pFormat->nSamplesPerSec > XAPOBASE_DEFAULT_FORMAT_MAX_FRAMERATE) {
                if (fOverwrite) {
                    pFormat->nSamplesPerSec = XAPOBASE_DEFAULT_FORMAT_MAX_FRAMERATE;
                }
            }
            if (pFormat->wBitsPerSample != XAPOBASE_DEFAULT_FORMAT_BITSPERSAMPLE) {
                if (fOverwrite) {
                    pFormat->wBitsPerSample = XAPOBASE_DEFAULT_FORMAT_BITSPERSAMPLE;
                }
            }
            if (pFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
                WAVEFORMATEXTENSIBLE* pExt = (WAVEFORMATEXTENSIBLE*)pFormat;
                if (pExt->Samples.wValidBitsPerSample != XAPOBASE_DEFAULT_FORMAT_BITSPERSAMPLE) {
                    if (fOverwrite) {
                        pExt->Samples.wValidBitsPerSample = XAPOBASE_DEFAULT_FORMAT_BITSPERSAMPLE;
                    }
                }
            }
            hr = XAPO_E_FORMAT_UNSUPPORTED;
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x14044d180
HRESULT CXAPOBase::ValidateFormatPair(const WAVEFORMATEX* pSupportedFormat, WAVEFORMATEX* pRequestedFormat, BOOL fOverwrite) {
    HRESULT hr = S_OK;
    if ((m_pRegistrationProperties->Flags & XAPO_FLAG_CHANNELS_MUST_MATCH) != 0) {
        if (pSupportedFormat->nChannels != pRequestedFormat->nChannels) {
            hr = XAPO_E_FORMAT_UNSUPPORTED;
            if (fOverwrite) {
                pRequestedFormat->nChannels = pSupportedFormat->nChannels;
            }
        }
    }
    if ((m_pRegistrationProperties->Flags & XAPO_FLAG_FRAMERATE_MUST_MATCH) != 0) {
        if (pSupportedFormat->nSamplesPerSec != pRequestedFormat->nSamplesPerSec) {
            hr = XAPO_E_FORMAT_UNSUPPORTED;
            if (fOverwrite) {
                pRequestedFormat->nSamplesPerSec = pSupportedFormat->nSamplesPerSec;
            }
        }
    }
    if ((m_pRegistrationProperties->Flags & XAPO_FLAG_BITSPERSAMPLE_MUST_MATCH) != 0) {
        if (pSupportedFormat->wBitsPerSample != pRequestedFormat->wBitsPerSample) {
            hr = XAPO_E_FORMAT_UNSUPPORTED;
            if (fOverwrite) {
                pRequestedFormat->wBitsPerSample = pSupportedFormat->wBitsPerSample;
            }
        }
        if (pSupportedFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
            const WAVEFORMATEXTENSIBLE* pSupExt = (const WAVEFORMATEXTENSIBLE*)pSupportedFormat;
            if (pRequestedFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
                WAVEFORMATEXTENSIBLE* pReqExt = (WAVEFORMATEXTENSIBLE*)pRequestedFormat;
                if (pSupExt->Samples.wValidBitsPerSample != pReqExt->Samples.wValidBitsPerSample) {
                    hr = XAPO_E_FORMAT_UNSUPPORTED;
                    if (fOverwrite) {
                        pReqExt->Samples.wValidBitsPerSample = pSupExt->Samples.wValidBitsPerSample;
                    }
                }
            } else {
                if (pSupExt->Samples.wValidBitsPerSample != pRequestedFormat->wBitsPerSample) {
                    hr = XAPO_E_FORMAT_UNSUPPORTED;
                }
            }
        } else if (pRequestedFormat->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
            WAVEFORMATEXTENSIBLE* pReqExt = (WAVEFORMATEXTENSIBLE*)pRequestedFormat;
            if (pSupportedFormat->wBitsPerSample != pReqExt->Samples.wValidBitsPerSample) {
                hr = XAPO_E_FORMAT_UNSUPPORTED;
                if (fOverwrite) {
                    pReqExt->Samples.wValidBitsPerSample = pSupportedFormat->wBitsPerSample;
                }
            }
        }
    }
    return hr;
}

