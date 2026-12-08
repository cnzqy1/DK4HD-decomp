#include "ktsl2_dsp_mixer.h"

namespace ktsl2 {

using namespace DirectX;

// Local canonical cross-TU forward declarations (kept out of ktsl2_dsp_mixer.h to avoid
// colliding with ktsl2_dsp_effects.h which includes ktsl2_dsp_mixer.h)
struct SpeakerAngleTable {
    void CalcPanCoords(float angle, float radius, float* outX, float* outY, bool use51) const; // 0x1403dafd0 (ktsl2_dsp_effects)
};
static inline void CalcAzimuthElevation(const void* panCfg, float az, float el,
                                        float* outAz, float* outEl, bool flag) {
    reinterpret_cast<const SpeakerAngleTable*>(panCfg)->CalcPanCoords(az, el, outAz, outEl, flag);
}

// Emitter3DBase (= ObstructionShapeBase) is constructed by its constructor in ktsl2_engine_core.cpp (0x1403065d0)

struct __declspec(align(16)) AlignedVec4 {
    float x, y, z, w;
};
static __forceinline void CopyVec4(XMVECTOR& dst, const XMVECTOR& src) {
    *reinterpret_cast<AlignedVec4*>(&dst) = *reinterpret_cast<const AlignedVec4*>(&src);
}
struct AudioTransform3D {
    XMVECTOR* TransformPoint(XMVECTOR* out, const XMVECTOR* in); // 0x140410000 (ktsl2_platform_audio)
};
inline XMVECTOR* SoundZoneBox::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return reinterpret_cast<AudioTransform3D*>(this)->TransformPoint(out, in);
}

// ============================================================================
// Cluster M1-A: Math, Matrices, MultiPointCache, ChannelRampState, Shared Base
// (0x1403fccd0..0x1404023bf)
// ============================================================================

// FUNCTION: KTSL2 0x1403fccd0
uint32_t MultiPointCache::CollectAndSortActive(uint32_t* outIndices, uint32_t maxCount) {
    uint32_t outCount = 0;
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        if ((m_activeMask[i >> 3] & (1u << (i & 7))) != 0) {
            if (m_dists[i] >= 0.0f) {
                if (outCount >= maxCount) {
                    break;
                }
                outIndices[outCount++] = i;
            }
        }
    }

    int32_t last = static_cast<int32_t>(outCount) - 1;
    if (last != 0) {
        int32_t pivotIdx = FindPivot(outIndices, 0, last);
        if (pivotIdx >= 0) {
            int32_t lo = 0;
            int32_t hi = last;
            while (lo <= hi) {
                while (lo <= last && m_dists[outIndices[lo]] < m_dists[outIndices[pivotIdx]]) {
                    ++lo;
                }
                while (hi >= 0 && m_dists[outIndices[hi]] >= m_dists[outIndices[pivotIdx]]) {
                    --hi;
                }
                if (lo > hi) {
                    break;
                }
                uint32_t tmp = outIndices[lo];
                outIndices[lo] = outIndices[hi];
                outIndices[hi] = tmp;
                ++lo;
                --hi;
            }
            QuickSort(outIndices, 0, lo - 1);
            QuickSort(outIndices, lo, last);
        }
    }
    return outCount;
}

// FUNCTION: KTSL2 0x1403fcf00
bool MultiPointCache::MarkActive(uint32_t idx) {
    if (idx >= m_pointCount) {
        return false;
    }
    m_dists[idx] = -1.0f;
    if ((m_activeMask[idx >> 3] & (1u << (idx & 7))) == 0) {
        m_activeMask[idx >> 3] |= static_cast<uint8_t>(1u << (idx & 7));
        ++m_activeCount;
    }
    return true;
}

// FUNCTION: KTSL2 0x1403fcf50
void MultiPointCache::MarkDirtyAndReset(uint32_t idx) {
    if (idx >= m_pointCount) {
        return;
    }
    m_vals38[idx] = 0.0f;
    m_vals40[idx] = 0.0f;
    m_dists[idx] = -1.0f;
    m_activeMask[idx >> 3] |= static_cast<uint8_t>(1u << (idx & 7));
    m_dirtyMask[idx >> 3] |= static_cast<uint8_t>(1u << (idx & 7));
    ++m_dirtyCount;
}

// FUNCTION: KTSL2 0x1403fcfc0
bool SpatialEmitterBase::IsListenerActive(uint32_t idx) {
    return (m_activeListenerMask & (1u << idx)) != 0u;
}

// FUNCTION: KTSL2 0x1403fcfd0
bool MultiPointCache::IsActive(uint32_t idx) const {
    if (idx >= m_pointCount) {
        return false;
    }
    return (m_activeMask[idx >> 3] & (1u << (idx & 7))) != 0;
}

// FUNCTION: KTSL2 0x1403fd010
bool SpatialEmitterBase::IsListenerInfoBitSet(uint32_t idx) {
    if (m_listenerInfo == NULL) {
        return false;
    }
    return (m_listenerInfo->m_bitmask18 & (1u << idx)) != 0u;
}

// FUNCTION: KTSL2 0x1403fd030
bool SpatialEmitterBase::IsEnabled() {
    return m_enabled;
}

// FUNCTION: KTSL2 0x1403fd040
bool SpatialEmitterBase::IsRampActiveBitSet(uint32_t idx) {
    if (m_rampState == NULL) {
        return false;
    }
    return (m_rampState->m_activeMask & (1u << idx)) != 0u;
}

// FUNCTION: KTSL2 0x1403fd060
bool SpatialEmitterBase::IsListenerCached(uint32_t idx, float param) {
    if (m_cachedParam == param) {
        return (m_cachedListenerMask & (1u << idx)) != 0u;
    }
    return false;
}

static __forceinline XMMATRIX* Matrix_ComposeTS(XMMATRIX* out, const XMVECTOR* pos, const XMVECTOR* scale) {
    *out = XMMatrixScalingFromVector(*scale);
    out->r[3] = XMVectorSetW(*pos, 1.0f);
    return out;
}

// Helper for EmitterTransform update (Single-Point vs Multi-Point variants)
template <typename EmitterT>
static __forceinline void UpdateEmitterTransformSingle(EmitterT* self) {
    if (self->m_transform.m_hasPos == 2u) {
        self->m_transform.m_hasPos = (XMVectorGetX(self->m_transform.m_pos) == 0.0f && XMVectorGetY(self->m_transform.m_pos) == 0.0f && XMVectorGetZ(self->m_transform.m_pos) == 0.0f) ? 0u : 1u;
    }
    if (self->m_transform.m_hasRot == 2u) {
        self->m_transform.m_hasRot = (XMVectorGetX(self->m_transform.m_rot) == 0.0f && XMVectorGetY(self->m_transform.m_rot) == 0.0f && XMVectorGetZ(self->m_transform.m_rot) == 0.0f) ? 0u : 1u;
    }
    if (self->m_transform.m_hasScale == 2u) {
        self->m_transform.m_hasScale = (XMVectorGetX(self->m_transform.m_scale) == 1.0f && XMVectorGetY(self->m_transform.m_scale) == 1.0f && XMVectorGetZ(self->m_transform.m_scale) == 1.0f) ? 0u : 1u;
    }

    self->m_transform.m_isIdentity = false;
    if (self->m_transform.m_hasPos != 0u) {
        if (self->m_transform.m_hasRot != 0u) {
            if (self->m_transform.m_hasScale != 0u) {
                Matrix_ComposeTRS(&self->m_transform.m_mat, &self->m_transform.m_pos, &self->m_transform.m_rot, &self->m_transform.m_scale);
            } else {
                Matrix_ComposeTR(&self->m_transform.m_mat, &self->m_transform.m_pos, &self->m_transform.m_rot);
            }
        } else if (self->m_transform.m_hasScale != 0u) {
            Matrix_ComposeTS(&self->m_transform.m_mat, &self->m_transform.m_pos, &self->m_transform.m_scale);
        } else {
            self->m_transform.m_mat = XMMatrixTranslationFromVector(self->m_transform.m_pos);
            self->m_transform.m_isIdentity = true;
        }
    } else if (self->m_transform.m_hasRot != 0u) {
        if (self->m_transform.m_hasScale != 0u) {
            Matrix_ComposeRS(&self->m_transform.m_mat, &self->m_transform.m_rot, &self->m_transform.m_scale);
        } else {
            Matrix_ComposeR(&self->m_transform.m_mat, &self->m_transform.m_rot);
        }
    } else if (self->m_transform.m_hasScale != 0u) {
        self->m_transform.m_mat = XMMatrixScalingFromVector(self->m_transform.m_scale);
    } else {
        self->m_transform.m_mat = *Matrix_GetIdentity();
        self->m_transform.m_isIdentity = true;
    }

    Matrix_Invert(&self->m_transform.m_invMat, &self->m_transform.m_mat);
    self->m_transform.m_dirty = false;
}

template <typename EmitterT>
static __forceinline void UpdateEmitterTransformMulti(EmitterT* self) {
    if (self->m_transform.m_hasPos == 2u) {
        self->m_transform.m_hasPos = (XMVectorGetX(self->m_transform.m_pos) == 0.0f && XMVectorGetY(self->m_transform.m_pos) == 0.0f && XMVectorGetZ(self->m_transform.m_pos) == 0.0f) ? 0u : 1u;
    }
    if (self->m_transform.m_hasRot == 2u) {
        self->m_transform.m_hasRot = (XMVectorGetX(self->m_transform.m_rot) == 0.0f && XMVectorGetY(self->m_transform.m_rot) == 0.0f && XMVectorGetZ(self->m_transform.m_rot) == 0.0f) ? 0u : 1u;
    }
    if (self->m_transform.m_hasScale == 2u) {
        self->m_transform.m_hasScale = (XMVectorGetX(self->m_transform.m_scale) == 1.0f && XMVectorGetY(self->m_transform.m_scale) == 1.0f && XMVectorGetZ(self->m_transform.m_scale) == 1.0f) ? 0u : 1u;
    }

    self->m_transform.m_isIdentity = false;
    if (self->m_transform.m_hasPos != 0u) {
        if (self->m_transform.m_hasRot != 0u) {
            if (self->m_transform.m_hasScale != 0u) {
                Matrix_ComposeTRS(&self->m_transform.m_mat, &self->m_transform.m_pos, &self->m_transform.m_rot, &self->m_transform.m_scale);
            } else {
                Matrix_ComposeTR(&self->m_transform.m_mat, &self->m_transform.m_pos, &self->m_transform.m_rot);
            }
        } else if (self->m_transform.m_hasScale != 0u) {
            Matrix_ComposeTS(&self->m_transform.m_mat, &self->m_transform.m_pos, &self->m_transform.m_scale);
        } else {
            self->m_transform.m_mat = XMMatrixTranslationFromVector(self->m_transform.m_pos);
        }
    } else if (self->m_transform.m_hasRot != 0u) {
        if (self->m_transform.m_hasScale != 0u) {
            Matrix_ComposeRS(&self->m_transform.m_mat, &self->m_transform.m_rot, &self->m_transform.m_scale);
        } else {
            Matrix_ComposeR(&self->m_transform.m_mat, &self->m_transform.m_rot);
        }
    } else if (self->m_transform.m_hasScale != 0u) {
        self->m_transform.m_mat = XMMatrixScalingFromVector(self->m_transform.m_scale);
    } else {
        self->m_transform.m_mat = *Matrix_GetIdentity();
        self->m_transform.m_isIdentity = true;
    }

    if (!self->m_transform.m_isIdentity) {
        Matrix_Invert(&self->m_transform.m_invMat, &self->m_transform.m_mat);
    }
    self->m_transform.m_dirty = false;
}

template <typename EmitterT>
static __forceinline XMVECTOR* TransformPointSingleFwd(EmitterT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_transform.m_dirty) {
        UpdateEmitterTransformSingle(self);
    }
    if (self->m_transform.m_isIdentity) {
        if (self->m_transform.m_hasPos != 0u) {
            XMVECTOR pos = XMVectorSet(XMVectorGetX(self->m_transform.m_pos), XMVectorGetY(self->m_transform.m_pos), XMVectorGetZ(self->m_transform.m_pos), 0.0f);
            *out = XMVectorAdd(pos, *in);
            return out;
        }
        CopyVec4(*out, *in);
        return out;
    }
    *out = XMVector4Transform(*in, self->m_transform.m_mat);
    return out;
}

template <typename EmitterT>
static __forceinline XMVECTOR* TransformPointSingleInv(EmitterT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_transform.m_dirty) {
        UpdateEmitterTransformSingle(self);
    }
    if (self->m_transform.m_isIdentity) {
        if (self->m_transform.m_hasPos != 0u) {
            XMVECTOR pos = XMVectorSet(XMVectorGetX(self->m_transform.m_pos), XMVectorGetY(self->m_transform.m_pos), XMVectorGetZ(self->m_transform.m_pos), 0.0f);
            *out = XMVectorSubtract(*in, pos);
            return out;
        }
        CopyVec4(*out, *in);
        return out;
    }
    *out = XMVector4Transform(*in, self->m_transform.m_invMat);
    return out;
}

template <typename EmitterT>
static __forceinline XMVECTOR* TransformPointMultiFwd(EmitterT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_transform.m_dirty) {
        UpdateEmitterTransformMulti(self);
    }
    if (self->m_transform.m_isIdentity) {
        if (out != in) {
            CopyVec4(*out, *in);
        }
    } else {
        *out = XMVector4Transform(*in, self->m_transform.m_mat);
    }
    return out;
}

template <typename EmitterT>
static __forceinline XMVECTOR* TransformPointMultiInv(EmitterT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_transform.m_dirty) {
        UpdateEmitterTransformMulti(self);
    }
    if (self->m_transform.m_isIdentity) {
        if (out != in) {
            CopyVec4(*out, *in);
        }
    } else {
        *out = XMVector4Transform(*in, self->m_transform.m_invMat);
    }
    return out;
}

// FUNCTION: KTSL2 0x1403fd090
XMVECTOR* EmitterBox::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointSingleFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fd4d0
XMVECTOR* EmitterPolyLine::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fd8d0
XMVECTOR* EmitterPointCloud::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fdcd0
XMVECTOR* EmitterPolygon::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fe0d0
XMVECTOR* EmitterSphere::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointSingleFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fe510
XMVECTOR* EmitterGrid2D::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fe910
XMVECTOR* EmitterVoxelGrid3D::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiFwd(this, out, in);
}

// FUNCTION: KTSL2 0x1403fed10
void SpatialEmitterBase::Enable() {
    m_enabled = true;
}

// FUNCTION: KTSL2 0x1403fed20
XMMATRIX* Matrix_Invert(XMMATRIX* out, const XMMATRIX* in) {
    XMVECTOR r2 = XMLoadFloat4(reinterpret_cast<const XMFLOAT4*>(&in->r[2]));
    XMVECTOR r1 = XMLoadFloat4(reinterpret_cast<const XMFLOAT4*>(&in->r[1]));
    XMVECTOR r0 = XMLoadFloat4(reinterpret_cast<const XMFLOAT4*>(&in->r[0]));
    XMFLOAT4 t;
    XMStoreFloat4(&t, in->r[3]);

    float c00 = XMVectorGetZ(r2) * XMVectorGetY(r1) - XMVectorGetZ(r1) * XMVectorGetY(r2);
    float c10 = XMVectorGetZ(r0) * XMVectorGetY(r2) - XMVectorGetY(r0) * XMVectorGetZ(r2);
    float c20 = XMVectorGetY(r0) * XMVectorGetZ(r1) - XMVectorGetZ(r0) * XMVectorGetY(r1);
    float det = c10 * XMVectorGetX(r1) + c00 * XMVectorGetX(r0) + c20 * XMVectorGetX(r2);
    if (det != 0.0f) {
        float invDet = 1.0f / det;
        XMVECTOR vInvDet = XMVectorReplicate(invDet);
        float c01 = XMVectorGetX(r2) * XMVectorGetZ(r1) - XMVectorGetX(r1) * XMVectorGetZ(r2);
        float c11 = XMVectorGetX(r0) * XMVectorGetZ(r2) - XMVectorGetX(r2) * XMVectorGetZ(r0);
        float c21 = XMVectorGetX(r1) * XMVectorGetZ(r0) - XMVectorGetX(r0) * XMVectorGetZ(r1);
        float c02 = XMVectorGetX(r1) * XMVectorGetY(r2) - XMVectorGetX(r2) * XMVectorGetY(r1);
        float c12 = XMVectorGetX(r0) * XMVectorGetY(r1) - XMVectorGetX(r1) * XMVectorGetY(r0);
        float c22 = XMVectorGetX(r2) * XMVectorGetY(r0) - XMVectorGetX(r0) * XMVectorGetY(r2);
        out->r[0] = XMVectorMultiply(XMVectorSet(c00, c10, c20, 0.0f), vInvDet);
        out->r[1] = XMVectorMultiply(XMVectorSet(c01, c11, c21, 0.0f), vInvDet);
        out->r[2] = XMVectorMultiply(XMVectorSet(c02, c22, c12, 0.0f), vInvDet);
        float tx = -t.x;
        float ty = -t.y;
        float tz = -t.z;
        float rx = ty * c01 + tx * c00 + tz * c02;
        float ry = ty * c21 + tx * c20 + tz * c12;
        float rz = ty * c11 + tx * c10 + tz * c22;
        out->r[3] = XMVectorSetW(XMVectorMultiply(XMVectorSet(rx, ry, rz, 0.0f), vInvDet), 1.0f);
    }
    return out;
}

// FUNCTION: KTSL2 0x1403ff0e0
XMMATRIX* Matrix_ComposeR(XMMATRIX* out, const XMVECTOR* rot) {
    // Lanes are read with XMVectorGet* at each use (no float locals) and r[3] is copied from the
    // identity row constant: both reproduce the original scheduling/register allocation.
    XMVECTOR s, c;
    XMVectorSinCos(&s, &c, *rot);
    out->r[0] = XMVectorSet(XMVectorGetZ(c) * XMVectorGetY(c),
                            XMVectorGetY(c) * XMVectorGetZ(s),
                            -XMVectorGetY(s), 0.0f);
    out->r[1] = XMVectorSet(XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(c) - XMVectorGetZ(s) * XMVectorGetX(c),
                            XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(s) + XMVectorGetZ(c) * XMVectorGetX(c),
                            XMVectorGetY(c) * XMVectorGetX(s), 0.0f);
    out->r[2] = XMVectorSet(XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(c) + XMVectorGetZ(s) * XMVectorGetX(s),
                            XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(s) - XMVectorGetZ(c) * XMVectorGetX(s),
                            XMVectorGetY(c) * XMVectorGetX(c), 0.0f);
    out->r[3] = g_VecIdentityR3;
    return out;
}

// FUNCTION: KTSL2 0x1403ff290
XMMATRIX* Matrix_ComposeRS(XMMATRIX* out, const XMVECTOR* rot, const XMVECTOR* scale) {
    XMVECTOR s, c;
    XMVectorSinCos(&s, &c, *rot);
    out->r[0] = XMVectorMultiply(XMVectorSet(XMVectorGetZ(c) * XMVectorGetY(c), XMVectorGetZ(s) * XMVectorGetY(c), -XMVectorGetY(s), 0.0f), XMVectorReplicate(XMVectorGetX(*scale)));
    out->r[1] = XMVectorMultiply(XMVectorSet(XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(c) - XMVectorGetZ(s) * XMVectorGetX(c), XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(s) + XMVectorGetZ(c) * XMVectorGetX(c), XMVectorGetY(c) * XMVectorGetX(s), 0.0f), XMVectorReplicate(XMVectorGetY(*scale)));
    out->r[2] = XMVectorMultiply(XMVectorSet(XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(c) + XMVectorGetZ(s) * XMVectorGetX(s), XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(s) - XMVectorGetZ(c) * XMVectorGetX(s), XMVectorGetY(c) * XMVectorGetX(c), 0.0f), XMVectorReplicate(XMVectorGetZ(*scale)));
    out->r[3] = g_VecIdentityR3;
    return out;
}

// FUNCTION: KTSL2 0x1403ff490
XMMATRIX* Matrix_ComposeTR(XMMATRIX* out, const XMVECTOR* pos, const XMVECTOR* rot) {
    XMVECTOR s, c;
    XMVectorSinCos(&s, &c, *rot);
    out->r[0] = XMVectorSet(XMVectorGetZ(c) * XMVectorGetY(c),
                            XMVectorGetY(c) * XMVectorGetZ(s),
                            -XMVectorGetY(s), 0.0f);
    out->r[1] = XMVectorSet(XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(c) - XMVectorGetZ(s) * XMVectorGetX(c),
                            XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(s) + XMVectorGetZ(c) * XMVectorGetX(c),
                            XMVectorGetY(c) * XMVectorGetX(s), 0.0f);
    out->r[2] = XMVectorSet(XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(c) + XMVectorGetZ(s) * XMVectorGetX(s),
                            XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(s) - XMVectorGetZ(c) * XMVectorGetX(s),
                            XMVectorGetY(c) * XMVectorGetX(c), 0.0f);
    out->r[3] = XMVectorSetW(*pos, 1.0f);
    return out;
}

// FUNCTION: KTSL2 0x1403ff660
XMMATRIX* Matrix_ComposeTRS(XMMATRIX* out, const XMVECTOR* pos, const XMVECTOR* rot, const XMVECTOR* scale) {
    XMVECTOR s, c;
    XMVectorSinCos(&s, &c, *rot);
    out->r[0] = XMVectorMultiply(XMVectorSet(XMVectorGetZ(c) * XMVectorGetY(c), XMVectorGetZ(s) * XMVectorGetY(c), -XMVectorGetY(s), 0.0f), XMVectorReplicate(XMVectorGetX(*scale)));
    out->r[1] = XMVectorMultiply(XMVectorSet(XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(c) - XMVectorGetZ(s) * XMVectorGetX(c), XMVectorGetY(s) * XMVectorGetX(s) * XMVectorGetZ(s) + XMVectorGetZ(c) * XMVectorGetX(c), XMVectorGetY(c) * XMVectorGetX(s), 0.0f), XMVectorReplicate(XMVectorGetY(*scale)));
    out->r[2] = XMVectorMultiply(XMVectorSet(XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(c) + XMVectorGetZ(s) * XMVectorGetX(s), XMVectorGetY(s) * XMVectorGetX(c) * XMVectorGetZ(s) - XMVectorGetZ(c) * XMVectorGetX(s), XMVectorGetY(c) * XMVectorGetX(c), 0.0f), XMVectorReplicate(XMVectorGetZ(*scale)));
    out->r[3] = XMVectorSetW(*pos, 1.0f);
    return out;
}

// FUNCTION: KTSL2 0x1403ff880
int32_t MultiPointCache::FindPivot(uint32_t* indices, int32_t lo, int32_t hi) {
    int32_t cur = lo + 1;
    while (cur <= hi && m_dists[indices[lo]] == m_dists[indices[cur]]) {
        ++cur;
    }
    if (cur > hi) {
        return -1;
    }
    if (m_dists[indices[lo]] >= m_dists[indices[cur]]) {
        return lo;
    }
    return cur;
}

// FUNCTION: KTSL2 0x1403ff920
uint32_t CalcEmitterBoxWorkSize(uint32_t maxListeners) {
    return maxListeners * 0x34u + 0x14u;
}

// FUNCTION: KTSL2 0x1403ff930
uint32_t CalcEmitterPolyLineWorkSize(uint32_t maxListeners, uint32_t segCount) {
    return ((segCount + 3u) * 0x16u + ((segCount + 7u) >> 3)) * maxListeners * 2u + 0x14u;
}

// FUNCTION: KTSL2 0x1403ff960
uint32_t MultiPointCache::CalcBufferSize(uint32_t pointCount) {
    return (pointCount * 0x16u + ((pointCount + 7u) >> 3)) * 2u + 0x10u;
}

// FUNCTION: KTSL2 0x1403ff980
uint32_t CalcEmitterPointCloudWorkSize(uint32_t maxListeners, uint32_t ptCount, uint32_t sort) {
    uint32_t extra = (sort != 0u) ? (ptCount * 4u) : 0u;
    uint32_t perListener = (ptCount + 3u) * 0x16u + ((ptCount + 7u) >> 3);
    return extra + (perListener * maxListeners + 10u) * 2u;
}

// FUNCTION: KTSL2 0x1403ff9c0
uint32_t CalcEmitterPointWorkSize(uint32_t maxListeners) {
    return maxListeners * 0x34u + 0x14u;
}

// FUNCTION: KTSL2 0x1403ff9d0
uint32_t CalcEmitterPolygonWorkSize(uint32_t maxListeners, uint32_t, uint32_t segCount) {
    return ((segCount + 3u) * 0x16u + ((segCount + 7u) >> 3)) * maxListeners * 2u + 0x14u;
}

// FUNCTION: KTSL2 0x1403ffa00
uint32_t CalcEmitterSphereWorkSize(uint32_t maxListeners) {
    return maxListeners * 0x34u + 0x14u;
}

// FUNCTION: KTSL2 0x1403ffa10
uint32_t CalcEmitterGrid2DWorkSize(uint32_t maxListeners, uint32_t cellCount, uint32_t sort) {
    uint32_t extra = (sort != 0u) ? (cellCount * 4u) : 0u;
    uint32_t perListener = (cellCount + 3u) * 0x16u + ((cellCount + 7u) >> 3);
    return extra + (perListener * maxListeners + cellCount * 4u + 10u) * 2u;
}

// FUNCTION: KTSL2 0x1403ffa60
uint32_t CalcEmitterVoxelGridWorkSize(uint32_t maxListeners, uint32_t cellCount, uint32_t sort) {
    uint32_t extra = (sort != 0u) ? (cellCount * 4u) : 0u;
    uint32_t perListener = (cellCount + 3u) * 0x16u + ((cellCount + 7u) >> 3);
    return extra + (perListener * maxListeners + cellCount * 6u + 10u) * 2u;
}

// FUNCTION: KTSL2 0x1403ffab0
void ChannelRampState::SnapListener(uint32_t listenerIdx) {
    uint32_t base = m_channelCount * listenerIdx;
    float* dstGain = m_curGain + base;
    const float* srcGain = m_targetGain + base;
    for (uint32_t i = 0; i < m_channelCount; ++i) {
        *dstGain++ = *srcGain++;
    }
    uint32_t base2 = m_channelCount * listenerIdx;
    float* dstCut = m_curCutoff + base2;
    const float* srcCut = m_targetCutoff + base2;
    for (uint32_t i = 0; i < m_channelCount; ++i) {
        *dstCut++ = *srcCut++;
    }
    m_gainRampMask &= ~(1u << listenerIdx);
    m_cutoffRampMask &= ~(1u << listenerIdx);
    m_dirty = true;
}

// FUNCTION: KTSL2 0x1403ffb90
void MultiPointCache::ResetDirty() {
    if (m_dirtyCount > 0u) {
        m_dirtyCount = 0;
        m_scale08 = 1.0f;
        uint32_t maskBytes = (m_pointCount + 7u) >> 3;
        for (uint32_t i = 0; i < maskBytes; ++i) {
            m_dirtyMask[i] = 0;
        }
    }
    m_flag50 = false;
}

// FUNCTION: KTSL2 0x1403ffc70
void MultiPointCache::QuickSort(uint32_t* indices, int32_t lo, int32_t hi) {
    if (lo == hi) {
        return;
    }
    int32_t pivotIdx = FindPivot(indices, lo, hi);
    if (pivotIdx < 0) {
        return;
    }
    int32_t i = lo;
    int32_t j = hi;
    while (i <= j) {
        while (i <= hi && m_dists[indices[i]] < m_dists[indices[pivotIdx]]) {
            ++i;
        }
        while (j >= lo && m_dists[indices[j]] >= m_dists[indices[pivotIdx]]) {
            --j;
        }
        if (i > j) {
            break;
        }
        uint32_t tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
        ++i;
        --j;
    }
    QuickSort(indices, lo, i - 1);
    QuickSort(indices, i, hi);
}

// FUNCTION: KTSL2 0x1403ffdd0
void EmitterBox::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_dist;
        }
    }
}

// FUNCTION: KTSL2 0x1403ffe30
void EmitterPolyLine::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_minDist;
        }
    }
}

// FUNCTION: KTSL2 0x1403ffe90
void EmitterPointCloud::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_minDist;
        }
    }
}

// FUNCTION: KTSL2 0x1403ffef0
void EmitterPoint::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_dist;
        }
    }
}

// FUNCTION: KTSL2 0x1403fff50
void EmitterPolygon::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_minDist;
        }
    }
}

// FUNCTION: KTSL2 0x1403fffb0
void EmitterSphere::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_dist;
        }
    }
}

// FUNCTION: KTSL2 0x140400010
void EmitterGrid2D::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_minDist;
        }
    }
}

// FUNCTION: KTSL2 0x140400070
void EmitterVoxelGrid3D::CopyListenerDistances() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        if ((m_activeListenerMask & (1u << i)) != 0u) {
            m_distCache[i] = m_caches[i].m_minDist;
        }
    }
}

// FUNCTION: KTSL2 0x1404000d0
void SpatialEmitterBase::Disable() {
    m_enabled = false;
}

// FUNCTION: KTSL2 0x1404000e0
void ChannelRampState::Update(uint32_t deltaSamples, uint32_t rampSamples) {
    for (uint32_t l = 0; l < m_listenerCount; ++l) {
        uint32_t bit = 1u << l;
        if ((m_gainRampMask & bit) != 0u) {
            bool anyRemaining = false;
            uint32_t base = m_channelCount * l;
            float* cur = &m_curGain[base];
            const float* tgt = &m_targetGain[base];
            for (uint32_t c = 0; c < m_channelCount; ++c, ++cur) {
                float target = *tgt++;
                if (*cur != target) {
                    if (rampSamples == 0u) {
                        *cur = target;
                    } else if (deltaSamples == 0u) {
                        anyRemaining = true;
                        continue;
                    } else if (target > *cur) {
                        float k = exp2f(static_cast<float>(deltaSamples) / static_cast<float>(rampSamples));
                        float next = 1.0f - (1.0f - *cur) / k;
                        *cur = next;
                        if (next > target - 1e-5f) {
                            *cur = target;
                        } else {
                            anyRemaining = true;
                        }
                    } else {
                        float k = exp2f(static_cast<float>(deltaSamples) / static_cast<float>(rampSamples));
                        float next = *cur / k;
                        *cur = next;
                        if (target - 1e-5f > next) {
                            *cur = target;
                        } else {
                            anyRemaining = true;
                        }
                    }
                    m_dirty = true;
                }
            }
            if (!anyRemaining) {
                m_gainRampMask &= ~(1u << l);
            }
        }

        if ((m_cutoffRampMask & bit) != 0u) {
            bool anyRemaining = false;
            uint32_t base = m_channelCount * l;
            float* cur = &m_curCutoff[base];
            const float* tgt = &m_targetCutoff[base];
            for (uint32_t c = 0; c < m_channelCount; ++c, ++cur) {
                float target = *tgt++;
                if (*cur != target) {
                    if (rampSamples == 0u) {
                        *cur = target;
                    } else if (deltaSamples == 0u) {
                        anyRemaining = true;
                        continue;
                    } else if (*cur == 0.0f) {
                        if (target >= 23500.0f) {
                            *cur = 23500.0f;
                        } else {
                            float k = exp2f(static_cast<float>(deltaSamples) / static_cast<float>(rampSamples));
                        float next = 23500.0f / k;
                            *cur = next;
                            if (target + 1.0f > next) {
                                *cur = target;
                            } else {
                                anyRemaining = true;
                            }
                        }
                    } else if (target == 0.0f) {
                        if (*cur < 23500.0f) {
                            float k = exp2f(static_cast<float>(deltaSamples) / static_cast<float>(rampSamples));
                        float next = 23500.0f - (23500.0f - *cur) / k;
                            *cur = next;
                            if (next > 23499.0f) {
                                *cur = 23500.0f;
                            } else {
                                anyRemaining = true;
                            }
                        } else {
                            *cur = 23500.0f;
                        }
                    } else if (target > *cur) {
                        float k = exp2f(static_cast<float>(deltaSamples) / static_cast<float>(rampSamples));
                        float next = 23500.0f - (23500.0f - *cur) / k;
                        *cur = next;
                        if (next > target - 1.0f) {
                            *cur = target;
                        } else {
                            anyRemaining = true;
                        }
                    } else {
                        float k = exp2f(static_cast<float>(deltaSamples) / static_cast<float>(rampSamples));
                        float next = *cur / k;
                        *cur = next;
                        if (target + 1.0f > next) {
                            *cur = target;
                        } else {
                            anyRemaining = true;
                        }
                    }
                    m_dirty = true;
                }
            }
            if (!anyRemaining) {
                m_cutoffRampMask &= ~(1u << l);
            }
        }
    }
}

// FUNCTION: KTSL2 0x140400550
void SpatialEmitterBase::UpdateRamps(uint32_t deltaSamples, uint32_t rampSamples) {
    if (m_rampState != NULL) {
        m_rampState->Update(deltaSamples, rampSamples);
    }
}

// FUNCTION: KTSL2 0x140400570
XMVECTOR* EmitterBox::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointSingleInv(this, out, in);
}

// FUNCTION: KTSL2 0x1404009c0
XMVECTOR* EmitterPolyLine::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiInv(this, out, in);
}

// FUNCTION: KTSL2 0x140400dc0
XMVECTOR* EmitterPointCloud::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiInv(this, out, in);
}

// FUNCTION: KTSL2 0x1404011c0
XMVECTOR* EmitterPolygon::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiInv(this, out, in);
}

// FUNCTION: KTSL2 0x1404015c0
XMVECTOR* EmitterSphere::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointSingleInv(this, out, in);
}

// FUNCTION: KTSL2 0x140401a10
XMVECTOR* EmitterGrid2D::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiInv(this, out, in);
}

// FUNCTION: KTSL2 0x140401e10
XMVECTOR* EmitterVoxelGrid3D::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointMultiInv(this, out, in);
}

// Note: 0x140402210 is DirectX::XMVectorSinCos (COMDAT from <DirectXMath.h>)

// ============================================================================
// Cluster M1-B Batch 1: MultiPointCache ctor, ListenerInfo, Ramp Updates,
// and Shared Emitter Virtual Slots [1], [2], [4], [8], [10], [21], [22], [24], [27]
// ============================================================================

static __forceinline bool Vec4Equal(FXMVECTOR a, FXMVECTOR b) {
    return _mm_movemask_ps(_mm_cmpeq_ps(a, b)) == 0xf;
}

static __forceinline void StoreVec128(XMVECTOR& dst, FXMVECTOR src) {
    _mm_store_si128(reinterpret_cast<__m128i*>(&dst), _mm_castps_si128(src));
}

static __forceinline float Vec3Len(FXMVECTOR v) {
    __m128 sq = _mm_mul_ps(v, v);
    __m128 s1 = _mm_shuffle_ps(sq, sq, 0x66);
    __m128 sum = _mm_add_ss(sq, s1);
    __m128 s2 = _mm_shuffle_ps(s1, s1, 0x55);
    sum = _mm_add_ss(sum, s2);
    __m128 b = _mm_shuffle_ps(sum, sum, 0);
    return _mm_cvtss_f32(_mm_sqrt_ps(b));
}

static __forceinline float Vec3Dot(FXMVECTOR a, FXMVECTOR b) {
    __m128 p = _mm_mul_ps(a, b);
    __m128 s1 = _mm_shuffle_ps(p, p, 0x99);
    __m128 sum = _mm_add_ss(p, s1);
    __m128 s2 = _mm_shuffle_ps(s1, s1, 0x55);
    __m128 res = _mm_add_ss(sum, s2);
    return res.m128_f32[0];
}

static __forceinline XMVECTOR VecSetW(FXMVECTOR v, float w) {
    return XMVectorSetW(v, w);
}

static __forceinline XMVECTOR VecScale3KeepW(FXMVECTOR v, float s) {
    return XMVectorSetW(_mm_mul_ps(_mm_set1_ps(s), v), XMVectorGetW(v));
}

// FUNCTION: KTSL2 0x1403dbaa0
MultiPointCache::MultiPointCache(uint32_t pointCount, void* workBuf)
    : m_pointCount(pointCount),
      m_minDist(0.0f),
      m_scale08(0.0f),
      m_worldPos(reinterpret_cast<XMVECTOR*>((reinterpret_cast<uintptr_t>(workBuf) + 0xfu) & ~static_cast<uintptr_t>(0xfu))),
      m_relPos(m_worldPos + pointCount) {
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&m_vec20), XMVectorZero());
    m_dists = reinterpret_cast<float*>(m_relPos + pointCount);
    m_vals38 = m_dists + pointCount;
    m_vals40 = m_vals38 + pointCount;
    m_activeCount = 0;
    m_dirtyCount = 0;
    m_flag50 = false;
    m_activeMask = reinterpret_cast<uint8_t*>(m_vals40 + pointCount);
    m_dirtyMask = m_activeMask + ((pointCount + 7u) >> 3);
    uint32_t n = (m_pointCount + 7u) >> 3;
    for (uint32_t i = 0; i < n; ++i) {
        m_dirtyMask[i] = 0;
        m_activeMask[i] = 0;
    }
}

// FUNCTION: KTSL2 0x1403e93f0
float SpatialEmitterBase::GetDistCache(uint32_t idx) {
    return m_distCache[idx];
}

// FUNCTION: KTSL2 0x1403e1000
void EmitterListenerInfo::Update(uint32_t idx, const XMVECTOR* listenerPos,
                                 const XMVECTOR* listenerVel,
                                 const XMVECTOR* emitterPos,
                                 const XMVECTOR* emitterVel) {
    XMVECTOR diff = XMVectorSetW(_mm_sub_ps(*emitterPos, *listenerPos), XMVectorGetW(*emitterPos));
    float len = Vec3Len(diff);
    if (len >= 4.76837158e-7f) {
        XMVECTOR dir = XMVectorSetW(_mm_mul_ps(_mm_set1_ps(1.0f / len), diff), XMVectorGetW(diff));
        m_arr08[idx] = Vec3Dot(*listenerVel, dir);
        m_arr10[idx] = Vec3Dot(*emitterVel, dir);
    } else {
        m_arr10[idx] = 0.0f;
        m_arr08[idx] = 0.0f;
    }
    m_bitmask18 |= (1u << idx);
}

// FUNCTION: KTSL2 0x1403e9130
float EmitterListenerInfo::CalcAttenuation(uint32_t idx, float dist, float maxDist) {
    float a = m_arr10[idx];
    if (a == 0.0f && m_arr08[idx] == 0.0f) {
        return 1.0f;
    }
    float denom = a * maxDist + dist;
    float ratio = denom;
    if (denom > 0.0f) {
        ratio = (maxDist * m_arr08[idx] + dist) / denom;
    }
    return (ratio > 4.76837158e-7f) ? ratio : 4.76837158e-7f;
}

// FUNCTION: KTSL2 0x1403e9450
const XMVECTOR* MultiPointCache::ComputeAverageDirSubset(const uint32_t* indices, uint32_t count) {
    if (!m_flag50) {
        float maxWeight = 1.0f;
        XMVECTOR initV = g_VecIdentityR3;
        StoreVec128(m_vec20, initV);
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t idx = indices[i];
            if ((m_dirtyMask[idx >> 3] & (1u << (idx & 7u))) != 0) {
                float d = m_dists[idx];
                if (!(d < 0.0f)) {
                    float w = (d < 0.0001f) ? 10000.0f : (1.0f / d);
                    XMVECTOR next;
                    if (w < maxWeight) {
                        next = XMVectorAdd(XMVectorScale(m_relPos[idx], w / maxWeight), m_vec20);
                    } else {
                        float s = maxWeight / w;
                        maxWeight = w;
                        next = XMVectorAdd(XMVectorScale(m_vec20, s), m_relPos[idx]);
                    }
                    m_vec20 = next;
                }
            }
        }
        XMVECTOR v = m_vec20;
        m_flag50 = true;
        float len = Vec3Len(v);
        XMVECTOR scaled = VecScale3KeepW(v, m_minDist / len);
        m_vec20 = XMVectorSet(XMVectorGetX(scaled), XMVectorGetY(scaled), XMVectorGetZ(scaled), 1.0f);
    }
    return &m_vec20;
}

// FUNCTION: KTSL2 0x1403e9630
const XMVECTOR* MultiPointCache::ComputeAverageDir() {
    if (!m_flag50) {
        float maxWeight = 1.0f;
        XMVECTOR initV = g_VecIdentityR3;
        StoreVec128(m_vec20, initV);
        for (uint32_t i = 0; i < m_pointCount; ++i) {
            if ((m_dirtyMask[i >> 3] & (1u << (i & 7u))) != 0) {
                float d = m_dists[i];
                if (!(d < 0.0f)) {
                    float w = (d < 0.0001f) ? 10000.0f : (1.0f / d);
                    XMVECTOR next;
                    if (w < maxWeight) {
                        next = XMVectorAdd(XMVectorScale(m_relPos[i], w / maxWeight), m_vec20);
                    } else {
                        float s = maxWeight / w;
                        maxWeight = w;
                        next = XMVectorAdd(XMVectorScale(m_vec20, s), m_relPos[i]);
                    }
                    m_vec20 = next;
                }
            }
        }
        XMVECTOR v = m_vec20;
        m_flag50 = true;
        float len = Vec3Len(v);
        XMVECTOR scaled = VecScale3KeepW(v, m_minDist / len);
        m_vec20 = XMVectorSet(XMVectorGetX(scaled), XMVectorGetY(scaled), XMVectorGetZ(scaled), 1.0f);
    }
    return &m_vec20;
}

// FUNCTION: KTSL2 0x1403e1e80
void SinglePointCache::UpdateRamp(ChannelRampState* ramp, uint32_t listenerIdx,
                                  const void* listenerPos, const void* obstCtx,
                                  uint32_t deltaSamples, uint32_t rampSamples) {
    uint32_t wasInit = ramp->m_initMask & (1u << listenerIdx);
    uint32_t base = ramp->m_channelCount * listenerIdx;
    float* gainPtr = &ramp->m_targetGain[base];
    float* cutPtr = &ramp->m_targetCutoff[base];
    *gainPtr = 1.0f;
    *cutPtr = 0.0f;
    ObstructionEvaluate(obstCtx, &m_vec0, listenerPos, gainPtr, cutPtr);
    ramp->m_activeMask |= (1u << listenerIdx);
    ramp->m_initMask |= (1u << listenerIdx);
    ramp->m_gainRampMask |= (1u << listenerIdx);
    ramp->m_cutoffRampMask |= (1u << listenerIdx);
    if (!wasInit) {
        ramp->SnapListener(listenerIdx);
    } else {
        ramp->Update(deltaSamples, rampSamples);
    }
}

// FUNCTION: KTSL2 0x1403e1950
void MultiPointCache::UpdateRamp(ChannelRampState* ramp, uint32_t listenerIdx,
                                 const void* listenerPos, const void* obstCtx,
                                 uint32_t deltaSamples, uint32_t rampSamples) {
    uint32_t wasInit = ramp->m_initMask & (1u << listenerIdx);
    uint32_t base = ramp->m_channelCount * listenerIdx;
    float* gainArr = &ramp->m_targetGain[base];
    float* cutArr = &ramp->m_targetCutoff[base];
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        gainArr[i] = 1.0f;
        cutArr[i] = 0.0f;
        if (!(0.0f > m_dists[i])) {
            ObstructionEvaluate(obstCtx, &m_worldPos[i], listenerPos, &gainArr[i], &cutArr[i]);
        }
    }
    ramp->m_activeMask |= (1u << listenerIdx);
    ramp->m_initMask |= (1u << listenerIdx);
    ramp->m_gainRampMask |= (1u << listenerIdx);
    ramp->m_cutoffRampMask |= (1u << listenerIdx);
    if (!wasInit) {
        ramp->SnapListener(listenerIdx);
    } else {
        ramp->Update(deltaSamples, rampSamples);
    }
}

// FUNCTION: KTSL2 0x1403e1af0
void MultiPointCache::UpdateRampSubset(ChannelRampState* ramp, uint32_t listenerIdx,
                                       const void* listenerPos, const void* obstCtx,
                                       uint32_t deltaSamples, uint32_t rampSamples,
                                       const uint32_t* indices, uint32_t count) {
    uint32_t wasInit = ramp->m_initMask & (1u << listenerIdx);
    uint32_t base = ramp->m_channelCount * listenerIdx;
    float* gainArr = &ramp->m_targetGain[base];
    float* cutArr = &ramp->m_targetCutoff[base];
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        gainArr[i] = 1.0f;
        cutArr[i] = 0.0f;
    }
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t idx = indices[i];
        if (!(0.0f > m_dists[idx])) {
            ObstructionEvaluate(obstCtx, &m_worldPos[idx], listenerPos, &gainArr[idx], &cutArr[idx]);
        }
    }
    ramp->m_activeMask |= (1u << listenerIdx);
    ramp->m_initMask |= (1u << listenerIdx);
    ramp->m_gainRampMask |= (1u << listenerIdx);
    ramp->m_cutoffRampMask |= (1u << listenerIdx);
    if (!wasInit) {
        ramp->SnapListener(listenerIdx);
    } else {
        ramp->Update(deltaSamples, rampSamples);
    }
}

// ---- Shared inline helpers for Emitter Slots [1], [2], [22] ----

template <typename EmitterT>
static __forceinline void CommitDirtyParamsTransform(EmitterT* self) {
    if ((self->m_dirtyFlags & 0x1fu) == 0) {
        return;
    }
    if ((self->m_dirtyFlags & 1u) != 0 && !Vec4Equal(self->m_prevPos, self->m_baseVec60)) {
        CopyVec4(self->m_prevPos, self->m_baseVec60);
        self->m_dirtyFlags |= 0x100u;
    }
    if ((self->m_dirtyFlags & 2u) != 0 && !Vec4Equal(self->m_prevRot, self->m_baseVec70)) {
        CopyVec4(self->m_prevRot, self->m_baseVec70);
        self->m_dirtyFlags |= 0x200u;
    }
    if ((self->m_dirtyFlags & 4u) != 0 && !Vec4Equal(self->m_prevScale, self->m_baseVec80)) {
        CopyVec4(self->m_prevScale, self->m_baseVec80);
        self->m_dirtyFlags |= 0x400u;
    }
    if ((self->m_dirtyFlags & 8u) != 0 && !Vec4Equal(self->m_baseVec90, self->m_prevExtra)) {
        CopyVec4(self->m_prevExtra, self->m_baseVec90);
        self->m_dirtyFlags |= 0x800u;
    }
    if ((self->m_dirtyFlags & 0x10u) != 0 && self->m_prevFloat != self->m_baseFloatA0) {
        self->m_prevFloat = self->m_baseFloatA0;
        self->m_dirtyFlags |= 0x1000u;
    }
    self->m_dirtyFlags &= ~0x1fu;
}

static __forceinline bool FinalizeSyncMasks(SpatialEmitterBase* self, uint32_t invMask, bool changed, uint32_t infoMask) {
    uint32_t keep = ~invMask;
    self->m_cachedParam = 0.0f;
    self->m_activeListenerMask &= keep;
    self->m_cachedListenerMask &= (keep | 0xffff0000u);
    if (self->m_listenerInfo != NULL) {
        self->m_listenerInfo->m_bitmask18 &= ~(infoMask | invMask);
    }
    if (self->m_rampState != NULL) {
        self->m_rampState->m_activeMask &= keep;
        if (self->m_rampState->m_dirty) {
            self->m_rampState->m_dirty = false;
            changed = true;
        }
    }
    return changed;
}

template <typename EmitterT>
static __forceinline bool SyncCommittedParamsBoxLike(EmitterT* self, uint32_t invalidateMask, const XMVECTOR& extentRef, float& diagDivPiOut) {
    uint32_t flags = self->m_dirtyFlags;
    bool changed = false;
    uint32_t infoMask = 0;
    if ((flags & 0x1f00u) != 0) {
        if ((flags & 0x100u) != 0 && !Vec4Equal(self->m_transform.m_pos, self->m_prevPos)) {
            CopyVec4(self->m_transform.m_pos, self->m_prevPos);
            self->m_transform.m_hasPos = 2;
            self->m_transform.m_dirty = true;
            invalidateMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x200u) != 0 && !Vec4Equal(self->m_transform.m_rot, self->m_prevRot)) {
            CopyVec4(self->m_transform.m_rot, self->m_prevRot);
            self->m_transform.m_hasRot = 2;
            self->m_transform.m_dirty = true;
            invalidateMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x400u) != 0 && !Vec4Equal(self->m_transform.m_scale, self->m_prevScale)) {
            CopyVec4(self->m_transform.m_scale, self->m_prevScale);
            self->m_transform.m_hasScale = 2;
            self->m_transform.m_dirty = true;
            invalidateMask = 0xffffffffu;
            changed = true;
            XMVECTOR scaled = _mm_mul_ps(extentRef, self->m_transform.m_scale);
            diagDivPiOut = Vec3Len(scaled) / 3.14159265f;
        }
        if ((flags & 0x800u) != 0 && !Vec4Equal(self->m_transform.m_extra30, self->m_prevExtra)) {
            CopyVec4(self->m_transform.m_extra30, self->m_prevExtra);
            infoMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x1000u) != 0 && self->m_transform.m_extra40 != self->m_prevFloat) {
            self->m_transform.m_extra40 = self->m_prevFloat;
            changed = true;
        }
        self->m_dirtyFlags = flags & ~0x1f00u;
    }
    return FinalizeSyncMasks(self, invalidateMask, changed, infoMask);
}

static __forceinline float CalcListenerAttenuationImpl(SpatialEmitterBase* self, uint32_t idx, float dist, float maxDist) {
    if (self->m_listenerInfo != NULL && !(0.0f >= maxDist) && (self->m_listenerInfo->m_bitmask18 & (1u << idx)) != 0u) {
        return self->m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// ---- Slot [1]: CommitDirtyParams (8 shapes) ----

// FUNCTION: KTSL2 0x1403e7790
void EmitterPoint::CommitDirtyParams() {
    if ((m_dirtyFlags & 0x1fu) == 0) {
        return;
    }
    if ((m_dirtyFlags & 1u) != 0 && !Vec4Equal(m_ptE0, m_baseVec60)) {
        CopyVec4(m_ptE0, m_baseVec60);
        m_dirtyFlags |= 0x100u;
    }
    if ((m_dirtyFlags & 8u) != 0 && !Vec4Equal(m_ptF0, m_baseVec90)) {
        CopyVec4(m_ptF0, m_baseVec90);
        m_dirtyFlags |= 0x800u;
    }
    if ((m_dirtyFlags & 0x10u) != 0 && m_pt124 != m_baseFloatA0) {
        m_pt124 = m_baseFloatA0;
        m_dirtyFlags |= 0x1000u;
    }
    m_dirtyFlags &= ~0x1fu;
}

// FUNCTION: KTSL2 0x1403e79b0
void EmitterSphere::CommitDirtyParams() { CommitDirtyParamsTransform(this); }
// FUNCTION: KTSL2 0x1403e73a0
void EmitterBox::CommitDirtyParams() { CommitDirtyParamsTransform(this); }
// FUNCTION: KTSL2 0x1403e74f0
void EmitterPolyLine::CommitDirtyParams() { CommitDirtyParamsTransform(this); }
// FUNCTION: KTSL2 0x1403e7860
void EmitterPolygon::CommitDirtyParams() { CommitDirtyParamsTransform(this); }
// FUNCTION: KTSL2 0x1403e7640
void EmitterPointCloud::CommitDirtyParams() { CommitDirtyParamsTransform(this); }
// FUNCTION: KTSL2 0x1403e7b00
void EmitterGrid2D::CommitDirtyParams() { CommitDirtyParamsTransform(this); }
// FUNCTION: KTSL2 0x1403e7c50
void EmitterVoxelGrid3D::CommitDirtyParams() { CommitDirtyParamsTransform(this); }

// ---- Slot [2]: SyncCommittedParams (8 shapes) ----

// FUNCTION: KTSL2 0x1403de1b0
bool EmitterPoint::SyncCommittedParams(uint32_t invalidateMask) {
    uint32_t flags = m_dirtyFlags;
    bool changed = false;
    uint32_t infoMask = 0;
    if ((flags & 0x1f00u) != 0) {
        if ((flags & 0x100u) != 0) {
            CopyVec4(m_pt100, m_ptE0);
            invalidateMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x800u) != 0) {
            CopyVec4(m_pt110, m_ptF0);
            infoMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x1000u) != 0) {
            m_pt124 = m_pt120;
            changed = true;
        }
        m_dirtyFlags = flags & ~0x1f00u;
    }
    return FinalizeSyncMasks(this, invalidateMask, changed, infoMask);
}

// FUNCTION: KTSL2 0x1403de530
bool EmitterSphere::SyncCommittedParams(uint32_t invalidateMask) {
    uint32_t flags = m_dirtyFlags;
    bool changed = false;
    uint32_t infoMask = 0;
    if ((flags & 0x1f00u) != 0) {
        if ((flags & 0x100u) != 0 && !Vec4Equal(m_transform.m_pos, m_prevPos)) {
            CopyVec4(m_transform.m_pos, m_prevPos);
            m_transform.m_hasPos = 2;
            m_transform.m_dirty = true;
            invalidateMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x200u) != 0 && !Vec4Equal(m_transform.m_rot, m_prevRot)) {
            CopyVec4(m_transform.m_rot, m_prevRot);
            m_transform.m_hasRot = 2;
            m_transform.m_dirty = true;
            invalidateMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x400u) != 0 && !Vec4Equal(m_transform.m_scale, m_prevScale)) {
            CopyVec4(m_transform.m_scale, m_prevScale);
            m_transform.m_hasScale = 2;
            m_transform.m_dirty = true;
            invalidateMask = 0xffffffffu;
            changed = true;
            XMVECTOR v = _mm_mul_ps(_mm_set1_ps(m_radius / 3.14159265f), m_transform.m_scale);
            m_radiusDivPi = _mm_cvtss_f32(v);
            float vy = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
            if (vy > m_radiusDivPi) {
                m_radiusDivPi = vy;
            }
            float vz = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
            if (vz > m_radiusDivPi) {
                m_radiusDivPi = vz;
            }
        }
        if ((flags & 0x800u) != 0 && !Vec4Equal(m_transform.m_extra30, m_prevExtra)) {
            CopyVec4(m_transform.m_extra30, m_prevExtra);
            infoMask = 0xffffffffu;
            changed = true;
        }
        if ((flags & 0x1000u) != 0 && m_transform.m_extra40 != m_prevFloat) {
            m_transform.m_extra40 = m_prevFloat;
            changed = true;
        }
        m_dirtyFlags = flags & ~0x1f00u;
    }
    return FinalizeSyncMasks(this, invalidateMask, changed, infoMask);
}

// FUNCTION: KTSL2 0x1403dda60
bool EmitterBox::SyncCommittedParams(uint32_t invalidateMask) {
    return SyncCommittedParamsBoxLike(this, invalidateMask, m_halfExtents, m_diagDivPi);
}
// FUNCTION: KTSL2 0x1403ddcd0
bool EmitterPolyLine::SyncCommittedParams(uint32_t invalidateMask) {
    return SyncCommittedParamsBoxLike(this, invalidateMask, m_boundsSize, m_diagDivPi);
}
// FUNCTION: KTSL2 0x1403de2c0
bool EmitterPolygon::SyncCommittedParams(uint32_t invalidateMask) {
    return SyncCommittedParamsBoxLike(this, invalidateMask, m_boundsSize, m_diagDivPi);
}
// FUNCTION: KTSL2 0x1403ddf40
bool EmitterPointCloud::SyncCommittedParams(uint32_t invalidateMask) {
    return SyncCommittedParamsBoxLike(this, invalidateMask, m_boundsSize, m_diagDivPi);
}
// FUNCTION: KTSL2 0x1403de7c0
bool EmitterGrid2D::SyncCommittedParams(uint32_t invalidateMask) {
    return SyncCommittedParamsBoxLike(this, invalidateMask, m_boundsSize, m_diagDivPi);
}
// FUNCTION: KTSL2 0x1403dea30
bool EmitterVoxelGrid3D::SyncCommittedParams(uint32_t invalidateMask) {
    return SyncCommittedParamsBoxLike(this, invalidateMask, m_boundsSize, m_diagDivPi);
}

// ---- Slot [4]: GetListenerClosestDir (8 shapes) ----

// FUNCTION: KTSL2 0x1403e9870
const XMVECTOR* EmitterPoint::GetListenerClosestDir(uint32_t idx) { return &m_caches[idx].m_vec1; }
// FUNCTION: KTSL2 0x1403e98b0
const XMVECTOR* EmitterSphere::GetListenerClosestDir(uint32_t idx) { return &m_caches[idx].m_vec1; }
// FUNCTION: KTSL2 0x1403e9410
const XMVECTOR* EmitterBox::GetListenerClosestDir(uint32_t idx) { return &m_caches[idx].m_vec1; }
// FUNCTION: KTSL2 0x1403e9430
const XMVECTOR* EmitterPolyLine::GetListenerClosestDir(uint32_t idx) { return m_caches[idx].ComputeAverageDir(); }
// FUNCTION: KTSL2 0x1403e9890
const XMVECTOR* EmitterPolygon::GetListenerClosestDir(uint32_t idx) { return m_caches[idx].ComputeAverageDir(); }
// FUNCTION: KTSL2 0x1403e9820
const XMVECTOR* EmitterPointCloud::GetListenerClosestDir(uint32_t idx) {
    MultiPointCache& cache = m_caches[idx];
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        return cache.ComputeAverageDirSubset(m_sortIndices, n);
    }
    return cache.ComputeAverageDir();
}
// FUNCTION: KTSL2 0x1403e98d0
const XMVECTOR* EmitterGrid2D::GetListenerClosestDir(uint32_t idx) {
    MultiPointCache& cache = m_caches[idx];
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        return cache.ComputeAverageDirSubset(m_sortIndices, n);
    }
    return cache.ComputeAverageDir();
}
// FUNCTION: KTSL2 0x1403e9920
const XMVECTOR* EmitterVoxelGrid3D::GetListenerClosestDir(uint32_t idx) {
    MultiPointCache& cache = m_caches[idx];
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        return cache.ComputeAverageDirSubset(m_sortIndices, n);
    }
    return cache.ComputeAverageDir();
}

// ---- Slot [8]: GetListenerMinDist (8 shapes) ----

// FUNCTION: KTSL2 0x1403e8f90
float EmitterPoint::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_dist; }
// FUNCTION: KTSL2 0x1403e8fd0
float EmitterSphere::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_dist; }
// FUNCTION: KTSL2 0x1403e8f30
float EmitterBox::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_dist; }
// FUNCTION: KTSL2 0x1403e8f50
float EmitterPolyLine::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_minDist; }
// FUNCTION: KTSL2 0x1403e8fb0
float EmitterPolygon::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_minDist; }
// FUNCTION: KTSL2 0x1403e8f70
float EmitterPointCloud::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_minDist; }
// FUNCTION: KTSL2 0x1403e8ff0
float EmitterGrid2D::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_minDist; }
// FUNCTION: KTSL2 0x1403e9010
float EmitterVoxelGrid3D::GetListenerMinDist(uint32_t idx) { return m_caches[idx].m_minDist; }

// ---- Slot [10]: GetSpreadRadius (8 shapes) ----

// FUNCTION: KTSL2 0x1403e9080
int32_t EmitterPoint::GetSpreadRadius(float* out) { if (out != NULL) *out = 0.0f; return 0; }
// FUNCTION: KTSL2 0x1403e90b0
int32_t EmitterSphere::GetSpreadRadius(float* out) { if (out != NULL) *out = m_radiusDivPi; return 1; }
// FUNCTION: KTSL2 0x1403e9030
int32_t EmitterBox::GetSpreadRadius(float* out) { if (out != NULL) *out = m_diagDivPi; return 1; }
// FUNCTION: KTSL2 0x1403e9050
int32_t EmitterPolyLine::GetSpreadRadius(float* out) { if (out != NULL) *out = m_diagDivPi; return 1; }
// FUNCTION: KTSL2 0x1403e9090
int32_t EmitterPolygon::GetSpreadRadius(float* out) { if (out != NULL) *out = m_diagDivPi; return 1; }
// FUNCTION: KTSL2 0x1403e9070
int32_t EmitterPointCloud::GetSpreadRadius(float* out) { if (out != NULL) *out = 0.0f; return 0; }
// FUNCTION: KTSL2 0x1403e90d0
int32_t EmitterGrid2D::GetSpreadRadius(float* out) { if (out != NULL) *out = 0.0f; return 0; }
// FUNCTION: KTSL2 0x1403e90e0
int32_t EmitterVoxelGrid3D::GetSpreadRadius(float* out) { if (out != NULL) *out = 0.0f; return 0; }

// ---- Slot [21]: UpdateAndCalcAttenuation (8 shapes) ----

// FUNCTION: KTSL2 0x1403e1410
float EmitterPoint::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                             const XMVECTOR* listenerVel,
                                             float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &m_pt100, &m_pt110);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e15a0
float EmitterSphere::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                              const XMVECTOR* listenerVel,
                                              float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &m_caches[idx].m_vec0, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e1150
float EmitterBox::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                           const XMVECTOR* listenerVel,
                                           float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &m_caches[idx].m_vec0, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e1200
float EmitterPolyLine::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                                const XMVECTOR* listenerVel,
                                                float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        const XMVECTOR* avg = m_caches[idx].ComputeAverageDir();
        XMVECTOR worldPos;
        TransformLocalToWorld(&worldPos, avg);
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &worldPos, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e14b0
float EmitterPolygon::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                               const XMVECTOR* listenerVel,
                                               float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        const XMVECTOR* avg = m_caches[idx].ComputeAverageDir();
        XMVECTOR worldPos;
        TransformLocalToWorld(&worldPos, avg);
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &worldPos, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e12f0
float EmitterPointCloud::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                                  const XMVECTOR* listenerVel,
                                                  float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        MultiPointCache& cache = m_caches[idx];
        const XMVECTOR* avg = (m_sortCount != 0)
            ? cache.ComputeAverageDirSubset(m_sortIndices, (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount)
            : cache.ComputeAverageDir();
        XMVECTOR worldPos;
        TransformLocalToWorld(&worldPos, avg);
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &worldPos, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e1650
float EmitterGrid2D::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                              const XMVECTOR* listenerVel,
                                              float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        MultiPointCache& cache = m_caches[idx];
        const XMVECTOR* avg = (m_sortCount != 0)
            ? cache.ComputeAverageDirSubset(m_sortIndices, (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount)
            : cache.ComputeAverageDir();
        XMVECTOR worldPos;
        TransformLocalToWorld(&worldPos, avg);
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &worldPos, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// FUNCTION: KTSL2 0x1403e1770
float EmitterVoxelGrid3D::UpdateAndCalcAttenuation(uint32_t idx, const XMVECTOR* listenerPos,
                                                   const XMVECTOR* listenerVel,
                                                   float dist, float maxDist) {
    if (m_listenerInfo != NULL && !(0.0f >= maxDist)) {
        MultiPointCache& cache = m_caches[idx];
        const XMVECTOR* avg = (m_sortCount != 0)
            ? cache.ComputeAverageDirSubset(m_sortIndices, (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount)
            : cache.ComputeAverageDir();
        XMVECTOR worldPos;
        TransformLocalToWorld(&worldPos, avg);
        m_listenerInfo->Update(idx, listenerPos, listenerVel, &worldPos, &m_transform.m_extra30);
        return m_listenerInfo->CalcAttenuation(idx, dist, maxDist);
    }
    return 1.0f;
}

// ---- Slot [22]: CalcListenerAttenuation (8 shapes) ----

// FUNCTION: KTSL2 0x1403e9230
float EmitterPoint::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e92b0
float EmitterSphere::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e90f0
float EmitterBox::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e91b0
float EmitterPolyLine::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e9270
float EmitterPolygon::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e91f0
float EmitterPointCloud::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e92f0
float EmitterGrid2D::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }
// FUNCTION: KTSL2 0x1403e9330
float EmitterVoxelGrid3D::CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) { return CalcListenerAttenuationImpl(this, idx, dist, maxDist); }

// ---- Slot [24]: UpdateRampTargets (8 shapes) ----

// FUNCTION: KTSL2 0x1403e1dc0
void EmitterPoint::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    if (m_rampState != NULL) {
        m_caches[idx].UpdateRamp(m_rampState, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
    }
}
// FUNCTION: KTSL2 0x1403e1f70
void EmitterSphere::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    if (m_rampState != NULL) {
        m_caches[idx].UpdateRamp(m_rampState, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
    }
}
// FUNCTION: KTSL2 0x1403e1890
void EmitterBox::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    if (m_rampState != NULL) {
        m_caches[idx].UpdateRamp(m_rampState, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
    }
}
// FUNCTION: KTSL2 0x1403e18f0
void EmitterPolyLine::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    if (m_rampState != NULL) {
        m_caches[idx].UpdateRamp(m_rampState, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
    }
}
// FUNCTION: KTSL2 0x1403e1e20
void EmitterPolygon::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    if (m_rampState != NULL) {
        m_caches[idx].UpdateRamp(m_rampState, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
    }
}
// FUNCTION: KTSL2 0x1403e1ce0
void EmitterPointCloud::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    ChannelRampState* ramp = m_rampState;
    if (ramp != NULL) {
        MultiPointCache* cache = &m_caches[idx];
        if (m_sortCount != 0) {
            uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
            cache->UpdateRampSubset(ramp, idx, listenerPos, obstCtx, deltaSamples, rampSamples, m_sortIndices, n);
        } else {
            cache->UpdateRamp(ramp, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
        }
    }
}
// FUNCTION: KTSL2 0x1403e1fd0
void EmitterGrid2D::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    ChannelRampState* ramp = m_rampState;
    if (ramp != NULL) {
        MultiPointCache* cache = &m_caches[idx];
        if (m_sortCount != 0) {
            uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
            cache->UpdateRampSubset(ramp, idx, listenerPos, obstCtx, deltaSamples, rampSamples, m_sortIndices, n);
        } else {
            cache->UpdateRamp(ramp, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
        }
    }
}
// FUNCTION: KTSL2 0x1403e20b0
void EmitterVoxelGrid3D::UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx, uint32_t deltaSamples, uint32_t rampSamples) {
    ChannelRampState* ramp = m_rampState;
    if (ramp != NULL) {
        MultiPointCache* cache = &m_caches[idx];
        if (m_sortCount != 0) {
            uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
            cache->UpdateRampSubset(ramp, idx, listenerPos, obstCtx, deltaSamples, rampSamples, m_sortIndices, n);
        } else {
            cache->UpdateRamp(ramp, idx, listenerPos, obstCtx, deltaSamples, rampSamples);
        }
    }
}

// ---- Slot [27]: GetTransformExtra40 (8 shapes) ----

// FUNCTION: KTSL2 0x1403e93a0
float EmitterPoint::GetTransformExtra40() { return m_pt124; }
// FUNCTION: KTSL2 0x1403e93c0
float EmitterSphere::GetTransformExtra40() { return m_transform.m_extra40; }
// FUNCTION: KTSL2 0x1403e9370
float EmitterBox::GetTransformExtra40() { return m_transform.m_extra40; }
// FUNCTION: KTSL2 0x1403e9380
float EmitterPolyLine::GetTransformExtra40() { return m_transform.m_extra40; }
// FUNCTION: KTSL2 0x1403e93b0
float EmitterPolygon::GetTransformExtra40() { return m_transform.m_extra40; }
// FUNCTION: KTSL2 0x1403e9390
float EmitterPointCloud::GetTransformExtra40() { return m_transform.m_extra40; }
// FUNCTION: KTSL2 0x1403e93d0
float EmitterGrid2D::GetTransformExtra40() { return m_transform.m_extra40; }
// FUNCTION: KTSL2 0x1403e93e0
float EmitterVoxelGrid3D::GetTransformExtra40() { return m_transform.m_extra40; }

// ============================================================================
// Cluster M1-B Batch 2: ClampMonoGain + Slots [13], [14], [16], [18], [25]
// and SinglePoint Slots [15], [17], [19] (50 functions)
// ============================================================================

static __forceinline bool IsNaNF(float v) {
    return (*reinterpret_cast<const uint32_t*>(&v) & 0x7fffffffu) > 0x7f800000u;
}

// FUNCTION: KTSL2 0x1403f8780
int32_t SpatialEmitterBase::CalcMonoMixScaled(uint32_t idx, const void* panCfg, float* outMono,
                                              float unused5, float gain) {
    (void)idx;
    (void)panCfg;
    (void)unused5;
    if (IsNaNF(gain)) {
        *outMono = 1.0f;
        return 0;
    }
    if (gain <= 0.0f) {
        *outMono = 0.0f;
        return 0;
    }
    *outMono = 1.0f;
    if (1.0f > gain) {
        *outMono = gain;
    }
    return 0;
}

// ---- Slot [13]: CalcMonoMix (8 shapes) ----

static __forceinline int32_t CalcMonoMixSingleImpl(SpatialEmitterBase* self, uint32_t idx,
                                                   float* outMono, bool useRamp) {
    *outMono = 1.0f;
    if (useRamp && self->m_rampState != NULL) {
        float g = self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
        if (!IsNaNF(g)) {
            *outMono = g;
        }
    }
    return 0;
}

template <typename SegEmitterT>
static __forceinline int32_t CalcMonoMixSegmentImpl(SegEmitterT* self, uint32_t idx,
                                                    float* outMono, bool useRamp) {
    if (!useRamp || self->m_rampState == NULL) {
        *outMono = 1.0f;
        return 0;
    }
    MultiPointCache& cache = self->m_caches[idx];
    float* rampGains = &self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
    *outMono = 0.0f;
    float sumG = 0.0f;
    float maxW = 1.0f;
    bool empty = true;
    for (uint32_t i = 0; i < self->m_segmentCount; ++i) {
        float lenParam = self->m_extra100[i];
        if (lenParam <= 0.0f) {
            continue;
        }
        if (i >= cache.m_pointCount) {
            continue;
        }
        uint32_t mask = 1u << (i & 7u);
        if ((cache.m_dirtyMask[i >> 3] & mask & cache.m_activeMask[i >> 3]) == 0) {
            continue;
        }
        float d = cache.m_dists[i];
        if (d < 0.0f) {
            continue;
        }
        float num = 1.0f + logf(lenParam + 1.0f);
        float w = (num / 10000.0f > d) ? 10000.0f : (num / d);
        if (IsNaNF(w)) {
            continue;
        }
        if (w < maxW) {
            float nw = w / maxW;
            *outMono += nw;
            float g = rampGains[i];
            if (IsNaNF(g)) {
                sumG += nw;
            } else {
                sumG += g * nw;
            }
        } else {
            float scale = maxW / w;
            *outMono = (*outMono) * scale + 1.0f;
            maxW = w;
            sumG = scale * sumG;
            float g = rampGains[i];
            if (IsNaNF(g)) {
                sumG += 1.0f;
            } else {
                sumG += g;
            }
        }
        empty = false;
    }
    if (empty) {
        return -4;
    }
    float totalW = *outMono;
    if (!(totalW >= 0.0f)) {
        totalW = -totalW;
    }
    *outMono = sumG / totalW;
    if (IsNaNF(*outMono)) {
        *outMono = 0.0f;
    }
    return 0;
}

template <typename GridEmitterT>
static __forceinline int32_t CalcMonoMixGridImpl(GridEmitterT* self, uint32_t idx,
                                                 const uint32_t& totalCount, float* outMono, bool useRamp) {
    if (!useRamp || self->m_rampState == NULL) {
        *outMono = 1.0f;
        return 0;
    }
    MultiPointCache& cache = self->m_caches[idx];
    float* rampGains = &self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
    *outMono = 0.0f;
    float sumG = 0.0f;
    float maxW = 1.0f;
    bool empty = true;
    if (self->m_sortCount != 0) {
        uint32_t n = (self->m_sortedActive < self->m_sortCount) ? self->m_sortedActive : self->m_sortCount;
        if (n == 0) {
            goto done;
        }
        for (uint32_t k = 0; k < n; ++k) {
            uint32_t i = self->m_sortIndices[k];
            if (i >= cache.m_pointCount) {
                continue;
            }
            uint32_t mask = 1u << (i & 7u);
            if ((cache.m_dirtyMask[i >> 3] & mask & cache.m_activeMask[i >> 3]) == 0) {
                continue;
            }
            float d = cache.m_dists[i];
            if (d < 0.0f) {
                continue;
            }
            float w = (d < 0.0001f) ? 10000.0f : (1.0f / d);
            if (IsNaNF(w)) {
                continue;
            }
            if (w < maxW) {
                float nw = w / maxW;
                *outMono += nw;
                float g = rampGains[i];
                if (IsNaNF(g)) {
                    sumG += nw;
                } else {
                    sumG += g * nw;
                }
            } else {
                float scale = maxW / w;
                *outMono = (*outMono) * scale + 1.0f;
                sumG = scale * sumG;
                maxW = w;
                float g = rampGains[i];
                if (IsNaNF(g)) {
                    sumG += 1.0f;
                } else {
                    sumG += g;
                }
            }
            empty = false;
        }
    } else {
        for (uint32_t i = 0; i < totalCount; ++i) {
            if (i >= cache.m_pointCount) {
                continue;
            }
            uint32_t mask = 1u << (i & 7u);
            if ((cache.m_dirtyMask[i >> 3] & mask & cache.m_activeMask[i >> 3]) == 0) {
                continue;
            }
            float d = cache.m_dists[i];
            if (d < 0.0f) {
                continue;
            }
            float w = (d < 0.0001f) ? 10000.0f : (1.0f / d);
            if (IsNaNF(w)) {
                continue;
            }
            if (w < maxW) {
                float nw = w / maxW;
                *outMono += nw;
                float g = rampGains[i];
                if (IsNaNF(g)) {
                    sumG += nw;
                } else {
                    sumG += g * nw;
                }
            } else {
                float scale = maxW / w;
                *outMono = (*outMono) * scale + 1.0f;
                sumG = scale * sumG;
                maxW = w;
                float g = rampGains[i];
                if (IsNaNF(g)) {
                    sumG += 1.0f;
                } else {
                    sumG += g;
                }
            }
            empty = false;
        }
    }
    if (empty) {
        return -4;
    }
    {
        float totalW = *outMono;
        if (totalW != 0.0f) {
            if (totalW < 0.0f) {
                totalW = -totalW;
            }
            *outMono = sumG / totalW;
        }
    }
done:
    if (IsNaNF(*outMono)) {
        *outMono = 0.0f;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403f8ff0
int32_t EmitterPoint::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixSingleImpl(this, idx, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f93d0
int32_t EmitterSphere::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixSingleImpl(this, idx, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f8720
int32_t EmitterBox::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixSingleImpl(this, idx, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f87f0
int32_t EmitterPolyLine::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixSegmentImpl(this, idx, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f9050
int32_t EmitterPolygon::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixSegmentImpl(this, idx, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f8b70
int32_t EmitterPointCloud::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixGridImpl(this, idx, m_pointCount, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f9430
int32_t EmitterGrid2D::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixGridImpl(this, idx, m_cellCount, outMono, useRamp);
}
// FUNCTION: KTSL2 0x1403f98b0
int32_t EmitterVoxelGrid3D::CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp) {
    (void)panCfg; (void)unused5;
    return CalcMonoMixGridImpl(this, idx, m_cellCount, outMono, useRamp);
}

// ---- Slots [14] & [15]: CalcStereoMixScaled (8) & SinglePoint CalcStereoMix (3) ----

template <typename SingleEmitterT>
static __forceinline int32_t CalcStereoMixSingleImpl(SingleEmitterT* self, uint32_t idx,
                                                     const void* panCfg, float* out2,
                                                     float spread, bool useRamp, bool flatEl) {
    SinglePointCache& c = self->m_caches[idx];
    float az = c.m_az;
    float el = c.m_el;
    float outAz = 0.0f;
    float outEl = 0.0f;
    if (flatEl) {
        el = 1.0f;
    }
    CalcAzimuthElevation(panCfg, az, el, &outAz, &outEl, false);
    CalcPan20(out2, outAz, spread);
    if (useRamp && self->m_rampState != NULL) {
        float g = self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
        if (!IsNaNF(g)) {
            out2[0] *= g;
            out2[1] *= g;
        }
    }
    return 0;
}

template <typename SingleEmitterT>
static __forceinline int32_t CalcStereoMixScaledSingleImpl(SingleEmitterT* self, uint32_t idx,
                                                           const void* panCfg, float* out2,
                                                           float spread, float gain, bool flatEl) {
    if (IsNaNF(gain)) {
        gain = 1.0f;
    } else if (gain <= 0.0f) {
        out2[0] = out2[1] = 0.0f;
        return 0;
    }
    SinglePointCache& c = self->m_caches[idx];
    float az = c.m_az;
    float el = c.m_el;
    float outAz = 0.0f;
    float outEl = 0.0f;
    if (flatEl) {
        el = 1.0f;
    }
    CalcAzimuthElevation(panCfg, az, el, &outAz, &outEl, false);
    CalcPan20(out2, outAz, spread);
    if (gain < 1.0f) {
        out2[0] *= gain;
        out2[1] *= gain;
    }
    return 0;
}

static __forceinline int32_t CalcStereoMixScaledMultiImpl(SpatialEmitterBase* self, uint32_t idx,
                                                          const void* panCfg, float* out2,
                                                          float spread, float gain, bool flatEl) {
    if (IsNaNF(gain)) {
        gain = 1.0f;
    } else if (gain <= 0.0f) {
        out2[0] = 0.0f;
        out2[1] = 0.0f;
        return 0;
    }
    int32_t ret = self->CalcStereoMix(idx, panCfg, out2, spread, false, flatEl);
    if (ret == 0 && gain < 1.0f) {
        out2[0] *= gain;
        out2[1] *= gain;
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403faf40
int32_t EmitterPoint::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcStereoMixSingleImpl(this, idx, panCfg, out2, spread, useRamp, flatEl);
}
// FUNCTION: KTSL2 0x1403fb840
int32_t EmitterSphere::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcStereoMixSingleImpl(this, idx, panCfg, out2, spread, useRamp, flatEl);
}
// FUNCTION: KTSL2 0x1403f9d30
int32_t EmitterBox::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcStereoMixSingleImpl(this, idx, panCfg, out2, spread, useRamp, flatEl);
}

// FUNCTION: KTSL2 0x1403fb060
int32_t EmitterPoint::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledSingleImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403fb960
int32_t EmitterSphere::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledSingleImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403f9e50
int32_t EmitterBox::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledSingleImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403fa540
int32_t EmitterPolyLine::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledMultiImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403fb750
int32_t EmitterPolygon::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledMultiImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403fae50
int32_t EmitterPointCloud::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledMultiImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403fc2d0
int32_t EmitterGrid2D::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledMultiImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403fcbe0
int32_t EmitterVoxelGrid3D::CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl) {
    return CalcStereoMixScaledMultiImpl(this, idx, panCfg, out2, spread, gain, flatEl);
}

// ---- Slots [16] & [17]: Calc51MixScaled (8) & SinglePoint Calc51Mix (3) ----

template <typename SingleEmitterT>
static __forceinline int32_t Calc51MixSingleImpl(SingleEmitterT* self, uint32_t idx,
                                                 const void* panCfg, float spread, float* out6,
                                                 float lfe, bool useRamp, bool flatEl) {
    SinglePointCache& c = self->m_caches[idx];
    float az = c.m_az;
    float el = c.m_el;
    float outAz = 0.0f;
    float outEl = 0.0f;
    if (flatEl) {
        el = 1.0f;
    }
    CalcAzimuthElevation(panCfg, az, el, &outAz, &outEl, false);
    CalcPan51(out6, outAz, outEl, spread, lfe);
    if (useRamp && self->m_rampState != NULL) {
        float g = self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
        if (!IsNaNF(g)) {
            for (int i = 0; i < 6; ++i) {
                out6[i] *= g;
            }
        }
    }
    return 0;
}

template <typename SingleEmitterT>
static __forceinline int32_t Calc51MixScaledSingleImpl(SingleEmitterT* self, uint32_t idx,
                                                       const void* panCfg, float spread, float* out6,
                                                       float lfe, float gain, bool flatEl) {
    if (IsNaNF(gain)) {
        gain = 1.0f;
    } else if (gain <= 0.0f) {
        out6[0] = out6[1] = out6[2] = out6[3] = out6[4] = out6[5] = 0.0f;
        return 0;
    }
    SinglePointCache& c = self->m_caches[idx];
    float az = c.m_az;
    float el = c.m_el;
    float outAz = 0.0f;
    float outEl = 0.0f;
    if (flatEl) {
        el = 1.0f;
    }
    CalcAzimuthElevation(panCfg, az, el, &outAz, &outEl, false);
    CalcPan51(out6, outAz, outEl, spread, lfe);
    if (gain < 1.0f) {
        for (int i = 0; i < 6; ++i) {
            out6[i] *= gain;
        }
    }
    return 0;
}

static __forceinline int32_t Calc51MixScaledMultiImpl(SpatialEmitterBase* self, uint32_t idx,
                                                      const void* panCfg, float spread, float* out6,
                                                      float lfe, float gain, bool flatEl) {
    if (IsNaNF(gain)) {
        gain = 1.0f;
    } else if (gain <= 0.0f) {
        memset(out6, 0, sizeof(float) * 6);
        return 0;
    }
    int32_t ret = self->Calc51Mix(idx, panCfg, spread, out6, lfe, false, flatEl);
    if (ret == 0 && gain < 1.0f) {
        for (int i = 0; i < 6; ++i) {
            out6[i] *= gain;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403edb80
int32_t EmitterPoint::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return Calc51MixSingleImpl(this, idx, panCfg, spread, out6, lfe, useRamp, flatEl);
}
// FUNCTION: KTSL2 0x1403eeaf0
int32_t EmitterSphere::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return Calc51MixSingleImpl(this, idx, panCfg, spread, out6, lfe, useRamp, flatEl);
}
// FUNCTION: KTSL2 0x1403eb850
int32_t EmitterBox::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return Calc51MixSingleImpl(this, idx, panCfg, spread, out6, lfe, useRamp, flatEl);
}

// FUNCTION: KTSL2 0x1403edce0
int32_t EmitterPoint::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledSingleImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403eec50
int32_t EmitterSphere::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledSingleImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403eb9b0
int32_t EmitterBox::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledSingleImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403ec690
int32_t EmitterPolyLine::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledMultiImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403ee9c0
int32_t EmitterPolygon::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledMultiImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403eda50
int32_t EmitterPointCloud::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledMultiImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403f0080
int32_t EmitterGrid2D::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledMultiImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}
// FUNCTION: KTSL2 0x1403f1440
int32_t EmitterVoxelGrid3D::Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl) {
    return Calc51MixScaledMultiImpl(this, idx, panCfg, spread, out6, lfe, gain, flatEl);
}

// ---- Slots [18] & [19]: Calc71MixScaled (8) & SinglePoint Calc71Mix (3) ----

template <typename SingleEmitterT>
static __forceinline int32_t Calc71MixSingleImpl(SingleEmitterT* self, uint32_t idx,
                                                 const void* panCfg, float spread, float* out8,
                                                 float lfe, bool useRamp, bool use71, bool flatEl) {
    SinglePointCache& c = self->m_caches[idx];
    float az = c.m_az;
    float el = c.m_el;
    float outAz = 0.0f;
    float outEl = 0.0f;
    if (flatEl) {
        el = 1.0f;
    }
    CalcAzimuthElevation(panCfg, az, el, &outAz, &outEl, use71);
    if (use71) {
        CalcPan71(out8, outAz, outEl, spread, lfe);
    } else {
        CalcPan71Spread(out8, outAz, outEl, spread, lfe);
    }
    if (useRamp && self->m_rampState != NULL) {
        float g = self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
        if (!IsNaNF(g)) {
            for (int i = 0; i < 8; ++i) {
                out8[i] *= g;
            }
        }
    }
    return 0;
}

template <typename SingleEmitterT>
static __forceinline int32_t Calc71MixScaledSingleImpl(SingleEmitterT* self, uint32_t idx,
                                                       const void* panCfg, float spread, float* out8,
                                                       float lfe, float gain, bool use71, bool flatEl) {
    if (IsNaNF(gain)) {
        gain = 1.0f;
    } else if (gain <= 0.0f) {
        out8[0] = out8[1] = out8[2] = out8[3] = out8[4] = out8[5] = out8[6] = out8[7] = 0.0f;
        return 0;
    }
    SinglePointCache& c = self->m_caches[idx];
    float az = c.m_az;
    float el = c.m_el;
    float outAz = 0.0f;
    float outEl = 0.0f;
    if (flatEl) {
        el = 1.0f;
    }
    CalcAzimuthElevation(panCfg, az, el, &outAz, &outEl, use71);
    if (use71) {
        CalcPan71(out8, outAz, outEl, spread, lfe);
    } else {
        CalcPan71Spread(out8, outAz, outEl, spread, lfe);
    }
    if (gain < 1.0f) {
        for (int i = 0; i != 8; ++i) {
            out8[i] *= gain;
        }
    }
    return 0;
}

static __forceinline int32_t Calc71MixScaledMultiImpl(SpatialEmitterBase* self, uint32_t idx,
                                                      const void* panCfg, float spread, float* out8,
                                                      float lfe, float gain, bool use71, bool flatEl) {
    if (IsNaNF(gain)) {
        gain = 1.0f;
    } else if (gain <= 0.0f) {
        memset(out8, 0, sizeof(float) * 8);
        return 0;
    }
    int32_t ret = self->Calc71Mix(idx, panCfg, spread, out8, lfe, false, use71, flatEl);
    if (ret == 0 && gain < 1.0f) {
        for (int i = 0; i < 8; ++i) {
            out8[i] *= gain;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403f4080
int32_t EmitterPoint::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return Calc71MixSingleImpl(this, idx, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f5340
int32_t EmitterSphere::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return Calc71MixSingleImpl(this, idx, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f1570
int32_t EmitterBox::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return Calc71MixSingleImpl(this, idx, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}

// FUNCTION: KTSL2 0x1403f41f0
int32_t EmitterPoint::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledSingleImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f54b0
int32_t EmitterSphere::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledSingleImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f16e0
int32_t EmitterBox::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledSingleImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f26d0
int32_t EmitterPolyLine::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledMultiImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f51e0
int32_t EmitterPolygon::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledMultiImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f3f20
int32_t EmitterPointCloud::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledMultiImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f6d70
int32_t EmitterGrid2D::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledMultiImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f85c0
int32_t EmitterVoxelGrid3D::Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl) {
    return Calc71MixScaledMultiImpl(this, idx, panCfg, spread, out8, lfe, gain, use71, flatEl);
}

// ---- Slot [25]: GetRampGainAndCutoff (8 shapes) ----

static __forceinline int32_t GetRampGainAndCutoffSingleImpl(SpatialEmitterBase* self, uint32_t idx,
                                                            float* outGain, float* outCutoff,
                                                            bool useCurrent) {
    if (self->m_rampState == NULL) {
        *outGain = 1.0f;
        *outCutoff = 0.0f;
        return 0;
    }
    if ((self->m_rampState->m_initMask & (1u << idx)) == 0) {
        return -4;
    }
    if (useCurrent) {
        *outGain = self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
        *outCutoff = self->m_rampState->m_curCutoff[idx * self->m_rampState->m_channelCount];
    } else {
        *outGain = self->m_rampState->m_targetGain[idx * self->m_rampState->m_channelCount];
        *outCutoff = self->m_rampState->m_targetCutoff[idx * self->m_rampState->m_channelCount];
    }
    return 0;
}

static __forceinline int32_t GetRampGainAndCutoffSegmentImpl(SpatialEmitterBase* self, uint32_t idx,
                                                             float* outGain, float* outCutoff,
                                                             bool useCurrent) {
    ChannelRampState* ramp = self->m_rampState;
    if (ramp == NULL) {
        *outGain = 1.0f;
        *outCutoff = 0.0f;
        return 0;
    }
    if ((ramp->m_initMask & (1u << idx)) == 0) {
        return -4;
    }
    uint32_t chCount = ramp->m_channelCount;
    if (chCount != 0) {
        *outGain = 0.0f;
        *outCutoff = 20.0f;
        ChannelRampState* r = self->m_rampState;
        const float* gains;
        const float* cuts;
        if (useCurrent) {
            gains = &r->m_curGain[idx * r->m_channelCount];
            cuts = &r->m_curCutoff[idx * r->m_channelCount];
        } else {
            gains = &r->m_targetGain[idx * r->m_channelCount];
            cuts = &r->m_targetCutoff[idx * r->m_channelCount];
        }
        for (uint32_t i = 0; i < chCount; ++i, ++gains, ++cuts) {
            if (*outGain < 1.0f && *gains > *outGain) {
                *outGain = *gains;
            }
            if (*outCutoff > 0.0f && *outCutoff < 23500.0f) {
                if (*cuts <= 0.0f) {
                    *outCutoff = 0.0f;
                } else if (*cuts > *outCutoff) {
                    *outCutoff = *cuts;
                }
            }
        }
    } else {
        *outGain = 1.0f;
        *outCutoff = 0.0f;
    }
    return 0;
}

template <typename GridEmitterT>
static __forceinline int32_t GetRampGainAndCutoffGridImpl(GridEmitterT* self, uint32_t idx,
                                                          float* outGain, float* outCutoff,
                                                          bool useCurrent) {
    if (self->m_rampState == NULL) {
        *outGain = 1.0f;
        *outCutoff = 0.0f;
        return 0;
    }
    if ((self->m_rampState->m_initMask & (1u << idx)) == 0) {
        return -4;
    }
    uint32_t chCount = self->m_rampState->m_channelCount;
    if (chCount != 0) {
        *outGain = 0.0f;
        *outCutoff = 20.0f;
        const float* gains;
        const float* cuts;
        if (useCurrent) {
            gains = &self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount];
            cuts = &self->m_rampState->m_curCutoff[idx * self->m_rampState->m_channelCount];
        } else {
            gains = &self->m_rampState->m_targetGain[idx * self->m_rampState->m_channelCount];
            cuts = &self->m_rampState->m_targetCutoff[idx * self->m_rampState->m_channelCount];
        }
        if (self->m_sortCount != 0) {
            uint32_t n = (self->m_sortedActive < self->m_sortCount) ? self->m_sortedActive : self->m_sortCount;
            for (uint32_t k = 0; k < n; ++k) {
                uint32_t i = self->m_sortIndices[k];
                if (*outGain < 1.0f && gains[i] > *outGain) {
                    *outGain = gains[i];
                }
                if (*outCutoff > 0.0f && *outCutoff < 23500.0f) {
                    if (cuts[i] <= 0.0f) {
                        *outCutoff = 0.0f;
                    } else if (cuts[i] > *outCutoff) {
                        *outCutoff = cuts[i];
                    }
                }
            }
        } else {
            for (uint32_t i = 0; i < chCount; ++i, ++gains, ++cuts) {
                if (*outGain < 1.0f && *gains > *outGain) {
                    *outGain = *gains;
                }
                if (*outCutoff > 0.0f && *outCutoff < 23500.0f) {
                    if (*cuts <= 0.0f) {
                        *outCutoff = 0.0f;
                    } else if (*cuts > *outCutoff) {
                        *outCutoff = *cuts;
                    }
                }
            }
        }
    } else {
        *outGain = 1.0f;
        *outCutoff = 0.0f;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403ea8a0
int32_t EmitterPoint::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffSingleImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403eac40
int32_t EmitterSphere::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffSingleImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403e9f50
int32_t EmitterBox::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffSingleImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403ea000
int32_t EmitterPolyLine::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffSegmentImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403ea950
int32_t EmitterPolygon::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffSegmentImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403ea2f0
int32_t EmitterPointCloud::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffGridImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403eacf0
int32_t EmitterGrid2D::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffGridImpl(this, idx, outGain, outCutoff, useCurrent);
}
// FUNCTION: KTSL2 0x1403eb2a0
int32_t EmitterVoxelGrid3D::GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent) {
    return GetRampGainAndCutoffGridImpl(this, idx, outGain, outCutoff, useCurrent);
}

// ============================================================================
// Cluster M1-B Batch 3: MultiPoint Slots [15], [17], [19] (15 functions)
// ============================================================================

template <int N>
static __forceinline void AccumulatePanChannels(float* out, float* accRamp, float* maxW,
                                                float w, float* tmp, bool useRamp,
                                                const float* rampGains, uint32_t ptIdx) {
    if (w < *maxW) {
        float nw = w / (*maxW);
        if (N == 2) {
            tmp[0] *= nw;
            tmp[1] *= nw;
            out[0] += tmp[0];
            out[1] += tmp[1];
            if (useRamp) {
                float g = rampGains[ptIdx];
                if (IsNaNF(g)) {
                    accRamp[0] += tmp[0];
                    accRamp[1] += tmp[1];
                } else {
                    accRamp[0] += tmp[0] * g;
                    accRamp[1] += tmp[1] * g;
                }
            }
        } else if (useRamp) {
            float g = rampGains[ptIdx];
            if (IsNaNF(g)) {
                for (int c = 0; c < N; ++c) {
                    float v = tmp[c] * nw;
                    out[c] += v;
                    accRamp[c] += v;
                }
            } else {
                for (int c = 0; c < N; ++c) {
                    float v = tmp[c] * nw;
                    out[c] += v;
                    accRamp[c] += v * g;
                }
            }
        } else {
            for (int c = 0; c < N; ++c) {
                out[c] += tmp[c] * nw;
            }
        }
    } else {
        float scale = (*maxW) / w;
        if (N == 2) {
            *maxW = w;
            out[0] = out[0] * scale + tmp[0];
            out[1] = out[1] * scale + tmp[1];
            if (useRamp) {
                float g = rampGains[ptIdx];
                if (IsNaNF(g)) {
                    accRamp[0] = accRamp[0] * scale + tmp[0];
                    accRamp[1] = accRamp[1] * scale + tmp[1];
                } else {
                    accRamp[0] = tmp[0] * g + accRamp[0] * scale;
                    accRamp[1] = tmp[1] * g + accRamp[1] * scale;
                }
            }
        } else {
            if (useRamp) {
                float g = rampGains[ptIdx];
                if (IsNaNF(g)) {
                    for (int c = 0; c < N; ++c) {
                        out[c] = out[c] * scale + tmp[c];
                        accRamp[c] = accRamp[c] * scale + tmp[c];
                    }
                } else {
                    for (int c = 0; c < N; ++c) {
                        out[c] = out[c] * scale + tmp[c];
                        accRamp[c] = tmp[c] * g + accRamp[c] * scale;
                    }
                }
            } else {
                for (int c = 0; c < N; ++c) {
                    out[c] = out[c] * scale + tmp[c];
                }
            }
            *maxW = w;
        }
    }
}

template <int N>
static __forceinline void FinalizePanChannels(float* out, const float* accRamp, bool useRamp,
                                              bool checkNormPos) {
    float sumSq;
    if (N == 2) {
        sumSq = out[1] * out[1] + out[0] * out[0];
    } else if (N == 6) {
        sumSq = out[0] * out[0] + out[1] * out[1] + out[2] * out[2] +
                out[3] * out[3] + out[4] * out[4] + out[5] * out[5];
    } else {
        sumSq = out[0] * out[0] + out[1] * out[1] + out[2] * out[2] + out[3] * out[3] +
                out[4] * out[4] + out[5] * out[5] + out[6] * out[6] + out[7] * out[7];
    }
    float norm = sqrtf(sumSq);
    if (!checkNormPos || norm > 0.0f) {
        if (useRamp) {
            for (int c = 0; c < N; ++c) {
                out[c] = accRamp[c] / norm;
            }
        } else {
            for (int c = 0; c < N; ++c) {
                out[c] /= norm;
            }
        }
    }
    bool anyNaN;
    if (N == 2) {
        anyNaN = IsNaNF(out[0]) || IsNaNF(out[1]);
    } else if (N == 6) {
        anyNaN = IsNaNF(out[0]) || IsNaNF(out[1]) || IsNaNF(out[2]) ||
                 IsNaNF(out[3]) || IsNaNF(out[4]) || IsNaNF(out[5]);
    } else {
        anyNaN = IsNaNF(out[0]) || IsNaNF(out[1]) || IsNaNF(out[2]) || IsNaNF(out[3]) ||
                 IsNaNF(out[4]) || IsNaNF(out[5]) || IsNaNF(out[6]) || IsNaNF(out[7]);
    }
    if (anyNaN) {
        memset(out, 0, sizeof(float) * N);
    }
}

template <int N, typename SegEmitterT>
static __forceinline int32_t CalcMultiMixSegmentImpl(SegEmitterT* self, uint32_t idx,
                                                     const void* panCfg, float spread,
                                                     float* out, float lfe, bool useRamp,
                                                     bool use71, bool flatEl) {
    MultiPointCache& cache = self->m_caches[idx];
    float defaultEl = cache.m_scale08;
    memset(out, 0, sizeof(float) * N);
    const float* rampGains;
    if (useRamp && self->m_rampState == NULL) {
        useRamp = false;
    }
    rampGains = useRamp ? &self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount] : NULL;
    float accRamp[N];
    if (N == 2) {
        accRamp[0] = 0.0f;
        accRamp[1] = 0.0f;
    } else {
        memset(accRamp, 0, sizeof(float) * N);
    }
    float maxW = 1.0f;
    bool empty = true;
    for (uint32_t i = 0; i < self->m_segmentCount; ++i) {
        float lenParam = self->m_extra100[i];
        if (lenParam <= 0.0f) {
            continue;
        }
        if (i >= cache.m_pointCount) {
            continue;
        }
        uint32_t mask = 1u << (i & 7u);
        if ((cache.m_dirtyMask[i >> 3] & mask & cache.m_activeMask[i >> 3]) == 0) {
            continue;
        }
        float d = cache.m_dists[i];
        float az = cache.m_vals38[i];
        if (d < 0.0f) {
            continue;
        }
        float num = 1.0f + logf(lenParam + 1.0f);
        float w = (num / 10000.0f > d) ? 10000.0f : (num / d);
        if (IsNaNF(w)) {
            continue;
        }
        float outAz = 0.0f;
        float outEl = 0.0f;
        CalcAzimuthElevation(panCfg, az, flatEl ? 1.0f : defaultEl, &outAz, &outEl,
                             (N == 8) ? use71 : false);
        float tmp[N];
        if (N == 2) {
            CalcPan20(tmp, outAz, spread);
        } else if (N == 6) {
            CalcPan51(tmp, outAz, outEl, spread, lfe);
        } else {
            if (use71) {
                CalcPan71(tmp, outAz, outEl, spread, lfe);
            } else {
                CalcPan71Spread(tmp, outAz, outEl, spread, lfe);
            }
        }
        AccumulatePanChannels<N>(out, accRamp, &maxW, w, tmp, useRamp, rampGains, i);
        empty = false;
    }
    if (empty) {
        return -4;
    }
    FinalizePanChannels<N>(out, accRamp, useRamp, false);
    return 0;
}

template <int N, typename GridEmitterT, typename CountT>
static __forceinline int32_t CalcMultiMixGridImpl(GridEmitterT* self, uint32_t idx,
                                                  CountT totalCount, const void* panCfg,
                                                  float spread, float* out, float lfe,
                                                  bool useRamp, bool use71, bool flatEl) {
    MultiPointCache& cache = self->m_caches[idx];
    float defaultEl = cache.m_scale08;
    memset(out, 0, sizeof(float) * N);
    const float* rampGains;
    if (useRamp && self->m_rampState == NULL) {
        useRamp = false;
    }
    rampGains = useRamp ? &self->m_rampState->m_curGain[idx * self->m_rampState->m_channelCount] : NULL;
    float accRamp[N];
    if (N == 2) {
        accRamp[0] = 0.0f;
        accRamp[1] = 0.0f;
    } else {
        memset(accRamp, 0, sizeof(float) * N);
    }
    float maxW = 1.0f;
    bool empty = true;
    if (self->m_sortCount != 0) {
        uint32_t n = (self->m_sortedActive < self->m_sortCount) ? self->m_sortedActive : self->m_sortCount;
        if (n != 0) {
            for (uint32_t k = 0; k < n; ++k) {
                uint32_t i = self->m_sortIndices[k];
                if (i >= cache.m_pointCount) {
                    continue;
                }
                uint32_t mask = 1u << (i & 7u);
                if ((cache.m_dirtyMask[i >> 3] & mask & cache.m_activeMask[i >> 3]) == 0) {
                    continue;
                }
                float d = cache.m_dists[i];
                float az = cache.m_vals38[i];
                if (d < 0.0f) {
                    continue;
                }
                float w = (d < 0.0001f) ? 10000.0f : (1.0f / d);
                if (IsNaNF(w)) {
                    continue;
                }
                float outAz = 0.0f;
                float outEl = 0.0f;
                CalcAzimuthElevation(panCfg, az, flatEl ? 1.0f : defaultEl, &outAz, &outEl,
                                     (N == 8) ? use71 : false);
                float tmp[N];
                if (N == 2) {
                    CalcPan20(tmp, outAz, spread);
                } else if (N == 6) {
                    CalcPan51(tmp, outAz, outEl, spread, lfe);
                } else {
                    if (use71) {
                        CalcPan71(tmp, outAz, outEl, spread, lfe);
                    } else {
                        CalcPan71Spread(tmp, outAz, outEl, spread, lfe);
                    }
                }
                AccumulatePanChannels<N>(out, accRamp, &maxW, w, tmp, useRamp, rampGains, i);
                empty = false;
            }
            if (empty) {
                return -4;
            }
        }
    } else {
        for (uint32_t i = 0; i < totalCount; ++i) {
            if (i >= cache.m_pointCount) {
                continue;
            }
            uint32_t mask = 1u << (i & 7u);
            if ((cache.m_dirtyMask[i >> 3] & mask & cache.m_activeMask[i >> 3]) == 0) {
                continue;
            }
            float d = cache.m_dists[i];
            float az = cache.m_vals38[i];
            if (d < 0.0f) {
                continue;
            }
            float w = (d < 0.0001f) ? 10000.0f : (1.0f / d);
            if (IsNaNF(w)) {
                continue;
            }
            float outAz = 0.0f;
            float outEl = 0.0f;
            CalcAzimuthElevation(panCfg, az, flatEl ? 1.0f : defaultEl, &outAz, &outEl,
                                 (N == 8) ? use71 : false);
            float tmp[N];
            if (N == 2) {
                CalcPan20(tmp, outAz, spread);
            } else if (N == 6) {
                CalcPan51(tmp, outAz, outEl, spread, lfe);
            } else {
                if (use71) {
                    CalcPan71(tmp, outAz, outEl, spread, lfe);
                } else {
                    CalcPan71Spread(tmp, outAz, outEl, spread, lfe);
                }
            }
            AccumulatePanChannels<N>(out, accRamp, &maxW, w, tmp, useRamp, rampGains, i);
            empty = false;
        }
        if (empty) {
            return -4;
        }
    }
    FinalizePanChannels<N>(out, accRamp, useRamp, true);
    return 0;
}

// ---- Slot [15]: MultiPoint CalcStereoMix (5 shapes) ----

// FUNCTION: KTSL2 0x1403f9fa0
int32_t EmitterPolyLine::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcMultiMixSegmentImpl<2>(this, idx, panCfg, spread, out2, 0.0f, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403fb1b0
int32_t EmitterPolygon::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcMultiMixSegmentImpl<2>(this, idx, panCfg, spread, out2, 0.0f, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403fa630
int32_t EmitterPointCloud::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcMultiMixGridImpl<2, EmitterPointCloud, const uint32_t&>(this, idx, m_pointCount, panCfg, spread, out2, 0.0f, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403fbab0
int32_t EmitterGrid2D::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcMultiMixGridImpl<2, EmitterGrid2D, const uint32_t&>(this, idx, m_cellCount, panCfg, spread, out2, 0.0f, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403fc3c0
int32_t EmitterVoxelGrid3D::CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl) {
    return CalcMultiMixGridImpl<2, EmitterVoxelGrid3D, const uint32_t&>(this, idx, m_cellCount, panCfg, spread, out2, 0.0f, useRamp, false, flatEl);
}

// ---- Slot [17]: MultiPoint Calc51Mix (5 shapes) ----

// FUNCTION: KTSL2 0x1403ebb50
int32_t EmitterPolyLine::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return CalcMultiMixSegmentImpl<6>(this, idx, panCfg, spread, out6, lfe, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403ede80
int32_t EmitterPolygon::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return CalcMultiMixSegmentImpl<6>(this, idx, panCfg, spread, out6, lfe, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403ec7c0
int32_t EmitterPointCloud::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return CalcMultiMixGridImpl<6>(this, idx, m_pointCount, panCfg, spread, out6, lfe, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403eedf0
int32_t EmitterGrid2D::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return CalcMultiMixGridImpl<6>(this, idx, m_cellCount, panCfg, spread, out6, lfe, useRamp, false, flatEl);
}
// FUNCTION: KTSL2 0x1403f01b0
int32_t EmitterVoxelGrid3D::Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl) {
    return CalcMultiMixGridImpl<6>(this, idx, m_cellCount, panCfg, spread, out6, lfe, useRamp, false, flatEl);
}

// ---- Slot [19]: MultiPoint Calc71Mix (5 shapes) ----

// FUNCTION: KTSL2 0x1403f18b0
int32_t EmitterPolyLine::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return CalcMultiMixSegmentImpl<8>(this, idx, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f43c0
int32_t EmitterPolygon::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return CalcMultiMixSegmentImpl<8>(this, idx, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f2830
int32_t EmitterPointCloud::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return CalcMultiMixGridImpl<8>(this, idx, m_pointCount, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f5680
int32_t EmitterGrid2D::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return CalcMultiMixGridImpl<8>(this, idx, m_cellCount, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}
// FUNCTION: KTSL2 0x1403f6ed0
int32_t EmitterVoxelGrid3D::Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl) {
    return CalcMultiMixGridImpl<8>(this, idx, m_cellCount, panCfg, spread, out8, lfe, useRamp, use71, flatEl);
}

// ============================================================================
// Cluster M1-B Batch 4A: 7 Emitter Constructors + Slot [3] GetBoundingSphere (15 funcs)
// ============================================================================

static __forceinline void InitEmitterTransform(EmitterTransform& tf, bool useTlsIdentity) {
    StoreVec128(tf.m_pos, g_VecIdentityR3);
    StoreVec128(tf.m_rot, g_VecZero);
    tf.m_scale = _mm_set1_ps(1.0f);
    StoreVec128(tf.m_extra30, g_VecZero);
    tf.m_extra40 = -1.0f;
    tf.m_dirty = false;
    tf.m_isIdentity = true;
    tf.m_hasPos = 0;
    tf.m_hasRot = 0;
    tf.m_hasScale = 0;
    if (useTlsIdentity) {
        tf.m_mat = *Matrix_GetIdentityTls();
        tf.m_invMat = *Matrix_GetIdentityTls();
    } else {
        tf.m_mat = *Matrix_GetIdentity();
        tf.m_invMat = *Matrix_GetIdentity();
    }
}

static __forceinline XMVECTOR VecTransformRowMajor(FXMVECTOR v, const XMMATRIX& m) {
    return XMVector4Transform(v, m);
}

// Plain 16-byte POD copy (movaps/movups through a float[4] struct). Unlike _mm_storeu_ps this is a
// typed member store, so MSVC keeps values loaded from other members live across it (as the
// original's bounds initialisation does).
struct Float4Pod {
    float v[4];
};
static __forceinline void CopyVec4Pod(XMVECTOR& dst, const XMVECTOR& src) {
    *reinterpret_cast<Float4Pod*>(&dst) = *reinterpret_cast<const Float4Pod*>(&src);
}

static __forceinline bool IsVec3AllEq(FXMVECTOR v, float val) {
    return XMVectorGetX(v) == val && XMVectorGetY(v) == val && XMVectorGetZ(v) == val;
}

static __forceinline void StoreVec3(float* dst, FXMVECTOR v) {
    // Lane extraction / store order chosen to reproduce the original register allocation.
    float z = XMVectorGetZ(v);
    float y = XMVectorGetY(v);
    float x = XMVectorGetX(v);
    dst[1] = y;
    dst[2] = z;
    dst[0] = x;
}

// FUNCTION: KTSL2 0x1403dc040
EmitterPoint::EmitterPoint(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                           ChannelRampState* rampState, void* workBuf)
    : SpatialEmitterBase(id, 1, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    StoreVec128(m_ptE0, g_VecZero);
    StoreVec128(m_ptF0, g_VecZero);
    StoreVec128(m_pt100, g_VecZero);
    StoreVec128(m_pt110, g_VecZero);
    m_pt120 = -1.0f;
    m_pt124 = -1.0f;
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_distCache + maxListeners) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<SinglePointCache*>(p);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) SinglePointCache();
    }
}

// FUNCTION: KTSL2 0x1403dc620
EmitterSphere::EmitterSphere(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                             ChannelRampState* rampState, void* workBuf, float radius)
    : SpatialEmitterBase(id, 2, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    m_radius = radius;
    StoreVec128(m_prevPos, g_VecIdentityR3);
    StoreVec128(m_prevRot, g_VecZero);
    m_prevScale = _mm_set1_ps(1.0f);
    StoreVec128(m_prevExtra, g_VecZero);
    m_prevFloat = -1.0f;
    InitEmitterTransform(m_transform, false);
    m_radiusDivPi = radius / 3.1415927f;
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_distCache + maxListeners) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<SinglePointCache*>(p);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) SinglePointCache();
    }
}

// FUNCTION: KTSL2 0x1403db6d0
EmitterPolyLine::EmitterPolyLine(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                                 ChannelRampState* rampState, void* workBuf, uint32_t vertexCount,
                                 const XMVECTOR* vertices, uint32_t segmentCount,
                                 const void* segments, const float* extra100)
    : SpatialEmitterBase(id, 4, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    m_vertexCount = vertexCount;
    m_vertices = vertices;
    m_segmentCount = segmentCount;
    m_segments = segments;
    m_extra100 = extra100;
    StoreVec128(m_prevPos, g_VecIdentityR3);
    StoreVec128(m_prevRot, g_VecZero);
    m_prevScale = _mm_set1_ps(1.0f);
    StoreVec128(m_prevExtra, g_VecZero);
    m_prevFloat = -1.0f;
    InitEmitterTransform(m_transform, true);
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_distCache + maxListeners) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<MultiPointCache*>(p);
    CopyVec4Pod(m_boundsMin, g_VecIdentityR3.v);
    CopyVec4Pod(m_boundsSize, g_VecZero.v);
    m_diagDivPi = -1.0f;
    uint8_t* cacheWork = reinterpret_cast<uint8_t*>(reinterpret_cast<MultiPointCache*>(p) + m_maxListeners);
    uint32_t perCacheSize = MultiPointCache::CalcBufferSize(segmentCount);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) MultiPointCache(segmentCount, cacheWork);
        cacheWork += perCacheSize;
    }
    if (m_vertexCount != 0) {
        XMVECTOR vMax = m_vertices[0];
        for (uint32_t i = 1; i < m_vertexCount; ++i) {
            vMax = _mm_min_ps(vMax, m_vertices[i]);
            vMax = _mm_max_ps(vMax, m_vertices[i]);
        }
        XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMax, XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(m_vertices))), XMVectorGetW(vMax));
        m_boundsSize = diff;
        m_diagDivPi = Vec3Len(diff) / 3.1415927f;
    }
}

// FUNCTION: KTSL2 0x1403dbc30
EmitterPointCloud::EmitterPointCloud(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                                     ChannelRampState* rampState, void* workBuf, uint32_t pointCount,
                                     const XMVECTOR* points, uint32_t sortCount)
    : SpatialEmitterBase(id, 6, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    m_pointCount = pointCount;
    m_sortCount = sortCount;
    m_sortedActive = 0;
    m_points = points;
    m_sortIndices = (sortCount != 0) ? reinterpret_cast<uint32_t*>(m_distCache + maxListeners) : NULL;
    StoreVec128(m_prevPos, g_VecIdentityR3);
    StoreVec128(m_prevRot, g_VecZero);
    m_prevScale = _mm_set1_ps(1.0f);
    StoreVec128(m_prevExtra, g_VecZero);
    m_prevFloat = -1.0f;
    InitEmitterTransform(m_transform, true);
    uint32_t extraU32 = (sortCount != 0) ? pointCount : 0u;
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_distCache + maxListeners + extraU32) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<MultiPointCache*>(p);
    CopyVec4Pod(m_boundsMin, g_VecIdentityR3.v);
    CopyVec4Pod(m_boundsSize, g_VecZero.v);
    m_diagDivPi = -1.0f;
    uint8_t* cacheWork = reinterpret_cast<uint8_t*>(m_caches + m_maxListeners);
    uint32_t perCacheSize = MultiPointCache::CalcBufferSize(pointCount);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) MultiPointCache(pointCount, cacheWork);
        cacheWork += perCacheSize;
    }
    if (m_pointCount != 0) {
        XMVECTOR vMax = m_points[0];
        for (uint32_t i = 1; i < m_pointCount; ++i) {
            vMax = _mm_min_ps(vMax, m_points[i]);
            vMax = _mm_max_ps(vMax, m_points[i]);
        }
        XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMax, XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(m_points))), XMVectorGetW(vMax));
        m_boundsSize = diff;
        m_diagDivPi = Vec3Len(diff) / 3.1415927f;
    }
    if (m_sortIndices != NULL) {
        for (uint32_t i = 0; i < m_pointCount; ++i) {
            m_sortIndices[i] = i;
        }
    }
}

// FUNCTION: KTSL2 0x1403dc1b0
EmitterPolygon::EmitterPolygon(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                               ChannelRampState* rampState, void* workBuf, float height,
                               uint32_t vertexCount, const float* vertices2D, uint32_t segmentCount,
                               const void* segments, const float* extra100)
    : SpatialEmitterBase(id, 5, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    m_height = height;
    m_vertexCount = vertexCount;
    m_vertices2D = vertices2D;
    m_segmentCount = segmentCount;
    m_segments = segments;
    m_extra100 = extra100;
    StoreVec128(m_prevPos, g_VecIdentityR3);
    StoreVec128(m_prevRot, g_VecZero);
    m_prevScale = _mm_set1_ps(1.0f);
    StoreVec128(m_prevExtra, g_VecZero);
    m_prevFloat = -1.0f;
    InitEmitterTransform(m_transform, true);
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_distCache + maxListeners) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<MultiPointCache*>(p);
    CopyVec4Pod(m_boundsMin, g_VecIdentityR3.v);
    CopyVec4Pod(m_boundsSize, g_VecZero.v);
    m_diagDivPi = -1.0f;
    uint8_t* cacheWork = reinterpret_cast<uint8_t*>(m_caches + m_maxListeners);
    uint32_t perCacheSize = MultiPointCache::CalcBufferSize(segmentCount);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) MultiPointCache(segmentCount, cacheWork);
        cacheWork += perCacheSize;
    }
    if (m_vertexCount != 0) {
        float minX = m_vertices2D[0];
        float minY = m_vertices2D[1];
        float maxX = minX;
        float maxY = minY;
        for (uint32_t i = 1; i < m_vertexCount; ++i) {
            const float* pv = &m_vertices2D[i * 2 + 1];
            float vx = pv[-1];
            float vy = *pv;
            if (vx < minX) minX = vx;
            if (vx > maxX) maxX = vx;
            if (vy < minY) minY = vy;
            if (vy > maxY) maxY = vy;
        }
        XMVECTOR vMin = _mm_setr_ps(minX, minY, 0.0f, 0.0f);
        XMVECTOR vMax = _mm_setr_ps(maxX, maxY, m_height, 0.0f);
        XMVECTOR diff = VecSetW(_mm_sub_ps(vMin, vMax), _mm_cvtss_f32(_mm_shuffle_ps(vMin, vMin, 0xff)));
        float len = Vec3Len(diff);
        m_boundsSize = diff;
        m_diagDivPi = len / 3.1415927f;
    }
}

// FUNCTION: KTSL2 0x1403dc8b0
EmitterGrid2D::EmitterGrid2D(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                             ChannelRampState* rampState, void* workBuf, const float* cellSize3,
                             uint32_t gridW, uint32_t gridH, uint32_t cellCount, const uint32_t* cells,
                             float cellParam, uint32_t sortCount)
    : SpatialEmitterBase(id, 7, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    { XMVECTOR cs = XMVectorSet(cellSize3[0], cellSize3[1], cellSize3[2], 0.0f); CopyVec4Pod(m_cellSize, cs); }
    m_gridW = gridW;
    m_gridH = gridH;
    m_cellCount = cellCount;
    m_cells = reinterpret_cast<uint32_t*>(m_distCache + maxListeners);
    m_cellParam = cellParam;
    m_sortCount = sortCount;
    m_sortedActive = 0;
    m_sortIndices = (sortCount != 0) ? (m_cells + cellCount * 2u) : NULL;
    StoreVec128(m_prevPos, g_VecIdentityR3);
    StoreVec128(m_prevRot, g_VecZero);
    m_prevScale = _mm_set1_ps(1.0f);
    StoreVec128(m_prevExtra, g_VecZero);
    m_prevFloat = -1.0f;
    InitEmitterTransform(m_transform, true);
    uint32_t strideU32 = (sortCount != 0) ? 3u : 2u;
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_cells + strideU32 * cellCount) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<MultiPointCache*>(p);
    CopyVec4Pod(m_boundsMin, g_VecIdentityR3.v);
    CopyVec4Pod(m_boundsSize, g_VecZero.v);
    m_diagDivPi = -1.0f;
    uint8_t* cacheWork = reinterpret_cast<uint8_t*>(m_caches + m_maxListeners);
    uint32_t perCacheSize = MultiPointCache::CalcBufferSize(cellCount);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) MultiPointCache(cellCount, cacheWork);
        cacheWork += perCacheSize;
    }
    memmove(m_cells, cells, static_cast<size_t>(m_cellCount) * 8u);
    m_maxU = 0;
    m_maxV = 0;
    m_minU = 0;
    m_minV = 0;
    const uint32_t* c = m_cells;
    for (uint32_t i = 0; i < cellCount; ++i) {
        if (i == 0) {
            m_minU = m_maxU = *c;
            ++c;
            m_maxV = m_minV = *c;
        } else {
            if (m_minU > *c) m_minU = *c;
            else m_maxU = (m_maxU < *c) ? *c : m_maxU;
            ++c;
            if (m_minV > *c) m_minV = *c;
            else m_maxV = (m_maxV < *c) ? *c : m_maxV;
        }
        ++c;
    }
    if (m_cellCount > 0) {
        XMVECTOR vMin = XMVectorSet(static_cast<float>(m_minU) * cellSize3[0],
                                    static_cast<float>(m_minV) * cellSize3[1],
                                    0.0f, 0.0f);
        XMVECTOR vMax = XMVectorSet(static_cast<float>(m_maxU + 1u) * cellSize3[0],
                                    static_cast<float>(m_maxV + 1u) * cellSize3[1],
                                    cellSize3[2], 0.0f);
        XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMin, vMax), XMVectorGetW(vMin));
        XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&m_boundsSize), diff);
        m_diagDivPi = Vec3Len(diff) / 3.1415927f;
    }
    if (m_sortIndices != NULL) {
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            m_sortIndices[i] = i;
        }
    }
}

// FUNCTION: KTSL2 0x1403dce90
EmitterVoxelGrid3D::EmitterVoxelGrid3D(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                                       ChannelRampState* rampState, void* workBuf, const float* cellSize3,
                                       uint32_t gridW, uint32_t gridH, uint32_t gridD, uint32_t cellCount,
                                       const uint32_t* cells, float cellParam, uint32_t sortCount)
    : SpatialEmitterBase(id, 8, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u))) {
    { XMVECTOR cs = XMVectorSet(cellSize3[0], cellSize3[1], cellSize3[2], 0.0f); CopyVec4Pod(m_cellSize, cs); }
    m_gridW = gridW;
    m_gridH = gridH;
    m_gridD = gridD;
    m_cellCount = cellCount;
    m_cells = reinterpret_cast<uint32_t*>(m_distCache + maxListeners);
    m_cellParam = cellParam;
    m_sortCount = sortCount;
    m_sortedActive = 0;
    m_sortIndices = (sortCount != 0) ? (m_cells + cellCount * 3u) : NULL;
    StoreVec128(m_prevPos, g_VecIdentityR3);
    StoreVec128(m_prevRot, g_VecZero);
    m_prevScale = _mm_set1_ps(1.0f);
    StoreVec128(m_prevExtra, g_VecZero);
    m_prevFloat = -1.0f;
    InitEmitterTransform(m_transform, true);
    uint32_t strideU32 = (sortCount != 0) ? 4u : 3u;
    uintptr_t p = (reinterpret_cast<uintptr_t>(m_cells + strideU32 * cellCount) + 0xfu) & ~static_cast<uintptr_t>(0xfu);
    m_caches = reinterpret_cast<MultiPointCache*>(p);
    CopyVec4Pod(m_boundsMin, g_VecIdentityR3.v);
    CopyVec4Pod(m_boundsSize, g_VecZero.v);
    m_diagDivPi = -1.0f;
    uint8_t* cacheWork = reinterpret_cast<uint8_t*>(m_caches + m_maxListeners);
    uint32_t perCacheSize = MultiPointCache::CalcBufferSize(cellCount);
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) MultiPointCache(cellCount, cacheWork);
        cacheWork += perCacheSize;
    }
    memmove(m_cells, cells, static_cast<size_t>(m_cellCount) * 12u);
    m_maxU = 0;
    m_maxV = 0;
    m_minU = 0;
    m_minV = 0;
    m_maxW = 0;
    m_minW = 0;
    const uint32_t* c = m_cells;
    for (uint32_t i = 0; i < cellCount; ++i) {
        if (i == 0) {
            m_minU = m_maxU = c[0];
            m_minV = m_maxV = c[1];
            c += 2;
            m_maxW = m_minW = *c;
        } else {
            if (m_minU > c[0]) m_minU = c[0];
            else m_maxU = (m_maxU < c[0]) ? c[0] : m_maxU;
            if (m_minV > c[1]) m_minV = c[1];
            else m_maxV = (m_maxV < c[1]) ? c[1] : m_maxV;
            c += 2;
            if (m_minW > *c) m_minW = *c;
            else m_maxW = (m_maxW < *c) ? *c : m_maxW;
        }
        ++c;
    }
    if (m_cellCount > 0) {
        XMVECTOR vMin = XMVectorSet(static_cast<float>(m_minU) * cellSize3[0],
                                    static_cast<float>(m_minV) * cellSize3[1],
                                    static_cast<float>(m_minW) * cellSize3[2], 0.0f);
        XMVECTOR vMax = XMVectorSet(static_cast<float>(m_maxU + 1u) * cellSize3[0],
                                    static_cast<float>(m_maxV + 1u) * cellSize3[1],
                                    static_cast<float>(m_maxW + 1u) * cellSize3[2], 0.0f);
        XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMin, vMax), XMVectorGetW(vMin));
        XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&m_boundsSize), diff);
        m_diagDivPi = Vec3Len(diff) / 3.1415927f;
    }
    if (m_sortIndices != NULL) {
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            m_sortIndices[i] = i;
        }
    }
}

// ---- Slot [3]: GetBoundingSphere (8 shapes) ----

// FUNCTION: KTSL2 0x1403e83f0
int32_t EmitterPoint::GetBoundingSphere(float* outCenter3, float* outRadius) {
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, m_baseVec60);
    }
    if (outRadius != NULL) {
        *outRadius = 0.0f;
    }
    m_minDist = 0.0f;
    return 0;
}

// FUNCTION: KTSL2 0x1403e88b0
int32_t EmitterSphere::GetBoundingSphere(float* outCenter3, float* outRadius) {
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, m_baseVec60);
    }
    if (outRadius != NULL) {
        if (m_minDist < 0.0f) {
            float sx = _mm_cvtss_f32(m_baseVec80);
            float sy = _mm_cvtss_f32(_mm_shuffle_ps(m_baseVec80, m_baseVec80, 0x55));
            float sz = _mm_cvtss_f32(_mm_shuffle_ps(m_baseVec80, m_baseVec80, 0xaa));
            float mx = (sx >= sy) ? sx : sy;
            m_minDist = mx;
            if (sz > mx) {
                m_minDist = sz;
            }
            m_minDist = m_radius * m_minDist;
        }
        *outRadius = m_minDist;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403e7da0
int32_t EmitterBox::GetBoundingSphere(float* outCenter3, float* outRadius) {
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, m_baseVec60);
    }
    if (outRadius != NULL) {
        if (m_minDist < 0.0f) {
            __m128 p = _mm_mul_ps(m_halfExtents, m_baseVec80);
            __m128 s1 = _mm_shuffle_ps(p, p, 0x99);
            __m128 sum = _mm_add_ss(p, s1);
            __m128 s2 = _mm_shuffle_ps(s1, s1, 0x55);
            __m128 res = _mm_add_ss(sum, s2);
            m_minDist = sqrtf(res.m128_f32[0]);
        }
        *outRadius = m_minDist;
    }
    return 0;
}

static __forceinline void FinalizeBoundingSphereFromAABB(SpatialEmitterBase* self, XMVECTOR& boundsCenter,
                                                         FXMVECTOR vMin, FXMVECTOR vMax) {
    XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMax, vMin), XMVectorGetW(vMax));
    XMVECTOR half = _mm_mul_ps(diff, _mm_set1_ps(0.5f));
    boundsCenter = XMVectorSetW(XMVectorAdd(half, vMin), XMVectorGetW(vMin));
    self->m_minDist = Vec3Len(half);
    if (!IsVec3AllEq(self->m_baseVec70, 0.0f)) {
        XMMATRIX rotMat;
        Matrix_ComposeR(&rotMat, &self->m_baseVec70);
        boundsCenter = VecTransformRowMajor(boundsCenter, rotMat);
    }
    boundsCenter = XMVectorSetW(XMVectorAdd(self->m_baseVec60, boundsCenter), XMVectorGetW(self->m_baseVec60));
}

static __forceinline int32_t GetBoundingSpherePointListImpl(SpatialEmitterBase* self,
                                                            XMVECTOR& boundsCenter,
                                                            const XMVECTOR* const& pts, const uint32_t& count,
                                                            float* outCenter3, float* outRadius) {
    if (outCenter3 == NULL && outRadius == NULL) {
        return 0;
    }
    if (self->m_minDist < 0.0f) {
        XMVECTOR vMin, vMax;
        if (IsVec3AllEq(self->m_baseVec80, 1.0f)) {
            vMin = pts[0];
            vMax = vMin;
            for (uint32_t i = 1; i < count; ++i) {
                vMin = _mm_min_ps(vMin, pts[i]);
                vMin = _mm_max_ps(vMin, pts[i]);
            }
        } else {
            const XMVECTOR* sc = &self->m_baseVec80;
            vMin = _mm_mul_ps(*sc, pts[0]);
            CopyVec4(vMax, vMin);
            for (uint32_t i = 1; i < count; ++i) {
                XMVECTOR sp = _mm_mul_ps(XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&pts[i])),
                                         XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(sc)));
                vMin = _mm_min_ps(vMin, sp);
                vMin = _mm_max_ps(vMin, sp);
            }
        }
        FinalizeBoundingSphereFromAABB(self, boundsCenter, vMin, vMax);
    }
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, boundsCenter);
    }
    if (outRadius != NULL) {
        *outRadius = self->m_minDist;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403e7e50
int32_t EmitterPolyLine::GetBoundingSphere(float* outCenter3, float* outRadius) {
    return GetBoundingSpherePointListImpl(this, m_boundsMin, m_vertices, m_vertexCount, outCenter3, outRadius);
}

// FUNCTION: KTSL2 0x1403e8120
int32_t EmitterPointCloud::GetBoundingSphere(float* outCenter3, float* outRadius) {
    return GetBoundingSpherePointListImpl(this, m_boundsMin, m_points, m_pointCount, outCenter3, outRadius);
}

// FUNCTION: KTSL2 0x1403e8440
int32_t EmitterPolygon::GetBoundingSphere(float* outCenter3, float* outRadius) {
    if (outCenter3 == NULL && outRadius == NULL) {
        return 0;
    }
    if (m_minDist < 0.0f) {
        XMVECTOR vMin, vMax;
        if (IsVec3AllEq(m_baseVec80, 1.0f)) {
            float minX = m_vertices2D[0];
            float minZ = m_vertices2D[1];
            float maxX = minX;
            float maxZ = minZ;
            for (uint32_t i = 1; i < m_vertexCount; ++i) {
                float vx = m_vertices2D[i * 2];
                float vz = m_vertices2D[i * 2 + 1];
                if (vx < minX) minX = vx;
                if (vx > maxX) maxX = vx;
                if (vz < minZ) minZ = vz;
                if (vz > maxZ) maxZ = vz;
            }
            vMin = _mm_setr_ps(minX, 0.0f, minZ, 0.0f);
            vMax = _mm_setr_ps(maxX, m_height, maxZ, 0.0f);
        } else {
            float sx = _mm_cvtss_f32(m_baseVec80);
            float sy = _mm_cvtss_f32(_mm_shuffle_ps(m_baseVec80, m_baseVec80, 0x55));
            float sh = sy * m_height;
            float minY = (sh < 0.0f) ? sh : 0.0f;
            float maxY = (sh > 0.0f) ? sh : 0.0f;
            float minX = m_vertices2D[0];
            float minZ = m_vertices2D[1];
            float maxX = minX;
            float maxZ = minZ;
            for (uint32_t i = 1; i < m_vertexCount; ++i) {
                float vx = sx * m_vertices2D[i * 2];
                float vz = sx * m_vertices2D[i * 2 + 1];
                if (vx < minX) minX = vx;
                if (vx > maxX) maxX = vx;
                if (vz < minZ) minZ = vz;
                if (vz > maxZ) maxZ = vz;
            }
            vMin = _mm_setr_ps(minX, minY, minZ, 0.0f);
            vMax = _mm_setr_ps(maxX, maxY, maxZ, 0.0f);
        }
        FinalizeBoundingSphereFromAABB(this, m_boundsMin, vMin, vMax);
    }
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, m_boundsMin);
    }
    if (outRadius != NULL) {
        *outRadius = m_minDist;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403e8960
int32_t EmitterGrid2D::GetBoundingSphere(float* outCenter3, float* outRadius) {
    if (outCenter3 == NULL && outRadius == NULL) {
        return 0;
    }
    if (m_minDist < 0.0f) {
        if (m_cellCount == 0) {
            return -44;
        }
        const XMVECTOR* sc = &m_baseVec80;
        XMVECTOR cs = IsVec3AllEq(m_baseVec80, 1.0f) ? m_cellSize : _mm_mul_ps(m_cellSize, *sc);
        XMVECTOR vMin = _mm_mul_ps(_mm_setr_ps(static_cast<float>(m_minU), static_cast<float>(m_minV), 0.0f, 0.0f), cs);
        XMVECTOR vMax = _mm_mul_ps(_mm_setr_ps(static_cast<float>(m_maxU + 1u), static_cast<float>(m_maxV + 1u), 1.0f, 0.0f), cs);
        FinalizeBoundingSphereFromAABB(this, m_boundsMin, vMin, vMax);
    }
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, m_boundsMin);
    }
    if (outRadius != NULL) {
        *outRadius = m_minDist;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403e8c40
int32_t EmitterVoxelGrid3D::GetBoundingSphere(float* outCenter3, float* outRadius) {
    if (outCenter3 == NULL && outRadius == NULL) {
        return 0;
    }
    if (m_minDist < 0.0f) {
        if (m_cellCount == 0) {
            return -44;
        }
        const XMVECTOR* sc = &m_baseVec80;
        XMVECTOR cs = IsVec3AllEq(m_baseVec80, 1.0f) ? m_cellSize : _mm_mul_ps(m_cellSize, *sc);
        XMVECTOR vMin = _mm_mul_ps(_mm_setr_ps(static_cast<float>(m_minU), static_cast<float>(m_minV), static_cast<float>(m_minW), 0.0f), cs);
        XMVECTOR vMax = _mm_mul_ps(_mm_setr_ps(static_cast<float>(m_maxU + 1u), static_cast<float>(m_maxV + 1u), static_cast<float>(m_maxW + 1u), 0.0f), cs);
        FinalizeBoundingSphereFromAABB(this, m_boundsMin, vMin, vMax);
    }
    if (outCenter3 != NULL) {
        StoreVec3(outCenter3, m_boundsMin);
    }
    if (outRadius != NULL) {
        *outRadius = m_minDist;
    }
    return 0;
}

// ============================================================================
// Cluster M1-B Batch 4B: Geometry Helpers + Slot [7] UpdateListenerDistance (13 funcs)
// ============================================================================

static __forceinline XMVECTOR VecSetW1(FXMVECTOR v) {
    return XMVectorSet(XMVectorGetX(v), XMVectorGetY(v), XMVectorGetZ(v), 1.0f);
}

static __forceinline float Vec3Dist(FXMVECTOR a, FXMVECTOR b) {
    XMVECTOR diff = XMVectorSetW(_mm_sub_ps(a, b), XMVectorGetW(a));
    return Vec3Len(diff);
}

// FUNCTION: KTSL2 0x1403e7210
void MultiPointCache::ResetAll() {
    m_minDist = -1.0f;
    m_scale08 = 1.0f;
    m_activeCount = 0;
    m_dirtyCount = 0;
    m_flag50 = false;
    uint32_t n = (m_pointCount + 7u) >> 3;
    for (uint32_t i = 0; i < n; ++i) {
        m_dirtyMask[i] = 0;
        m_activeMask[i] = 0;
    }
}

// FUNCTION: KTSL2 0x1403e7360
void SpatialEmitterBase::ResetDistCache() {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        m_distCache[i] = -1.0f;
    }
}

// FUNCTION: KTSL2 0x1403df0d0
float MultiPointCache::SetPointDistance(uint32_t ptIdx, const XMVECTOR* worldPos, const XMVECTOR* listenerPos) {
    if (ptIdx >= m_pointCount) {
        return -1.0f;
    }
    m_worldPos[ptIdx] = XMVectorSet(XMVectorGetX(*worldPos), XMVectorGetY(*worldPos), XMVectorGetZ(*worldPos), 1.0f);
    float dist = Vec3Dist(*worldPos, *listenerPos);
    m_dists[ptIdx] = dist;
    if (m_minDist < 0.0f || dist < m_minDist) {
        m_minDist = dist;
    }
    m_activeMask[ptIdx >> 3] |= static_cast<uint8_t>(1u << (ptIdx & 7u));
    ++m_activeCount;
    return dist;
}

// FUNCTION: KTSL2 0x1403e9970
XMVECTOR* EmitterBox::CalcClosestPoint(XMVECTOR* outWorld, const XMVECTOR* listenerPos) {
    if (m_transform.m_hasRot == 2) {
        m_transform.m_hasRot = (XMVectorGetX(m_transform.m_rot) == 0.0f && XMVectorGetY(m_transform.m_rot) == 0.0f && XMVectorGetZ(m_transform.m_rot) == 0.0f) ? 0u : 1u;
    }
    if (m_transform.m_hasRot != 0) {
        XMVECTOR local;
        TransformWorldToLocal(&local, listenerPos);
        bool negX = (XMVectorGetX(local) < 0.0f);
        bool negY = (XMVectorGetY(local) < 0.0f);
        bool negZ = (XMVectorGetZ(local) < 0.0f);
        XMVECTOR absLocal = XMVectorAbs(local);
        XMVECTOR clamped = XMVectorMin(m_halfExtents, absLocal);
        if (negX || negY || negZ) {
            clamped = XMVectorSet(negX ? -XMVectorGetX(clamped) : XMVectorGetX(clamped),
                                  negY ? -XMVectorGetY(clamped) : XMVectorGetY(clamped),
                                  negZ ? -XMVectorGetZ(clamped) : XMVectorGetZ(clamped),
                                  1.0f);
        }
        TransformLocalToWorld(outWorld, &clamped);
        return outWorld;
    }
    XMVECTOR rel = XMVectorSetW(XMVectorSubtract(*listenerPos, m_transform.m_pos), XMVectorGetW(*listenerPos));
    bool negY = (XMVectorGetY(rel) < 0.0f);
    XMVECTOR absRel = XMVectorAbs(rel);
    bool negZ = (XMVectorGetZ(rel) < 0.0f);
    bool negX = (XMVectorGetX(rel) < 0.0f);
    if (m_transform.m_hasScale == 2) {
        m_transform.m_hasScale = (XMVectorGetX(m_transform.m_scale) == 1.0f && XMVectorGetY(m_transform.m_scale) == 1.0f && XMVectorGetZ(m_transform.m_scale) == 1.0f) ? 0u : 1u;
    }
    XMVECTOR ext = (m_transform.m_hasScale != 0) ? XMVectorMultiply(m_transform.m_scale, m_halfExtents) : m_halfExtents;
    XMVECTOR clamped = XMVectorMin(ext, absRel);
    if (negX || negY || negZ) {
        float z = XMVectorGetZ(clamped);
        if (negZ) z = -z;
        float y = XMVectorGetY(clamped);
        if (negY) y = -y;
        clamped = XMVectorSet(negX ? -XMVectorGetX(clamped) : XMVectorGetX(clamped), y, z, 1.0f);
    }
    const XMVECTOR* pp = &m_transform.m_pos;
    XMVECTOR sum = XMVectorSetW(XMVectorAdd(*pp, clamped), XMVectorGetW(*pp));
    *outWorld = VecSetW1(sum);
    return outWorld;
}

// FUNCTION: KTSL2 0x1403e9ca0
XMVECTOR* EmitterSphere::CalcClosestPoint(XMVECTOR* outWorld, const XMVECTOR* listenerPos) {
    if (m_transform.m_hasRot == 2) {
        m_transform.m_hasRot = (XMVectorGetX(m_transform.m_rot) == 0.0f && XMVectorGetY(m_transform.m_rot) == 0.0f && XMVectorGetZ(m_transform.m_rot) == 0.0f) ? 0u : 1u;
    }
    if (m_transform.m_hasScale == 2) {
        m_transform.m_hasScale = (XMVectorGetX(m_transform.m_scale) == 1.0f && XMVectorGetY(m_transform.m_scale) == 1.0f && XMVectorGetZ(m_transform.m_scale) == 1.0f) ? 0u : 1u;
    }
    if (m_transform.m_hasRot == 0 && m_transform.m_hasScale == 0) {
        XMVECTOR rel = XMVectorSetW(XMVectorSubtract(*listenerPos, m_transform.m_pos), XMVectorGetW(*listenerPos));
        float dist = Vec3Len(rel);
        if (dist <= m_radius) {
            CopyVec4(*outWorld, *listenerPos);
            return outWorld;
        }
        XMVECTOR scaled = VecScale3KeepW(rel, m_radius / dist);
        *outWorld = VecSetW1(_mm_add_ps(scaled, m_transform.m_pos));
        return outWorld;
    }
    XMVECTOR local;
    TransformWorldToLocal(&local, listenerPos);
    float dist = Vec3Len(local);
    if (dist <= m_radius) {
        StoreVec128(*outWorld, *listenerPos);
    } else {
        XMVECTOR pt = VecSetW1(VecScale3KeepW(local, m_radius / dist));
        TransformLocalToWorld(outWorld, &pt);
    }
    return outWorld;
}

// ---- Slot [7]: UpdateListenerDistance (8 shapes) ----

// FUNCTION: KTSL2 0x1403df3c0
float EmitterPoint::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    SinglePointCache& c = m_caches[idx];
    XMVECTOR pt = VecSetW1(m_pt100);
    c.m_vec0 = pt;
    float dist = Vec3Dist(pt, *listenerPos);
    c.m_dist = dist;
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return dist;
}

// FUNCTION: KTSL2 0x1403e0260
float EmitterSphere::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    XMVECTOR pt;
    CalcClosestPoint(&pt, listenerPos);
    SinglePointCache& c = m_caches[idx];
    pt = VecSetW1(pt);
    c.m_vec0 = pt;
    float dist = Vec3Dist(pt, *listenerPos);
    c.m_dist = dist;
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return dist;
}

// FUNCTION: KTSL2 0x1403deca0
float EmitterBox::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    XMVECTOR pt;
    CalcClosestPoint(&pt, listenerPos);
    SinglePointCache& c = m_caches[idx];
    pt = VecSetW1(pt);
    c.m_vec0 = pt;
    float dist = Vec3Dist(pt, *listenerPos);
    c.m_dist = dist;
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return dist;
}

// FUNCTION: KTSL2 0x1403deda0
float EmitterPolyLine::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    MultiPointCache& cache = m_caches[idx];
    cache.ResetAll();
    for (uint32_t i = 0; i < m_segmentCount; ++i) {
        const uint32_t* segs = reinterpret_cast<const uint32_t*>(m_segments);
        XMVECTOR p0, p1;
        TransformLocalToWorld(&p0, &m_vertices[segs[i * 2]]);
        TransformLocalToWorld(&p1, &m_vertices[segs[i * 2 + 1]]);
        XMVECTOR seg = _mm_sub_ps(p0, p1);
        float lenSq = Vec3Dot(seg, seg);
        float d;
        if (lenSq > 0.0f) {
            float t = Vec3Dot(_mm_sub_ps(p0, *listenerPos), seg) / lenSq;
            if (t > 0.0f) {
                if (t < 1.0f) {
                    XMVECTOR proj = _mm_sub_ps(p0, _mm_mul_ps(_mm_set1_ps(t), seg));
                    d = cache.SetPointDistance(i, &proj, listenerPos);
                } else {
                    d = cache.SetPointDistance(i, &p1, listenerPos);
                }
            } else {
                d = cache.SetPointDistance(i, &p0, listenerPos);
            }
        } else {
            d = cache.SetPointDistance(i, &p0, listenerPos);
        }
        if (d < 0.0f) {
            break;
        }
    }
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return cache.m_minDist;
}

// FUNCTION: KTSL2 0x1403df1d0
float EmitterPointCloud::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    MultiPointCache& cache = m_caches[idx];
    cache.ResetAll();
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &m_points[i]);
        float d = cache.SetPointDistance(i, &wp, listenerPos);
        if (d <= 0.0f) {
            break;
        }
    }
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return cache.m_minDist;
}

static __forceinline bool PolygonCrossOutside(float cross, float area2) {
    if (cross < 1.1920929e-7f && cross > -1.1920929e-7f) {
        return false;
    }
    return (cross * area2) < 0.0f;
}

// FUNCTION: KTSL2 0x1403df490
float EmitterPolygon::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    MultiPointCache& cache = m_caches[idx];
    cache.ResetAll();
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = _mm_cvtss_f32(localPos);
    float ly = _mm_cvtss_f32(_mm_shuffle_ps(localPos, localPos, 0x55));
    float lz = _mm_cvtss_f32(_mm_shuffle_ps(localPos, localPos, 0xaa));
    float cy = (ly < 0.0f) ? 0.0f : ((ly < m_height) ? ly : m_height);
    const uint32_t* tris = reinterpret_cast<const uint32_t*>(m_segments);
    for (uint32_t i = 0; i < m_segmentCount; ++i) {
        uint32_t i0 = tris[i * 3];
        uint32_t i1 = tris[i * 3 + 1];
        uint32_t i2 = tris[i * 3 + 2];
        float x0 = m_vertices2D[i0 * 2], z0 = m_vertices2D[i0 * 2 + 1];
        float x1 = m_vertices2D[i1 * 2], z1 = m_vertices2D[i1 * 2 + 1];
        float x2 = m_vertices2D[i2 * 2], z2 = m_vertices2D[i2 * 2 + 1];
        float e02x = x2 - x0, e02z = z2 - z0;
        float e01x = x1 - x0, e01z = z1 - z0;
        float area2 = e02z * e01x - e02x * e01z;
        if (area2 < 1.1920929e-7f && area2 > -1.1920929e-7f) {
            continue;
        }
        float p0x = lx - x0, p0z = lz - z0;
        float c1 = p0z * e01x - p0x * e01z;
        if (PolygonCrossOutside(c1, area2)) {
            float dot01 = p0z * e01z + p0x * e01x;
            if (dot01 <= 0.0f) {
                float dot02 = p0z * e02z + p0x * e02x;
                if (dot02 <= 0.0f) {
                    XMVECTOR lp = _mm_setr_ps(x0, cy, z0, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                } else {
                    float lenSq02 = e02z * e02z + e02x * e02x;
                    XMVECTOR lp;
                    if (dot02 >= lenSq02) {
                        lp = _mm_setr_ps(x2, cy, z2, 1.0f);
                    } else {
                        float t = dot02 / lenSq02;
                        lp = _mm_setr_ps(x0 + t * e02x, cy, z0 + t * e02z, 1.0f);
                    }
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                }
            } else {
                float lenSq01 = e01z * e01z + e01x * e01x;
                if (dot01 <= lenSq01) {
                    float t = dot01 / lenSq01;
                    XMVECTOR lp = _mm_setr_ps(x0 + t * e01x, cy, z0 + t * e01z, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                } else {
                    float e12x = x2 - x1, e12z = z2 - z1;
                    float dot12 = (lz - z1) * e12z + (lx - x1) * e12x;
                    XMVECTOR lp;
                    if (dot12 <= 0.0f) {
                        lp = _mm_setr_ps(x1, cy, z1, 1.0f);
                    } else {
                        float lenSq12 = e12z * e12z + e12x * e12x;
                        if (dot12 >= lenSq12) {
                            lp = _mm_setr_ps(x2, cy, z2, 1.0f);
                        } else {
                            float t = dot12 / lenSq12;
                            lp = _mm_setr_ps(x1 + t * e12x, cy, z1 + t * e12z, 1.0f);
                        }
                    }
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                }
            }
            continue;
        }
        float c2 = p0x * e02z - p0z * e02x;
        if (PolygonCrossOutside(c2, area2)) {
            float dot02 = p0z * e02z + p0x * e02x;
            if (dot02 <= 0.0f) {
                XMVECTOR lp = _mm_setr_ps(x0, cy, z0, 1.0f);
                XMVECTOR wp;
                TransformLocalToWorld(&wp, &lp);
                cache.SetPointDistance(i, &wp, listenerPos);
            } else {
                float lenSq02 = e02z * e02z + e02x * e02x;
                if (dot02 < lenSq02) {
                    float t = dot02 / lenSq02;
                    XMVECTOR lp = _mm_setr_ps(x0 + t * e02x, cy, z0 + t * e02z, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                } else {
                    float e12x = x2 - x1, e12z = z2 - z1;
                    float dot12 = (lz - z1) * e12z + (lx - x1) * e12x;
                    XMVECTOR lp;
                    if (dot12 <= 0.0f) {
                        lp = _mm_setr_ps(x1, cy, z1, 1.0f);
                    } else {
                        float lenSq12 = e12z * e12z + e12x * e12x;
                        if (dot12 >= lenSq12) {
                            lp = _mm_setr_ps(x2, cy, z2, 1.0f);
                        } else {
                            float t = dot12 / lenSq12;
                            lp = _mm_setr_ps(x1 + t * e12x, cy, z1 + t * e12z, 1.0f);
                        }
                    }
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                }
            }
            continue;
        }
        float p1x = lx - x1, p1z = lz - z1;
        float e12x = x2 - x1, e12z = z2 - z1;
        float c3 = p1z * e12x - p1x * e12z;
        if (PolygonCrossOutside(c3, area2)) {
            float dot12 = p1z * e12z + p1x * e12x;
            if (dot12 <= 0.0f) {
                float dot01 = p0z * e01z + p0x * e01x;
                if (dot01 <= 0.0f) {
                    XMVECTOR lp = _mm_setr_ps(x0, cy, z0, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                } else {
                    float lenSq01 = e01z * e01z + e01x * e01x;
                    XMVECTOR lp;
                    if (dot01 >= lenSq01) {
                        lp = _mm_setr_ps(x1, cy, z1, 1.0f);
                    } else {
                        float t = dot01 / lenSq01;
                        lp = _mm_setr_ps(x0 + t * e01x, cy, z0 + t * e01z, 1.0f);
                    }
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                }
            } else {
                float lenSq12 = e12z * e12z + e12x * e12x;
                if (dot12 < lenSq12) {
                    float t = dot12 / lenSq12;
                    XMVECTOR lp = _mm_setr_ps(x1 + t * e12x, cy, z1 + t * e12z, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                } else {
                    float dot02 = p0z * e02z + p0x * e02x;
                    XMVECTOR lp;
                    if (dot02 <= 0.0f) {
                        lp = _mm_setr_ps(x0, cy, z0, 1.0f);
                    } else {
                        float lenSq02 = e02z * e02z + e02x * e02x;
                        if (dot02 >= lenSq02) {
                            lp = _mm_setr_ps(x2, cy, z2, 1.0f);
                        } else {
                            float t = dot02 / lenSq02;
                            lp = _mm_setr_ps(x0 + t * e02x, cy, z0 + t * e02z, 1.0f);
                        }
                    }
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    cache.SetPointDistance(i, &wp, listenerPos);
                }
            }
            continue;
        }
        XMVECTOR lp = _mm_setr_ps(lx, cy, lz, 1.0f);
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &lp);
        float d = cache.SetPointDistance(i, &wp, listenerPos);
        if (d >= 0.0f) {
            break;
        }
    }
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return cache.m_minDist;
}

// FUNCTION: KTSL2 0x1403e0360
float EmitterGrid2D::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    MultiPointCache& cache = m_caches[idx];
    cache.ResetAll();
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = XMVectorGetX(localPos);
    float ly = XMVectorGetY(localPos);
    float lz = XMVectorGetZ(localPos);
    int32_t iu = static_cast<int32_t>(lx / XMVectorGetX(m_cellSize));
    int32_t iv = static_cast<int32_t>(ly / XMVectorGetY(m_cellSize));
    int32_t iw = static_cast<int32_t>(lz / XMVectorGetZ(m_cellSize));
    if (m_cellParam >= 0.0f) {
        int32_t minU = static_cast<int32_t>((lx - m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t minV = static_cast<int32_t>((ly - m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t minW = static_cast<int32_t>((lz - m_cellParam) / XMVectorGetZ(m_cellSize));
        int32_t maxU = static_cast<int32_t>((lx + m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t maxV = static_cast<int32_t>((ly + m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t maxW = static_cast<int32_t>((lz + m_cellParam) / XMVectorGetZ(m_cellSize));
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = 0;
            p += 2;
            if (u < minU || u > maxU || v < minV || v > maxV || w < minW || w > maxW) {
                cache.MarkActive(i);
                continue;
            }
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > iw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d <= 0.0f) {
                break;
            }
            if (d > m_cellParam) {
                cache.MarkActive(i);
            }
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            int32_t u = static_cast<int32_t>(*p++);
            int32_t v = static_cast<int32_t>(*p++);
            int32_t w = 0;
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > iw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d <= 0.0f) {
                break;
            }
        }
    }
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return cache.m_minDist;
}

// FUNCTION: KTSL2 0x1403e0970
float EmitterVoxelGrid3D::UpdateListenerDistance(uint32_t idx, const XMVECTOR* listenerPos) {
    MultiPointCache& cache = m_caches[idx];
    cache.ResetAll();
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = XMVectorGetX(localPos);
    float ly = XMVectorGetY(localPos);
    float lz = XMVectorGetZ(localPos);
    int32_t iu = static_cast<int32_t>(lx / XMVectorGetX(m_cellSize));
    int32_t iv = static_cast<int32_t>(ly / XMVectorGetY(m_cellSize));
    int32_t iw = static_cast<int32_t>(lz / XMVectorGetZ(m_cellSize));
    if (m_cellParam >= 0.0f) {
        int32_t minU = static_cast<int32_t>((lx - m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t minV = static_cast<int32_t>((ly - m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t minW = static_cast<int32_t>((lz - m_cellParam) / XMVectorGetZ(m_cellSize));
        int32_t maxU = static_cast<int32_t>((lx + m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t maxV = static_cast<int32_t>((ly + m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t maxW = static_cast<int32_t>((lz + m_cellParam) / XMVectorGetZ(m_cellSize));
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = static_cast<int32_t>(p[2]);
            p += 3;
            if (u < minU || u > maxU || v < minV || v > maxV || w < minW || w > maxW) {
                cache.MarkActive(i);
                continue;
            }
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d <= 0.0f) {
                break;
            }
            if (d > m_cellParam) {
                cache.MarkActive(i);
            }
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = static_cast<int32_t>(p[2]);
            p += 3;
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d <= 0.0f) {
                break;
            }
        }
    }
    m_activeListenerMask |= (1u << idx);
    m_cachedListenerMask &= ~(1u << idx);
    return cache.m_minDist;
}

// ============================================================================
// Cluster M1-B Batch 4C: Pan Helpers + Slots [11] & [12] (22 functions)
// ============================================================================

// FUNCTION: KTSL2 0x1403e2740
void CalcAzimuthElevationFromDir(const XMVECTOR* relDir, float dist, float param,
                                 float* outAz, float* outEl) {
    if (param > 0.0f) {
        float x = _mm_cvtss_f32(*relDir);
        float z = _mm_cvtss_f32(_mm_shuffle_ps(*relDir, *relDir, 0xaa));
        float xzLen = Vec3Len(_mm_setr_ps(x, 0.0f, z, 0.0f));
        float minP = (param < xzLen) ? param : xzLen;
        float el = (minP / dist) * xzLen / param;
        *outEl = el;
        if (!IsNaNF(el)) {
            if (el < 0.0f) {
                *outEl = 0.0f;
                el = 0.0f;
            } else if (el > 1.0f) {
                *outEl = 1.0f;
                el = 1.0f;
            }
        }
        if (el == 0.0f) {
            *outAz = 0.0f;
            return;
        }
    } else {
        *outEl = 1.0f;
    }
    float x = _mm_cvtss_f32(*relDir);
    float z = _mm_cvtss_f32(_mm_shuffle_ps(*relDir, *relDir, 0xaa));
    float az = atan2f(x, -z);
    *outAz = az;
    if (!IsNaNF(az)) {
        if (az < -3.1415927f) {
            *outAz = -3.1415927f;
        } else if (az > 3.1415927f) {
            *outAz = 3.1415927f;
        }
    }
}

// FUNCTION: KTSL2 0x1403e3540
void SinglePointCache::UpdatePan(const XMMATRIX* listenerInvMat, float param) {
    if (m_dist > 0.0f) {
        XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&m_vec1), VecTransformRowMajor(m_vec0, *listenerInvMat));
        CalcAzimuthElevationFromDir(&m_vec1, m_dist, param, &m_az, &m_el);
    } else {
        StoreVec128(m_vec1, g_VecIdentityR3);
        m_az = 0.0f;
        m_el = 0.0f;
    }
}

// FUNCTION: KTSL2 0x1403e35f0
void SinglePointCache::UpdatePanWithOffset(const XMVECTOR* offsetPos,
                                           const XMMATRIX* listenerInvMat, float param) {
    m_vec1 = VecTransformRowMajor(m_vec0, *listenerInvMat);
    XMVECTOR diff = XMVectorSetW(XMVectorSubtract(m_vec1, *offsetPos), XMVectorGetW(m_vec1));
    float d = XMVectorGetX(XMVector3Length(diff));
    if (d > 0.0f) {
        CalcAzimuthElevationFromDir(&diff, d, param, &m_az, &m_el);
    } else {
        StoreVec128(m_vec1, g_VecIdentityR3);
        m_az = 0.0f;
        m_el = 0.0f;
    }
}

// FUNCTION: KTSL2 0x1403e44b0
void MultiPointCache::UpdatePanAll(const XMMATRIX* listenerInvMat, float param) {
    if (m_activeCount == 0 || m_dirtyCount > 0) {
        return;
    }
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        if ((m_activeMask[i >> 3] & (1u << (i & 7u))) == 0) {
            continue;
        }
        float d = m_dists[i];
        if (d > 0.0f) {
            XMVECTOR* relPos = &m_relPos[i];
            *relPos = VecTransformRowMajor(m_worldPos[i], *listenerInvMat);
            CalcAzimuthElevationFromDir(relPos, d, param, &m_vals38[i], &m_vals40[i]);
            if (m_vals40[i] < m_scale08) {
                m_scale08 = m_vals40[i];
            }
        } else {
            m_vals38[i] = 0.0f;
            m_vals40[i] = 0.0f;
            m_scale08 = 0.0f;
        }
        m_dirtyMask[i >> 3] |= static_cast<uint8_t>(1u << (i & 7u));
    }
    m_dirtyCount = m_activeCount;
}

// FUNCTION: KTSL2 0x1403e2270
void MultiPointCache::UpdatePanSubset(const uint32_t* indices, uint32_t count,
                                      const XMMATRIX* listenerInvMat, float param) {
    if (m_activeCount == 0 || m_dirtyCount > 0) {
        return;
    }
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        m_vals38[i] = 0.0f;
        m_vals40[i] = 0.0f;
    }
    for (uint32_t k = 0; k < count; ++k) {
        uint32_t i = indices[k];
        if ((m_activeMask[i >> 3] & (1u << (i & 7u))) == 0) {
            continue;
        }
        float d = m_dists[i];
        if (d > 0.0f) {
            XMVECTOR* relPos = &m_relPos[i];
            *relPos = VecTransformRowMajor(m_worldPos[i], *listenerInvMat);
            CalcAzimuthElevationFromDir(relPos, d, param, &m_vals38[i], &m_vals40[i]);
            if (m_vals40[i] < m_scale08) {
                m_scale08 = m_vals40[i];
            }
        } else {
            m_scale08 = 0.0f;
        }
        m_dirtyMask[i >> 3] |= static_cast<uint8_t>(1u << (i & 7u));
    }
    m_dirtyCount = m_activeCount;
}

// FUNCTION: KTSL2 0x1403e49f0
bool MultiPointCache::UpdatePointPanWithOffset(uint32_t ptIdx, const XMVECTOR* worldPos,
                                               const XMVECTOR* offsetPos,
                                               const XMMATRIX* listenerInvMat, float param) {
    if (ptIdx >= m_pointCount) {
        return false;
    }
    XMVECTOR wp = VecSetW1(*worldPos);
    m_worldPos[ptIdx] = wp;
    XMVECTOR rp = VecTransformRowMajor(wp, *listenerInvMat);
    m_relPos[ptIdx] = rp;
    XMVECTOR diff = XMVectorSetW(XMVectorSubtract(rp, *offsetPos), XMVectorGetW(rp));
    float d = Vec3Len(diff);
    if (d > 0.0f) {
        CalcAzimuthElevationFromDir(&diff, d, param, &m_vals38[ptIdx], &m_vals40[ptIdx]);
        if (m_vals40[ptIdx] < m_scale08) {
            m_scale08 = m_vals40[ptIdx];
        }
    } else {
        m_vals38[ptIdx] = 0.0f;
        m_vals40[ptIdx] = 0.0f;
        m_scale08 = 0.0f;
    }
    m_dists[ptIdx] = d;
    m_activeMask[ptIdx >> 3] |= static_cast<uint8_t>(1u << (ptIdx & 7u));
    m_dirtyMask[ptIdx >> 3] |= static_cast<uint8_t>(1u << (ptIdx & 7u));
    ++m_dirtyCount;
    return true;
}

// ---- Shared Triangle Closest-Point Helper for Polygon Slots [11] & [12] ----

static __forceinline bool PolygonTriangleClosestLocal(const float* verts2D, const uint32_t* tri,
                                                      float lx, float cy, float lz, XMVECTOR* outLocal) {
    struct V2 { float x, z; };
    const V2* vv = reinterpret_cast<const V2*>(verts2D);
    uint32_t i0 = tri[0];
    uint32_t i1 = tri[1];
    uint32_t i2 = tri[2];
    float x0 = vv[i0].x, z0 = vv[i0].z;
    float x1 = vv[i1].x, z1 = vv[i1].z;
    float x2 = vv[i2].x, z2 = vv[i2].z;
    float e02x = x2 - x0, e02z = z2 - z0;
    float e01x = x1 - x0, e01z = z1 - z0;
    float area2 = e02z * e01x - e02x * e01z;
    if (area2 < 1.1920929e-7f && area2 > -1.1920929e-7f) {
        return false;
    }
    float p0x = lx - x0, p0z = lz - z0;
    float c1 = p0z * e01x - p0x * e01z;
    if (PolygonCrossOutside(c1, area2)) {
        float dot01 = p0z * e01z + p0x * e01x;
        if (dot01 <= 0.0f) {
            float dot02 = p0z * e02z + p0x * e02x;
            if (dot02 <= 0.0f) {
                *outLocal = _mm_setr_ps(x0, cy, z0, 1.0f);
            } else {
                float lenSq02 = e02z * e02z + e02x * e02x;
                if (dot02 >= lenSq02) {
                    *outLocal = _mm_setr_ps(x2, cy, z2, 1.0f);
                } else {
                    float t = dot02 / lenSq02;
                    *outLocal = _mm_setr_ps(x0 + t * e02x, cy, z0 + t * e02z, 1.0f);
                }
            }
        } else {
            float lenSq01 = e01z * e01z + e01x * e01x;
            if (dot01 <= lenSq01) {
                float t = dot01 / lenSq01;
                *outLocal = _mm_setr_ps(x0 + t * e01x, cy, z0 + t * e01z, 1.0f);
            } else {
                float e12x = x2 - x1, e12z = z2 - z1;
                float dot12 = (lz - z1) * e12z + (lx - x1) * e12x;
                if (dot12 <= 0.0f) {
                    *outLocal = _mm_setr_ps(x1, cy, z1, 1.0f);
                } else {
                    float lenSq12 = e12z * e12z + e12x * e12x;
                    if (dot12 >= lenSq12) {
                        *outLocal = _mm_setr_ps(x2, cy, z2, 1.0f);
                    } else {
                        float t = dot12 / lenSq12;
                        *outLocal = _mm_setr_ps(x1 + t * e12x, cy, z1 + t * e12z, 1.0f);
                    }
                }
            }
        }
        return true;
    }
    float c2 = p0x * e02z - p0z * e02x;
    if (PolygonCrossOutside(c2, area2)) {
        float dot02 = p0z * e02z + p0x * e02x;
        if (dot02 <= 0.0f) {
            *outLocal = _mm_setr_ps(x0, cy, z0, 1.0f);
        } else {
            float lenSq02 = e02z * e02z + e02x * e02x;
            if (dot02 < lenSq02) {
                float t = dot02 / lenSq02;
                *outLocal = _mm_setr_ps(x0 + t * e02x, cy, z0 + t * e02z, 1.0f);
            } else {
                float e12x = x2 - x1, e12z = z2 - z1;
                float dot12 = (lz - z1) * e12z + (lx - x1) * e12x;
                if (dot12 <= 0.0f) {
                    *outLocal = _mm_setr_ps(x1, cy, z1, 1.0f);
                } else {
                    float lenSq12 = e12z * e12z + e12x * e12x;
                    if (dot12 >= lenSq12) {
                        *outLocal = _mm_setr_ps(x2, cy, z2, 1.0f);
                    } else {
                        float t = dot12 / lenSq12;
                        *outLocal = _mm_setr_ps(x1 + t * e12x, cy, z1 + t * e12z, 1.0f);
                    }
                }
            }
        }
        return true;
    }
    float p1x = lx - x1, p1z = lz - z1;
    float e12x = x2 - x1, e12z = z2 - z1;
    float c3 = p1z * e12x - p1x * e12z;
    if (PolygonCrossOutside(c3, area2)) {
        float dot12 = p1z * e12z + p1x * e12x;
        if (dot12 <= 0.0f) {
            float dot01 = p0z * e01z + p0x * e01x;
            if (dot01 <= 0.0f) {
                *outLocal = _mm_setr_ps(x0, cy, z0, 1.0f);
            } else {
                float lenSq01 = e01z * e01z + e01x * e01x;
                if (dot01 >= lenSq01) {
                    *outLocal = _mm_setr_ps(x1, cy, z1, 1.0f);
                } else {
                    float t = dot01 / lenSq01;
                    *outLocal = _mm_setr_ps(x0 + t * e01x, cy, z0 + t * e01z, 1.0f);
                }
            }
        } else {
            float lenSq12 = e12z * e12z + e12x * e12x;
            if (dot12 < lenSq12) {
                float t = dot12 / lenSq12;
                *outLocal = _mm_setr_ps(x1 + t * e12x, cy, z1 + t * e12z, 1.0f);
            } else {
                float dot02 = p0z * e02z + p0x * e02x;
                if (dot02 <= 0.0f) {
                    *outLocal = _mm_setr_ps(x0, cy, z0, 1.0f);
                } else {
                    float lenSq02 = e02z * e02z + e02x * e02x;
                    if (dot02 >= lenSq02) {
                        *outLocal = _mm_setr_ps(x2, cy, z2, 1.0f);
                    } else {
                        float t = dot02 / lenSq02;
                        *outLocal = _mm_setr_ps(x0 + t * e02x, cy, z0 + t * e02z, 1.0f);
                    }
                }
            }
        }
        return true;
    }
    *outLocal = _mm_setr_ps(lx, cy, lz, 1.0f);
    return true;
}

// ---- Slot [11]: UpdateListenerPan (8 shapes) ----

// FUNCTION: KTSL2 0x1403e28b0
void EmitterPoint::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                     const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    m_caches[idx].UpdatePan(listenerInvMat, param);
    m_cachedParam = param;
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e36f0
void EmitterSphere::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                      const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    m_caches[idx].UpdatePan(listenerInvMat, param);
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e2190
void EmitterBox::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                   const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    m_caches[idx].UpdatePan(listenerInvMat, param);
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e21f0
void EmitterPolyLine::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                        const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    MultiPointCache& cache = m_caches[idx];
    cache.ResetDirty();
    cache.UpdatePanAll(listenerInvMat, param);
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e2930
void EmitterPolygon::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                       const XMMATRIX* listenerInvMat, float param) {
    MultiPointCache& cache = m_caches[idx];
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = _mm_cvtss_f32(localPos);
    float ly = _mm_cvtss_f32(_mm_shuffle_ps(localPos, localPos, 0x55));
    float lz = _mm_cvtss_f32(_mm_shuffle_ps(localPos, localPos, 0xaa));
    float cy = (ly < 0.0f) ? 0.0f : ((ly < m_height) ? ly : m_height);
    const uint32_t* tris = reinterpret_cast<const uint32_t*>(m_segments);
    for (uint32_t i = 0; i < m_segmentCount; ++i) {
        if (cache.IsActive(i)) {
            continue;
        }
        XMVECTOR lp;
        if (!PolygonTriangleClosestLocal(m_vertices2D, &tris[i * 3], lx, cy, lz, &lp)) {
            continue;
        }
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &lp);
        cache.SetPointDistance(i, &wp, listenerPos);
    }
    cache.ResetDirty();
    cache.UpdatePanAll(listenerInvMat, param);
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e24a0
void EmitterPointCloud::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                          const XMMATRIX* listenerInvMat, float param) {
    MultiPointCache& cache = m_caches[idx];
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        if (cache.IsActive(i)) {
            continue;
        }
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &m_points[i]);
        cache.SetPointDistance(i, &wp, listenerPos);
    }
    if (m_sortCount > 0) {
        m_sortedActive = cache.CollectAndSortActive(m_sortIndices, m_pointCount);
    }
    cache.ResetDirty();
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        cache.UpdatePanSubset(m_sortIndices, n, listenerInvMat, param);
    } else {
        cache.UpdatePanAll(listenerInvMat, param);
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e3750
void EmitterGrid2D::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                      const XMMATRIX* listenerInvMat, float param) {
    MultiPointCache& cache = m_caches[idx];
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = XMVectorGetX(localPos);
    float ly = XMVectorGetY(localPos);
    float lz = XMVectorGetZ(localPos);
    int32_t iu = static_cast<int32_t>(lx / XMVectorGetX(m_cellSize));
    int32_t iv = static_cast<int32_t>(ly / XMVectorGetY(m_cellSize));
    int32_t iw = static_cast<int32_t>(lz / XMVectorGetZ(m_cellSize));
    if (m_cellParam >= 0.0f) {
        int32_t minU = static_cast<int32_t>((lx - m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t minV = static_cast<int32_t>((ly - m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t minW = static_cast<int32_t>((lz - m_cellParam) / XMVectorGetZ(m_cellSize));
        int32_t maxU = static_cast<int32_t>((lx + m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t maxV = static_cast<int32_t>((ly + m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t maxW = static_cast<int32_t>((lz + m_cellParam) / XMVectorGetZ(m_cellSize));
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 2;
                continue;
            }
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = 0;
            p += 2;
            if (u < minU || u > maxU || v < minV || v > maxV) {
                cache.MarkActive(i);
                continue;
            }
            if (w < minW || w > maxW) {
                cache.MarkActive(i);
                continue;
            }
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > iw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d > m_cellParam) {
                cache.MarkActive(i);
            }
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 2;
                continue;
            }
            int32_t u = static_cast<int32_t>(*p++);
            int32_t v = static_cast<int32_t>(*p++);
            int32_t w = 0;
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > iw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            cache.SetPointDistance(i, &wp, listenerPos);
        }
    }
    if (m_sortCount > 0) {
        m_sortedActive = cache.CollectAndSortActive(m_sortIndices, m_cellCount);
    }
    cache.ResetDirty();
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        cache.UpdatePanSubset(m_sortIndices, n, listenerInvMat, param);
    } else {
        cache.UpdatePanAll(listenerInvMat, param);
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e3dd0
void EmitterVoxelGrid3D::UpdateListenerPan(uint32_t idx, const XMVECTOR* listenerPos,
                                           const XMMATRIX* listenerInvMat, float param) {
    MultiPointCache& cache = m_caches[idx];
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = XMVectorGetX(localPos);
    float ly = XMVectorGetY(localPos);
    float lz = XMVectorGetZ(localPos);
    int32_t iu = static_cast<int32_t>(lx / XMVectorGetX(m_cellSize));
    int32_t iv = static_cast<int32_t>(ly / XMVectorGetY(m_cellSize));
    int32_t iw = static_cast<int32_t>(lz / XMVectorGetZ(m_cellSize));
    if (m_cellParam >= 0.0f) {
        int32_t minU = static_cast<int32_t>((lx - m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t minV = static_cast<int32_t>((ly - m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t minW = static_cast<int32_t>((lz - m_cellParam) / XMVectorGetZ(m_cellSize));
        int32_t maxU = static_cast<int32_t>((lx + m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t maxV = static_cast<int32_t>((ly + m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t maxW = static_cast<int32_t>((lz + m_cellParam) / XMVectorGetZ(m_cellSize));
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 3;
                continue;
            }
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = static_cast<int32_t>(p[2]);
            p += 3;
            if (u < minU || u > maxU || v < minV || v > maxV) {
                cache.MarkActive(i);
                continue;
            }
            if (w < minW || w > maxW) {
                cache.MarkActive(i);
                continue;
            }
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d > m_cellParam) {
                cache.MarkActive(i);
            }
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 3;
                continue;
            }
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            p += 3;
            int32_t w = static_cast<int32_t>(p[-1]);
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            cache.SetPointDistance(i, &wp, listenerPos);
        }
    }
    if (m_sortCount > 0) {
        m_sortedActive = cache.CollectAndSortActive(m_sortIndices, m_cellCount);
    }
    cache.ResetDirty();
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        cache.UpdatePanSubset(m_sortIndices, n, listenerInvMat, param);
    } else {
        cache.UpdatePanAll(listenerInvMat, param);
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// ---- Slot [12]: UpdateListenerPanWithOffset (8 shapes) ----

// FUNCTION: KTSL2 0x1403e5020
void EmitterPoint::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                               const XMVECTOR* closestListenerPos,
                                               const XMVECTOR* offsetPos,
                                               const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    (void)closestListenerPos;
    m_caches[idx].UpdatePanWithOffset(offsetPos, listenerInvMat, param);
    m_cachedParam = param;
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e5d00
void EmitterSphere::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                                const XMVECTOR* closestListenerPos,
                                                const XMVECTOR* offsetPos,
                                                const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    XMVECTOR pt;
    CalcClosestPoint(&pt, closestListenerPos);
    SinglePointCache& c = m_caches[idx];
    c.m_vec0 = VecSetW1(pt);
    c.UpdatePanWithOffset(offsetPos, listenerInvMat, param);
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e46a0
void EmitterBox::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                             const XMVECTOR* closestListenerPos,
                                             const XMVECTOR* offsetPos,
                                             const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    XMVECTOR pt;
    CalcClosestPoint(&pt, closestListenerPos);
    SinglePointCache& c = m_caches[idx];
    c.m_vec0 = VecSetW1(pt);
    c.UpdatePanWithOffset(offsetPos, listenerInvMat, param);
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e4750
void EmitterPolyLine::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                                  const XMVECTOR* closestListenerPos,
                                                  const XMVECTOR* offsetPos,
                                                  const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    MultiPointCache& cache = m_caches[idx];
    cache.ResetDirty();
    for (uint32_t i = 0; i < m_segmentCount; ++i) {
        const uint32_t* segs = reinterpret_cast<const uint32_t*>(m_segments);
        XMVECTOR p0, p1;
        TransformLocalToWorld(&p0, &m_vertices[segs[i * 2]]);
        TransformLocalToWorld(&p1, &m_vertices[segs[i * 2 + 1]]);
        XMVECTOR seg = _mm_sub_ps(p0, p1);
        float lenSq = Vec3Dot(seg, seg);
        XMVECTOR pt;
        if (lenSq > 0.0f) {
            float t = XMVectorGetX(XMVector3Dot(_mm_sub_ps(p0, *closestListenerPos), seg)) / lenSq;
            if (t > 0.0f) {
                if (t < 1.0f) {
                    pt = _mm_sub_ps(p0, _mm_mul_ps(_mm_set1_ps(t), seg));
                } else {
                    StoreVec128(pt, p1);
                }
            } else {
                StoreVec128(pt, p0);
            }
        } else {
            StoreVec128(pt, p0);
        }
        if (!cache.UpdatePointPanWithOffset(i, &pt, offsetPos, listenerInvMat, param)) {
            break;
        }
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e50a0
void EmitterPolygon::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                                 const XMVECTOR* closestListenerPos,
                                                 const XMVECTOR* offsetPos,
                                                 const XMMATRIX* listenerInvMat, float param) {
    (void)listenerPos;
    MultiPointCache& cache = m_caches[idx];
    cache.ResetDirty();
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, closestListenerPos);
    float lx = _mm_cvtss_f32(localPos);
    float ly = _mm_cvtss_f32(_mm_shuffle_ps(localPos, localPos, 0x55));
    float lz = _mm_cvtss_f32(_mm_shuffle_ps(localPos, localPos, 0xaa));
    float cy = (ly < 0.0f) ? 0.0f : ((ly < m_height) ? ly : m_height);
    const uint32_t* tris = reinterpret_cast<const uint32_t*>(m_segments);
    for (uint32_t i = 0; i < m_segmentCount; ++i) {
        XMVECTOR lp;
        if (!PolygonTriangleClosestLocal(m_vertices2D, &tris[i * 3], lx, cy, lz, &lp)) {
            continue;
        }
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &lp);
        if (!cache.UpdatePointPanWithOffset(i, &wp, offsetPos, listenerInvMat, param)) {
            break;
        }
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e4bf0
void EmitterPointCloud::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                                    const XMVECTOR* closestListenerPos,
                                                    const XMVECTOR* offsetPos,
                                                    const XMMATRIX* listenerInvMat, float param) {
    (void)closestListenerPos;
    MultiPointCache& cache = m_caches[idx];
    for (uint32_t i = 0; i < m_pointCount; ++i) {
        if (cache.IsActive(i)) {
            continue;
        }
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &m_points[i]);
        cache.SetPointDistance(i, &wp, listenerPos);
    }
    if (m_sortCount > 0) {
        m_sortedActive = cache.CollectAndSortActive(m_sortIndices, m_pointCount);
    }
    cache.ResetDirty();
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        for (uint32_t k = 0; k < n; ++k) {
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &m_points[m_sortIndices[k]]);
            if (!cache.UpdatePointPanWithOffset(m_sortIndices[k], &wp, offsetPos, listenerInvMat, param)) {
                break;
            }
        }
        for (uint32_t k = n; k < m_pointCount; ++k) {
            cache.MarkDirtyAndReset(m_sortIndices[k]);
        }
    } else {
        for (uint32_t i = 0; i < m_pointCount; ++i) {
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &m_points[i]);
            if (!cache.UpdatePointPanWithOffset(i, &wp, offsetPos, listenerInvMat, param)) {
                break;
            }
        }
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e5db0
void EmitterGrid2D::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                                const XMVECTOR* closestListenerPos,
                                                const XMVECTOR* offsetPos,
                                                const XMMATRIX* listenerInvMat, float param) {
    MultiPointCache& cache = m_caches[idx];
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = XMVectorGetX(localPos);
    float ly = XMVectorGetY(localPos);
    float lz = XMVectorGetZ(localPos);
    int32_t iu = static_cast<int32_t>(lx / XMVectorGetX(m_cellSize));
    int32_t iv = static_cast<int32_t>(ly / XMVectorGetY(m_cellSize));
    int32_t iw = static_cast<int32_t>(lz / XMVectorGetZ(m_cellSize));
    if (m_cellParam >= 0.0f) {
        int32_t minU = static_cast<int32_t>((lx - m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t minV = static_cast<int32_t>((ly - m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t minW = static_cast<int32_t>((lz - m_cellParam) / XMVectorGetZ(m_cellSize));
        int32_t maxU = static_cast<int32_t>((lx + m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t maxV = static_cast<int32_t>((ly + m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t maxW = static_cast<int32_t>((lz + m_cellParam) / XMVectorGetZ(m_cellSize));
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 2;
                continue;
            }
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = 0;
            p += 2;
            if (u < minU || u > maxU || v < minV || v > maxV) {
                cache.MarkActive(i);
                continue;
            }
            if (w < minW || w > maxW) {
                cache.MarkActive(i);
                continue;
            }
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > iw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d > m_cellParam) {
                cache.MarkActive(i);
            }
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 2;
                continue;
            }
            int32_t u = static_cast<int32_t>(*p++);
            int32_t v = static_cast<int32_t>(*p++);
            int32_t w = 0;
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > iw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            cache.SetPointDistance(i, &wp, listenerPos);
        }
    }
    if (m_sortCount > 0) {
        m_sortedActive = cache.CollectAndSortActive(m_sortIndices, m_cellCount);
    }
    cache.ResetDirty();
    XMVECTOR localClosest;
    TransformWorldToLocal(&localClosest, closestListenerPos);
    float clx = XMVectorGetX(localClosest);
    float cly = XMVectorGetY(localClosest);
    float clz = XMVectorGetZ(localClosest);
    int32_t ciu = static_cast<int32_t>(clx / XMVectorGetX(m_cellSize));
    int32_t civ = static_cast<int32_t>(cly / XMVectorGetY(m_cellSize));
    int32_t ciw = static_cast<int32_t>(clz / XMVectorGetZ(m_cellSize));
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        const uint32_t* p = m_cells;
        for (uint32_t k = 0; k < n; ++k) {
            int32_t u = static_cast<int32_t>(*p++);
            int32_t v = static_cast<int32_t>(*p++);
            int32_t w = 0;
            float px = clx;
            float py = cly;
            float pz = clz;
            if (u < ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < ciw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > ciw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            if (!cache.UpdatePointPanWithOffset(m_sortIndices[k], &wp, offsetPos, listenerInvMat, param)) {
                break;
            }
        }
        for (uint32_t k = n; k < m_cellCount; ++k) {
            cache.MarkDirtyAndReset(m_sortIndices[k]);
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            int32_t u = static_cast<int32_t>(*p++);
            int32_t v = static_cast<int32_t>(*p++);
            int32_t w = 0;
            float px = clx;
            float py = cly;
            float pz = clz;
            if (u < ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < ciw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa));
            else if (w > ciw) pz = 0.0f;
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            if (!cache.UpdatePointPanWithOffset(i, &wp, offsetPos, listenerInvMat, param)) {
                break;
            }
        }
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// FUNCTION: KTSL2 0x1403e6780
void EmitterVoxelGrid3D::UpdateListenerPanWithOffset(uint32_t idx, const XMVECTOR* listenerPos,
                                                     const XMVECTOR* closestListenerPos,
                                                     const XMVECTOR* offsetPos,
                                                     const XMMATRIX* listenerInvMat, float param) {
    MultiPointCache& cache = m_caches[idx];
    XMVECTOR localPos;
    TransformWorldToLocal(&localPos, listenerPos);
    float lx = XMVectorGetX(localPos);
    float ly = XMVectorGetY(localPos);
    float lz = XMVectorGetZ(localPos);
    int32_t iu = static_cast<int32_t>(lx / XMVectorGetX(m_cellSize));
    int32_t iv = static_cast<int32_t>(ly / XMVectorGetY(m_cellSize));
    int32_t iw = static_cast<int32_t>(lz / XMVectorGetZ(m_cellSize));
    if (m_cellParam >= 0.0f) {
        int32_t minU = static_cast<int32_t>((lx - m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t minV = static_cast<int32_t>((ly - m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t minW = static_cast<int32_t>((lz - m_cellParam) / XMVectorGetZ(m_cellSize));
        int32_t maxU = static_cast<int32_t>((lx + m_cellParam) / XMVectorGetX(m_cellSize));
        int32_t maxV = static_cast<int32_t>((ly + m_cellParam) / XMVectorGetY(m_cellSize));
        int32_t maxW = static_cast<int32_t>((lz + m_cellParam) / XMVectorGetZ(m_cellSize));
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 3;
                continue;
            }
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = static_cast<int32_t>(p[2]);
            p += 3;
            if (u < minU || u > maxU || v < minV || v > maxV) {
                cache.MarkActive(i);
                continue;
            }
            if (w < minW || w > maxW) {
                cache.MarkActive(i);
                continue;
            }
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            float d = cache.SetPointDistance(i, &wp, listenerPos);
            if (d > m_cellParam) {
                cache.MarkActive(i);
            }
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            if (cache.IsActive(i)) {
                p += 3;
                continue;
            }
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            p += 3;
            int32_t w = static_cast<int32_t>(p[-1]);
            float px = lx;
            float py = ly;
            float pz = lz;
            if (u < iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > iu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > iv) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > iw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            cache.SetPointDistance(i, &wp, listenerPos);
        }
    }
    if (m_sortCount > 0) {
        m_sortedActive = cache.CollectAndSortActive(m_sortIndices, m_cellCount);
    }
    cache.ResetDirty();
    XMVECTOR localClosest;
    TransformWorldToLocal(&localClosest, closestListenerPos);
    float clx = XMVectorGetX(localClosest);
    float cly = XMVectorGetY(localClosest);
    float clz = XMVectorGetZ(localClosest);
    int32_t ciu = static_cast<int32_t>(clx / XMVectorGetX(m_cellSize));
    int32_t civ = static_cast<int32_t>(cly / XMVectorGetY(m_cellSize));
    int32_t ciw = static_cast<int32_t>(clz / XMVectorGetZ(m_cellSize));
    if (m_sortCount != 0) {
        uint32_t n = (m_sortedActive < m_sortCount) ? m_sortedActive : m_sortCount;
        const uint32_t* p = m_cells;
        for (uint32_t k = 0; k < n; ++k) {
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = static_cast<int32_t>(p[2]);
            p += 3;
            float px = clx;
            float py = cly;
            float pz = clz;
            if (u < ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < ciw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > ciw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            if (!cache.UpdatePointPanWithOffset(m_sortIndices[k], &wp, offsetPos, listenerInvMat, param)) {
                break;
            }
        }
        for (uint32_t k = n; k < m_cellCount; ++k) {
            cache.MarkDirtyAndReset(m_sortIndices[k]);
        }
    } else {
        const uint32_t* p = m_cells;
        for (uint32_t i = 0; i < m_cellCount; ++i) {
            int32_t u = static_cast<int32_t>(p[0]);
            int32_t v = static_cast<int32_t>(p[1]);
            int32_t w = static_cast<int32_t>(p[2]);
            p += 3;
            float px = clx;
            float py = cly;
            float pz = clz;
            if (u < ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u + 1);
            else if (u > ciu) px = _mm_cvtss_f32(m_cellSize) * static_cast<float>(u);
            if (v < civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v + 1);
            else if (v > civ) py = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0x55)) * static_cast<float>(v);
            if (w < ciw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w + 1);
            else if (w > ciw) pz = _mm_cvtss_f32(_mm_shuffle_ps(m_cellSize, m_cellSize, 0xaa)) * static_cast<float>(w);
            XMVECTOR lp = _mm_setr_ps(px, py, pz, 1.0f);
            XMVECTOR wp;
            TransformLocalToWorld(&wp, &lp);
            if (!cache.UpdatePointPanWithOffset(i, &wp, offsetPos, listenerInvMat, param)) {
                break;
            }
        }
    }
    m_cachedListenerMask |= (0x10001u << idx);
}

// ============================================================================
// Module M2-A: ObstructionShape Hierarchy & Geometry Helpers
//              (0x1404023c0..0x140406470, 32 functions + SDD/thunk)
// ============================================================================

// FUNCTION: KTSL2 0x1404023c0
ObstructionPolygon::ObstructionPolygon(uint32_t id, void* workBuf, float height,
                                       uint32_t vertCount, const float* verts2D,
                                       uint32_t triCount, const uint32_t* tris,
                                       uint32_t param8, uint32_t param9)
    : ObstructionShapeBase(id, 2u, workBuf, param8, param9),
      m_height(height),
      m_vertCount(vertCount),
      m_verts2D(verts2D),
      m_triCount(triCount),
      m_tris(tris),
      m_dirty(false),
      m_boundDirty(true),
      m_isIdentity(true),
      m_hasPos(0),
      m_hasRot(0),
      m_hasScale(0) {
    m_mat = *Matrix_GetIdentity();
    m_invMat = *Matrix_GetIdentity();
    _mm_storeu_ps(reinterpret_cast<float*>(&m_boundCenter), g_VecIdentityR3);
    m_boundRad = 0.0f;
    m_boundRadSq = 0.0f;
}

// Fade-ramp view over {cur,start,target,elapsed,remaining}; written through a pointer like the
// original fade-ramp methods (stores are opaque to alias analysis).
struct FadeView {
    float cur;
    float start;
    float target;
    uint32_t elapsed;
    uint32_t remaining;
};

static __forceinline void FadeBeginIn(FadeView* f, uint32_t samples) {
    if (samples != 0 && f->cur < 1.0f) {
        float span = 1.0f - f->cur;
        f->target = 1.0f;
        f->elapsed = 0;
        f->start = f->cur;
        f->remaining = static_cast<uint32_t>(span * static_cast<float>(samples));
    } else {
        f->target = 1.0f;
        f->start = 1.0f;
        f->cur = 1.0f;
        f->elapsed = 0;
        f->remaining = 0;
    }
}

static __forceinline void FadeBeginOut(FadeView* f, uint32_t samples) {
    if (samples != 0 && f->cur > 0.0f) {
        float span = f->cur;
        f->target = 0.0f;
        f->elapsed = 0;
        f->start = f->cur;
        f->remaining = static_cast<uint32_t>(span * static_cast<float>(samples));
    } else {
        f->cur = 0.0f;
        f->start = 0.0f;
        f->target = 0.0f;
        f->elapsed = 0;
        f->remaining = 0;
    }
}

// FUNCTION: KTSL2 0x1404025e0
bool ObstructionShapeBase::UpdateFadeAndParams() {
    uint32_t flags = m_committed.m_flags;
    if (flags == 0) {
        return m_fade.m_fadeRemaining > 0;
    }
    FadeView* fade = reinterpret_cast<FadeView*>(&m_fade.m_curFade);
    if ((flags & 1u) != 0) {
        FadeBeginIn(fade, m_committed.m_fadeSamples);
    } else if ((flags & 2u) != 0) {
        FadeBeginOut(fade, m_committed.m_fadeSamples);
    }
    uint32_t f = m_committed.m_flags;
    if ((f & 4u) != 0) {
        m_categoryMask = m_committed.m_categoryMask;
    }
    if ((f & 8u) != 0) {
        m_obstGain = m_committed.m_gain;
    }
    if ((f & 0x10u) != 0) {
        m_obstCutoff = m_committed.m_cutoff;
    }
    if ((f & 0x20u) != 0) {
        m_param144 = m_committed.m_param144;
    }
    if ((f & 0x200u) != 0) {
        for (uint32_t i = 0; i < m_zoneCap; ++i) {
            m_activeZones[i].AssignInline(m_committed.m_zones[i].m_ptr, m_committed.m_zones[i].m_flag);
        }
    }
    m_committed.m_flags = 0;
    return true;
}

// FUNCTION: KTSL2 0x140402820
void ObstructionBox::ApplyTransformParams() {
    uint32_t flags = m_committed.m_flags;
    uint32_t fPos = flags & 0x40u;
    if (fPos != 0) {
        m_hasPos = 2;
        m_dirty = true;
    }
    uint32_t fRot = flags & 0x80u;
    if (fRot != 0) {
        m_hasRot = 2;
        m_dirty = true;
    }
    uint32_t fScale = flags & 0x100u;
    if (fScale != 0) {
        m_hasScale = 2;
        m_dirty = true;
        m_boundDirty = true;
    }
    if (fPos != 0) {
        StoreVec128(m_pos, m_committed.m_pos);
    }
    if (fRot != 0) {
        StoreVec128(m_rot, m_committed.m_rot);
    }
    if (fScale != 0) {
        StoreVec128(m_scale, m_committed.m_scale);
    }
    m_committed.m_flags = flags & ~0x1c0u;
}

// FUNCTION: KTSL2 0x1404028f0
void ObstructionShapeBase::ApplyTransformParams() {
    uint32_t flags = m_committed.m_flags;
    if ((flags & 0x40u) != 0) {
        StoreVec128(m_pos, m_committed.m_pos);
    }
    if ((flags & 0x80u) != 0) {
        StoreVec128(m_rot, m_committed.m_rot);
    }
    if ((flags & 0x100u) != 0) {
        StoreVec128(m_scale, m_committed.m_scale);
    }
    m_committed.m_flags = flags & ~0x1c0u;
}

// FUNCTION: KTSL2 0x140402950
void ObstructionPolygon::ApplyTransformParams() {
    uint32_t flags = m_committed.m_flags;
    uint32_t fPos = flags & 0x40u;
    if (fPos != 0) {
        m_hasPos = 2;
        m_dirty = true;
        m_boundDirty = true;
    }
    uint32_t fRot = flags & 0x80u;
    if (fRot != 0) {
        m_hasRot = 2;
        m_dirty = true;
        m_boundDirty = true;
    }
    uint32_t fScale = flags & 0x100u;
    if (fScale != 0) {
        m_hasScale = 2;
        m_dirty = true;
        m_boundDirty = true;
    }
    if (fPos != 0) {
        StoreVec128(m_pos, m_committed.m_pos);
    }
    if (fRot != 0) {
        StoreVec128(m_rot, m_committed.m_rot);
    }
    if (fScale != 0) {
        StoreVec128(m_scale, m_committed.m_scale);
    }
    m_committed.m_flags = flags & ~0x1c0u;
}

// FUNCTION: KTSL2 0x140402a20
int32_t ObstructionGroup::AddChild(ObstructionShapeBase* child) {
    if (child->m_parent != NULL) {
        return -38;
    }
    if (child->m_prev != NULL || child->m_next != NULL) {
        return -4;
    }
    if (child->m_isActiveInGroup) {
        if (m_listBTail != NULL) {
            child->m_prev = m_listBTail;
            m_listBTail->m_next = child;
            m_listBTail = child;
        } else {
            m_listBTail = child;
            m_listBHead = child;
        }
    } else {
        if (m_listATail != NULL) {
            child->m_prev = m_listATail;
            m_listATail->m_next = child;
        } else {
            m_listAHead = child;
        }
        m_listATail = child;
    }
    child->m_parent = this;
    ++m_refCount;
    ++child->m_refCount;
    return 0;
}

// FUNCTION: KTSL2 0x140402b10
int32_t ObstructionParamSet::AddOrUpdateSlot(SoundZoneBase* obj, bool flag) {
    for (uint32_t i = 0; i < m_zoneCap; ++i) {
        SoundZoneBase* cur = m_zones[i].m_ptr;
        if (cur == obj) {
            if (flag) {
                if (!m_zones[i].m_flag) {
                    m_zones[i].m_flag = true;
                    m_flags |= 0x200u;
                    return 0;
                }
            } else {
                if (m_zones[i].m_flag) {
                    m_zones[i].m_flag = false;
                    m_flags |= 0x200u;
                    return 0;
                }
            }
            return -38;
        }
        if (cur == NULL) {
            m_zones[i].AssignInline(obj, flag);
            m_flags |= 0x200u;
            return 0;
        }
    }
    return -39;
}

// FUNCTION: KTSL2 0x140402c20
float DistPointToSegment3D(const XMVECTOR* a, const XMVECTOR* b, const XMVECTOR* p) {
    XMVECTOR ab = XMVectorSetW(XMVectorSubtract(*a, *b), XMVectorGetW(*a));
    XMVECTOR ap = XMVectorSetW(XMVectorSubtract(*a, *p), XMVectorGetW(*a));
    float lenSq = Vec3Dot(ab, ab);
    XMVECTOR diff;
    if (lenSq <= 0.0f) {
        diff = XMVectorSubtract(*p, *a);
    } else {
        float t = XMVectorGetX(XMVector3Dot(ap, ab)) / lenSq;
        if (t <= 0.0f) {
            diff = XMVectorSubtract(*p, *a);
        } else if (t >= 1.0f) {
            diff = XMVectorSubtract(*p, *b);
        } else {
            XMVECTOR closest = XMVectorSubtract(*a, XMVectorScale(ab, t));
            diff = XMVectorSubtract(*p, closest);
        }
    }
    diff = XMVectorSetW(diff, XMVectorGetW(*p));
    return XMVectorGetX(XMVector3Length(diff));
}

// FUNCTION: KTSL2 0x140402d70
float DistSqPointToSegment3D(const XMVECTOR* a, const XMVECTOR* b, const XMVECTOR* p) {
    XMVECTOR va = *a;
    XMVECTOR vp = *p;
    XMVECTOR ab = XMVectorSetW(XMVectorSubtract(*a, *b), XMVectorGetW(*a));
    XMVECTOR ap = XMVectorSetW(XMVectorSubtract(*a, *p), XMVectorGetW(*a));
    float lenSq = Vec3Dot(ab, ab);
    XMVECTOR diff;
    if (lenSq <= 0.0f) {
        diff = _mm_sub_ps(vp, va);
    } else {
        float t = XMVectorGetX(XMVector3Dot(ap, ab)) / lenSq;
        if (t <= 0.0f) {
            diff = _mm_sub_ps(vp, va);
        } else if (t >= 1.0f) {
            diff = _mm_sub_ps(vp, *b);
        } else {
            XMVECTOR closest = _mm_sub_ps(va, _mm_mul_ps(_mm_set1_ps(t), ab));
            diff = _mm_sub_ps(vp, closest);
        }
    }
    diff = VecSetW(diff, _mm_cvtss_f32(_mm_shuffle_ps(vp, vp, 0xff)));
    return Vec3Dot(diff, diff);
}

// FUNCTION: KTSL2 0x140402ec0
float DistSqPointToSegment2D(float ax, float ay, float bx, float by, float px, float py) {
    float dx = ax - bx;
    float dy = ay - by;
    float apx = ax - px;
    float apy = ay - py;
    float lenSq = dy * dy + dx * dx;
    if (lenSq <= 0.0f) {
        return apy * apy + apx * apx;
    }
    float t = (apy * dy + apx * dx) / lenSq;
    if (t <= 0.0f) {
        return apy * apy + apx * apx;
    }
    if (t >= 1.0f) {
        float ex = bx - px;
        float ey = by - py;
        return ey * ey + ex * ex;
    }
    float cx = ax - t * dx;
    float cy = ay - t * dy;
    float ex = px - cx;
    float ey = py - cy;
    return ey * ey + ex * ex;
}

// FUNCTION: KTSL2 0x140403060
float ObstructionBox::CalcDistanceToPoint(const XMVECTOR* pt) {
    if (m_hasRot == 2) {
        m_hasRot = (XMVectorGetX(m_rot) == 0.0f && XMVectorGetY(m_rot) == 0.0f && XMVectorGetZ(m_rot) == 0.0f) ? 0u : 1u;
    }
    if (m_hasRot != 0) {
        XMVECTOR local;
        TransformWorldToLocal(&local, pt);
        bool negX = (XMVectorGetX(local) < 0.0f);
        bool negY = (XMVectorGetY(local) < 0.0f);
        bool negZ = (XMVectorGetZ(local) < 0.0f);
        XMVECTOR absLocal = XMVectorAbs(local);
        XMVECTOR clamped = XMVectorMin(m_halfExtents, absLocal);
        if (negX || negY || negZ) {
            clamped = XMVectorSet(negX ? -XMVectorGetX(clamped) : XMVectorGetX(clamped),
                                  negY ? -XMVectorGetY(clamped) : XMVectorGetY(clamped),
                                  negZ ? -XMVectorGetZ(clamped) : XMVectorGetZ(clamped),
                                  1.0f);
        }
        XMVECTOR worldClosest;
        TransformLocalToWorld(&worldClosest, &clamped);
        return Vec3Dist(worldClosest, *pt);
    }
    XMVECTOR rel = XMVectorSetW(XMVectorSubtract(*pt, m_pos), XMVectorGetW(*pt));
    XMVECTOR absRel = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), rel), rel);
    if (m_hasScale == 2) {
        m_hasScale = (XMVectorGetX(m_scale) == 1.0f && XMVectorGetY(m_scale) == 1.0f && XMVectorGetZ(m_scale) == 1.0f) ? 0u : 1u;
    }
    XMVECTOR ext = (m_hasScale != 0) ? _mm_mul_ps(m_halfExtents, m_scale) : m_halfExtents;
    XMVECTOR clamped = _mm_min_ps(ext, absRel);
    return Vec3Dist(clamped, absRel);
}

// FUNCTION: KTSL2 0x140403300
float ObstructionPolygon::CalcDistanceToPoint(const XMVECTOR* pt) {
    static const float kEps = 1.1920929e-7f;
    XMVECTOR local;
    TransformWorldToLocal(&local, pt);
    float ly = _mm_cvtss_f32(_mm_shuffle_ps(local, local, 0x55));
    float cy = (ly < 0.0f) ? 0.0f : ((ly > m_height) ? m_height : ly);
    float minDist = -1.0f;

    for (uint32_t i = 0; i < m_triCount; ++i) {
        uint32_t i0 = m_tris[i * 3];
        uint32_t i1 = m_tris[i * 3 + 1];
        uint32_t i2 = m_tris[i * 3 + 2];
        float x0 = m_verts2D[i0 * 2], z0 = m_verts2D[i0 * 2 + 1];
        float x1 = m_verts2D[i1 * 2], z1 = m_verts2D[i1 * 2 + 1];
        float x2 = m_verts2D[i2 * 2], z2 = m_verts2D[i2 * 2 + 1];
        float e02x = x2 - x0, e02z = z2 - z0;
        float e01x = x1 - x0, e01z = z1 - z0;
        float area2 = e02z * e01x - e02x * e01z;
        if (area2 < kEps && area2 > -kEps) {
            continue;
        }
        float px = _mm_cvtss_f32(local);
        float pz = _mm_cvtss_f32(_mm_shuffle_ps(local, local, 0xaa));
        float p0x = px - x0, p0z = pz - z0;

        float cx = 0.0f;
        float cz = 0.0f;
        float c1 = p0z * e01x - p0x * e01z;
        if ((c1 < kEps && c1 > -kEps) || (c1 * area2 < 0.0f)) {
            float d01 = p0z * e01z + p0x * e01x;
            if (d01 < 0.0f) {
                float d02 = p0z * e02z + p0x * e02x;
                if (d02 <= 0.0f) {
                    cx = x0; cz = z0;
                } else {
                    float lenSq02 = e02z * e02z + e02x * e02x;
                    if (d02 >= lenSq02) {
                        cx = x2; cz = z2;
                    } else {
                        float t = d02 / lenSq02;
                        cx = x0 + t * e02x; cz = z0 + t * e02z;
                    }
                }
            } else {
                float lenSq01 = e01z * e01z + e01x * e01x;
                if (d01 <= lenSq01) {
                    float t = d01 / lenSq01;
                    cx = x0 + t * e01x; cz = z0 + t * e01z;
                } else {
                    float e12x = x2 - x1, e12z = z2 - z1;
                    float d12 = (pz - z1) * e12z + (px - x1) * e12x;
                    if (d12 <= 0.0f) {
                        cx = x1; cz = z1;
                    } else {
                        float lenSq12 = e12z * e12z + e12x * e12x;
                        if (d12 >= lenSq12) {
                            cx = x2; cz = z2;
                        } else {
                            float t = d12 / lenSq12;
                            cx = x1 + t * e12x; cz = z1 + t * e12z;
                        }
                    }
                }
            }
        } else {
            float c2 = p0x * e02z - p0z * e02x;
            if ((c2 < kEps && c2 > -kEps) || (c2 * area2 < 0.0f)) {
                float d02 = p0z * e02z + p0x * e02x;
                if (d02 <= 0.0f) {
                    cx = x0; cz = z0;
                } else {
                    float lenSq02 = e02z * e02z + e02x * e02x;
                    if (d02 >= lenSq02) {
                        float e12x = x2 - x1, e12z = z2 - z1;
                        float d12 = (pz - z1) * e12z + (px - x1) * e12x;
                        if (d12 <= 0.0f) {
                            cx = x1; cz = z1;
                        } else {
                            float lenSq12 = e12z * e12z + e12x * e12x;
                            if (d12 >= lenSq12) {
                                cx = x2; cz = z2;
                            } else {
                                float t = d12 / lenSq12;
                                cx = x1 + t * e12x; cz = z1 + t * e12z;
                            }
                        }
                    } else {
                        float t = d02 / lenSq02;
                        cx = x0 + t * e02x; cz = z0 + t * e02z;
                    }
                }
            } else {
                float e12x = x2 - x1, e12z = z2 - z1;
                float p1x = px - x1, p1z = pz - z1;
                float c3 = p1z * e12x - p1x * e12z;
                if ((c3 < kEps && c3 > -kEps) || (c3 * area2 < 0.0f)) {
                    float d12 = p1z * e12z + p1x * e12x;
                    if (d12 <= 0.0f) {
                        float d01 = p0z * e01z + p0x * e01x;
                        if (d01 <= 0.0f) {
                            cx = x0; cz = z0;
                        } else {
                            float lenSq01 = e01z * e01z + e01x * e01x;
                            if (d01 >= lenSq01) {
                                cx = x1; cz = z1;
                            } else {
                                float t = d01 / lenSq01;
                                cx = x0 + t * e01x; cz = z0 + t * e01z;
                            }
                        }
                    } else {
                        float lenSq12 = e12z * e12z + e12x * e12x;
                        if (d12 >= lenSq12) {
                            float d02 = p0z * e02z + p0x * e02x;
                            if (d02 <= 0.0f) {
                                cx = x0; cz = z0;
                            } else {
                                float lenSq02 = e02z * e02z + e02x * e02x;
                                if (d02 >= lenSq02) {
                                    cx = x2; cz = z2;
                                } else {
                                    float t = d02 / lenSq02;
                                    cx = x0 + t * e02x; cz = z0 + t * e02z;
                                }
                            }
                        } else {
                            float t = d12 / lenSq12;
                            cx = x1 + t * e12x; cz = z1 + t * e12z;
                        }
                    }
                } else {
                    XMVECTOR lp = _mm_setr_ps(px, cy, pz, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    return Vec3Dist(wp, *pt);
                }
            }
        }

        XMVECTOR lp = _mm_setr_ps(cx, cy, cz, 1.0f);
        XMVECTOR wp;
        TransformLocalToWorld(&wp, &lp);
        float d = Vec3Dist(wp, *pt);
        if (minDist < 0.0f || d < minDist) {
            minDist = d;
        }
    }
    return minDist;
}

// Commit setters: the original writes committed params through member pointers, which
// makes the stores opaque to alias analysis (forces the pending-flag reloads seen in the binary).
static __forceinline void ZoneCommitU32(uint32_t* flags, uint32_t clr, uint32_t set, uint32_t* dst, uint32_t v) {
    *flags = (*flags & ~clr) | set;
    *dst = v;
}
static __forceinline void ZoneCommitF32(uint32_t* flags, uint32_t set, float* dst, float v) {
    *flags |= set;
    *dst = v;
}
static __forceinline void ZoneCommitVec(uint32_t* flags, uint32_t set, XMVECTOR* dst, const XMVECTOR* src) {
    *flags |= set;
    CopyVec4(*dst, *src);
}

// FUNCTION: KTSL2 0x140404370
void ObstructionShapeBase::CommitDirtyParams() {
    uint32_t flags = m_pending.m_flags;
    if (flags == 0) {
        return;
    }
    if ((flags & 1u) != 0) {
        ZoneCommitU32(&m_committed.m_flags, 2u, 1u, &m_committed.m_fadeSamples, m_pending.m_fadeSamples);
    } else if ((flags & 2u) != 0) {
        ZoneCommitU32(&m_committed.m_flags, 1u, 2u, &m_committed.m_fadeSamples, m_pending.m_fadeSamples);
    }
    if ((m_pending.m_flags & 4u) != 0) {
        ZoneCommitU32(&m_committed.m_flags, 0u, 4u, &m_committed.m_categoryMask, m_pending.m_categoryMask);
    }
    if ((m_pending.m_flags & 8u) != 0) {
        ZoneCommitF32(&m_committed.m_flags, 8u, &m_committed.m_gain, m_pending.m_gain);
    }
    if ((m_pending.m_flags & 0x10u) != 0) {
        ZoneCommitF32(&m_committed.m_flags, 0x10u, &m_committed.m_cutoff, m_pending.m_cutoff);
    }
    if ((m_pending.m_flags & 0x20u) != 0) {
        ZoneCommitF32(&m_committed.m_flags, 0x20u, &m_committed.m_param144, m_pending.m_param144);
    }
    if ((m_pending.m_flags & 0x40u) != 0 && !Vec4Equal(m_committed.m_pos, m_pending.m_pos)) {
        ZoneCommitVec(&m_committed.m_flags, 0x40u, &m_committed.m_pos, &m_pending.m_pos);
    }
    if ((m_pending.m_flags & 0x80u) != 0 && !Vec4Equal(m_committed.m_rot, m_pending.m_rot)) {
        ZoneCommitVec(&m_committed.m_flags, 0x80u, &m_committed.m_rot, &m_pending.m_rot);
    }
    if ((m_pending.m_flags & 0x100u) != 0 && !Vec4Equal(m_committed.m_scale, m_pending.m_scale)) {
        ZoneCommitVec(&m_committed.m_flags, 0x100u, &m_committed.m_scale, &m_pending.m_scale);
    }
    if ((m_pending.m_flags & 0x200u) != 0) {
        for (uint32_t i = 0; i < m_zoneCap; ++i) {
            m_committed.m_zones[i].AssignInline(m_pending.m_zones[i].m_ptr, m_pending.m_zones[i].m_flag);
        }
        m_committed.m_flags |= 0x200u;
    }
    m_pending.m_flags = 0;
}

// FUNCTION: KTSL2 0x1404045b0
void ObstructionParamSet::ClearSlots() {
    for (uint32_t i = 0; i < m_zoneCap; ++i) {
        if (m_zones[i].m_ptr == NULL) {
            break;
        }
        m_zones[i].ClearInline();
    }
    for (uint32_t i = 0; i < m_zoneCap; ++i) {
        if (m_zones[i].m_ptr == NULL) {
            break;
        }
        m_zones[i].ClearInline();
    }
}

// FUNCTION: KTSL2 0x140404650
int32_t ObstructionGroup::RemoveChild(ObstructionShapeBase* child) {
    if (child->m_parent != this) {
        return -39;
    }
    if (m_listAHead == child) {
        ObstructionShapeBase* next = child->m_next;
        m_listAHead = next;
        if (m_listATail == child) {
            m_listATail = NULL;
        } else {
            next->m_prev = NULL;
        }
    } else if (m_listATail == child) {
        ObstructionShapeBase* prev = child->m_prev;
        m_listATail = prev;
        prev->m_next = NULL;
    } else if (m_listBHead == child) {
        ObstructionShapeBase* next = child->m_next;
        m_listBHead = next;
        if (m_listBTail == child) {
            m_listBTail = NULL;
        } else {
            next->m_prev = NULL;
        }
    } else if (m_listBTail == child) {
        ObstructionShapeBase* prev = child->m_prev;
        m_listBTail = prev;
        prev->m_next = NULL;
    } else {
        child->m_prev->m_next = child->m_next;
        child->m_next->m_prev = child->m_prev;
    }
    child->m_next = NULL;
    child->m_prev = NULL;
    child->m_parent = NULL;
    --m_refCount;
    --child->m_refCount;
    return 0;
}

// FUNCTION: KTSL2 0x1404047a0
int32_t ObstructionShapeBase::RemoveZone(SoundZoneBase* obj, bool immediate) {
    if (immediate) {
        m_committed.RemoveSlot(obj);
        m_pending.RemoveSlot(obj);
        for (uint32_t i = 0; i < m_zoneCap; ++i) {
            if (m_activeZones[i].m_ptr == obj) {
                m_activeZones[i].ClearInline();
                for (++i; i < m_zoneCap; ++i) {
                    m_activeZones[i - 1u].AssignInline(m_activeZones[i].m_ptr, m_activeZones[i].m_flag);
                    if (m_activeZones[i].m_ptr == NULL) {
                        return 0;
                    }
                }
                m_activeZones[m_zoneCap - 1u].ClearInline();
                return 0;
            }
        }
        return 0;
    } else {
        return m_pending.RemoveSlot(obj);
    }
}

// FUNCTION: KTSL2 0x140404940
int32_t ObstructionParamSet::RemoveSlot(SoundZoneBase* obj) {
    for (uint32_t i = 0; i < m_zoneCap; ++i) {
        if (m_zones[i].m_ptr == obj) {
            m_zones[i].ClearInline();
            for (++i; i < m_zoneCap; ++i) {
                m_zones[i - 1u].AssignInline(m_zones[i].m_ptr, m_zones[i].m_flag);
                if (m_zones[i].m_ptr == NULL) {
                    return 0;
                }
            }
            m_zones[m_zoneCap - 1u].ClearInline();
            return 0;
        }
    }
    return -39;
}

// FUNCTION: KTSL2 0x140404a60
bool ObstructionBox::EvalPointInShape(uint32_t mask, const XMVECTOR* pt, float weight,
                                      float* outGain, float* outCutoff, bool* outMatch) {
    XMVECTOR local;
    TransformWorldToLocal(&local, pt);
    XMVECTOR absLocal = XMVectorAbs(local);
    *outMatch = (m_categoryMask & mask) != 0;
    if (*outMatch) {
        if (XMVectorGetX(absLocal) <= XMVectorGetX(m_halfExtents) &&
            XMVectorGetY(absLocal) <= XMVectorGetY(m_halfExtents) &&
            XMVectorGetZ(absLocal) <= XMVectorGetZ(m_halfExtents)) {
            *outGain = 1.0f;
            *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
            return false;
        }
    } else {
        if (XMVectorGetX(absLocal) >= XMVectorGetX(m_halfExtents) ||
            XMVectorGetY(absLocal) >= XMVectorGetY(m_halfExtents) ||
            XMVectorGetZ(absLocal) >= XMVectorGetZ(m_halfExtents)) {
            *outGain = 1.0f;
            *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
            return false;
        }
    }
    ObstructionShapeBase* root = this;
    while (root->m_parent != NULL) {
        root = root->m_parent;
    }
    float spread = root->EvalZoneSpread(pt);
    ComputeGainAndCutoff(spread * weight, outGain, outCutoff);
    return true;
}

// FUNCTION: KTSL2 0x140404bf0
bool ObstructionGroup::EvalPointInShape(uint32_t mask, const XMVECTOR* pt, float weight,
                                        float* outGain, float* outCutoff, bool* outMatch) {
    for (ObstructionShapeBase* child = m_listBHead; child != NULL; child = child->m_next) {
        float fade = child->m_fade.m_curFade;
        if (fade <= 0.0f) {
            continue;
        }
        float childGain = 0.0f;
        if (mask == 0) childGain = 1.0f;
        float childCutoff = 0.0f;
        bool childMatch = false;
        if (child->EvalPointInShape(mask, pt, fade * weight, &childGain, &childCutoff, &childMatch)) {
            if (childMatch) {
                if (childGain > *outGain) {
                    *outGain = childGain;
                }
                if (*outCutoff <= 0.0f) {
                    *outCutoff = childCutoff;
                } else if (childCutoff > 0.0f && childCutoff > *outCutoff) {
                    *outCutoff = childCutoff;
                }
                *outMatch = true;
            } else {
                if (childGain < *outGain) {
                    *outGain = childGain;
                }
                if (*outCutoff <= 0.0f) {
                    *outCutoff = childCutoff;
                } else if (childCutoff > 0.0f && childCutoff < *outCutoff) {
                    *outCutoff = childCutoff;
                }
            }
        } else {
            if (childMatch) {
                *outGain = 1.0f;
                *outCutoff = (child->m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
                *outMatch = true;
                return false;
            }
            if (*outCutoff == 0.0f && child->m_obstCutoff > 0.0f) {
                *outCutoff = 23500.0f;
            }
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x140404e20
bool ObstructionPolygon::EvalPointInShape(uint32_t mask, const XMVECTOR* pt, float weight,
                                          float* outGain, float* outCutoff, bool* outMatch) {
    XMVECTOR local;
    TransformWorldToLocal(&local, pt);
    *outMatch = (m_categoryMask & mask) != 0;
    bool match = *outMatch;
    float ly = _mm_cvtss_f32(_mm_shuffle_ps(local, local, 0x55));
    if (match) {
        if (ly < 0.0f || ly > m_height) {
            ObstructionShapeBase* root = this;
            while (root->m_parent != NULL) {
                root = root->m_parent;
            }
            float spread = root->EvalZoneSpread(pt);
            ComputeGainAndCutoff(spread * weight, outGain, outCutoff);
            return true;
        }
    } else {
        if (ly <= 0.0f || ly >= m_height) {
            *outGain = 1.0f;
            *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
            return false;
        }
    }
    bool inside2D = ContainsPoint2D(XMVectorGetX(local), XMVectorGetZ(local));
    if (match) {
        if (inside2D) {
            *outGain = 1.0f;
            *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
            return false;
        }
    } else {
        if (!inside2D) {
            *outGain = 1.0f;
            *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
            return false;
        }
    }
    ObstructionShapeBase* root = this;
    while (root->m_parent != NULL) {
        root = root->m_parent;
    }
    float spread = root->EvalZoneSpread(pt);
    ComputeGainAndCutoff(spread * weight, outGain, outCutoff);
    return true;
}

// FUNCTION: KTSL2 0x140405000
void ObstructionEvaluatePoint(const ObstructionContext* ctx, uint32_t mask,
                              const XMVECTOR* pt, float* outGain, float* outCutoff) {
    for (ObstructionShapeBase* node = ctx->m_head; node != NULL; node = node->NextInContext()) {
        if (node->m_parent != NULL) {
            continue;
        }
        float fade = node->m_fade.m_curFade;
        if (fade <= 0.0f) {
            continue;
        }
        float nodeGain = 0.0f;
        if (mask == 0) nodeGain = 1.0f;
        float nodeCutoff = 0.0f;
        bool nodeMatch = false;
        if (node->EvalPointInShape(mask, pt, fade, &nodeGain, &nodeCutoff, &nodeMatch)) {
            if (nodeMatch) {
                if (nodeGain > *outGain) {
                    *outGain = nodeGain;
                }
                if (*outCutoff <= 0.0f) {
                    *outCutoff = nodeCutoff;
                } else if (nodeCutoff > 0.0f && nodeCutoff > *outCutoff) {
                    *outCutoff = nodeCutoff;
                }
            } else {
                if (nodeGain < *outGain) {
                    *outGain = nodeGain;
                }
                if (*outCutoff <= 0.0f) {
                    *outCutoff = nodeCutoff;
                } else if (nodeCutoff > 0.0f && nodeCutoff < *outCutoff) {
                    *outCutoff = nodeCutoff;
                }
            }
        } else {
            if (nodeMatch) {
                *outGain = 1.0f;
                *outCutoff = (node->m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
                break;
            }
            if (*outCutoff == 0.0f && node->m_obstCutoff > 0.0f) {
                *outCutoff = 23500.0f;
            }
        }
    }
}

// FUNCTION: KTSL2 0x140405210
void ObstructionShapeBase::EvalZoneAttenuation(const XMVECTOR* pt, float* outAll,
                                               float* outUnflagged) {
    if (outAll == NULL && outUnflagged == NULL) {
        return;
    }
    float minAll = 1.0f;
    float minUnflagged = 1.0f;
    for (uint32_t i = 0; i < m_zoneCap; ++i) {
        SoundZoneBase* zone = m_activeZones[i].m_ptr;
        if (zone == NULL) {
            break;
        }
        float val = zone->m_activeParamA * zone->m_curFade;
        if (val <= 0.0f) {
            continue;
        }
        float atten = 1.0f - val;
        float dist = zone->CalcDistanceToPoint(pt);
        if (dist > 0.0f) {
            float range = zone->m_activeParamB;
            if (dist >= range) {
                continue;
            }
            atten += (1.0f - atten) * dist / range;
        }
        if (outAll != NULL) {
            if (atten < minAll) {
                minAll = atten;
            }
        }
        if (outUnflagged != NULL && !m_activeZones[i].m_flag) {
            if (atten < minUnflagged) {
                minUnflagged = atten;
            }
        }
    }
    if (outAll != NULL) {
        *outAll = minAll;
    }
    if (outUnflagged != NULL) {
        *outUnflagged = minUnflagged;
    }
}

// FUNCTION: KTSL2 0x1404053f0
float ObstructionGroup::EvalZoneSpread(const XMVECTOR* pt) {
    float minVal = ObstructionShapeBase::EvalZoneSpread(pt);
    for (ObstructionShapeBase* child = m_listBHead; child != NULL; child = child->m_next) {
        if (!(0.0f >= child->m_fade.m_curFade)) {
            float v = child->EvalZoneSpread(pt);
            if (v < minVal) {
                minVal = v;
            }
        }
    }
    return minVal;
}

// FUNCTION: KTSL2 0x140405480
float ObstructionShapeBase::EvalZoneSpread(const XMVECTOR* pt) {
    float minVal = 1.0f;
    for (uint32_t i = 0; i < m_zoneCap; ++i) {
        SoundZoneBase* zone = m_activeZones[i].m_ptr;
        if (zone == NULL) {
            break;
        }
        if (m_activeZones[i].m_flag) {
            continue;
        }
        float val = zone->m_activeParamA * zone->m_curFade;
        if (val <= 0.0f) {
            continue;
        }
        float atten = 1.0f - val;
        float dist = zone->CalcDistanceToPoint(pt);
        if (dist > 0.0f) {
            float range = zone->m_activeParamB;
            if (dist > range * 0.25f) {
                atten = 1.0f - (range / (dist * 4.0f)) * (1.0f - atten);
            }
        }
        if (atten < minVal) {
            minVal = atten;
        }
    }
    return minVal;
}

// FUNCTION: KTSL2 0x140405630
void ObstructionShapeBase::ComputeGainAndCutoff(float factor, float* outGain, float* outCutoff) {
    if (factor <= 0.0f) {
        *outGain = 1.0f;
        *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
        return;
    }
    if (1.0f > factor) {
        float g = m_obstGain;
        if (g >= 1.0f) {
            *outGain = 1.0f;
        } else {
            float clampedG = (g > 0.0f) ? g : 0.0f;
            *outGain = 1.0f - (1.0f - clampedG) * factor;
        }
        float c = m_obstCutoff;
        if (c > 0.0f) {
            if (c >= 23500.0f) {
                *outCutoff = 23500.0f;
                return;
            }
            float clampedC = (c > 20.0f) ? c : 20.0f;
            *outCutoff = powf(clampedC / 23500.0f, factor) * 23500.0f;
            return;
        }
        *outCutoff = 0.0f;
        return;
    }
    *outGain = m_obstGain;
    if (m_obstCutoff > 0.0f) {
        float c = m_obstCutoff;
        *outCutoff = (c < 23500.0f) ? c : 23500.0f;
        return;
    }
    *outCutoff = 0.0f;
}

// FUNCTION: KTSL2 0x140405770
bool ObstructionBox::GetBoundingSphere(XMVECTOR* outCenter, float* outRad) {
    if (outCenter != NULL) {
        *outCenter = _mm_loadu_ps(reinterpret_cast<const float*>(&m_pos));
    }
    if (outRad != NULL) {
        if (m_boundDirty) {
            XMVECTOR ext = _mm_mul_ps(m_halfExtents, m_scale);
            float radSq = Vec3Dot(ext, ext);
            m_boundRadSq = radSq;
            m_boundRad = sqrtf(radSq);
            m_boundDirty = false;
        }
        *outRad = m_boundRad;
    }
    return true;
}

// FUNCTION: KTSL2 0x140405820
bool ObstructionPolygon::GetBoundingSphere(XMVECTOR* outCenter, float* outRad) {
    if (m_boundDirty) {
        XMVECTOR vMin, vMax;
        CopyVec4Pod(vMin, m_pos);
        CopyVec4Pod(vMax, vMin);
        for (uint32_t i = 0; i < m_vertCount; ++i) {
            const XMFLOAT2* verts = reinterpret_cast<const XMFLOAT2*>(m_verts2D);
            XMVECTOR pt = _mm_setr_ps(verts[i].x, 0.0f, verts[i].y, 1.0f);
            XMVECTOR tmp;
            XMVECTOR wLo = *TransformLocalToWorld(&tmp, &pt);
            const XMFLOAT2* verts2 = reinterpret_cast<const XMFLOAT2*>(m_verts2D);
            pt = _mm_setr_ps(verts2[i].x, m_height, verts2[i].y, 1.0f);
            TransformLocalToWorld(&tmp, &pt);
            vMin = _mm_min_ps(vMin, wLo);
            vMax = _mm_max_ps(vMax, wLo);
            vMin = _mm_min_ps(vMin, tmp);
            vMax = _mm_max_ps(vMax, tmp);
        }
        XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMax, vMin), XMVectorGetW(vMax));
        float radSq = Vec3Dot(diff, diff) * 0.25f;
        m_boundRadSq = radSq;
        m_boundRad = sqrtf(radSq);
        XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&m_boundCenter), _mm_add_ps(_mm_mul_ps(_mm_set1_ps(0.5f), diff), vMin));
        m_boundDirty = false;
    }
    if (outCenter != NULL) {
        StoreVec128(*outCenter, m_boundCenter);
    }
    if (outRad != NULL) {
        *outRad = m_boundRad;
    }
    return true;
}

// FUNCTION: KTSL2 0x140405a80
bool ObstructionBox::EvalObstructionSplit(const XMVECTOR* pA, const XMVECTOR* pB,
                                          float weight, float* g0, float* c0, float* g1, float* c1,
                                          float* g2, float* c2, float* outD0, float* outD1,
                                          float* outT0, float* outT1) {
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    if (!CalcObstructionFactors(pA, pB, &f0, &f1, &f2, outD0, outD1, outT0, outT1)) {
        *g2 = 1.0f;
        *g0 = 1.0f;
        float c = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
        *c2 = c;
        *c0 = c;
        return false;
    }
    ComputeGainAndCutoff(f0 * weight, g0, c0);
    ComputeGainAndCutoff(f1 * weight, g1, c1);
    ComputeGainAndCutoff(f2 * weight, g2, c2);
    return true;
}

// FUNCTION: KTSL2 0x140405c40
bool ObstructionBox::EvalObstruction(const XMVECTOR* pA, const XMVECTOR* pB,
                                     float weight, float* outGain, float* outCutoff) {
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    if (!CalcObstructionFactors(pA, pB, &f0, &f1, &f2, NULL, NULL, NULL, NULL)) {
        *outGain = 1.0f;
        *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
        return false;
    }
    if (f2 > f0) {
        ComputeGainAndCutoff(f0 * weight, outGain, outCutoff);
    } else {
        ComputeGainAndCutoff(f2 * weight, outGain, outCutoff);
    }
    return true;
}

// FUNCTION: KTSL2 0x140405d80
bool ObstructionGroup::EvalObstructionSplit(const XMVECTOR* pA, const XMVECTOR* pB,
                                            float weight, float* g0, float* c0, float* g1, float* c1,
                                            float* g2, float* c2, float* outD0, float* outD1,
                                            float* outT0, float* outT1) {
    bool hit = false;
    *g0 = 1.0f;
    *c0 = 0.0f;
    *g1 = 1.0f;
    *c1 = 0.0f;
    *g2 = 1.0f;
    *c2 = 0.0f;
    for (ObstructionShapeBase* child = m_listBHead; child != NULL; child = child->m_next) {
        float fade = child->m_fade.m_curFade;
        if (fade <= 0.0f) {
            continue;
        }
        float lg0 = 1.0f, lc0 = 0.0f;
        float lg1 = 1.0f, lc1 = 0.0f;
        float lg2 = 1.0f, lc2 = 0.0f;
        if (child->EvalObstructionSplit(pA, pB, fade * weight,
                                        &lg0, &lc0, &lg1, &lc1, &lg2, &lc2,
                                        outD0, outD1, outT0, outT1)) {
            if (lg0 < *g0) {
                *g0 = lg0;
            }
            if (lc0 > 0.0f && (*c0 <= 0.0f || lc0 < *c0)) {
                *c0 = lc0;
            }
            if (lg1 < *g1) {
                *g1 = lg1;
            }
            if (lc1 > 0.0f && (*c1 <= 0.0f || lc1 < *c1)) {
                *c1 = lc1;
            }
            if (lg2 < *g2) {
                *g2 = lg2;
            }
            if (lc2 > 0.0f && (*c2 <= 0.0f || lc2 < *c2)) {
                *c2 = lc2;
            }
            if (*g0 <= 0.0f && *g2 <= 0.0f) {
                return true;
            }
            hit = true;
        }
    }
    return hit;
}

// FUNCTION: KTSL2 0x1404060b0
bool ObstructionGroup::EvalObstruction(const XMVECTOR* pA, const XMVECTOR* pB,
                                       float weight, float* outGain, float* outCutoff) {
    float g0 = 1.0f, c0 = 0.0f;
    float g1 = 1.0f, c1 = 0.0f;
    float g2 = 1.0f, c2 = 0.0f;
    float d0 = 1.0f, t0 = 0.0f;
    float d1 = 0.0f, t1 = 0.0f;
    if (!EvalObstructionSplit(pA, pB, weight, &g0, &c0, &g1, &c1, &g2, &c2, &d0, &d1, &t0, &t1)) {
        *outGain = 1.0f;
        *outCutoff = 0.0f;
        return false;
    }
    bool useG2 = false;
    if (d0 >= 0.0f) {
        if (t0 >= d0) {
            if (1.0f > d1 && 1.0f > t1) {
                useG2 = true;
            }
        } else if (0.0f > t0) {
            useG2 = (1.0f > d1);
        }
    } else if (t0 >= 0.0f) {
        useG2 = (1.0f > t1);
    } else {
        useG2 = true;
    }
    float pickG = useG2 ? g2 : g1;
    float pickC = useG2 ? c2 : c1;
    *outGain = (g0 > pickG) ? g0 : pickG;
    if (c0 > 0.0f) {
        if (pickC > 0.0f) {
            *outCutoff = (c0 > pickC) ? c0 : pickC;
        } else {
            *outCutoff = 23500.0f;
        }
    } else if (pickC > 0.0f) {
        *outCutoff = 23500.0f;
    } else {
        *outCutoff = 0.0f;
    }
    return true;
}

// FUNCTION: KTSL2 0x1404062b0
bool ObstructionPolygon::EvalObstructionSplit(const XMVECTOR* pA, const XMVECTOR* pB,
                                              float weight, float* g0, float* c0, float* g1, float* c1,
                                              float* g2, float* c2, float* outD0, float* outD1,
                                              float* outT0, float* outT1) {
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    if (!CalcObstructionFactors(pA, pB, &f0, &f1, &f2, outD0, outD1, outT0, outT1)) {
        *g2 = 1.0f;
        *g0 = 1.0f;
        float c = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
        *c2 = c;
        *c0 = c;
        return false;
    }
    ComputeGainAndCutoff(f0 * weight, g0, c0);
    ComputeGainAndCutoff(f1 * weight, g1, c1);
    ComputeGainAndCutoff(f2 * weight, g2, c2);
    return true;
}

// FUNCTION: KTSL2 0x140406470
bool ObstructionPolygon::EvalObstruction(const XMVECTOR* pA, const XMVECTOR* pB,
                                         float weight, float* outGain, float* outCutoff) {
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    if (!CalcObstructionFactors(pA, pB, &f0, &f1, &f2, NULL, NULL, NULL, NULL)) {
        *outGain = 1.0f;
        *outCutoff = (m_obstCutoff > 0.0f) ? 23500.0f : 0.0f;
        return false;
    }
    if (f2 > f0) {
        ComputeGainAndCutoff(f0 * weight, outGain, outCutoff);
    } else {
        ComputeGainAndCutoff(f2 * weight, outGain, outCutoff);
    }
    return true;
}

// Helper for ObstructionBox::CalcObstructionFactors (one-endpoint-inside edge picking)
static __forceinline void BoxPickInsideEdgePair(
    float c1, float c2, bool greater1, bool greater2,
    float plane, float h1, float h2, bool aOutside,
    float& outP1, float& outU1, float& outP2, float& outU2) {
    bool pos1 = aOutside ? (c1 >= 0.0f) : (c1 > 0.0f);
    outU1 = pos1 ? h1 : -h1;
    outP1 = (pos1 == greater1) ? -plane : plane;
    bool pos2 = aOutside ? (c2 >= 0.0f) : (c2 > 0.0f);
    outU2 = pos2 ? h2 : -h2;
    outP2 = (pos2 == greater2) ? -plane : plane;
}

// Helper for ObstructionBox::CalcObstructionFactors (outside-outside closest cap on axis)
static __forceinline XMVECTOR BoxPickClosestCapAxis(
    const XMVECTOR& hitA, const XMVECTOR& hitB, const XMVECTOR& half, int axis) {
    float a[3] = { _mm_cvtss_f32(hitA),
                   _mm_cvtss_f32(_mm_shuffle_ps(hitA, hitA, 0x55)),
                   _mm_cvtss_f32(_mm_shuffle_ps(hitA, hitA, 0xaa)) };
    float b[3] = { _mm_cvtss_f32(hitB),
                   _mm_cvtss_f32(_mm_shuffle_ps(hitB, hitB, 0x55)),
                   _mm_cvtss_f32(_mm_shuffle_ps(hitB, hitB, 0xaa)) };
    float h[3] = { _mm_cvtss_f32(half),
                   _mm_cvtss_f32(_mm_shuffle_ps(half, half, 0x55)),
                   _mm_cvtss_f32(_mm_shuffle_ps(half, half, 0xaa)) };
    float dpA = h[axis] - a[axis];
    float dmA = h[axis] + a[axis];
    float dpB = h[axis] - b[axis];
    float dmB = h[axis] + b[axis];
    float maxP = (dpA > dpB) ? dpA : dpB;
    float maxM = (dmA > dmB) ? dmA : dmB;
    float res[3];
    if (maxM > maxP) {
        bool pickA = (dpA >= dpB);
        res[0] = pickA ? a[0] : b[0];
        res[1] = pickA ? a[1] : b[1];
        res[2] = pickA ? a[2] : b[2];
        res[axis] = h[axis];
    } else {
        bool pickA = (dmA >= dmB);
        res[0] = pickA ? a[0] : b[0];
        res[1] = pickA ? a[1] : b[1];
        res[2] = pickA ? a[2] : b[2];
        res[axis] = -h[axis];
    }
    return _mm_setr_ps(res[0], res[1], res[2], 1.0f);
}

// FUNCTION: KTSL2 0x1404065b0
bool ObstructionBox::CalcObstructionFactors(const XMVECTOR* pA, const XMVECTOR* pB,
                                            float* outF0, float* outF1, float* outF2,
                                            float* outD0, float* outD1,
                                            float* outT0, float* outT1) {
    static const float kEps = 1.1920929e-7f;
    static const float kOneEps = 1.0000001f;

    if (m_boundDirty) {
        XMVECTOR ext = _mm_mul_ps(m_scale, m_halfExtents);
        float radSq = Vec3Dot(ext, ext);
        m_boundRadSq = radSq;
        m_boundRad = sqrtf(radSq);
        m_boundDirty = false;
    }
    if (DistSqPointToSegment3D(pA, pB, &m_pos) >= m_boundRadSq) {
        *outF2 = 0.0f;
        *outF1 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    XMVECTOR locA, locB;
    TransformWorldToLocal(&locA, pA);
    TransformWorldToLocal(&locB, pB);

    XMVECTOR half = m_halfExtents;
    float hx = _mm_cvtss_f32(half);
    float hy = _mm_cvtss_f32(_mm_shuffle_ps(half, half, 0x55));
    float hz = _mm_cvtss_f32(_mm_shuffle_ps(half, half, 0xaa));

    float ax = _mm_cvtss_f32(locA);
    float ay = _mm_cvtss_f32(_mm_shuffle_ps(locA, locA, 0x55));
    float az = _mm_cvtss_f32(_mm_shuffle_ps(locA, locA, 0xaa));
    float bx = _mm_cvtss_f32(locB);
    float by = _mm_cvtss_f32(_mm_shuffle_ps(locB, locB, 0x55));
    float bz = _mm_cvtss_f32(_mm_shuffle_ps(locB, locB, 0xaa));

    XMVECTOR absA = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), locA), locA);
    bool inA = (_mm_cvtss_f32(absA) <= hx &&
                _mm_cvtss_f32(_mm_shuffle_ps(absA, absA, 0x55)) <= hy &&
                _mm_cvtss_f32(_mm_shuffle_ps(absA, absA, 0xaa)) <= hz);
    XMVECTOR absB = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), locB), locB);
    bool inB = (_mm_cvtss_f32(absB) <= hx &&
                _mm_cvtss_f32(_mm_shuffle_ps(absB, absB, 0x55)) <= hy &&
                _mm_cvtss_f32(_mm_shuffle_ps(absB, absB, 0xaa)) <= hz);

    if (inA && inB) {
        if (outD0 != NULL && outD1 != NULL) *outD0 = -1.0f;
        if (outT0 != NULL && outT1 != NULL) *outT0 = -1.0f;
        *outF2 = 0.0f;
        *outF1 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    if (inA || inB) {
        bool aOutside = !inA;
        float ix = aOutside ? bx : ax;
        float iy = aOutside ? by : ay;
        float iz = aOutside ? bz : az;
        float ox = aOutside ? ax : bx;
        float oy = aOutside ? ay : by;
        float oz = aOutside ? az : bz;

        if ((ox > hx && ix == hx) || (ox < -hx && ix == -hx) ||
            (oy > hy && iy == hy) || (oy < -hy && iy == -hy) ||
            (oz > hz && iz == hz) || (oz < -hz && iz == -hz)) {
            *outF2 = 0.0f;
            *outF1 = 0.0f;
            *outF0 = 0.0f;
            return false;
        }

        float hitX = 0.0f, hitY = 0.0f, hitZ = 0.0f;
        float tHit = 0.0f;
        float e0x = 0.0f, e0y = 0.0f, e0z = 0.0f;
        float e1x = 0.0f, e1y = 0.0f, e1z = 0.0f;
        bool found = false;

        if (fabsf(ox) > hx) {
            float px = (ox >= 0.0f) ? hx : -hx;
            float t = (px - ix) / (ox - ix);
            float yy = iy + (oy - iy) * t;
            float zz = iz + (oz - iz) * t;
            if (fabsf(yy) <= hy + kEps && fabsf(zz) <= hz + kEps) {
                hitX = px; hitY = yy; hitZ = zz;
                tHit = aOutside ? (1.0f - t) : t;
                float c1 = by * ax - ay * bx;
                float c2 = bz * ax - az * bx;
                bool g1 = aOutside ? (ay >= by) : (by > ay);
                bool g2 = aOutside ? (az >= bz) : (bz > az);
                BoxPickInsideEdgePair(c1, c2, g1, g2, px, hy, hz, aOutside, e0x, e0y, e1x, e1z);
                e0z = zz;
                e1y = yy;
                found = true;
            }
        }
        if (!found && fabsf(oy) > hy) {
            float py = (oy >= 0.0f) ? hy : -hy;
            float t = (py - iy) / (oy - iy);
            float xx = ix + (ox - ix) * t;
            float zz = iz + (oz - iz) * t;
            if (fabsf(xx) <= hx + kEps && fabsf(zz) <= hz + kEps) {
                hitX = xx; hitY = py; hitZ = zz;
                tHit = aOutside ? (1.0f - t) : t;
                float c1 = bz * ay - az * by;
                float c2 = ay * bx - by * ax;
                bool g1 = aOutside ? (az >= bz) : (bz > az);
                bool g2 = aOutside ? (ax >= bx) : (bx > ax);
                BoxPickInsideEdgePair(c1, c2, g1, g2, py, hz, hx, aOutside, e0y, e0z, e1y, e1x);
                e0x = xx;
                e1z = zz;
                found = true;
            }
        }
        if (!found && fabsf(oz) > hz) {
            float pz = (oz >= 0.0f) ? hz : -hz;
            float t = (pz - iz) / (oz - iz);
            float xx = ix + (ox - ix) * t;
            float yy = iy + (oy - iy) * t;
            if (fabsf(xx) <= hx + kEps && fabsf(yy) <= hy + kEps) {
                hitX = xx; hitY = yy; hitZ = pz;
                tHit = aOutside ? (1.0f - t) : t;
                float c1 = az * bx - bz * ax;
                float c2 = az * by - bz * ay;
                bool g1 = aOutside ? (ax >= bx) : (bx > ax);
                bool g2 = aOutside ? (ay >= by) : (by > ay);
                BoxPickInsideEdgePair(c1, c2, g1, g2, pz, hx, hy, aOutside, e0z, e0x, e1z, e1y);
                e0y = yy;
                e1x = xx;
                found = true;
            }
        }
        if (!found) {
            *outF2 = 0.0f;
            *outF1 = 0.0f;
            *outF0 = 0.0f;
            return false;
        }

        if (m_param144 > 0.0f) {
            float zoneUnf = 1.0f;
            EvalZoneAttenuation(aOutside ? pB : pA, NULL, &zoneUnf);
            if (zoneUnf < 1.0f) {
                XMVECTOR le0 = _mm_setr_ps(e0x, e0y, e0z, 1.0f);
                XMVECTOR we0;
                TransformLocalToWorld(&we0, &le0);
                float d0 = DistSqPointToSegment3D(pA, pB, &we0);
                XMVECTOR le1 = _mm_setr_ps(e1x, e1y, e1z, 1.0f);
                XMVECTOR we1;
                TransformLocalToWorld(&we1, &le1);
                float d1 = DistSqPointToSegment3D(pA, pB, &we1);
                float d = sqrtf((d1 < d0) ? d1 : d0);
                if (d < m_param144) {
                    *outF0 = 1.0f - (m_param144 - d) * (1.0f - zoneUnf) / m_param144;
                } else {
                    *outF0 = 1.0f;
                }
            } else {
                *outF0 = 1.0f;
            }
        } else {
            *outF0 = 1.0f;
        }

        XMVECTOR lHit = _mm_setr_ps(hitX, hitY, hitZ, 1.0f);
        XMVECTOR wHit;
        TransformLocalToWorld(&wHit, &lHit);
        EvalZoneAttenuation(&wHit, outF2, outF1);

        if (aOutside) {
            if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tHit < *outD0) {
                *outD0 = tHit;
                *outD1 = *outF1;
            }
            if (outT0 != NULL && outT1 != NULL) {
                *outT0 = -1.0f;
            }
        } else {
            if (outD0 != NULL && outD1 != NULL) {
                *outD0 = -1.0f;
            }
            if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tHit > *outT0) {
                *outT0 = tHit;
                *outT1 = *outF1;
            }
        }
        return true;
    }

    // Both endpoints outside
    if ((ax <= -hx && bx <= -hx) || (ax >= hx && bx >= hx) ||
        (ay <= -hy && by <= -hy) || (ay >= hy && by >= hy) ||
        (az <= -hz && bz <= -hz) || (az >= hz && bz >= hz)) {
        *outF2 = 0.0f;
        *outF1 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    uint8_t maskA = 0, maskB = 0;
    if (ax < -hx) maskA |= 2u; else if (ax > hx) maskA |= 1u;
    if (bx < -hx) maskB |= 2u; else if (bx > hx) maskB |= 1u;
    if (ay < -hy) maskA |= 8u; else if (ay > hy) maskA |= 4u;
    if (by < -hy) maskB |= 8u; else if (by > hy) maskB |= 4u;
    if (az < -hz) maskA |= 0x20u; else if (az > hz) maskA |= 0x10u;
    if (bz < -hz) maskB |= 0x20u; else if (bz > hz) maskB |= 0x10u;
    if (maskA == 0 || maskB == 0) {
        *outF2 = 0.0f;
        *outF1 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    XMVECTOR dir = XMVectorSetW(XMVectorSubtract(locB, locA), XMVectorGetW(locB));
    float dx = _mm_cvtss_f32(dir);
    float dy = _mm_cvtss_f32(_mm_shuffle_ps(dir, dir, 0x55));
    float dz = _mm_cvtss_f32(_mm_shuffle_ps(dir, dir, 0xaa));

    int8_t faceA = -1;
    float tA = -1.0f;
    XMVECTOR hitA = locA;
    for (int8_t f = 0; f < 6; ++f) {
        if ((maskA & (1u << f)) == 0) continue;
        switch (f) {
        case 0: case 1: {
            float pl = (f == 0) ? hx : -hx;
            if (dx > kEps || dx < -kEps) {
                float t = -(ax - pl) / dx;
                if (t >= -kEps && t <= kOneEps) {
                    float yy = ay + dy * t;
                    float zz = az + dz * t;
                    tA = t;
                    hitA = _mm_setr_ps(pl, yy, zz, 1.0f);
                    if (yy < hy + kEps && yy > -hy - kEps && zz < hz + kEps && zz > -hz - kEps) {
                        faceA = f;
                    }
                }
            }
            break;
        }
        case 2: case 3: {
            float pl = (f == 2) ? hy : -hy;
            if (dy > kEps || dy < -kEps) {
                float t = -(ay - pl) / dy;
                if (t >= -kEps && t <= kOneEps) {
                    float xx = ax + dx * t;
                    float zz = az + dz * t;
                    tA = t;
                    hitA = _mm_setr_ps(xx, pl, zz, 1.0f);
                    if (zz < hz + kEps && zz > -hz - kEps && xx < hx + kEps && xx > -hx - kEps) {
                        faceA = f;
                    }
                }
            }
            break;
        }
        case 4: case 5: {
            float pl = (f == 4) ? hz : -hz;
            if (dz > kEps || dz < -kEps) {
                float t = -(az - pl) / dz;
                if (t >= -kEps && t <= kOneEps) {
                    float xx = ax + dx * t;
                    float yy = ay + dy * t;
                    tA = t;
                    hitA = _mm_setr_ps(xx, yy, pl, 1.0f);
                    if (xx < hx + kEps && xx > -hx - kEps && yy < hy + kEps && yy > -hy - kEps) {
                        faceA = f;
                    }
                }
            }
            break;
        }
        }
        if (faceA != -1) break;
    }
    if (faceA == -1) {
        *outF2 = 0.0f;
        *outF1 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    int8_t faceB = -1;
    float tB = -1.0f;
    XMVECTOR hitB = locB;
    for (int8_t f = 0; f < 6; ++f) {
        if ((maskB & (1u << f)) == 0) continue;
        switch (f) {
        case 0: case 1: {
            float pl = (f == 0) ? hx : -hx;
            if (dx > kEps || dx < -kEps) {
                float t = -(ax - pl) / dx;
                if (t >= -kEps && t <= kOneEps) {
                    float yy = ay + dy * t;
                    float zz = az + dz * t;
                    tB = t;
                    hitB = _mm_setr_ps(pl, yy, zz, 1.0f);
                    if (yy < hy + kEps && yy > -hy - kEps && zz < hz + kEps && zz > -hz - kEps) {
                        faceB = f;
                    }
                }
            }
            break;
        }
        case 2: case 3: {
            float pl = (f == 2) ? hy : -hy;
            if (dy > kEps || dy < -kEps) {
                float t = -(ay - pl) / dy;
                if (t >= -kEps && t <= kOneEps) {
                    float xx = ax + dx * t;
                    float zz = az + dz * t;
                    tB = t;
                    hitB = _mm_setr_ps(xx, pl, zz, 1.0f);
                    if (zz < hz + kEps && zz > -hz - kEps && xx < hx + kEps && xx > -hx - kEps) {
                        faceB = f;
                    }
                }
            }
            break;
        }
        case 4: case 5: {
            float pl = (f == 4) ? hz : -hz;
            if (dz > kEps || dz < -kEps) {
                float t = -(az - pl) / dz;
                if (t >= -kEps && t <= kOneEps) {
                    float xx = ax + dx * t;
                    float yy = ay + dy * t;
                    tB = t;
                    hitB = _mm_setr_ps(xx, yy, pl, 1.0f);
                    if (xx < hx + kEps && xx > -hx - kEps && yy < hy + kEps && yy > -hy - kEps) {
                        faceB = f;
                    }
                }
            }
            break;
        }
        }
        if (faceB != -1) break;
    }
    if (faceB == -1 || faceA == faceB) {
        *outF2 = 0.0f;
        *outF1 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    if (m_param144 > 0.0f) {
        uint32_t pairType = 0;
        switch (faceA) {
        case 0: case 1:
            switch (faceB) {
            case 0: case 1: pairType = 1; break;
            case 2: case 3: pairType = 4; break;
            case 4: case 5: pairType = 6; break;
            }
            break;
        case 2: case 3:
            switch (faceB) {
            case 0: case 1: pairType = 4; break;
            case 2: case 3: pairType = 2; break;
            case 4: case 5: pairType = 5; break;
            }
            break;
        case 4: case 5:
            switch (faceB) {
            case 0: case 1: pairType = 6; break;
            case 2: case 3: pairType = 5; break;
            case 4: case 5: pairType = 3; break;
            }
            break;
        }

        XMVECTOR edge0 = _mm_setzero_ps();
        XMVECTOR edge1 = _mm_setzero_ps();
        float hAx = _mm_cvtss_f32(hitA), hAy = _mm_cvtss_f32(_mm_shuffle_ps(hitA, hitA, 0x55)), hAz = _mm_cvtss_f32(_mm_shuffle_ps(hitA, hitA, 0xaa));
        float hBx = _mm_cvtss_f32(hitB), hBy = _mm_cvtss_f32(_mm_shuffle_ps(hitB, hitB, 0x55)), hBz = _mm_cvtss_f32(_mm_shuffle_ps(hitB, hitB, 0xaa));

        switch (pairType) {
        case 1:
            edge0 = BoxPickClosestCapAxis(hitA, hitB, half, 1);
            edge1 = BoxPickClosestCapAxis(hitA, hitB, half, 2);
            break;
        case 2:
            edge0 = BoxPickClosestCapAxis(hitA, hitB, half, 0);
            edge1 = BoxPickClosestCapAxis(hitA, hitB, half, 2);
            break;
        case 3:
            edge0 = BoxPickClosestCapAxis(hitA, hitB, half, 0);
            edge1 = BoxPickClosestCapAxis(hitA, hitB, half, 1);
            break;
        case 4: {
            float adx = (hAx >= hBx) ? (hAx - hBx) : (hBx - hAx);
            float ady = (hAy >= hBy) ? (hAy - hBy) : (hBy - hAy);
            if (faceA <= 1) {
                edge0 = _mm_setr_ps(hAx, hBy, hAz + (hBz - hAz) * ady / (ady + adx), 1.0f);
            } else {
                edge0 = _mm_setr_ps(hBx, hAy, hAz + (hBz - hAz) * adx / (ady + adx), 1.0f);
            }
            edge1 = BoxPickClosestCapAxis(hitA, hitB, half, 2);
            break;
        }
        case 5: {
            float ady = (hAy >= hBy) ? (hAy - hBy) : (hBy - hAy);
            float adz = (hAz >= hBz) ? (hAz - hBz) : (hBz - hAz);
            if (faceA == 2 || faceA == 3) {
                edge0 = _mm_setr_ps(hAx + (hBx - hAx) * adz / (adz + ady), hAy, hBz, 1.0f);
            } else {
                edge0 = _mm_setr_ps(hAx + (hBx - hAx) * ady / (adz + ady), hBy, hAz, 1.0f);
            }
            edge1 = BoxPickClosestCapAxis(hitA, hitB, half, 0);
            break;
        }
        case 6: {
            float adz = (hAz >= hBz) ? (hAz - hBz) : (hBz - hAz);
            float adx = (hAx >= hBx) ? (hAx - hBx) : (hBx - hAx);
            if (faceA == 4 || faceA == 5) {
                edge0 = _mm_setr_ps(hBx, hAy + (hBy - hAy) * adx / (adx + adz), hAz, 1.0f);
            } else {
                edge0 = _mm_setr_ps(hAx, hAy + (hBy - hAy) * adz / (adx + adz), hBz, 1.0f);
            }
            edge1 = BoxPickClosestCapAxis(hitA, hitB, half, 1);
            break;
        }
        }

        XMVECTOR we0, we1;
        TransformLocalToWorld(&we0, &edge0);
        float d0 = DistSqPointToSegment3D(pA, pB, &we0);
        TransformLocalToWorld(&we1, &edge1);
        float d1 = DistSqPointToSegment3D(pA, pB, &we1);
        float d = sqrtf((d1 < d0) ? d1 : d0);
        *outF0 = (d < m_param144) ? (d / m_param144) : 1.0f;
    } else {
        *outF0 = 1.0f;
    }

    XMVECTOR wHitA, wHitB;
    TransformLocalToWorld(&wHitA, &hitA);
    float allA = 1.0f, unfA = 1.0f;
    EvalZoneAttenuation(&wHitA, &allA, &unfA);
    TransformLocalToWorld(&wHitB, &hitB);
    float allB = 1.0f, unfB = 1.0f;
    EvalZoneAttenuation(&wHitB, &allB, &unfB);
    *outF1 = (unfA > unfB) ? unfA : unfB;
    *outF2 = (allA > allB) ? allA : allB;

    if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tA < *outD0) {
        *outD0 = tA;
        *outD1 = unfA;
    }
    if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tB > *outT0) {
        *outT0 = tB;
        *outT1 = unfB;
    }
    return true;
}

// Helpers for ObstructionPolygon::CalcObstructionFactors
static __forceinline void PolyClosestOnEdge2D(float ax, float az, float bx, float bz,
                                              float px, float pz, float& outX, float& outZ) {
    float dx = ax - bx;
    float dz = az - bz;
    float lenSq = dz * dz + dx * dx;
    if (lenSq <= 0.0f) {
        outX = ax;
        outZ = az;
        return;
    }
    float t = ((az - pz) * dz + (ax - px) * dx) / lenSq;
    if (t <= 0.0f) {
        outX = ax;
        outZ = az;
        return;
    }
    if (t >= 1.0f) {
        outX = bx;
        outZ = bz;
        return;
    }
    outX = ax - t * dx;
    outZ = az - t * dz;
}

static __forceinline float PolyEvalSideVertexDiffract(
    ObstructionPolygon* self, const XMVECTOR* pA, const XMVECTOR* pB,
    const XMVECTOR& wPt, const XMVECTOR& cPt, float capY,
    uint32_t vEdgeA, uint32_t vEdgeB, uint32_t vCorner) {
    float cPtX = _mm_cvtss_f32(cPt);
    float cPtY = _mm_cvtss_f32(_mm_shuffle_ps(cPt, cPt, 0x55));
    float cPtZ = _mm_cvtss_f32(_mm_shuffle_ps(cPt, cPt, 0xaa));
    float wPtX = _mm_cvtss_f32(wPt);
    float wPtY = _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0x55));
    float wPtZ = _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0xaa));

    float closest[2];
    ClosestPointOnSegment2D(closest,
                            self->m_verts2D[vEdgeA * 2], self->m_verts2D[vEdgeA * 2 + 1],
                            self->m_verts2D[vEdgeB * 2], self->m_verts2D[vEdgeB * 2 + 1],
                            cPtX, cPtZ);
    XMVECTOR lp = _mm_setr_ps(closest[0], capY, closest[1], 1.0f);
    XMVECTOR wp;
    self->TransformLocalToWorld(&wp, &lp);
    float dAdj = DistSqPointToSegment3D(pA, pB, &wp);

    float vx = self->m_verts2D[vCorner * 2];
    float vz = self->m_verts2D[vCorner * 2 + 1];
    float segX = cPtX - wPtX;
    float segZ = cPtZ - wPtZ;
    float dot1 = (vz - wPtZ) * segZ + (vx - wPtX) * segX;
    float vy;
    if (dot1 <= 0.0f) {
        vy = wPtY;
    } else {
        float dot2 = (vz - cPtZ) * segZ + (vx - cPtX) * segX;
        if (dot2 >= 0.0f) {
            vy = capY;
        } else {
            vy = cPtY - (wPtY - cPtY) * dot2 / (segZ * segZ + segX * segX);
        }
    }
    XMVECTOR vp = _mm_setr_ps(vx, vy, vz, 1.0f);
    self->TransformLocalToWorld(&wp, &vp);
    float dVert = DistSqPointToSegment3D(pA, pB, &wp);
    return (dVert > dAdj) ? dVert : dAdj;
}

// FUNCTION: KTSL2 0x140409940
bool ObstructionPolygon::CalcObstructionFactors(const XMVECTOR* pA, const XMVECTOR* pB,
                                                float* outF0, float* outF1, float* outF2,
                                                float* outD0, float* outD1,
                                                float* outT0, float* outT1) {
    static const float kEps = 1.1920929e-7f;
    static const float kOneEps = 1.0000001f;

    if (m_boundDirty) {
        XMVECTOR vMin = m_pos;
        XMVECTOR vMax = m_pos;
        for (uint32_t i = 0; i < m_vertCount; ++i) {
            XMVECTOR lo = _mm_setr_ps(m_verts2D[i * 2], 0.0f, m_verts2D[i * 2 + 1], 1.0f);
            XMVECTOR wLo;
            TransformLocalToWorld(&wLo, &lo);
            XMVECTOR hi = _mm_setr_ps(m_verts2D[i * 2], m_height, m_verts2D[i * 2 + 1], 1.0f);
            XMVECTOR wHi;
            TransformLocalToWorld(&wHi, &hi);
            vMin = _mm_min_ps(vMin, wLo);
            vMax = _mm_max_ps(vMax, wLo);
            vMin = _mm_min_ps(vMin, wHi);
            vMax = _mm_max_ps(vMax, wHi);
        }
        XMVECTOR diff = XMVectorSetW(XMVectorSubtract(vMax, vMin), XMVectorGetW(vMax));
        float radSq = Vec3Dot(diff, diff) * 0.25f;
        m_boundRadSq = radSq;
        m_boundRad = sqrtf(radSq);
        m_boundCenter = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(0.5f), diff), vMin);
        m_boundDirty = false;
    }

    if (DistSqPointToSegment3D(pA, pB, &m_boundCenter) >= m_boundRadSq) {
        *outF2 = 0.0f;
        *outF0 = 0.0f;
        return false;
    }

    XMVECTOR locA, locB;
    TransformWorldToLocal(&locA, pA);
    TransformWorldToLocal(&locB, pB);

    float ax = _mm_cvtss_f32(locA);
    float ay = _mm_cvtss_f32(_mm_shuffle_ps(locA, locA, 0x55));
    float az = _mm_cvtss_f32(_mm_shuffle_ps(locA, locA, 0xaa));
    float bx = _mm_cvtss_f32(locB);
    float by = _mm_cvtss_f32(_mm_shuffle_ps(locB, locB, 0x55));
    float bz = _mm_cvtss_f32(_mm_shuffle_ps(locB, locB, 0xaa));
    float h = m_height;

    uint32_t state = 0;
    if (ay < 0.0f) {
        if (by <= 0.0f) {
            *outF2 = 0.0f; *outF0 = 0.0f; return false;
        }
        state = (by <= h && ContainsPoint2D(bx, bz)) ? 2u : 1u;
    } else if (ay > h) {
        if (by >= h) {
            *outF2 = 0.0f; *outF0 = 0.0f; return false;
        }
        state = (by >= 0.0f && ContainsPoint2D(bx, bz)) ? 2u : 1u;
    } else if (by < 0.0f) {
        if (ay <= 0.0f) {
            *outF2 = 0.0f; *outF0 = 0.0f; return false;
        }
        state = (ay <= h && ContainsPoint2D(ax, az)) ? 3u : 1u;
    } else if (by > h) {
        if (ay >= h) {
            *outF2 = 0.0f; *outF0 = 0.0f; return false;
        }
        state = (ay >= 0.0f && ContainsPoint2D(ax, az)) ? 3u : 1u;
    } else {
        if (ContainsPoint2D(ax, az)) {
            state = ContainsPoint2D(bx, bz) ? 4u : 3u;
        } else {
            state = ContainsPoint2D(bx, bz) ? 2u : 1u;
        }
    }

    float tTop = -1.0f;
    float tBot = -1.0f;
    bool hitTop = false;
    bool hitBot = false;
    XMVECTOR ptTop = _mm_setzero_ps();
    XMVECTOR ptBot = _mm_setzero_ps();

    if (state != 4u) {
        XMVECTOR dir = XMVectorSetW(XMVectorSubtract(locB, locA), XMVectorGetW(locB));
        float dy = _mm_cvtss_f32(_mm_shuffle_ps(dir, dir, 0x55));
        if (dy > kEps || dy < -kEps) {
            float t = -(ay - h) / dy;
            if (t >= -kEps && t <= kOneEps) {
                tTop = t;
                float xx = ax + _mm_cvtss_f32(dir) * t;
                float zz = az + _mm_cvtss_f32(_mm_shuffle_ps(dir, dir, 0xaa)) * t;
                ptTop = _mm_setr_ps(xx, h, zz, 1.0f);
                if (ContainsPoint2D(xx, zz)) {
                    hitTop = true;
                }
            }
        }
    }
    if (state != 4u) {
        XMVECTOR dir = VecSetW(_mm_sub_ps(locB, locA), _mm_cvtss_f32(_mm_shuffle_ps(locB, locB, 0xff)));
        float dy = _mm_cvtss_f32(_mm_shuffle_ps(dir, dir, 0x55));
        if (dy > kEps || dy < -kEps) {
            float t = -(ay - 0.0f) / dy;
            if (t >= -kEps && t <= kOneEps) {
                tBot = t;
                float xx = ax + _mm_cvtss_f32(dir) * t;
                float zz = az + _mm_cvtss_f32(_mm_shuffle_ps(dir, dir, 0xaa)) * t;
                ptBot = _mm_setr_ps(xx, 0.0f, zz, 1.0f);
                if (ContainsPoint2D(xx, zz)) {
                    hitBot = true;
                }
            }
        }
    }

    float wallT[32];
    uint32_t wallEdge[32];
    XMVECTOR wallPt[32];
    uint32_t wallCount = 0;
    uint32_t nVerts = m_vertCount;
    if (nVerts > 0) {
        float dx = bx - ax;
        float dz = bz - az;
        float dy = by - ay;
        for (uint32_t i = 0; i < nVerts; ++i) {
            uint32_t nxt = (i + 1u) % nVerts;
            float vx0 = m_verts2D[i * 2], vz0 = m_verts2D[i * 2 + 1];
            float ex = m_verts2D[nxt * 2] - vx0;
            float ez = m_verts2D[nxt * 2 + 1] - vz0;
            float det = ez * dx - ex * dz;
            if (det <= kEps && det >= -kEps) continue;
            float rx = vx0 - ax;
            float rz = vz0 - az;
            float t = (rx * ez - rz * ex) / det;
            if (t < -kEps || t > kOneEps) continue;
            float u = (rx * dz - rz * dx) / det;
            if (u < -kEps || u > kOneEps) continue;
            float hy = ay + dy * t;
            if (hy <= -kEps || hy >= h + kEps) continue;
            if (wallCount < 32u) {
                wallT[wallCount] = t;
                wallEdge[wallCount] = i;
                wallPt[wallCount] = _mm_setr_ps(ax + dx * t, hy, az + dz * t, 1.0f);
                ++wallCount;
            }
        }
    }

    // Case 1: Both top and bottom caps hit
    if (hitTop && hitBot) {
        if (m_param144 > 0.0f) {
            float minD3Sq = 0.0f;
            float topX = _mm_cvtss_f32(ptTop);
            float topZ = _mm_cvtss_f32(_mm_shuffle_ps(ptTop, ptTop, 0xaa));
            float botX = _mm_cvtss_f32(ptBot);
            float botZ = _mm_cvtss_f32(_mm_shuffle_ps(ptBot, ptBot, 0xaa));
            for (uint32_t i = 0; i < nVerts; ++i) {
                uint32_t nxt = (i + 1u) % nVerts;
                float vx0 = m_verts2D[i * 2], vz0 = m_verts2D[i * 2 + 1];
                float vx1 = m_verts2D[nxt * 2], vz1 = m_verts2D[nxt * 2 + 1];
                float cTopX, cTopZ, cBotX, cBotZ;
                PolyClosestOnEdge2D(vx0, vz0, vx1, vz1, topX, topZ, cTopX, cTopZ);
                float dTop = DistSqPointToSegment2D(ax, az, bx, bz, cTopX, cTopZ);
                PolyClosestOnEdge2D(vx0, vz0, vx1, vz1, botX, botZ, cBotX, cBotZ);
                float dBot = DistSqPointToSegment2D(ax, az, bx, bz, cBotX, cBotZ);
                XMVECTOR lp = (dTop < dBot)
                    ? _mm_setr_ps(cBotX, 0.0f, cBotZ, 1.0f)
                    : _mm_setr_ps(cTopX, m_height, cTopZ, 1.0f);
                XMVECTOR wp;
                TransformLocalToWorld(&wp, &lp);
                float d3 = DistSqPointToSegment3D(pA, pB, &wp);
                if (i == 0 || d3 < minD3Sq) {
                    minD3Sq = d3;
                }
            }
            float d = sqrtf(minD3Sq);
            *outF0 = (d < m_param144) ? (d / m_param144) : 1.0f;
        } else {
            *outF0 = 1.0f;
        }

        *outF2 = 0.0f;
        XMVECTOR wp;
        float all = 1.0f, unf = 1.0f;
        TransformLocalToWorld(&wp, &ptTop);
        EvalZoneAttenuation(&wp, &all, &unf);
        if (unf > *outF1) *outF1 = unf;
        if (all > *outF2) *outF2 = all;
        if (ay >= by) {
            if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tTop < *outD0) {
                *outD0 = tTop; *outD1 = unf;
            }
        } else {
            if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tTop > *outT0) {
                *outT0 = tTop; *outT1 = unf;
            }
        }

        TransformLocalToWorld(&wp, &ptBot);
        EvalZoneAttenuation(&wp, &all, &unf);
        if (unf > *outF1) *outF1 = unf;
        if (all > *outF2) *outF2 = all;
        if (ay >= by) {
            if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tBot > *outT0) {
                *outT0 = tBot; *outT1 = unf;
            }
        } else {
            if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tBot < *outD0) {
                *outD0 = tBot; *outD1 = unf;
            }
        }

        if (*outF2 < 1.0f) {
            for (uint32_t i = 0; i < wallCount; ++i) {
                TransformLocalToWorld(&wp, &wallPt[i]);
                EvalZoneAttenuation(&wp, &all, &unf);
                if (unf > *outF1) *outF1 = unf;
                if (all > *outF2) {
                    *outF2 = all;
                    if (all >= 1.0f) break;
                }
            }
        }
        return true;
    }

    // Case 2: Top cap only
    if (hitTop) {
        if (wallCount > 0 && state == 1u) {
            uint32_t bestWall = 0;
            if (ay >= by) {
                for (uint32_t i = 1; i < wallCount; ++i) {
                    if (wallT[i] > wallT[bestWall]) bestWall = i;
                }
            } else {
                for (uint32_t i = 1; i < wallCount; ++i) {
                    if (wallT[i] < wallT[bestWall]) bestWall = i;
                }
            }
            XMVECTOR wPt = wallPt[bestWall];
            float dpx = fabsf(_mm_cvtss_f32(ptTop) - _mm_cvtss_f32(wPt));
            float dpy = fabsf(_mm_cvtss_f32(_mm_shuffle_ps(ptTop, ptTop, 0x55)) - _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0x55)));
            float dpz = fabsf(_mm_cvtss_f32(_mm_shuffle_ps(ptTop, ptTop, 0xaa)) - _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0xaa)));
            if (dpx < kEps && dpy < kEps && dpz < kEps) {
                *outF2 = 0.0f; *outF0 = 0.0f; return false;
            }

            if (m_param144 > 0.0f) {
                uint32_t eIdx = wallEdge[bestWall];
                uint32_t vPrev = (eIdx + nVerts - 1u) % nVerts;
                uint32_t vNext = (eIdx + 1u) % nVerts;
                uint32_t vNext2 = (eIdx + 2u) % nVerts;
                XMVECTOR lp0 = _mm_setr_ps(_mm_cvtss_f32(wPt), m_height, _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0xaa)), 1.0f);
                XMVECTOR wp0;
                TransformLocalToWorld(&wp0, &lp0);
                float d0 = DistSqPointToSegment3D(pA, pB, &wp0);
                float d1 = PolyEvalSideVertexDiffract(this, pA, pB, wPt, ptTop, m_height, vPrev, eIdx, eIdx);
                float bestD = (d1 < d0) ? d1 : d0;
                float d2 = PolyEvalSideVertexDiffract(this, pA, pB, wPt, ptTop, m_height, vNext, vNext2, vNext);
                if (d2 < bestD) bestD = d2;
                float d = sqrtf(bestD);
                *outF0 = (d < m_param144) ? (d / m_param144) : 1.0f;
            } else {
                *outF0 = 1.0f;
            }

            *outF2 = 0.0f;
            XMVECTOR wp;
            float all = 1.0f, unf = 1.0f;
            TransformLocalToWorld(&wp, &ptTop);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (ay >= by) {
                if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tTop < *outD0) {
                    *outD0 = tTop; *outD1 = unf;
                }
            } else {
                if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tTop > *outT0) {
                    *outT0 = tTop; *outT1 = unf;
                }
            }

            TransformLocalToWorld(&wp, &wallPt[bestWall]);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (ay >= by) {
                if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && wallT[bestWall] > *outT0) {
                    *outT0 = wallT[bestWall]; *outT1 = unf;
                }
            } else {
                if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && wallT[bestWall] < *outD0) {
                    *outD0 = wallT[bestWall]; *outD1 = unf;
                }
            }

            if (*outF2 < 1.0f) {
                for (uint32_t i = 0; i < wallCount; ++i) {
                    if (i == bestWall) continue;
                    TransformLocalToWorld(&wp, &wallPt[i]);
                    EvalZoneAttenuation(&wp, &all, &unf);
                    if (unf > *outF1) *outF1 = unf;
                    if (all > *outF2) {
                        *outF2 = all;
                        if (all >= 1.0f) break;
                    }
                }
            }
            return true;
        }

        // Case 2B: Top cap with one endpoint inside
        if (m_param144 > 0.0f) {
            float zoneUnf = 1.0f;
            EvalZoneAttenuation((by > ay) ? pA : pB, NULL, &zoneUnf);
            if (zoneUnf < 1.0f) {
                XMVECTOR inPt = (by > ay) ? locA : locB;
                float ix = _mm_cvtss_f32(inPt);
                float iy = _mm_cvtss_f32(_mm_shuffle_ps(inPt, inPt, 0x55));
                float iz = _mm_cvtss_f32(_mm_shuffle_ps(inPt, inPt, 0xaa));
                float tx = _mm_cvtss_f32(ptTop);
                float ty = _mm_cvtss_f32(_mm_shuffle_ps(ptTop, ptTop, 0x55));
                float tz = _mm_cvtss_f32(_mm_shuffle_ps(ptTop, ptTop, 0xaa));
                if (fabsf(ix - tx) < kEps && fabsf(iz - tz) < kEps) {
                    *outF0 = 1.0f;
                } else {
                    float dx = ix - tx;
                    float dz = iz - tz;
                    float lenSq = dz * dz + dx * dx;
                    float maxL = 0.0f, maxR = 0.0f;
                    uint32_t idxL = 0, idxR = 0;
                    for (uint32_t i = 0; i < nVerts; ++i) {
                        float vx = m_verts2D[i * 2], vz = m_verts2D[i * 2 + 1];
                        float rx = ix - vx, rz = iz - vz;
                        float proj = (rz * dz + rx * dx) / lenSq;
                        float side = rz * dx - rx * dz;
                        float px2 = ix - proj * dx;
                        float pz2 = iz - proj * dz;
                        float d2 = (vx - px2) * (vx - px2) + (vz - pz2) * (vz - pz2);
                        if (side < 0.0f) {
                            if (i == 0 || d2 > maxL) { maxL = d2; idxL = i; }
                        } else {
                            if (i == 0 || d2 > maxR) { maxR = d2; idxR = i; }
                        }
                    }
                    uint32_t bestV = (maxR >= maxL) ? idxL : idxR;
                    float vx = m_verts2D[bestV * 2], vz = m_verts2D[bestV * 2 + 1];
                    float d1 = sqrtf((vx - ix) * (vx - ix) + (vz - iz) * (vz - iz));
                    float d2 = sqrtf((vx - tx) * (vx - tx) + (vz - tz) * (vz - tz));
                    float vy = iy + (ty - iy) * d1 / (d1 + d2);
                    XMVECTOR lp = _mm_setr_ps(vx, vy, vz, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    float dVertSq = DistSqPointToSegment3D(pA, pB, &wp);
                    float capY2 = (iy >= m_height * 0.5f) ? m_height : 0.0f;
                    XMVECTOR cp = _mm_setr_ps(ix, capY2, iz, 1.0f);
                    TransformLocalToWorld(&wp, &cp);
                    float dCapSq = DistSqPointToSegment3D(pA, pB, &wp);
                    float d = sqrtf((dCapSq < dVertSq) ? dCapSq : dVertSq);
                    if (d < m_param144) {
                        *outF0 = 1.0f - (m_param144 - d) * (1.0f - zoneUnf) / m_param144;
                    } else {
                        *outF0 = 1.0f;
                    }
                }
            } else {
                *outF0 = 1.0f;
            }
        } else {
            *outF0 = 1.0f;
        }

        *outF2 = 0.0f;
        XMVECTOR wp;
        float all = 1.0f, unf = 1.0f;
        TransformLocalToWorld(&wp, &ptTop);
        EvalZoneAttenuation(&wp, &all, &unf);
        if (unf > *outF1) *outF1 = unf;
        if (all > *outF2) *outF2 = all;
        if (ay >= by) {
            if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tTop < *outD0) {
                *outD0 = tTop; *outD1 = unf;
            }
            if (outT0 != NULL && outT1 != NULL) *outT0 = -1.0f;
        } else {
            if (outD0 != NULL && outD1 != NULL) *outD0 = -1.0f;
            if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tTop > *outT0) {
                *outT0 = tTop; *outT1 = unf;
            }
        }

        if (*outF2 < 1.0f) {
            for (uint32_t i = 0; i < wallCount; ++i) {
                TransformLocalToWorld(&wp, &wallPt[i]);
                EvalZoneAttenuation(&wp, &all, &unf);
                if (unf > *outF1) *outF1 = unf;
                if (all > *outF2) {
                    *outF2 = all;
                    if (all >= 1.0f) break;
                }
            }
        }
        return true;
    }

    // Case 3: Bottom cap only
    if (hitBot) {
        if (wallCount > 0 && state == 1u) {
            uint32_t bestWall = 0;
            if (ay >= by) {
                for (uint32_t i = 1; i < wallCount; ++i) {
                    if (wallT[i] < wallT[bestWall]) bestWall = i;
                }
            } else {
                for (uint32_t i = 1; i < wallCount; ++i) {
                    if (wallT[i] > wallT[bestWall]) bestWall = i;
                }
            }
            XMVECTOR wPt = wallPt[bestWall];
            float dpx = fabsf(_mm_cvtss_f32(ptBot) - _mm_cvtss_f32(wPt));
            float dpy = fabsf(_mm_cvtss_f32(_mm_shuffle_ps(ptBot, ptBot, 0x55)) - _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0x55)));
            float dpz = fabsf(_mm_cvtss_f32(_mm_shuffle_ps(ptBot, ptBot, 0xaa)) - _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0xaa)));
            if (dpx < kEps && dpy < kEps && dpz < kEps) {
                *outF2 = 0.0f; *outF0 = 0.0f; return false;
            }

            if (m_param144 > 0.0f) {
                uint32_t eIdx = wallEdge[bestWall];
                uint32_t vPrev = (eIdx + nVerts - 1u) % nVerts;
                uint32_t vNext = (eIdx + 1u) % nVerts;
                uint32_t vNext2 = (eIdx + 2u) % nVerts;
                XMVECTOR lp0 = _mm_setr_ps(_mm_cvtss_f32(wPt), 0.0f, _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0xaa)), 1.0f);
                XMVECTOR wp0;
                TransformLocalToWorld(&wp0, &lp0);
                float d0 = DistSqPointToSegment3D(pA, pB, &wp0);
                float d1 = PolyEvalSideVertexDiffract(this, pA, pB, wPt, ptBot, 0.0f, vPrev, eIdx, eIdx);
                float bestD = (d1 < d0) ? d1 : d0;
                float d2 = PolyEvalSideVertexDiffract(this, pA, pB, wPt, ptBot, 0.0f, vNext, vNext2, vNext);
                if (d2 < bestD) bestD = d2;
                float d = sqrtf(bestD);
                *outF0 = (d < m_param144) ? (d / m_param144) : 1.0f;
            } else {
                *outF0 = 1.0f;
            }

            *outF2 = 0.0f;
            XMVECTOR wp;
            float all = 1.0f, unf = 1.0f;
            TransformLocalToWorld(&wp, &ptBot);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (ay >= by) {
                if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tBot > *outT0) {
                    *outT0 = tBot; *outT1 = unf;
                }
            } else {
                if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tBot < *outD0) {
                    *outD0 = tBot; *outD1 = unf;
                }
            }

            TransformLocalToWorld(&wp, &wallPt[bestWall]);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (ay >= by) {
                if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && wallT[bestWall] < *outD0) {
                    *outD0 = wallT[bestWall]; *outD1 = unf;
                }
            } else {
                if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && wallT[bestWall] > *outT0) {
                    *outT0 = wallT[bestWall]; *outT1 = unf;
                }
            }

            if (*outF2 < 1.0f) {
                for (uint32_t i = 0; i < wallCount; ++i) {
                    if (i == bestWall) continue;
                    TransformLocalToWorld(&wp, &wallPt[i]);
                    EvalZoneAttenuation(&wp, &all, &unf);
                    if (unf > *outF1) *outF1 = unf;
                    if (all > *outF2) {
                        *outF2 = all;
                        if (all >= 1.0f) break;
                    }
                }
            }
            return true;
        }

        // Case 3B: Bottom cap with one endpoint inside
        if (m_param144 > 0.0f) {
            float zoneUnf = 1.0f;
            EvalZoneAttenuation((ay >= by) ? pA : pB, NULL, &zoneUnf);
            if (zoneUnf < 1.0f) {
                XMVECTOR inPt = (by > ay) ? locA : locB;
                float ix = _mm_cvtss_f32(inPt);
                float iy = _mm_cvtss_f32(_mm_shuffle_ps(inPt, inPt, 0x55));
                float iz = _mm_cvtss_f32(_mm_shuffle_ps(inPt, inPt, 0xaa));
                float tx = _mm_cvtss_f32(ptBot);
                float ty = _mm_cvtss_f32(_mm_shuffle_ps(ptBot, ptBot, 0x55));
                float tz = _mm_cvtss_f32(_mm_shuffle_ps(ptBot, ptBot, 0xaa));
                if (fabsf(ix - tx) < kEps && fabsf(iz - tz) < kEps) {
                    *outF0 = 1.0f;
                } else {
                    float dx = ix - tx;
                    float dz = iz - tz;
                    float lenSq = dz * dz + dx * dx;
                    float maxL = 0.0f, maxR = 0.0f;
                    uint32_t idxL = 0, idxR = 0;
                    for (uint32_t i = 0; i < nVerts; ++i) {
                        float vx = m_verts2D[i * 2], vz = m_verts2D[i * 2 + 1];
                        float rx = ix - vx, rz = iz - vz;
                        float proj = (rz * dz + rx * dx) / lenSq;
                        float side = rz * dx - rx * dz;
                        float px2 = ix - proj * dx;
                        float pz2 = iz - proj * dz;
                        float d2 = (vx - px2) * (vx - px2) + (vz - pz2) * (vz - pz2);
                        if (side < 0.0f) {
                            if (i == 0 || d2 > maxL) { maxL = d2; idxL = i; }
                        } else {
                            if (i == 0 || d2 > maxR) { maxR = d2; idxR = i; }
                        }
                    }
                    uint32_t bestV = (maxR >= maxL) ? idxL : idxR;
                    float vx = m_verts2D[bestV * 2], vz = m_verts2D[bestV * 2 + 1];
                    float d1 = sqrtf((vx - ix) * (vx - ix) + (vz - iz) * (vz - iz));
                    float d2 = sqrtf((vx - tx) * (vx - tx) + (vz - tz) * (vz - tz));
                    float vy = iy + (ty - iy) * d1 / (d1 + d2);
                    XMVECTOR lp = _mm_setr_ps(vx, vy, vz, 1.0f);
                    XMVECTOR wp;
                    TransformLocalToWorld(&wp, &lp);
                    float dVertSq = DistSqPointToSegment3D(pA, pB, &wp);
                    float capY2 = (iy >= m_height * 0.5f) ? m_height : 0.0f;
                    XMVECTOR cp = _mm_setr_ps(ix, capY2, iz, 1.0f);
                    TransformLocalToWorld(&wp, &cp);
                    float dCapSq = DistSqPointToSegment3D(pA, pB, &wp);
                    float d = sqrtf((dCapSq < dVertSq) ? dCapSq : dVertSq);
                    if (d < m_param144) {
                        *outF0 = 1.0f - (m_param144 - d) * (1.0f - zoneUnf) / m_param144;
                    } else {
                        *outF0 = 1.0f;
                    }
                }
            } else {
                *outF0 = 1.0f;
            }
        } else {
            *outF0 = 1.0f;
        }

        *outF2 = 0.0f;
        XMVECTOR wp;
        float all = 1.0f, unf = 1.0f;
        TransformLocalToWorld(&wp, &ptBot);
        EvalZoneAttenuation(&wp, &all, &unf);
        if (unf > *outF1) *outF1 = unf;
        if (all > *outF2) *outF2 = all;
        if (ay >= by) {
            if (outD0 != NULL && outD1 != NULL) *outD0 = -1.0f;
            if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && tBot > *outT0) {
                *outT0 = tBot; *outT1 = unf;
            }
        } else {
            if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && tBot < *outD0) {
                *outD0 = tBot; *outD1 = unf;
            }
            if (outT0 != NULL && outT1 != NULL) *outT0 = -1.0f;
        }

        if (*outF2 < 1.0f) {
            for (uint32_t i = 0; i < wallCount; ++i) {
                TransformLocalToWorld(&wp, &wallPt[i]);
                EvalZoneAttenuation(&wp, &all, &unf);
                if (unf > *outF1) *outF1 = unf;
                if (all > *outF2) {
                    *outF2 = all;
                    if (all >= 1.0f) break;
                }
            }
        }
        return true;
    }

    // Case 4: Side walls only
    if (wallCount > 0) {
        if (wallCount > 1u && state == 1u) {
            uint32_t minIdx = 0, maxIdx = 0;
            float minT = wallT[0], maxT = wallT[0];
            for (uint32_t i = 1; i < wallCount; ++i) {
                if (wallT[i] < minT) { minT = wallT[i]; minIdx = i; }
                if (wallT[i] > maxT) { maxT = wallT[i]; maxIdx = i; }
            }
            XMVECTOR p0 = wallPt[minIdx];
            XMVECTOR p1 = wallPt[maxIdx];
            float p0x = _mm_cvtss_f32(p0), p0y = _mm_cvtss_f32(_mm_shuffle_ps(p0, p0, 0x55)), p0z = _mm_cvtss_f32(_mm_shuffle_ps(p0, p0, 0xaa));
            float p1x = _mm_cvtss_f32(p1), p1y = _mm_cvtss_f32(_mm_shuffle_ps(p1, p1, 0x55)), p1z = _mm_cvtss_f32(_mm_shuffle_ps(p1, p1, 0xaa));
            if (fabsf(p0x - p1x) < kEps && fabsf(p0z - p1z) < kEps) {
                *outF2 = 0.0f; *outF0 = 0.0f; return false;
            }

            if (m_param144 > 0.0f) {
                float dx = p0x - p1x;
                float dz = p0z - p1z;
                float lenSq = dz * dz + dx * dx;
                float maxL = 0.0f, maxR = 0.0f;
                uint32_t idxL = 0, idxR = 0;
                for (uint32_t i = 0; i < nVerts; ++i) {
                    float vx = m_verts2D[i * 2], vz = m_verts2D[i * 2 + 1];
                    float rx = p0x - vx, rz = p0z - vz;
                    float proj = (rz * dz + rx * dx) / lenSq;
                    float side = rz * dx - rx * dz;
                    float px2 = p0x - proj * dx;
                    float pz2 = p0z - proj * dz;
                    float d2 = (vx - px2) * (vx - px2) + (vz - pz2) * (vz - pz2);
                    if (side < 0.0f) {
                        if (i == 0 || d2 > maxL) { maxL = d2; idxL = i; }
                    } else {
                        if (i == 0 || d2 > maxR) { maxR = d2; idxR = i; }
                    }
                }
                uint32_t bestV = (maxR >= maxL) ? idxL : idxR;
                float vx = m_verts2D[bestV * 2], vz = m_verts2D[bestV * 2 + 1];
                float d1 = sqrtf((vx - p0x) * (vx - p0x) + (vz - p0z) * (vz - p0z));
                float d2 = sqrtf((vx - p1x) * (vx - p1x) + (vz - p1z) * (vz - p1z));
                float vy = p0y + (p1y - p0y) * d1 / (d1 + d2);
                XMVECTOR lp = _mm_setr_ps(vx, vy, vz, 1.0f);
                XMVECTOR wp;
                TransformLocalToWorld(&wp, &lp);
                float dVertSq = DistSqPointToSegment3D(pA, pB, &wp);

                float y1 = (p1y > p0y) ? m_height : 0.0f;
                XMVECTOR c1 = _mm_setr_ps(p0x, y1, p0z, 1.0f);
                TransformLocalToWorld(&wp, &c1);
                float dCap1Sq = DistSqPointToSegment3D(pA, pB, &wp);
                float bestD = (dCap1Sq < dVertSq) ? dCap1Sq : dVertSq;

                float y2 = (p1y > p0y) ? 0.0f : m_height;
                XMVECTOR c2 = _mm_setr_ps(p1x, y2, p1z, 1.0f);
                TransformLocalToWorld(&wp, &c2);
                float dCap2Sq = DistSqPointToSegment3D(pA, pB, &wp);
                if (dCap2Sq < bestD) bestD = dCap2Sq;

                float d = sqrtf(bestD);
                *outF0 = (d < m_param144) ? (d / m_param144) : 1.0f;
            } else {
                *outF0 = 1.0f;
            }

            *outF2 = 0.0f;
            XMVECTOR wp;
            float all = 1.0f, unf = 1.0f;
            TransformLocalToWorld(&wp, &wallPt[minIdx]);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && wallT[minIdx] < *outD0) {
                *outD0 = wallT[minIdx]; *outD1 = unf;
            }

            TransformLocalToWorld(&wp, &wallPt[maxIdx]);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && wallT[maxIdx] > *outT0) {
                *outT0 = wallT[maxIdx]; *outT1 = unf;
            }

            if (*outF2 < 1.0f) {
                for (uint32_t i = 0; i < wallCount; ++i) {
                    if (i == minIdx || i == maxIdx) continue;
                    TransformLocalToWorld(&wp, &wallPt[i]);
                    EvalZoneAttenuation(&wp, &all, &unf);
                    if (unf > *outF1) *outF1 = unf;
                    if (all > *outF2) {
                        *outF2 = all;
                        if (all >= 1.0f) break;
                    }
                }
            }
            return true;
        }

        if (state == 2u || state == 3u) {
            uint32_t bestWall = 0;
            float bestT = wallT[0];
            if (state == 2u) {
                for (uint32_t i = 1; i < wallCount; ++i) {
                    if (wallT[i] < bestT) { bestT = wallT[i]; bestWall = i; }
                }
            } else {
                for (uint32_t i = 1; i < wallCount; ++i) {
                    if (wallT[i] > bestT) { bestT = wallT[i]; bestWall = i; }
                }
            }
            XMVECTOR wPt = wallPt[bestWall];
            XMVECTOR inPt = (state == 2u) ? locB : locA;
            float ix = _mm_cvtss_f32(inPt), iy = _mm_cvtss_f32(_mm_shuffle_ps(inPt, inPt, 0x55)), iz = _mm_cvtss_f32(_mm_shuffle_ps(inPt, inPt, 0xaa));
            float wx = _mm_cvtss_f32(wPt), wy = _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0x55)), wz = _mm_cvtss_f32(_mm_shuffle_ps(wPt, wPt, 0xaa));
            if (fabsf(ix - wx) < kEps && fabsf(iz - wz) < kEps) {
                *outF2 = 0.0f; *outF0 = 0.0f; return false;
            }

            if (m_param144 > 0.0f) {
                float zoneUnf = 1.0f;
                EvalZoneAttenuation((state == 2u) ? pB : pA, NULL, &zoneUnf);
                if (zoneUnf < 1.0f) {
                    float dx = ix - wx;
                    float dz = iz - wz;
                    float lenSq = dz * dz + dx * dx;
                    float maxL = 0.0f, maxR = 0.0f;
                    int32_t idxL = -1, idxR = -1;
                    for (uint32_t i = 0; i < nVerts; ++i) {
                        float vx = m_verts2D[i * 2], vz = m_verts2D[i * 2 + 1];
                        float rx = ix - vx, rz = iz - vz;
                        float proj = (rz * dz + rx * dx) / lenSq;
                        if (proj < 0.0f) continue;
                        float side = rz * dx - rx * dz;
                        float px2 = ix - proj * dx;
                        float pz2 = iz - proj * dz;
                        float d2 = (vx - px2) * (vx - px2) + (vz - pz2) * (vz - pz2);
                        if (side < 0.0f) {
                            if (idxL < 0 || d2 > maxL) { maxL = d2; idxL = static_cast<int32_t>(i); }
                        } else {
                            if (idxR < 0 || d2 > maxR) { maxR = d2; idxR = static_cast<int32_t>(i); }
                        }
                    }
                    float d;
                    if (idxL < 0 && idxR < 0) {
                        float capY2 = (iy >= m_height * 0.5f) ? m_height : 0.0f;
                        XMVECTOR cp = _mm_setr_ps(ix, capY2, iz, 1.0f);
                        XMVECTOR wp;
                        TransformLocalToWorld(&wp, &cp);
                        d = DistPointToSegment3D(pA, pB, &wp);
                    } else {
                        int32_t bestV;
                        if (idxL < 0) bestV = idxR;
                        else if (idxR < 0) bestV = idxL;
                        else bestV = (maxR < maxL) ? idxR : idxL;
                        float vx = m_verts2D[bestV * 2], vz = m_verts2D[bestV * 2 + 1];
                        float d1 = sqrtf((vx - ix) * (vx - ix) + (vz - iz) * (vz - iz));
                        float d2 = sqrtf((vx - wx) * (vx - wx) + (vz - wz) * (vz - wz));
                        float vy = iy + (wy - iy) * d1 / (d1 + d2);
                        XMVECTOR lp = _mm_setr_ps(vx, vy, vz, 1.0f);
                        XMVECTOR wp;
                        TransformLocalToWorld(&wp, &lp);
                        float dVertSq = DistSqPointToSegment3D(pA, pB, &wp);
                        float capY2 = (iy >= m_height * 0.5f) ? m_height : 0.0f;
                        XMVECTOR cp = _mm_setr_ps(ix, capY2, iz, 1.0f);
                        TransformLocalToWorld(&wp, &cp);
                        float dCapSq = DistSqPointToSegment3D(pA, pB, &wp);
                        d = sqrtf((dCapSq < dVertSq) ? dCapSq : dVertSq);
                    }
                    if (d < m_param144) {
                        *outF0 = 1.0f - (m_param144 - d) * (1.0f - zoneUnf) / m_param144;
                    } else {
                        *outF0 = 1.0f;
                    }
                } else {
                    *outF0 = 1.0f;
                }
            } else {
                *outF0 = 1.0f;
            }

            *outF2 = 0.0f;
            XMVECTOR wp;
            float all = 1.0f, unf = 1.0f;
            TransformLocalToWorld(&wp, &wallPt[bestWall]);
            EvalZoneAttenuation(&wp, &all, &unf);
            if (unf > *outF1) *outF1 = unf;
            if (all > *outF2) *outF2 = all;
            if (state == 2u) {
                if (outD0 != NULL && outD1 != NULL && *outD0 >= 0.0f && wallT[bestWall] < *outD0) {
                    *outD0 = wallT[bestWall]; *outD1 = unf;
                }
                if (outT0 != NULL && outT1 != NULL) *outT0 = -1.0f;
            } else {
                if (outD0 != NULL && outD1 != NULL) *outD0 = -1.0f;
                if (outT0 != NULL && outT1 != NULL && *outT0 >= 0.0f && wallT[bestWall] > *outT0) {
                    *outT0 = wallT[bestWall]; *outT1 = unf;
                }
            }

            if (*outF2 < 1.0f) {
                for (uint32_t i = 0; i < wallCount; ++i) {
                    if (i == bestWall) continue;
                    TransformLocalToWorld(&wp, &wallPt[i]);
                    all = 1.0f; unf = 1.0f;
                    EvalZoneAttenuation(&wp, &all, &unf);
                    if (unf > *outF1) *outF1 = unf;
                    if (all > *outF2) {
                        *outF2 = all;
                        if (all >= 1.0f) break;
                    }
                }
            }
            return true;
        }
    }

    if (state == 4u) {
        if (outD0 != NULL && outD1 != NULL) *outD0 = -1.0f;
        if (outT0 != NULL && outT1 != NULL) *outT0 = -1.0f;
    }
    *outF2 = 0.0f;
    *outF0 = 0.0f;
    return false;
}

// ============================================================================
// Module M3: Obstruction Evaluation, Zone Geometry, SoundZoneBase / SoundZoneBox
//            (0x14040dc00..0x14040ff25, 17 functions)
// ============================================================================

// FUNCTION: KTSL2 0x14040dc00
void ObstructionEvaluate(const void* obstCtx, const XMVECTOR* point,
                         const void* listenerPos, float* outGain, float* outCutoff) {
    ObstructionShapeBase* node = reinterpret_cast<const ObstructionContext*>(obstCtx)->m_head;
    while (node != NULL) {
        if (node->m_parent == NULL && !(0.0f >= node->m_fade.m_curFade)) {
            float gain = 1.0f;
            float cutoff = 0.0f;
            if (node->EvalObstruction(point, reinterpret_cast<const XMVECTOR*>(listenerPos),
                                      node->m_fade.m_curFade, &gain, &cutoff)) {
                if (gain < *outGain) {
                    *outGain = gain;
                }
                if (*outCutoff <= 0.0f) {
                    *outCutoff = cutoff;
                } else if (cutoff > 0.0f && cutoff < *outCutoff) {
                    *outCutoff = cutoff;
                }
                if (*outGain <= 0.0f) {
                    break;
                }
            }
        }
        node = node->NextInContext();
    }
}

// FUNCTION: KTSL2 0x14040dd30
void ClosestPointOnSegment2D(float* out2, float ax, float ay, float bx, float by,
                             float px, float py) {
    float d[2];
    float q[2];
    d[1] = ay - by;
    d[0] = ax - bx;
    q[0] = ax - px;
    q[1] = ay - py;
    float lenSq = d[1] * d[1] + d[0] * d[0];
    if (lenSq <= 0.0f) {
        out2[0] = ax;
        out2[1] = ay;
    } else {
        float t = (q[1] * d[1] + q[0] * d[0]) / lenSq;
        if (t <= 0.0f) {
            out2[0] = ax;
            out2[1] = ay;
        } else if (t >= 1.0f) {
            out2[0] = bx;
            out2[1] = by;
        } else {
            out2[0] = ax - t * d[0];
            out2[1] = ay - t * d[1];
        }
    }
}

template <typename ZoneT>
static __forceinline void UpdateZoneTransformSingle(ZoneT* self) {
    if (self->m_hasPos == 2u) {
        self->m_hasPos = (XMVectorGetX(self->m_pos) == 0.0f && XMVectorGetY(self->m_pos) == 0.0f && XMVectorGetZ(self->m_pos) == 0.0f) ? 0u : 1u;
    }
    if (self->m_hasRot == 2u) {
        self->m_hasRot = (XMVectorGetX(self->m_rot) == 0.0f && XMVectorGetY(self->m_rot) == 0.0f && XMVectorGetZ(self->m_rot) == 0.0f) ? 0u : 1u;
    }
    if (self->m_hasScale == 2u) {
        self->m_hasScale = (XMVectorGetX(self->m_scale) == 1.0f && XMVectorGetY(self->m_scale) == 1.0f && XMVectorGetZ(self->m_scale) == 1.0f) ? 0u : 1u;
    }

    self->m_isIdentity = false;
    if (self->m_hasPos != 0u) {
        if (self->m_hasRot != 0u) {
            if (self->m_hasScale != 0u) {
                Matrix_ComposeTRS(&self->m_mat, &self->m_pos, &self->m_rot, &self->m_scale);
            } else {
                Matrix_ComposeTR(&self->m_mat, &self->m_pos, &self->m_rot);
            }
        } else if (self->m_hasScale != 0u) {
            Matrix_ComposeTS(&self->m_mat, &self->m_pos, &self->m_scale);
        } else {
            self->m_mat = XMMatrixTranslationFromVector(self->m_pos);
            self->m_isIdentity = true;
        }
    } else if (self->m_hasRot != 0u) {
        if (self->m_hasScale != 0u) {
            Matrix_ComposeRS(&self->m_mat, &self->m_rot, &self->m_scale);
        } else {
            Matrix_ComposeR(&self->m_mat, &self->m_rot);
        }
    } else if (self->m_hasScale != 0u) {
        self->m_mat = XMMatrixScalingFromVector(self->m_scale);
    } else {
        self->m_mat = *Matrix_GetIdentity();
        self->m_isIdentity = true;
    }

    Matrix_Invert(&self->m_invMat, &self->m_mat);
    self->m_dirty = false;
}

template <typename ZoneT>
static __forceinline void UpdateZoneTransformMulti(ZoneT* self) {
    if (self->m_hasPos == 2u) {
        self->m_hasPos = (XMVectorGetX(self->m_pos) == 0.0f && XMVectorGetY(self->m_pos) == 0.0f && XMVectorGetZ(self->m_pos) == 0.0f) ? 0u : 1u;
    }
    if (self->m_hasRot == 2u) {
        self->m_hasRot = (XMVectorGetX(self->m_rot) == 0.0f && XMVectorGetY(self->m_rot) == 0.0f && XMVectorGetZ(self->m_rot) == 0.0f) ? 0u : 1u;
    }
    if (self->m_hasScale == 2u) {
        self->m_hasScale = (XMVectorGetX(self->m_scale) == 1.0f && XMVectorGetY(self->m_scale) == 1.0f && XMVectorGetZ(self->m_scale) == 1.0f) ? 0u : 1u;
    }

    self->m_isIdentity = false;
    if (self->m_hasPos != 0u) {
        if (self->m_hasRot != 0u) {
            if (self->m_hasScale != 0u) {
                Matrix_ComposeTRS(&self->m_mat, &self->m_pos, &self->m_rot, &self->m_scale);
            } else {
                Matrix_ComposeTR(&self->m_mat, &self->m_pos, &self->m_rot);
            }
        } else if (self->m_hasScale != 0u) {
            Matrix_ComposeTS(&self->m_mat, &self->m_pos, &self->m_scale);
        } else {
            self->m_mat = XMMatrixTranslationFromVector(self->m_pos);
        }
    } else if (self->m_hasRot != 0u) {
        if (self->m_hasScale != 0u) {
            Matrix_ComposeRS(&self->m_mat, &self->m_rot, &self->m_scale);
        } else {
            Matrix_ComposeR(&self->m_mat, &self->m_rot);
        }
    } else if (self->m_hasScale != 0u) {
        self->m_mat = XMMatrixScalingFromVector(self->m_scale);
    } else {
        self->m_mat = *Matrix_GetIdentity();
        self->m_isIdentity = true;
    }

    if (!self->m_isIdentity) {
        Matrix_Invert(&self->m_invMat, &self->m_mat);
    }
    self->m_dirty = false;
}

template <typename ZoneT>
static __forceinline XMVECTOR* ZoneTransformSingleFwd(ZoneT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_dirty) {
        UpdateZoneTransformSingle(self);
    }
    if (self->m_isIdentity) {
        if (self->m_hasPos != 0u) {
            XMVECTOR pos = XMVectorSet(XMVectorGetX(self->m_pos), XMVectorGetY(self->m_pos), XMVectorGetZ(self->m_pos), 0.0f);
            *out = XMVectorAdd(pos, *in);
            return out;
        }
        CopyVec4(*out, *in);
        return out;
    }
    *out = XMVector4Transform(*in, self->m_mat);
    return out;
}

template <typename ZoneT>
static __forceinline XMVECTOR* ZoneTransformSingleInv(ZoneT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_dirty) {
        UpdateZoneTransformSingle(self);
    }
    if (self->m_isIdentity) {
        if (self->m_hasPos != 0u) {
            XMVECTOR pos = XMVectorSet(XMVectorGetX(self->m_pos), XMVectorGetY(self->m_pos), XMVectorGetZ(self->m_pos), 0.0f);
            *out = XMVectorSubtract(*in, pos);
            return out;
        }
        CopyVec4(*out, *in);
        return out;
    }
    *out = XMVector4Transform(*in, self->m_invMat);
    return out;
}

template <typename ZoneT>
static __forceinline XMVECTOR* ZoneTransformMultiFwd(ZoneT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_dirty) {
        UpdateZoneTransformMulti(self);
    }
    if (self->m_isIdentity) {
        if (out != in) {
            CopyVec4(*out, *in);
        }
    } else {
        *out = XMVector4Transform(*in, self->m_mat);
    }
    return out;
}

template <typename ZoneT>
static __forceinline XMVECTOR* ZoneTransformMultiInv(ZoneT* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_dirty) {
        UpdateZoneTransformMulti(self);
    }
    if (self->m_isIdentity) {
        if (out != in) {
            CopyVec4(*out, *in);
        }
    } else {
        *out = XMVector4Transform(*in, self->m_invMat);
    }
    return out;
}

// FUNCTION: KTSL2 0x14040de40
XMVECTOR* ObstructionBox::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return ZoneTransformSingleFwd(this, out, in);
}

// FUNCTION: KTSL2 0x14040ec40
XMVECTOR* ObstructionBox::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return ZoneTransformSingleInv(this, out, in);
}

// FUNCTION: KTSL2 0x14040e280
XMVECTOR* ObstructionPolygon::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return ZoneTransformMultiFwd(this, out, in);
}

// FUNCTION: KTSL2 0x14040f090
XMVECTOR* ObstructionPolygon::TransformWorldToLocal(XMVECTOR* out, const XMVECTOR* in) {
    return ZoneTransformMultiInv(this, out, in);
}

// FUNCTION: KTSL2 0x14040e680
bool ObstructionPolygon::ContainsPoint2D(float px, float pz) const {
    const XMFLOAT2* verts = reinterpret_cast<const XMFLOAT2*>(m_verts2D);
    for (uint32_t i = 0; i < m_triCount; ++i) {
        const uint32_t* tri = &m_tris[i * 3];
        const XMFLOAT2& v0 = verts[tri[0]];
        const XMFLOAT2& v1 = verts[tri[1]];
        const XMFLOAT2& v2 = verts[tri[2]];
        float x0 = v0.x, z0 = v0.y;
        float x1 = v1.x, z1 = v1.y;
        float x2 = v2.x, z2 = v2.y;
        float e02x = v2.x - v0.x;
        float e02z = v2.y - v0.y;
        float e01z = v1.y - v0.y;
        float e01x = v1.x - v0.x;
        float area2 = e02z * e01x - e02x * e01z;
        if (area2 < 1.1920929e-7f && area2 > -1.1920929e-7f) {
            continue;
        }
        float p0x = px - x0, p0z = pz - z0;
        float c1 = p0z * e01x - p0x * e01z;
        if ((c1 < 1.1920929e-7f && c1 > -1.1920929e-7f) || (c1 * area2 < 0.0f)) {
            continue;
        }
        float c2 = p0x * e02z - p0z * e02x;
        if ((c2 < 1.1920929e-7f && c2 > -1.1920929e-7f) || (c2 * area2 < 0.0f)) {
            continue;
        }
        float e12x = x2 - x1, e12z = z2 - z1;
        float c3 = (pz - z1) * e12x - (px - x1) * e12z;
        if ((c3 < 1.1920929e-7f && c3 > -1.1920929e-7f) || (c3 * area2 < 0.0f)) {
            continue;
        }
        return true;
    }
    return false;
}

// FUNCTION: KTSL2 0x14040e920
void RefObjSlot::Assign(SoundZoneBase* obj, bool flag) {
    if (m_ptr != obj) {
        if (m_ptr != NULL) {
            --m_ptr->m_refCount;
            m_ptr = NULL;
        }
        if (obj != NULL) {
            ++obj->m_refCount;
            m_ptr = obj;
        }
    }
    m_flag = flag;
}

// FUNCTION: KTSL2 0x14040e950
int32_t ObstructionGroup::MoveNodeToListB(ObstructionShapeBase* node) {
    if (node->m_parent != this) {
        return -39;
    }
    ObstructionShapeBase* head = node;
    while (head->m_prev != NULL) {
        head = head->m_prev;
    }
    if (m_listBHead == head) {
        return 0;
    }
    if (m_listAHead == head) {
        if (m_listAHead == node) {
            ObstructionShapeBase* next = node->m_next;
            m_listAHead = next;
            if (m_listATail == node) {
                m_listATail = NULL;
            } else {
                next->m_prev = NULL;
                node->m_next = NULL;
            }
        } else if (m_listATail == node) {
            ObstructionShapeBase* prev = node->m_prev;
            m_listATail = prev;
            prev->m_next = NULL;
            node->m_prev = NULL;
        } else {
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            node->m_prev = NULL;
            node->m_next = NULL;
        }
        if (m_listBTail != NULL) {
            node->m_prev = m_listBTail;
            m_listBTail->m_next = node;
            m_listBTail = node;
            return 0;
        }
        m_listBTail = node;
        m_listBHead = node;
        return 0;
    }
    return -4;
}

// FUNCTION: KTSL2 0x14040eac0
void VoiceBudgetTracker::Update(bool overloaded, uint32_t limitA, uint32_t limitB) {
    if (m_stepA == 0 && m_stepB == 0) {
        m_curA = m_capA;
        m_curB = m_capA;
        if (overloaded) {
            m_stepA = (m_peakA > limitA) ? (m_peakA - 1u) : limitA;
            m_stepB = (m_peakB > limitB) ? (m_peakB - 1u) : limitB;
        }
        m_calmTicks = 0;
    } else {
        uint32_t remA = m_capA - m_curA;
        m_curA += (remA < m_stepA) ? remA : m_stepA;
        uint32_t remB = m_capB - m_curB;
        m_curB += (remB < m_stepB) ? remB : m_stepB;
        if (overloaded) {
            if (m_stepA > limitA) {
                --m_stepA;
            } else {
                m_stepA = limitA;
            }
            if (m_stepB > limitB) {
                --m_stepB;
            } else {
                m_stepB = limitB;
            }
            m_calmTicks = 0;
        } else if (limitA == 0 && limitB == 0) {
            m_stepA = 0;
            m_stepB = 0;
            m_calmTicks = 0;
        } else if (m_calmTicks >= 2u) {
            if (m_stepA <= m_peakA) {
                ++m_stepA;
            }
            if (m_stepB <= m_peakB) {
                ++m_stepB;
            }
            if (m_stepA >= m_peakA && m_stepB >= m_peakB) {
                m_stepA = 0;
                m_stepB = 0;
            }
        } else {
            ++m_calmTicks;
        }
    }
    m_outA = m_curA;
    m_outB = m_curB;
    m_peakA = 0;
    m_peakB = 0;
}

// FUNCTION: KTSL2 0x14040f9d0
void SoundZoneBase::CommitDirtyParams() {
    if (m_pendingFlags == 0) {
        return;
    }
    if ((m_pendingFlags & 1u) != 0) {
        ZoneCommitU32(&m_committedFlags, 2u, 1u, &m_committedFadeSamples, m_pendingFadeSamples);
    } else if ((m_pendingFlags & 2u) != 0) {
        ZoneCommitU32(&m_committedFlags, 1u, 2u, &m_committedFadeSamples, m_pendingFadeSamples);
    }
    if ((m_pendingFlags & 4u) != 0) {
        ZoneCommitF32(&m_committedFlags, 4u, &m_committedParamA, m_pendingParamA);
    }
    if ((m_pendingFlags & 8u) != 0) {
        ZoneCommitF32(&m_committedFlags, 8u, &m_committedParamB, m_pendingParamB);
    }
    if ((m_pendingFlags & 0x10u) != 0 && !Vec4Equal(m_committedPos, m_pendingPos)) {
        ZoneCommitVec(&m_committedFlags, 0x10u, &m_committedPos, &m_pendingPos);
    }
    if ((m_pendingFlags & 0x20u) != 0 && !Vec4Equal(m_committedRot, m_pendingRot)) {
        ZoneCommitVec(&m_committedFlags, 0x20u, &m_committedRot, &m_pendingRot);
    }
    if ((m_pendingFlags & 0x40u) != 0 && !Vec4Equal(m_committedScale, m_pendingScale)) {
        ZoneCommitVec(&m_committedFlags, 0x40u, &m_committedScale, &m_pendingScale);
    }
    m_pendingFlags = 0;
}

// FUNCTION: KTSL2 0x14040f6d0
void SoundZoneBase::ApplyTransformParams() {
    uint32_t flags = m_committedFlags;
    if ((flags & 0x10u) != 0) {
        StoreVec128(m_pos, m_committedPos);
    }
    if ((flags & 0x20u) != 0) {
        StoreVec128(m_rot, m_committedRot);
    }
    if ((flags & 0x40u) != 0) {
        StoreVec128(m_scale, m_committedScale);
    }
    m_committedFlags = flags & ~0x70u;
}

// FUNCTION: KTSL2 0x14040f600
void SoundZoneBox::ApplyTransformParams() {
    uint32_t flags = m_committedFlags;
    uint32_t fPos = flags & 0x10u;
    if (fPos != 0) {
        m_hasPos = 2;
        m_dirty = true;
    }
    uint32_t fRot = flags & 0x20u;
    if (fRot != 0) {
        m_hasRot = 2;
        m_dirty = true;
    }
    uint32_t fScale = flags & 0x40u;
    if (fScale != 0) {
        m_hasScale = 2;
        m_dirty = true;
        m_boundRadius = -1.0f;
    }
    if (fPos != 0) {
        StoreVec128(m_pos, m_committedPos);
    }
    if (fRot != 0) {
        StoreVec128(m_rot, m_committedRot);
    }
    if (fScale != 0) {
        StoreVec128(m_scale, m_committedScale);
    }
    m_committedFlags = flags & ~0x70u;
}

// FUNCTION: KTSL2 0x14040f490
bool SoundZoneBase::UpdateFadeAndParams() {
    uint32_t flags = m_committedFlags;
    if (flags == 0) {
        return m_fadeRemaining > 0;
    }
    FadeView* fade = reinterpret_cast<FadeView*>(&m_curFade);
    if ((flags & 1u) != 0) {
        FadeBeginIn(fade, m_committedFadeSamples);
    } else if ((flags & 2u) != 0) {
        FadeBeginOut(fade, m_committedFadeSamples);
    }
    if ((m_committedFlags & 4u) != 0) {
        m_activeParamA = m_committedParamA;
    }
    if ((m_committedFlags & 8u) != 0) {
        m_activeParamB = m_committedParamB;
    }
    m_committedFlags = 0;
    return true;
}

// FUNCTION: KTSL2 0x14040fb20
bool SoundZoneBox::GetBoundingSphere(XMVECTOR* outCenter, float* outRad) {
    if (outCenter != NULL) {
        *outCenter = _mm_loadu_ps(reinterpret_cast<const float*>(&m_pos));
    }
    if (outRad != NULL) {
        if (0.0f > m_boundRadius) {
            XMVECTOR ext = _mm_mul_ps(m_halfExtents, m_scale);
            m_boundRadius = sqrtf(Vec3Dot(ext, ext));
        }
        *outRad = m_boundRadius;
    }
    return true;
}

// FUNCTION: KTSL2 0x14040f730
float SoundZoneBox::CalcDistanceToPoint(const XMVECTOR* pt) {
    if (m_hasRot == 2) {
        m_hasRot = (XMVectorGetX(m_rot) == 0.0f && XMVectorGetY(m_rot) == 0.0f && XMVectorGetZ(m_rot) == 0.0f) ? 0u : 1u;
    }
    if (m_hasRot != 0) {
        XMVECTOR local;
        TransformWorldToLocal(&local, pt);
        bool negX = (XMVectorGetX(local) < 0.0f);
        bool negY = (XMVectorGetY(local) < 0.0f);
        bool negZ = (XMVectorGetZ(local) < 0.0f);
        XMVECTOR absLocal = XMVectorAbs(local);
        XMVECTOR clamped = XMVectorMin(m_halfExtents, absLocal);
        if (negX || negY || negZ) {
            clamped = XMVectorSet(negX ? -XMVectorGetX(clamped) : XMVectorGetX(clamped),
                                  negY ? -XMVectorGetY(clamped) : XMVectorGetY(clamped),
                                  negZ ? -XMVectorGetZ(clamped) : XMVectorGetZ(clamped),
                                  1.0f);
        }
        XMVECTOR worldClosest;
        TransformLocalToWorld(&worldClosest, &clamped);
        return Vec3Dist(worldClosest, *pt);
    }
    XMVECTOR rel = XMVectorSetW(XMVectorSubtract(*pt, m_pos), XMVectorGetW(*pt));
    XMVECTOR absRel = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), rel), rel);
    if (m_hasScale == 2) {
        m_hasScale = (XMVectorGetX(m_scale) == 1.0f && XMVectorGetY(m_scale) == 1.0f && XMVectorGetZ(m_scale) == 1.0f) ? 0u : 1u;
    }
    XMVECTOR ext = (m_hasScale != 0) ? _mm_mul_ps(m_halfExtents, m_scale) : m_halfExtents;
    XMVECTOR clamped = _mm_min_ps(ext, absRel);
    return Vec3Dist(clamped, absRel);
}

// FUNCTION: KTSL2 0x14040fbc0
XMVECTOR* SoundZoneBox::TransformLocalToWorld(XMVECTOR* out, const XMVECTOR* in) {
    return ZoneTransformSingleFwd(this, out, in);
}

} // namespace ktsl2
