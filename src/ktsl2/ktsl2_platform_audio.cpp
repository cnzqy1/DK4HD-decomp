#include "ktsl2_platform_audio.h"

namespace ktsl2 {

using namespace DirectX;

static inline void Matrix_SetScaling(XMMATRIX* out, FXMVECTOR s) {
    out->r[0] = _mm_and_ps(s, g_XMMaskX);
    out->r[1] = _mm_and_ps(s, g_XMMaskY);
    out->r[2] = _mm_and_ps(s, g_XMMaskZ);
    out->r[3] = g_XMIdentityR3.v;
}

static inline void Matrix_SetTranslation(XMMATRIX* out, FXMVECTOR p) {
    out->r[0] = g_XMIdentityR0.v;
    out->r[1] = g_XMIdentityR1.v;
    out->r[2] = g_XMIdentityR2.v;
    out->r[3] = XMVectorSelect(g_XMIdentityR3.v, p, g_XMSelect1110.v);
}

// ============================================================================
// Cluster A (0x140410000..0x140411fb0, 37 funcs)
// ============================================================================

static __forceinline XMMATRIX* Matrix_ComposeTS(XMMATRIX* out, const XMVECTOR* pos, const XMVECTOR* scale) {
    *out = XMMatrixScalingFromVector(*scale);
    out->r[3] = XMVectorSetW(*pos, 1.0f);
    return out;
}

static __forceinline void UpdateTransform3D(AudioTransform3D* self) {
    if (self->m_posState == 2) {
        self->m_posState = (XMVectorGetX(self->m_pos) == 0.0f && XMVectorGetY(self->m_pos) == 0.0f && XMVectorGetZ(self->m_pos) == 0.0f) ? 0 : 1;
    }
    if (self->m_rotState == 2) {
        self->m_rotState = (XMVectorGetX(self->m_rot) == 0.0f && XMVectorGetY(self->m_rot) == 0.0f && XMVectorGetZ(self->m_rot) == 0.0f) ? 0 : 1;
    }
    if (self->m_scaleState == 2) {
        self->m_scaleState = (XMVectorGetX(self->m_scale) == 1.0f && XMVectorGetY(self->m_scale) == 1.0f && XMVectorGetZ(self->m_scale) == 1.0f) ? 0 : 1;
    }

    self->m_simple = false;
    if (self->m_posState != 0) {
        if (self->m_rotState != 0) {
            if (self->m_scaleState != 0) {
                Matrix_ComposeTRS(&self->m_world, &self->m_pos, &self->m_rot, &self->m_scale);
            } else {
                Matrix_ComposeTR(&self->m_world, &self->m_pos, &self->m_rot);
            }
        } else if (self->m_scaleState != 0) {
            Matrix_ComposeTS(&self->m_world, &self->m_pos, &self->m_scale);
        } else {
            self->m_world = XMMatrixTranslationFromVector(self->m_pos);
            self->m_simple = true;
        }
    } else if (self->m_rotState != 0) {
        if (self->m_scaleState != 0) {
            Matrix_ComposeRS(&self->m_world, &self->m_rot, &self->m_scale);
        } else {
            Matrix_ComposeR(&self->m_world, &self->m_rot);
        }
    } else if (self->m_scaleState != 0) {
        self->m_world = XMMatrixScalingFromVector(self->m_scale);
    } else {
        self->m_world = *Matrix_GetIdentity();
        self->m_simple = true;
    }

    Matrix_Invert(&self->m_invWorld, &self->m_world);
    self->m_dirty = false;
}

static __forceinline XMVECTOR* TransformPointInv3D(AudioTransform3D* self, XMVECTOR* out, const XMVECTOR* in) {
    if (self->m_dirty) {
        UpdateTransform3D(self);
    }
    if (self->m_simple) {
        if (self->m_posState != 0) {
            XMVECTOR pos = XMVectorSet(XMVectorGetX(self->m_pos), XMVectorGetY(self->m_pos), XMVectorGetZ(self->m_pos), 0.0f);
            *out = XMVectorSubtract(*in, pos);
            return out;
        }
        *reinterpret_cast<AlignedVec4*>(out) = *reinterpret_cast<const AlignedVec4*>(in);
        return out;
    }
    *out = XMVector4Transform(*in, self->m_invWorld);
    return out;
}

// FUNCTION: KTSL2 0x140410000
XMVECTOR* AudioTransform3D::TransformPoint(XMVECTOR* out, const XMVECTOR* in) {
    return TransformPointInv3D(this, out, in);
}


// FUNCTION: KTSL2 0x140410450
DynamicRangeCompressor::DynamicRangeCompressor(void* buf, const CompressorConfig* cfg, uint32_t maxEntries)
    : m_rms(0.0f)
    , m_gain(cfg->params.threshold)
    , m_entries(reinterpret_cast<CompressorEntry*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7)))
    , m_maxEntries(maxEntries)
    , m_count(0)
    , m_cfg(*cfg)
    , m_flag9c(0)
    , m_flag9d(0)
{
    m_paramsA.threshold = cfg->params.threshold;
    m_paramsA.cutoffRatio = cfg->params.cutoffRatio;
    m_paramsA.param08 = cfg->params.param08;
    m_paramsA.releaseRate = cfg->params.releaseRate;
    m_paramsA.attackRate = cfg->params.attackRate;
    m_paramsA.maxGainFactor = cfg->params.maxGainFactor;
    m_paramsA.slope = cfg->params.slope;
    m_paramsA.maxActiveCount = cfg->params.maxActiveCount;

    m_paramsB = m_paramsA;
    m_paramsC = m_paramsA;
    memset(m_flags9e, 0, sizeof(m_flags9e));
}

// FUNCTION: KTSL2 0x140410520
bool DynamicRangeCompressor::AddEntry(void* a, CompressorItemTarget* b, float energy, float score) {
    uint32_t count = m_count;
    for (uint32_t i = 0; i < count; ++i) {
        CompressorEntry* e = &m_entries[i];
        if (e->objA == a && e->objB == b) {
            e->score += score;
            e->energy += energy;
            for (uint32_t j = i; j > 0 && e[0].score > e[-1].score; --j) {
                CompressorEntry tmp = e[0];
                e[0] = e[-1];
                e[-1] = tmp;
            }
            return true;
        }
    }

    for (int32_t i = 0; i < static_cast<int32_t>(count); ++i) {
        if (score > m_entries[i].score) {
            if (count < m_maxEntries) {
                m_count = count + 1;
            }
            for (int32_t k = static_cast<int32_t>(m_count) - 1; k > i; --k) {
                m_entries[k] = m_entries[k - 1];
            }
            CompressorEntry* dst = &m_entries[i];
            dst->energy = energy;
            dst->score = score;
            dst->objA = a;
            dst->objB = b;
            return true;
        }
    }

    if (count >= m_maxEntries) {
        return false;
    }

    CompressorEntry* dst = &m_entries[count];
    m_count = count + 1;
    dst->energy = energy;
    dst->score = score;
    dst->objA = a;
    dst->objB = b;
    return true;
}

// FUNCTION: KTSL2 0x1404108b0
void DynamicRangeCompressor::Update(uint32_t samples, uint32_t sampleRate) {
    if (m_count > m_paramsC.maxActiveCount) {
        m_count = m_paramsC.maxActiveCount;
    }

    double sum = 0.0;
    for (uint32_t i = 0; i < m_count; ++i) {
        if (static_cast<double>(m_entries[i].score) < sum / static_cast<double>(m_paramsC.cutoffRatio * m_paramsC.cutoffRatio)) {
            m_count = i;
            break;
        }
        sum += static_cast<double>(m_entries[i].energy);
    }

    float target = m_paramsC.threshold;
    float rms = sqrtf(static_cast<float>(sum));
    m_rms = rms;
    if (rms > m_paramsC.threshold) {
        target *= powf(rms / target, m_paramsC.slope);
    }

    if (m_gain < 0.0f) {
        m_gain = m_paramsC.threshold / target;
        return;
    }

    if (m_gain >= target) {
        float dt = static_cast<float>(samples) * m_paramsC.attackRate / static_cast<float>(sampleRate);
        float next = (m_gain * m_paramsC.threshold) / (dt * m_gain + m_paramsC.threshold);
        m_gain = (next > target) ? next : target;
    } else {
        float dt = static_cast<float>(samples) * m_paramsC.releaseRate / static_cast<float>(sampleRate);
        double denom = static_cast<double>(m_paramsC.threshold - dt * m_gain);
        if (denom > 0.0) {
            double next = static_cast<double>(m_gain * m_paramsC.threshold) / denom;
            float minGain = target / m_paramsC.maxGainFactor;
            m_gain = minGain;
            if (next < static_cast<double>(target)) {
                if (next > static_cast<double>(minGain)) {
                    m_gain = static_cast<float>(next);
                }
            } else {
                if (target > minGain) {
                    m_gain = target;
                }
            }
        } else {
            m_gain = target;
        }
    }
}

// FUNCTION: KTSL2 0x140410ad0
uint32_t DynamicRangeCompressor::GetTotalVoiceCount() const {
    uint32_t total = 0;
    for (uint32_t i = 0; i < m_count; ++i) {
        total += m_entries[i].objB->GetChannelOrVoiceCount();
    }
    return total;
}

// FUNCTION: KTSL2 0x140410b40
bool DynamicRangeCompressor::PopLast(void** outA, CompressorItemTarget** outB) {
    if (m_count == 0) {
        return false;
    }
    --m_count;
    CompressorEntry* e = &m_entries[m_count];
    if (outA) {
        *outA = e->objA;
    }
    if (outB) {
        *outB = e->objB;
    }
    return true;
}

// FUNCTION: KTSL2 0x140410b90
int32_t SoundChain::StopAll(bool immediate) {
    switch (m_state) {
    case 0:
        for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
            cur->Stop(immediate);
        }
        m_state = 2;
        break;
    case 1:
        m_state = 2;
        for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
            if (cur->Stop(immediate) == 1) {
                m_state = 1;
            }
        }
        break;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x140410c70
int32_t SoundChain::StopById(uint32_t id, bool immediate) {
    switch (m_state) {
    case 0:
        m_state = 2;
        for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
            if (cur->m_id == id) {
                cur->Stop(immediate);
            } else if (cur->GetState() != 2) {
                m_state = 0;
            }
        }
        break;
    case 1:
        m_state = 2;
        for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
            int32_t st;
            if (cur->m_id == id) {
                st = cur->Stop(immediate);
            } else {
                st = cur->GetState();
            }
            if (st != 2) {
                m_state = 1;
            }
        }
        break;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x140410d80
int32_t SoundChain::StartAll() {
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        cur->Start();
    }
    m_state = 1;
    return 1;
}

// FUNCTION: KTSL2 0x140410df0
int32_t SoundChain::PostMixAll() {
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        cur->PostMix();
    }
    return 0;
}

// FUNCTION: KTSL2 0x140410e30
int32_t SoundChain::PreMixAll() {
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        cur->PreMix();
    }
    return 0;
}

// FUNCTION: KTSL2 0x140410e70
int32_t SoundChain::CleanupAll(void** outUserData) {
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        cur->Cleanup();
    }
    if (outUserData) {
        *outUserData = m_userData;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140410ee0
int32_t SoundChain::UpdateStateAll() {
    switch (m_state) {
    case 0:
        m_state = 2;
        for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
            if (cur->UpdateState() != 2) {
                m_state = 0;
            }
        }
        break;
    case 1:
        m_state = 2;
        for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
            if (cur->UpdateState() == 1) {
                m_state = 1;
            }
        }
        break;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x140410fc0
__declspec(noinline) void SoundChain::PauseAll() {
    m_paused = true;
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        cur->Pause();
    }
}

// FUNCTION: KTSL2 0x140411000
__declspec(noinline) void SoundChain::ResumeAll() {
    m_paused = false;
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        cur->Resume();
    }
}

// FUNCTION: KTSL2 0x140411040
int32_t SoundChain::ProcessAll(uint32_t samples, ChainProcessOut* outArr, uint32_t maxOut, uint32_t* outCount) {
    uint32_t count = 0;
    m_state = 2;
    for (ChainNodeItem* cur = m_head; cur != NULL; cur = cur->m_next) {
        if (cur->GetState() == 1) {
            ChainProcessOut* slot = (count < maxOut) ? &outArr[count] : NULL;
            if (cur->Process(samples, slot) == 1) {
                if (slot != NULL && slot->ptr0 != NULL) {
                    ++count;
                }
                m_state = 1;
            }
        }
    }
    if (outCount) {
        *outCount = count;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x140411130
int32_t SoundChain::GetUserData(void** outUserData) {
    if (outUserData) {
        *outUserData = m_userData;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140411150
void SoundChainGroup::PauseAll() {
    m_paused = true;
    for (ChainRefEntry* cur = m_head; cur != NULL; cur = cur->m_next) {
        if (cur->m_chain != NULL) {
            cur->m_chain->PauseAll();
        }
    }
}

// FUNCTION: KTSL2 0x140411190
void SoundChainGroup::ResumeAll() {
    m_paused = false;
    for (ChainRefEntry* cur = m_head; cur != NULL; cur = cur->m_next) {
        if (cur->m_chain != NULL) {
            cur->m_chain->ResumeAll();
        }
    }
}

// FUNCTION: KTSL2 0x1404111d0
bool VoiceLimitGroup::AddInstance(SoundInstanceBase* inst) {
    LimitListLink* link = &inst->m_limitLink;
    if (link->listOwner != NULL) {
        return false;
    }
    if (m_tail != NULL) {
        m_tail->next = link;
        link->prev = m_tail;
    } else {
        m_head = link;
    }
    m_tail = link;
    link->listOwner = this;
    ++m_count;
    return true;
}

// FUNCTION: KTSL2 0x140411230
void VoiceLimitGroup::EnforceLimit(void* arg1, void* arg2, void* ctx) {
    if (m_maxVoices == 0) {
        return;
    }
    while (m_count > m_maxVoices) {
        SoundInstanceBase* victim = NULL;
        int32_t bestPrio = static_cast<int32_t>(0x80000000);
        float bestWeight = 0.0f;
        uint32_t playingCount = 0;
        int32_t prio;
        bool flag;

        for (LimitListLink* cur = m_head; cur != NULL; cur = cur->next) {
            SoundInstanceBase* inst = cur->owner;
            if (inst->m_playState == 2) {
                prio = static_cast<int32_t>(0x80000000);
                flag = false;
                ++playingCount;

                float weight = 0.0f;
                switch (inst->m_type) {
                case 1:
                    VoiceType1_GetPriority(static_cast<SoundInstanceFull*>(inst), &prio, &flag, NULL);
                    weight = VoiceType1_GetWeight(static_cast<SoundInstanceFull*>(inst), ctx);
                    break;
                case 2:
                case 3:
                    VoiceType23_GetPriority(static_cast<SoundInstanceFull*>(inst), &prio, &flag, NULL);
                    weight = VoiceType23_GetWeight(static_cast<SoundInstanceFull*>(inst));
                    break;
                case 4:
                    VoiceType4_GetPriority(static_cast<SoundInstanceFull*>(inst), &prio, &flag, NULL);
                    weight = VoiceType4_GetWeight(static_cast<SoundInstanceFull*>(inst), ctx);
                    break;
                default:
                    break;
                }

                if (victim != NULL) {
                    if (prio > bestPrio) {
                        continue;
                    }
                    if (prio == bestPrio) {
                        if (bestWeight >= 0.0f) {
                            if (weight < 0.0f) {
                                continue;
                            }
                            if (weight > bestWeight) {
                                continue;
                            }
                            if (bestWeight > weight) {
                                goto select_victim;
                            }
                        } else {
                            if (weight > 0.0f) {
                                goto select_victim;
                            }
                        }
                        if (!flag) {
                            continue;
                        }
                    }
                }
            select_victim:
                bestPrio = prio;
                bestWeight = weight;
                victim = inst;
            }
        }

        if (victim == NULL || playingCount <= m_maxVoices) {
            break;
        }

        switch (victim->m_type) {
        case 1: {
            SoundInstanceFull* f = static_cast<SoundInstanceFull*>(victim);
            VoiceType1_Stop(f, arg1, true);
            f->m_stopReason = 8;
            f->m_playState = 3;
            break;
        }
        case 2:
        case 3: {
            SoundInstanceFull* f = static_cast<SoundInstanceFull*>(victim);
            VoiceType23_Stop(f, arg2, true);
            f->m_stopReason = 8;
            f->m_playState = 3;
            break;
        }
        case 4: {
            SoundInstanceFull* f = static_cast<SoundInstanceFull*>(victim);
            VoiceType4_Stop(f, arg1, arg2, true);
            f->m_stopReason = 8;
            f->m_playState = 3;
            break;
        }
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x140411540
bool LimitListLink::UnlinkFromLimit(VoiceLimitGroup* grp) {
    if (listOwner != grp) {
        return false;
    }
    if (grp->m_head == this) {
        if (grp->m_tail == this) {
            grp->m_head = NULL;
            grp->m_tail = NULL;
        } else {
            grp->m_head = next;
            next->prev = NULL;
            next = NULL;
        }
    } else if (grp->m_tail == this) {
        grp->m_tail = prev;
        prev->next = NULL;
        prev = NULL;
    } else {
        prev->next = next;
        next->prev = prev;
        prev = NULL;
        next = NULL;
    }
    listOwner = NULL;
    --grp->m_count;
    return true;
}

// FUNCTION: KTSL2 0x140411610
bool VoiceLimitGroup::RemoveInstance(SoundInstanceBase* inst) {
    return inst->m_limitLink.UnlinkFromLimit(this);
}

// FUNCTION: KTSL2 0x140411630
bool SoundCategory::AddInstance(SoundInstanceBase* inst) {
    LimitListLink* link = &inst->m_catLink;
    if (link->listOwner != NULL) {
        return false;
    }
    if (m_tail != NULL) {
        m_tail->next = link;
        link->prev = m_tail;
    } else {
        m_head = link;
    }
    m_tail = link;
    link->listOwner = this;
    ++m_count;
    return true;
}

// FUNCTION: KTSL2 0x140411690
IdListNode* SoundRegistry::FindInListA(uint32_t id) {
    for (IdListNode* cur = m_listA; cur != NULL; cur = cur->m_next) {
        if (cur->m_id == id) {
            return cur;
        }
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1404116c0
IdListNode* SoundRegistry::FindInListB(uint32_t id) {
    for (IdListNode* cur = m_listB; cur != NULL; cur = cur->m_next) {
        if (cur->m_id == id) {
            return cur;
        }
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1404116f0
bool SoundCategory::CheckTriggerLimit(SoundInstanceBase* candidate, uint32_t nowTime, void* ctx, SoundInstanceBase** outSteal) {
    if ((candidate->m_flags & 0x10000) != 0) {
        return true;
    }
    for (LimitListLink* cur = m_tail; cur != NULL; cur = cur->prev) {
        SoundInstanceBase* inst = cur->owner;
        if (inst == candidate || inst->m_playState != 2 || (inst->m_flags & 0x10000) == 0) {
            continue;
        }
        if (nowTime - inst->m_startTime <= m_minInterval) {
            if (cur->owner->m_priority > candidate->m_priority) {
                return false;
            }
            if (cur->owner->m_priority == candidate->m_priority) {
                float wCand;

                switch (candidate->m_type) {
                case 1:
                    wCand = VoiceType1_GetWeight(static_cast<SoundInstanceFull*>(candidate), ctx);
                    break;
                case 2:
                    wCand = VoiceType23_GetWeight(static_cast<SoundInstanceFull*>(candidate));
                    break;
                case 4:
                    wCand = VoiceType4_GetWeight(static_cast<SoundInstanceFull*>(candidate), ctx);
                    break;
                default:
                    wCand = 0.0f;
                    break;
                }
                float wCur;
                SoundInstanceBase* curInst = cur->owner;
                switch (curInst->m_type) {
                case 1:
                    wCur = VoiceType1_GetWeight(static_cast<SoundInstanceFull*>(curInst), ctx);
                    break;
                case 2:
                    wCur = VoiceType23_GetWeight(static_cast<SoundInstanceFull*>(curInst));
                    break;
                case 4:
                    wCur = VoiceType4_GetWeight(static_cast<SoundInstanceFull*>(curInst), ctx);
                    break;
                default:
                    wCur = 0.0f;
                    break;
                }

                if (wCand >= 0.0f) {
                    if (wCur < 0.0f) {
                        return false;
                    }
                    if (wCur > wCand) {
                        return false;
                    }
                    if (wCand > wCur) {
                        *outSteal = cur->owner;
                        return true;
                    }
                } else {
                    if (wCur > 0.0f) {
                        *outSteal = cur->owner;
                        return true;
                    }
                }
                if (m_rejectEqual) {
                    return false;
                }
            }
            *outSteal = cur->owner;
            return true;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x1404118c0
bool LimitListLink::UnlinkFromCategory(SoundCategory* cat) {
    if (listOwner != cat) {
        return false;
    }
    if (cat->m_head == this) {
        if (cat->m_tail == this) {
            cat->m_head = NULL;
            cat->m_tail = NULL;
        } else {
            cat->m_head = next;
            next->prev = NULL;
            next = NULL;
        }
    } else if (cat->m_tail == this) {
        cat->m_tail = prev;
        prev->next = NULL;
        prev = NULL;
    } else {
        prev->next = next;
        next->prev = prev;
        prev = NULL;
        next = NULL;
    }
    listOwner = NULL;
    --cat->m_count;
    return true;
}

// FUNCTION: KTSL2 0x140411990
bool SoundCategory::RemoveInstance(SoundInstanceBase* inst) {
    return inst->m_catLink.UnlinkFromCategory(this);
}

// FUNCTION: KTSL2 0x1404119b0
void SoundTreeWalker::Traverse(SoundTreeNode* node) {
    if (node == NULL) {
        return;
    }
    VisitNode(node);
    Traverse(node->m_firstChild);
    Traverse(node->m_nextSibling);
}

static __forceinline void FadeController_FinishImmediate(FadeController* self) {
    self->m_interp.SetImmediate(self->m_active.target);
    self->m_cachedValue = self->m_active.target;
    self->m_doneNotified = false;
    self->m_paused = false;
    if (self->m_activeToken != 0) {
        if (self->m_pendingToken == self->m_activeToken) {
            self->m_pendingToken = 0;
        }
        self->m_activeToken = 0;
    }
}

// FUNCTION: KTSL2 0x140411a00
void FadeController::ApplyCommand(uint32_t sampleRate) {
    switch (m_activeFlags.raw & 3) {
    case 0:
        if (m_activeToken != 0 && m_interp.m_duration <= 0) {
            if (m_pendingToken == m_activeToken) {
                m_pendingToken = 0;
            }
            m_activeToken = 0;
        }
        m_cachedValue = m_interp.m_curValue;
        break;
    case 1:
        if (m_activeFlags.bits.cancel || m_active.timeOrRate <= 0.0f) {
            FadeController_FinishImmediate(this);
        } else {
            m_interp.m_targetValue = m_active.target;
            m_interp.m_elapsed = 0;
            m_interp.m_startValue = m_interp.m_curValue;
            m_interp.m_duration = static_cast<uint32_t>(static_cast<float>(sampleRate) * m_active.timeOrRate);
            m_doneNotified = false;
            m_paused = false;
            m_cachedValue = m_interp.m_curValue;
        }
        break;
    case 2:
        if (m_activeFlags.bits.cancel || m_active.timeOrRate <= 0.0f) {
            FadeController_FinishImmediate(this);
        } else {
            float diff = m_active.target - m_interp.m_curValue;
            float dur = diff / m_active.timeOrRate;
            if (!(diff >= 0.0f)) {
                dur = -dur;
            }
            m_interp.m_targetValue = m_active.target;
            if (dur <= 0.0f) {
                FadeController_FinishImmediate(this);
            } else {
                m_interp.m_startValue = m_interp.m_curValue;
                m_interp.m_elapsed = 0;
                m_interp.m_duration = static_cast<uint32_t>(static_cast<float>(sampleRate) * dur);
                m_doneNotified = false;
                m_paused = false;
                m_cachedValue = m_interp.m_curValue;
            }
        }
        break;
    default:
        break;
    }

    if (m_activeToken != 0 && m_activeToken == m_pendingToken) {
        if (m_activeFlags.bits.cancel && m_interp.m_duration <= 0) {
            FadeController_FinishImmediate(this);
        }
        if (m_activeFlags.bits.pause) {
            m_paused = true;
        } else if (m_activeFlags.bits.resume) {
            m_paused = false;
        }
    }
    m_activeFlags.raw = 0;
}

// FUNCTION: KTSL2 0x140411ca0
void FadeController::CommitCommand() {
    uint32_t pf = m_pendingFlags.raw;
    uint32_t mode = pf & 3;
    if (mode == 1 || mode == 2) {
        if (m_active.target != m_pending.target || !m_activeFlags.bits.startTime || m_active.timeOrRate != 0.0f) {
            m_active = m_pending;
            m_activeFlags.raw = (static_cast<uint8_t>(pf) & 1) ? 1 : 2;
        }
        m_activeToken = m_pendingToken;
    }
    if (m_activeToken != 0 && m_activeToken == m_pendingToken) {
        if (m_pendingFlags.bits.cancel) {
            if ((m_activeFlags.raw & 3) != 0) {
                m_active.timeOrRate = 0.0f;
            } else {
                m_activeFlags.bits.cancel = 1;
            }
        }
        if (m_pendingFlags.bits.pause) {
            m_activeFlags.bits.resume = 0;
            m_activeFlags.bits.pause = 1;
        } else if (m_pendingFlags.bits.resume) {
            m_activeFlags.bits.pause = 0;
            m_activeFlags.bits.resume = 1;
        }
    }
    m_pendingFlags.raw = 0;
}

// FUNCTION: KTSL2 0x140411db0
int32_t FadeController::CancelFade(uint32_t token) {
    if (m_pendingToken != token) {
        return -59;
    }
    m_pendingFlags.bits.cancel = 1;
    return 0;
}

// FUNCTION: KTSL2 0x140411dd0
int32_t FadeController::PauseFade(uint32_t token) {
    if (m_pendingToken != token) {
        return -59;
    }
    m_pendingFlags.bits.resume = 0;
    m_pendingFlags.bits.pause = 1;
    return 0;
}

// FUNCTION: KTSL2 0x140411df0
int32_t FadeController::ResumeFade(uint32_t token) {
    if (m_pendingToken != token) {
        return -59;
    }
    m_pendingFlags.bits.pause = 0;
    m_pendingFlags.bits.resume = 1;
    return 0;
}

// FUNCTION: KTSL2 0x140411e10
int32_t FadeController::StartFadeTime(float target, float timeSec, uint32_t token) {
    if (target < 0.0f || target > 1.0f || timeSec < 0.0f) {
        return -1;
    }
    if (m_pending.target != target || !m_pendingFlags.bits.startTime || m_pending.timeOrRate != 0.0f) {
        m_pending.target = target;
        m_pending.timeOrRate = timeSec;
        m_pendingFlags.raw = 1;
        m_pendingToken = token;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140411e80
int32_t FadeController::StartFadeRate(float target, float ratePerSec, uint32_t token) {
    if (target < 0.0f || target > 1.0f || ratePerSec <= 0.0f) {
        return -1;
    }
    if (m_pending.target != target || !m_pendingFlags.bits.startTime || m_pending.timeOrRate != 0.0f) {
        m_pending.target = target;
        m_pending.timeOrRate = ratePerSec;
        m_pendingFlags.raw = 2;
        m_pendingToken = token;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140411ef0
bool FadeController::Step(FadeOutput* out, uint32_t samples) {
    if (m_paused) {
        return false;
    }
    if (m_interp.m_duration > 0) {
        m_outputValue = m_interp.Advance(samples) * m_baseScale;
    } else {
        if (m_doneNotified) {
            return false;
        }
        m_outputValue = m_interp.m_curValue * m_baseScale;
    }
    if (out != NULL) {
        out->id = m_id;
        out->value = m_outputValue;
        if (m_interp.m_duration <= 0) {
            m_doneNotified = true;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x140411fb0
bool DuckerEnvelope::Update(uint32_t activeMask, uint32_t samples) {
    float cur = m_curDuck;
    float maxDuck = m_cfg->m_maxDuck;
    float next;
    if ((m_triggerMask & activeMask) != 0) {
        if (m_attackSamples == 0) {
            next = maxDuck;
        } else {
            float v = static_cast<float>(samples) * maxDuck / static_cast<float>(m_attackSamples) + cur;
            next = (maxDuck < v) ? maxDuck : v;
        }
    } else {
        if (m_releaseSamples <= 0) {
            next = 0.0f;
        } else {
            float v = cur - static_cast<float>(samples) * maxDuck / static_cast<float>(m_attackSamples);
            next = (0.0f > v) ? 0.0f : v;
        }
    }
    if (cur == next) {
        return false;
    }
    m_curDuck = next;
    return true;
}

// ============================================================================
// Cluster B (0x140412060..0x1404171e0, 140 inv funcs)
// ============================================================================

// Global default configs (.data 0x14068b9d0 and 0x14068ba00)
static StreamConfigOutA g_defaultStreamConfigB = {
    0x28, 0, 0, 0, 0x80, 8, 1, 1, 0, 2
};
static StreamConfigOutA g_defaultStreamConfigA = {
    0x28, 0, 0, 0, 0x80, 0, 0, 0, 1, 0
};

// GUIDs used in Cluster B
static const GUID kCLSID_MMDeviceEnumerator = {
    0xbcde0395, 0xe52f, 0x467c, { 0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e }
};
static const GUID kIID_IMMDeviceEnumerator = {
    0xa95664d2, 0x9614, 0x4f35, { 0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6 }
};
static const GUID kCLSID_XAudio2 = {
    0x5a508685, 0xa254, 0x4fba, { 0x9b, 0x82, 0x9a, 0x24, 0xb0, 0x03, 0x06, 0xaf }
};
static const GUID kCLSID_XAudio2_Debug = {
    0xdb05ea35, 0x0329, 0x4d4b, { 0xa5, 0x3a, 0x6d, 0xea, 0xd0, 0x3d, 0x38, 0x52 }
};
static const GUID kIID_IClassFactory = {
    0x00000001, 0x0000, 0x0000, { 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};

// --- BusMonitorBase / LoudnessMonitor / LevelMonitor / RmsMonitor ---

// FUNCTION: KTSL2 0x140412060
template <>
BusMonitorBase<LevelMeterData>::BusMonitorBase(const MeterBusDesc* desc)
    : m_desc(*desc)
    , m_writePtr(NULL)
    , m_readyPtr(NULL)
    , m_freePtr(NULL)
{
    for (uint32_t i = 0; i < 2; ++i) {
        m_buf[i].Reset();
    }
    m_writePtr = &m_buf[0];
    m_freePtr = &m_buf[1];
}

// FUNCTION: KTSL2 0x1404120f0
template <>
BusMonitorBase<RmsMeterData>::BusMonitorBase(const MeterBusDesc* desc)
    : m_desc(*desc)
    , m_writePtr(NULL)
    , m_readyPtr(NULL)
    , m_freePtr(NULL)
{
    for (uint32_t i = 0; i < 2; ++i) {
        m_buf[i].Reset();
    }
    m_writePtr = &m_buf[0];
    m_freePtr = &m_buf[1];
}

template <>
__forceinline BusMonitorBase<LoudnessMeterData>::BusMonitorBase(const MeterBusDesc* desc)
    : m_desc(*desc)
    , m_writePtr(NULL)
    , m_readyPtr(NULL)
    , m_freePtr(NULL)
{
    for (uint32_t i = 0; i < 2; ++i) {
        m_buf[i].Reset();
    }
    m_writePtr = &m_buf[0];
    m_freePtr = &m_buf[1];
}

// FUNCTION: KTSL2 0x1404121a0
LoudnessMonitor::LoudnessMonitor(const MeterBusDesc* desc)
    : BusMonitorBase<LoudnessMeterData>(desc)
{
}

// FUNCTION: KTSL2 0x140412230
MixerExtension::MixerExtension()
    : m_field00(0)
    , m_allocBuf(NULL)
    , m_syncEvent(true, true, L"MExtSync")
    , m_rmsCount(0)
    , m_rmsMonitors(NULL)
    , m_loudnessCount(0)
    , m_loudnessMonitors(NULL)
    , m_levelCount(0)
    , m_levelMonitors(NULL)
    , m_activeCb(&m_cbSlots[0])
    , m_freeCb(&m_cbSlots[1])
    , m_enumerator(NULL)
    , m_notify()
    , m_flag90(false)
    , m_deviceLost(false)
{
}

// FUNCTION: KTSL2 0x140412300
LevelMonitor::LevelMonitor(const MeterBusDesc* desc, void* captureBuf, uint32_t slotSize, AudioEngineContext* ctx)
    : BusMonitorBase<LevelMeterData>(desc)
    , m_ctx(ctx)
    , m_freeCount(0)
    , m_readIdx(0)
    , m_writeIdx(0)
    , m_dropCount(0)
{
    m_slotBufSize = (captureBuf != NULL) ? slotSize : 0;
    if (m_slotBufSize != 0) {
        uint8_t* p = static_cast<uint8_t*>(captureBuf);
        for (int i = 0; i < 8; ++i) {
            m_slotPtr[i] = p;
            p += slotSize;
        }
        m_freeCount = 8;
    } else {
        memset(m_slotPtr, 0, sizeof(m_slotPtr));
    }
    memset(m_slotBytes, 0, sizeof(m_slotBytes) + sizeof(m_slotSamples) + sizeof(m_slotDrop));
}

// FUNCTION: KTSL2 0x140412460
RmsMonitor::RmsMonitor(const MeterBusDesc* desc, void* captureBuf, uint32_t slotSize, AudioEngineContext* ctx)
    : BusMonitorBase<RmsMeterData>(desc)
    , m_ctx(ctx)
    , m_freeCount(0)
    , m_readIdx(0)
    , m_writeIdx(0)
    , m_dropCount(0)
{
    m_slotBufSize = (captureBuf != NULL) ? slotSize : 0;
    if (m_slotBufSize != 0) {
        uint8_t* p = static_cast<uint8_t*>(captureBuf);
        for (int i = 0; i < 8; ++i) {
            m_slotPtr[i] = p;
            p += slotSize;
        }
        m_freeCount = 8;
    } else {
        memset(m_slotPtr, 0, sizeof(m_slotPtr));
    }

    memset(m_slotBytes, 0, sizeof(m_slotBytes) + sizeof(m_slotSamples) + sizeof(m_slotDrop));
}

// FUNCTION: KTSL2 0x1404126d0
void MixerCallbackSlot::Clear() {
    func = NULL;
    userData = NULL;
}

// --- BusEffectControllerBase & BusEffectControllerT<T> ---

static inline int32_t EffectCtrl_StopImpl(BusEffectControllerBase* base, volatile bool& inFlight, bool& stopping, bool immediate) {
    switch (base->m_state) {
    case 0:
        base->m_state = 2;
        break;
    case 1:
        if (!immediate && inFlight) {
            stopping = true;
        } else {
            base->m_state = 2;
        }
        break;
    default:
        break;
    }
    return base->m_state;
}

// FUNCTION: KTSL2 0x140412be0
template <>
int32_t BusEffectControllerT<EffectParam20A>::Stop(bool immediate) {
    return EffectCtrl_StopImpl(this, m_inFlight, m_stopping, immediate);
}
// FUNCTION: KTSL2 0x140412c20
template <>
int32_t BusEffectControllerT<EffectParam20B>::Stop(bool immediate) {
    return EffectCtrl_StopImpl(this, m_inFlight, m_stopping, immediate);
}
// FUNCTION: KTSL2 0x140412c60
template <>
int32_t BusEffectControllerT<EffectParam08>::Stop(bool immediate) {
    return EffectCtrl_StopImpl(this, m_inFlight, m_stopping, immediate);
}
// FUNCTION: KTSL2 0x140412ca0
template <>
int32_t BusEffectControllerT<EffectParam40A>::Stop(bool immediate) {
    return EffectCtrl_StopImpl(this, m_inFlight, m_stopping, immediate);
}
// FUNCTION: KTSL2 0x140412ce0
template <>
int32_t BusEffectControllerT<EffectParam2C>::Stop(bool immediate) {
    return EffectCtrl_StopImpl(this, m_inFlight, m_stopping, immediate);
}
// FUNCTION: KTSL2 0x140412d20
template <>
int32_t BusEffectControllerT<EffectParam40B>::Stop(bool immediate) {
    return EffectCtrl_StopImpl(this, m_inFlight, m_stopping, immediate);
}

// FUNCTION: KTSL2 0x140412d60
template <> int32_t BusEffectControllerT<EffectParam20A>::Start() { m_state = 1; return 1; }
// FUNCTION: KTSL2 0x140412d70
template <> int32_t BusEffectControllerT<EffectParam20B>::Start() { m_state = 1; return 1; }
// FUNCTION: KTSL2 0x140412d80
template <> int32_t BusEffectControllerT<EffectParam08>::Start()  { m_state = 1; return 1; }
// FUNCTION: KTSL2 0x140412d90
template <> int32_t BusEffectControllerT<EffectParam40A>::Start() { m_state = 1; return 1; }
// FUNCTION: KTSL2 0x140412da0
template <> int32_t BusEffectControllerT<EffectParam2C>::Start()  { m_state = 1; return 1; }
// FUNCTION: KTSL2 0x140412db0
template <> int32_t BusEffectControllerT<EffectParam40B>::Start() { m_state = 1; return 1; }

// FUNCTION: KTSL2 0x140412dc0
int32_t BusEffectControllerBase::PostMix() {
    uint8_t f = m_committedFlags;
    if ((f & 1) != 0) {
        m_activeFlags |= 1;
    } else if ((f & 2) != 0) {
        m_activeFlags &= static_cast<uint8_t>(~1);
    }
    return 0;
}

// FUNCTION: KTSL2 0x140412de0
int32_t AudioEngineContext::QueryBusActivityMask(uint32_t queryMask, uint32_t* outMask) {
    uint32_t result = 0;
    for (uint32_t i = 0; i < m_busCount; ++i) {
        uint32_t bit = 1u << i;
        if ((queryMask & bit) != 0) {
            IBusNode* bus = NULL;
            m_mixer->GetBus(i, &bus);
            BusActivityProp prop;
            prop.id = 0x8003;
            prop.size = sizeof(BusActivityProp);
            prop.next = NULL;
            prop.reserved10 = 0;
            prop.active = false;
            if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&prop) == 0 && prop.active) {
                result |= bit;
            }
        }
    }
    if (outMask != NULL) {
        *outMask = result;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140412f00
int32_t BusEffectControllerBase::PreMix() {
    uint8_t f = m_pendingFlags;
    if ((f & 1) != 0) {
        m_committedFlags = static_cast<uint8_t>((m_committedFlags & ~2) | 1);
    } else if ((f & 2) != 0) {
        m_committedFlags = static_cast<uint8_t>((m_committedFlags & ~1) | 2);
    }
    return 0;
}

// FUNCTION: KTSL2 0x140412f30
int32_t AudioEngineContext::CreateBusEffectController(
    BusEffectOwner* owner,
    uint32_t busSlot,
    float fadeSec,
    void* buf,
    BusEffectControllerBase** outCtrl)
{
    if (outCtrl == NULL) {
        return -4;
    }
    uint32_t hash = owner->data->spec->effectHash;
    switch (hash) {
    case 0x0be05866: {
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
        EffectCtrl0* obj = new (aligned) EffectCtrl0(owner, busSlot, static_cast<uint32_t>(static_cast<float>(m_sampleRate) * fadeSec));
        *outCtrl = obj;
        return static_cast<int32_t>((reinterpret_cast<uint8_t*>(obj) + sizeof(EffectCtrl0)) - static_cast<uint8_t*>(buf));
    }
    case 0xa6a39905: {
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
        EffectCtrl1* obj = new (aligned) EffectCtrl1(owner, busSlot, static_cast<uint32_t>(static_cast<float>(m_sampleRate) * fadeSec));
        *outCtrl = obj;
        return static_cast<int32_t>((reinterpret_cast<uint8_t*>(obj) + sizeof(EffectCtrl1)) - static_cast<uint8_t*>(buf));
    }
    case 0xc28a0b3e: {
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
        EffectCtrl2* obj = new (aligned) EffectCtrl2(owner, busSlot, static_cast<uint32_t>(static_cast<float>(m_sampleRate) * fadeSec));
        *outCtrl = obj;
        return static_cast<int32_t>((reinterpret_cast<uint8_t*>(obj) + sizeof(EffectCtrl2)) - static_cast<uint8_t*>(buf));
    }
    case 0x5634f60e: {
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
        EffectCtrl3* obj = new (aligned) EffectCtrl3(owner, busSlot, static_cast<uint32_t>(static_cast<float>(m_sampleRate) * fadeSec));
        *outCtrl = obj;
        return static_cast<int32_t>((reinterpret_cast<uint8_t*>(obj) + sizeof(EffectCtrl3)) - static_cast<uint8_t*>(buf));
    }
    case 0x30471be3:
    case 0x5ea216d1: {
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
        EffectCtrl4* obj = new (aligned) EffectCtrl4(owner, busSlot, static_cast<uint32_t>(static_cast<float>(m_sampleRate) * fadeSec));
        *outCtrl = obj;
        return static_cast<int32_t>((reinterpret_cast<uint8_t*>(obj) + sizeof(EffectCtrl4)) - static_cast<uint8_t*>(buf));
    }
    case 0xd31c2a3a: {
        void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
        EffectCtrl5* obj = new (aligned) EffectCtrl5(owner, busSlot, static_cast<uint32_t>(static_cast<float>(m_sampleRate) * fadeSec));
        *outCtrl = obj;
        return static_cast<int32_t>((reinterpret_cast<uint8_t*>(obj) + sizeof(EffectCtrl5)) - static_cast<uint8_t*>(buf));
    }
    default:
        return -54;
    }
}

// Forward declarations for static/internal KTSR helpers
static const KtsrHeader* ValidateKtsrHeader(const void* data, uint32_t size);
__declspec(noinline) const KtsrChunkHeader* FindKtsrChunk(const KtsrHeader* hdr, uint32_t tag, const KtsrChunkHeader* after);
static void InvokeMixerCallbackThunk(void* unused1, uint32_t busIdx, float* buf, uint32_t channels, uint32_t frames, const void* params, AudioEngineContext* ctx);

// FUNCTION: KTSL2 0x1404133f0
int32_t AudioEngineContext::ParseKtsrConfigA(const void* data, uint32_t size, StreamConfigOutA* out) {
    if (data == NULL || size < 0x40) {
        return -1;
    }
    const KtsrHeader* hdr = ValidateKtsrHeader(data, size);
    if (hdr == NULL) {
        return -52;
    }
    const KtsrMixerChunk* chunk = reinterpret_cast<const KtsrMixerChunk*>(FindKtsrChunk(hdr, 0xe0736214, NULL));
    if (chunk == NULL || chunk->field14 == 0) {
        return -52;
    }
    memcpy(out, &g_defaultStreamConfigA, sizeof(StreamConfigOutA));
    out->f10 = chunk->field18;
    out->f14 = 1;
    out->f18 = chunk->field14;
    out->f1c = chunk->field1c;
    out->f20 = 0x1000;
    return 0;
}

// FUNCTION: KTSL2 0x1404134d0
int32_t AudioEngineContext::CreateVoiceOnBus(
    void** outVoice,
    const void* wfx,
    uint32_t flags,
    float maxFreqRatio,
    void* callback,
    uint32_t busId)
{
    BusRoutingInfo* routing = static_cast<BusRoutingInfo*>(Engine_FindBusRouting(m_routingMgr, busId, m_routingInfo));
    if (routing == NULL) {
        return static_cast<int32_t>(0x80004005);
    }
    return m_mixer->CreateSourceVoice(
        outVoice,
        wfx,
        flags,
        maxFreqRatio,
        callback,
        routing->desc->sendCount,
        routing->busIndices,
        routing->busChannels);
}

// FUNCTION: KTSL2 0x1404135c0
int32_t AudioEngineContext::GetStreamBufferInfo(
    void* a2,
    void* a3,
    const StreamConfigIn* inCfg,
    void* a5,
    uint32_t* outInfo,
    uint32_t* outMemSize)
{
    (void)a2;
    (void)a3;
    struct Pair8 { uint32_t a; uint32_t b; };
    Pair8 tmp;
    tmp.a = Bank_GetStreamInfoBase(a5);
    tmp.b = 0;
    *reinterpret_cast<double*>(outInfo) = *reinterpret_cast<const double*>(&tmp);
    outInfo[2] = 0x10000;
    if (outMemSize != NULL) {
        *outMemSize = inCfg->f50 * inCfg->f4c * 0x17800;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140413630
int32_t AudioEngineContext::ParseKtsrConfigB(
    const void* data,
    uint32_t size,
    const StreamConfigIn* inCfg,
    StreamConfigOutA* out)
{
    if (data == NULL || size < 0x40) {
        return -1;
    }
    const KtsrHeader* hdr = ValidateKtsrHeader(data, size);
    if (hdr == NULL) {
        return -52;
    }
    const KtsrMixerChunk* chunk = reinterpret_cast<const KtsrMixerChunk*>(FindKtsrChunk(hdr, 0xe0736214, NULL));
    if (chunk == NULL || chunk->field14 == 0) {
        return -52;
    }
    memcpy(out, &g_defaultStreamConfigB, sizeof(StreamConfigOutA));
    out->f10 = inCfg->f48;
    out->f14 = inCfg->f4c;
    out->f18 = inCfg->f50;
    out->f1c = chunk->field14;
    out->f20 = chunk->field38;
    out->f24 = 3;
    return 0;
}

// FUNCTION: KTSL2 0x140413720
int32_t AudioEngineContext::ParseKtsrMixerConfig(const void* data, uint32_t size, MixerConfig* outCfg) {
    if (data == NULL || size < 0x40) {
        return -1;
    }
    const KtsrHeader* hdr = ValidateKtsrHeader(data, size);
    if (hdr == NULL) {
        return -52;
    }
    BusConfig* busBuf = outCfg->buses;
    *outCfg = *Bank_GetDefaultMixerConfig();
    outCfg->busCount = 0;

    const uint8_t* end = static_cast<const uint8_t*>(data) + size;
    const KtsrChunkHeader* cur = reinterpret_cast<const KtsrChunkHeader*>(hdr + 1);
    const KtsrMixerChunk* mixerChunk = NULL;
    const KtsrStreamChunk* streamChunk = NULL;

    while (reinterpret_cast<const uint8_t*>(cur) + 8 < end) {
        if (cur->tag == 0) {
            break;
        }
        switch (cur->tag) {
        case 0x1326cfa5u:
            if (cur->size < 0x0c) {
                return -53;
            }
            streamChunk = reinterpret_cast<const KtsrStreamChunk*>(cur);
            break;
        case 0xe0736214u:
            if (cur->size < 0x60) {
                return -53;
            }
            mixerChunk = reinterpret_cast<const KtsrMixerChunk*>(cur);
            break;
        default:
            break;
        }
        cur = reinterpret_cast<const KtsrChunkHeader*>(reinterpret_cast<const uint8_t*>(cur) + cur->size);
    }

    if (mixerChunk == NULL || streamChunk == NULL || mixerChunk->busCount == 0) {
        return -52;
    }

    for (uint32_t i = 0; i < mixerChunk->busCount; ++i) {
        const uint32_t* offs = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(mixerChunk) + mixerChunk->busTableOffset);
        const KtsrBusEntry* entry = reinterpret_cast<const KtsrBusEntry*>(reinterpret_cast<const uint8_t*>(mixerChunk) + offs[i]);
        busBuf[i] = entry->cfg;
        uint32_t type = entry->cfg.type;
        if (type == 7) {
            if ((m_flags & 0x5000) != 0 && entry->cfg.subType == 0) {
                busBuf[i].subType = 1;
            }
        } else if (type == 0) {
            if ((m_flags & 0x4000) != 0) {
                uint32_t st = entry->cfg.subType;
                if (st == 0) {
                    busBuf[i].subType = 1;
                } else if (st == 2) {
                    busBuf[i].subType = 3;
                } else if (st == 6) {
                    busBuf[i].subType = 7;
                }
            }
        } else if (type == 2) {
            if ((m_flags & 0x4000) != 0) {
                uint32_t st = entry->cfg.subType;
                if (st == 0) {
                    busBuf[i].subType = 1;
                } else if (st == 2) {
                    busBuf[i].subType = 3;
                } else if (st == 4) {
                    busBuf[i].subType = 5;
                } else if (st == 6) {
                    busBuf[i].subType = 7;
                } else if (st == 8) {
                    busBuf[i].subType = 9;
                } else if (st == 10) {
                    busBuf[i].subType = 11;
                }
            }
        } else if (type == 5) {
            if ((m_flags & 0x4000) != 0) {
                uint32_t st = entry->cfg.subType;
                if (st == 0) {
                    busBuf[i].subType = 1;
                } else if (st == 2) {
                    busBuf[i].subType = 3;
                } else if (st == 4) {
                    busBuf[i].subType = 5;
                } else if (st == 6) {
                    busBuf[i].subType = 7;
                } else if (st == 8) {
                    busBuf[i].subType = 9;
                } else if (st == 10) {
                    busBuf[i].subType = 11;
                }
            }
        } else if (type == 6) {
            if ((m_flags & 0x4000) != 0) {
                uint32_t st = entry->cfg.subType;
                if (st == 0) {
                    busBuf[i].subType = 1;
                } else if (st == 2) {
                    busBuf[i].subType = 3;
                }
            }
        }
    }

    outCfg->buses = busBuf;
    outCfg->busCount = mixerChunk->busCount;
    outCfg->channelCount = mixerChunk->channelCount;
    outCfg->field38 = reinterpret_cast<void*>(&InvokeMixerCallbackThunk);
    outCfg->mixerCount = 1;
    outCfg->field40 = this;
    *reinterpret_cast<uint32_t*>(outCfg->pad_24 + 0x08) = streamChunk->field08;
    if ((m_flags & 0x2000) != 0) {
        outCfg->flags |= 0x20000;
    }
    *reinterpret_cast<float*>(outCfg->pad_24 + 0x0c) = ((m_flags & 0x8000) != 0) ? 1.0f : 0.0f;
    return 0;
}

// FUNCTION: KTSL2 0x140413b40
int32_t AudioEngineContext::DestroyVoiceBridge(void* voice, void* arg) {
    return Bank_DestroyVoiceInternal(voice, arg);
}

// FUNCTION: KTSL2 0x140413b70
template <> int32_t BusEffectControllerT<EffectParam20A>::Cleanup() { return 0; }
// FUNCTION: KTSL2 0x140413b80
template <> int32_t BusEffectControllerT<EffectParam20B>::Cleanup() { return 0; }
// FUNCTION: KTSL2 0x140413b90
template <> int32_t BusEffectControllerT<EffectParam08>::Cleanup()  { return 0; }
// FUNCTION: KTSL2 0x140413ba0
template <> int32_t BusEffectControllerT<EffectParam40A>::Cleanup() { return 0; }
// FUNCTION: KTSL2 0x140413bb0
template <> int32_t BusEffectControllerT<EffectParam2C>::Cleanup()  { return 0; }
// FUNCTION: KTSL2 0x140413bc0
template <> int32_t BusEffectControllerT<EffectParam40B>::Cleanup() { return 0; }

// FUNCTION: KTSL2 0x140413bd0
int32_t MixerExtension::Term(AudioEngineContext* ctx) {
    for (uint32_t i = 0; i < m_rmsCount; ++i) {
        m_rmsMonitors[i].~RmsMonitor();
    }
    m_rmsCount = 0;
    m_rmsMonitors = NULL;

    for (uint32_t i = 0; i < m_loudnessCount; ++i) {
        m_loudnessMonitors[i].~LoudnessMonitor();
    }
    m_loudnessCount = 0;
    m_loudnessMonitors = NULL;

    for (uint32_t i = 0; i < m_levelCount; ++i) {
        m_levelMonitors[i].~LevelMonitor();
    }
    m_levelCount = 0;
    m_levelMonitors = NULL;

    if (m_allocBuf != NULL) {
        Engine_Free(ctx, m_allocBuf);
        m_allocBuf = NULL;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140413cf0
template <> int32_t BusEffectControllerT<EffectParam20A>::UpdateState() { int32_t st = m_state; if (st == 0 || st == 1) m_elapsedSamples = m_totalSamples; return st; }
// FUNCTION: KTSL2 0x140413d10
template <> int32_t BusEffectControllerT<EffectParam20B>::UpdateState() { int32_t st = m_state; if (st == 0 || st == 1) m_elapsedSamples = m_totalSamples; return st; }
// FUNCTION: KTSL2 0x140413d30
template <> int32_t BusEffectControllerT<EffectParam08>::UpdateState()  { int32_t st = m_state; if (st == 0 || st == 1) m_elapsedSamples = m_totalSamples; return st; }
// FUNCTION: KTSL2 0x140413d50
template <> int32_t BusEffectControllerT<EffectParam40A>::UpdateState() { int32_t st = m_state; if (st == 0 || st == 1) m_elapsedSamples = m_totalSamples; return st; }
// FUNCTION: KTSL2 0x140413d70
template <> int32_t BusEffectControllerT<EffectParam2C>::UpdateState()  { int32_t st = m_state; if (st == 0 || st == 1) m_elapsedSamples = m_totalSamples; return st; }
// FUNCTION: KTSL2 0x140413d90
template <> int32_t BusEffectControllerT<EffectParam40B>::UpdateState() { int32_t st = m_state; if (st == 0 || st == 1) m_elapsedSamples = m_totalSamples; return st; }

// FUNCTION: KTSL2 0x140413db0
void LevelMonitor::FlushCapture(MeterCallback* cb) {
    if (m_slotBufSize <= 0) {
        return;
    }
    while (m_freeCount < 8) {
        uint32_t flags = (m_slotDrop[m_readIdx] > 0) ? 0x1008u : 8u;
        cb->OnCapture(m_desc.busId, flags, m_slotBytes[m_readIdx], m_slotSamples[m_readIdx], m_slotPtr[m_readIdx]);
        m_readIdx = (m_readIdx + 1) % 8;
        _InterlockedIncrement(&m_freeCount);
    }
}

// FUNCTION: KTSL2 0x140413ed0
void RmsMonitor::FlushCapture(MeterCallback* cb) {
    if (m_slotBufSize <= 0) {
        return;
    }
    while (m_freeCount < 8) {
        uint32_t flags = (m_slotDrop[m_readIdx] > 0) ? 0x1008u : 8u;
        cb->OnCapture(m_desc.busId, flags, m_slotBytes[m_readIdx], m_slotSamples[m_readIdx], m_slotPtr[m_readIdx]);
        m_readIdx = (m_readIdx + 1) % 8;
        _InterlockedIncrement(&m_freeCount);
    }
}

// FUNCTION: KTSL2 0x140413ff0
uint32_t GetLevelCaptureSlotSize() {
    return GetMaxBlockFrames(48000) * 32;
}

// FUNCTION: KTSL2 0x140414010
uint32_t GetRmsCaptureSlotSize() {
    return GetMaxBlockFrames(48000) * 32;
}

// FUNCTION: KTSL2 0x140414030
int32_t ExtStub_ReturnZeroA() {
    return 0;
}

// FUNCTION: KTSL2 0x140414040
static const KtsrHeader* ValidateKtsrHeader(const void* data, uint32_t size) {
    const KtsrHeader* hdr = static_cast<const KtsrHeader*>(data);
    if (hdr->magic[0] == 'K' &&
        hdr->magic[1] == 'T' &&
        hdr->magic[2] == 'S' &&
        hdr->magic[3] == 'R' &&
        hdr->version == 1 &&
        hdr->typeId == 0x9ee638c6 &&
        Ktsr_IsPlatformSupported(Ktsr_ValidatePlatformId(reinterpret_cast<const uint8_t*>(hdr))))
    {
        return (hdr->fileSize > size) ? NULL : hdr;
    }
    return NULL;
}

template <typename ParamT>
static inline void EffectCtrl_InitCallbackImpl(BusEffectControllerT<ParamT>* self, AudioMixer* mixer) {
    uint8_t busIdx = self->m_owner->data->busIndices[self->m_busSlot];
    IBusNode* bus = NULL;
    if (mixer->GetBus(busIdx, &bus) != 0) {
        self->m_error = true;
        self->m_inFlight = false;
        return;
    }
    if (self->ReadBusParam(bus, &self->m_startParam) != 0) {
        self->m_error = true;
        self->m_inFlight = false;
        return;
    }
    self->m_initialized = true;
    self->m_inFlight = false;
}

// FUNCTION: KTSL2 0x1404140d0
template <> void BusEffectControllerT<EffectParam20A>::InitCallback(void* self, AudioMixer* mixer) { EffectCtrl_InitCallbackImpl(static_cast<BusEffectControllerT<EffectParam20A>*>(self), mixer); }
// FUNCTION: KTSL2 0x140414160
template <> void BusEffectControllerT<EffectParam20B>::InitCallback(void* self, AudioMixer* mixer) { EffectCtrl_InitCallbackImpl(static_cast<BusEffectControllerT<EffectParam20B>*>(self), mixer); }
// FUNCTION: KTSL2 0x1404141f0
template <> void BusEffectControllerT<EffectParam08>::InitCallback(void* self, AudioMixer* mixer)  { EffectCtrl_InitCallbackImpl(static_cast<BusEffectControllerT<EffectParam08>*>(self), mixer); }
// FUNCTION: KTSL2 0x140414280
template <> void BusEffectControllerT<EffectParam40A>::InitCallback(void* self, AudioMixer* mixer) { EffectCtrl_InitCallbackImpl(static_cast<BusEffectControllerT<EffectParam40A>*>(self), mixer); }
// FUNCTION: KTSL2 0x140414310
template <> void BusEffectControllerT<EffectParam2C>::InitCallback(void* self, AudioMixer* mixer)  { EffectCtrl_InitCallbackImpl(static_cast<BusEffectControllerT<EffectParam2C>*>(self), mixer); }
// FUNCTION: KTSL2 0x1404143a0
template <> void BusEffectControllerT<EffectParam40B>::InitCallback(void* self, AudioMixer* mixer) { EffectCtrl_InitCallbackImpl(static_cast<BusEffectControllerT<EffectParam40B>*>(self), mixer); }

// FUNCTION: KTSL2 0x140414430
int32_t BusEffectControllerBase::GetState() {
    return m_state;
}

// FUNCTION: KTSL2 0x140414440
int32_t ExtStub_ReturnZeroB() {
    return 0;
}

// FUNCTION: KTSL2 0x140414450
IUnknown* AudioEngineContext::GetXAudio2Locked() {
    ScopedLock lock(m_lock);
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng != NULL) {
        IUnknown* xa2 = static_cast<IUnknown*>(eng->m_xaudio2);
        if (xa2 != NULL) {
            xa2->AddRef();
        }
        return static_cast<IUnknown*>(eng->m_xaudio2);
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1404144e0
IUnknown* AudioEngineContext::GetXAudio2UnlockedA() {
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng != NULL) {
        IUnknown* xa2 = static_cast<IUnknown*>(eng->m_xaudio2);
        if (xa2 != NULL) {
            xa2->AddRef();
        }
        return static_cast<IUnknown*>(eng->m_xaudio2);
    }
    return NULL;
}

// FUNCTION: KTSL2 0x140414530
IUnknown* AudioEngineContext::GetXAudio2UnlockedB() {
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng != NULL) {
        IUnknown* xa2 = static_cast<IUnknown*>(eng->m_xaudio2);
        if (xa2 != NULL) {
            xa2->AddRef();
        }
        return static_cast<IUnknown*>(eng->m_xaudio2);
    }
    return NULL;
}

// FUNCTION: KTSL2 0x140414580
uint32_t AudioEngineContext::GetChannelMask() {
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng != NULL) {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(eng) + 0x5a8);
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404145b0
int32_t AudioEngineContext::GetDeviceStatusLocked() {
    ScopedLock lock(m_lock);
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng == NULL) {
        return 3;
    }
    if (eng->m_deviceInvalid != 0) {
        return 1;
    }
    if (!XAudioEngine_IsDeviceValid(eng) || m_ext->m_flag90) {
        return 2;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140414670
int32_t AudioEngineContext::GetDeviceStatusUnlockedA() {
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng == NULL) {
        return 3;
    }
    if (eng->m_deviceInvalid != 0) {
        return 1;
    }
    return m_ext->m_flag90 ? 2 : 0;
}

// FUNCTION: KTSL2 0x1404146e0
int32_t AudioEngineContext::GetDeviceStatusUnlockedB() {
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng == NULL) {
        return 3;
    }
    if (eng->m_deviceInvalid != 0) {
        return 1;
    }
    return m_ext->m_flag90 ? 2 : 0;
}

// FUNCTION: KTSL2 0x140414750
int32_t MixerExtension::Init(AudioEngineContext* ctx, const void* ktsrData, uint32_t ktsrSize) {
    m_flag90 = false;
    m_deviceLost = false;
    if (m_enumerator == NULL) {
        HRESULT hr = CoCreateInstance(
            kCLSID_MMDeviceEnumerator,
            NULL,
            CLSCTX_INPROC_SERVER,
            kIID_IMMDeviceEnumerator,
            reinterpret_cast<void**>(&m_enumerator));
        if (SUCCEEDED(hr)) {
            m_enumerator->RegisterEndpointNotificationCallback(&m_notify);
        }
    }
    _InterlockedExchange(&m_notify.m_deviceChanged, 0);

    if (ktsrData == NULL && ktsrSize >= 0x40) {
        return 0;
    }
    const KtsrHeader* hdr = ValidateKtsrHeader(ktsrData, ktsrSize);
    if (hdr == NULL) {
        return 0;
    }
    const KtsrMixerChunk* chunk = reinterpret_cast<const KtsrMixerChunk*>(FindKtsrChunk(hdr, 0xe0736214, NULL));
    if (chunk == NULL || chunk->size < 0x60) {
        return 0;
    }

    switch (chunk->channelCount) {
    case 2:
    case 4:
        Dsp_SetSpeakerMode(ctx->m_dspObj, 0);
        break;
    case 6:
        Dsp_SetSpeakerMode(ctx->m_dspObj, 1);
        break;
    case 8:
        Dsp_SetSpeakerMode(ctx->m_dspObj, 2);
        break;
    default:
        break;
    }

    uint32_t rmsNoCapCount = 0;
    uint32_t rmsCapCount = 0;
    uint32_t loudnessCount = 0;
    uint32_t levelCount = 0;

    if (chunk->busCount != 0) {
        const uint32_t* offs = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(chunk) + chunk->busTableOffset);
        for (uint32_t i = 0; i < chunk->busCount; ++i) {
            const KtsrBusEntry* entry = reinterpret_cast<const KtsrBusEntry*>(reinterpret_cast<const uint8_t*>(chunk) + offs[i]);
            uint32_t type = entry->cfg.type;
            if (type == 0) {
                uint32_t st = entry->cfg.subType;
                if (st == 4 || st == 5) {
                    ++rmsCapCount;
                } else if ((ctx->m_flags & 0x4000) != 0) {
                    ++rmsNoCapCount;
                } else if (st == 1 || st == 3 || st == 7) {
                    ++rmsNoCapCount;
                }
            } else if (type == 6 && ((ctx->m_flags & 0x4000) != 0 || entry->cfg.subType == 1 || entry->cfg.subType == 3)) {
                ++loudnessCount;
            } else if (type == 2 && ((ctx->m_flags & 0x4000) != 0 ||
                                     entry->cfg.subType == 1 || entry->cfg.subType == 3 || entry->cfg.subType == 5 ||
                                     entry->cfg.subType == 7 || entry->cfg.subType == 9 || entry->cfg.subType == 11)) {
                ++loudnessCount;
            } else if (type == 5 && ((ctx->m_flags & 0x4000) != 0 ||
                                     entry->cfg.subType == 1 || entry->cfg.subType == 3 || entry->cfg.subType == 5 ||
                                     entry->cfg.subType == 7 || entry->cfg.subType == 9 || entry->cfg.subType == 11)) {
                ++loudnessCount;
            } else if (type == 7 && ((ctx->m_flags & 0x5000) != 0 || entry->cfg.subType == 1)) {
                ++levelCount;
            }

        }
    }

    uint32_t rmsCapStride = (rmsCapCount != 0) ? (GetMaxBlockFrames(48000) * 256 + 4) : 0;
    uint32_t levelCapStride = ((ctx->m_flags & 0x2000) != 0) ? (GetMaxBlockFrames(48000) * 256 + 4) : 0;

    uint32_t totalRms = rmsCapCount + rmsNoCapCount;
    size_t szRms = (totalRms != 0) ? (totalRms * sizeof(RmsMonitor) + 8) : 0;
    uint32_t szRmsCap = (rmsCapCount != 0) ? (rmsCapStride * rmsCapCount) : 0;
    size_t szLoud = (loudnessCount != 0) ? (loudnessCount * sizeof(LoudnessMonitor) + 8) : 0;
    size_t szLevel = (levelCount != 0) ? ((levelCapStride + sizeof(LevelMonitor)) * levelCount + 8) : 0;

    uint32_t totalSize = static_cast<uint32_t>(szLoud + szRms + szLevel + szRmsCap);
    if (totalSize == 0) {
        return 0;
    }

    int32_t err = 0;
    void* mem = Engine_Alloc(ctx, totalSize, 8, true, &err);
    m_allocBuf = mem;
    if (mem == NULL) {
        return err;
    }

    uint8_t* ptr = static_cast<uint8_t*>(mem);
    if (totalRms != 0) {
        uint8_t* aligned = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(ptr) + 7) & ~static_cast<uintptr_t>(7));
        m_rmsMonitors = reinterpret_cast<RmsMonitor*>(aligned);
        ptr = aligned + static_cast<size_t>(rmsCapCount + rmsNoCapCount) * sizeof(RmsMonitor);
    }
    if (loudnessCount != 0) {
        uint8_t* aligned = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(ptr) + 7) & ~static_cast<uintptr_t>(7));
        m_loudnessMonitors = reinterpret_cast<LoudnessMonitor*>(aligned);
        ptr = aligned + static_cast<size_t>(loudnessCount) * sizeof(LoudnessMonitor);
    }
    if (levelCount != 0) {
        uint8_t* aligned = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(ptr) + 7) & ~static_cast<uintptr_t>(7));
        m_levelMonitors = reinterpret_cast<LevelMonitor*>(aligned);
        ptr = aligned + static_cast<size_t>(levelCount) * sizeof(LevelMonitor);
    }

    for (uint32_t i = 0; i < chunk->busCount; ++i) {
        const uint32_t* offs = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(chunk) + chunk->busTableOffset);
        const KtsrBusEntry* entry = reinterpret_cast<const KtsrBusEntry*>(reinterpret_cast<const uint8_t*>(chunk) + offs[i]);
        uint32_t type = entry->cfg.type;
        if (type == 0) {
            uint32_t st = entry->cfg.subType;
            if (st == 4 || st == 5) {
                MeterBusDesc desc;
                desc.busIdx = i;
                desc.busId = entry->id;
                desc.channelCount = chunk->channelCount;
                uint8_t* capAligned = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(ptr) + 3) & ~static_cast<uintptr_t>(3));
                uint32_t slotSz = GetMaxBlockFrames(48000) * 32;
                RmsMonitor* dst = &m_rmsMonitors[m_rmsCount++];
                new (dst) RmsMonitor(&desc, capAligned, slotSz, ctx);
                ptr = capAligned + slotSz * 8;
            } else if ((ctx->m_flags & 0x4000) != 0 || st == 1 || st == 3 || st == 7) {
                MeterBusDesc desc;
                desc.busIdx = i;
                desc.busId = entry->id;
                desc.channelCount = chunk->channelCount;
                RmsMonitor* dst = &m_rmsMonitors[m_rmsCount++];
                new (dst) RmsMonitor(&desc, NULL, 0, ctx);
            }
        } else if (type == 6) {
            if ((ctx->m_flags & 0x4000) != 0 || entry->cfg.subType == 1 || entry->cfg.subType == 3) {
                MeterBusDesc desc;
                desc.busIdx = i;
                desc.busId = entry->id;
                desc.channelCount = chunk->channelCount;
                LoudnessMonitor* dst = &m_loudnessMonitors[m_loudnessCount++];
                new (dst) LoudnessMonitor(&desc);
            }
        } else if (type == 2) {
            if ((ctx->m_flags & 0x4000) != 0 ||
                entry->cfg.subType == 1 || entry->cfg.subType == 3 || entry->cfg.subType == 5 ||
                entry->cfg.subType == 7 || entry->cfg.subType == 9 || entry->cfg.subType == 11)
            {
                MeterBusDesc desc;
                desc.busIdx = i;
                desc.busId = entry->id;
                desc.channelCount = chunk->channelCount;
                LoudnessMonitor* dst = &m_loudnessMonitors[m_loudnessCount++];
                new (dst) LoudnessMonitor(&desc);
            }
        } else if (type == 5) {
            if ((ctx->m_flags & 0x4000) != 0 ||
                entry->cfg.subType == 1 || entry->cfg.subType == 3 || entry->cfg.subType == 5 ||
                entry->cfg.subType == 7 || entry->cfg.subType == 9 || entry->cfg.subType == 11)
            {
                MeterBusDesc desc;
                desc.busIdx = i;
                desc.busId = entry->id;
                desc.channelCount = chunk->channelCount;
                LoudnessMonitor* dst = &m_loudnessMonitors[m_loudnessCount++];
                new (dst) LoudnessMonitor(&desc);
            }
        } else if (type == 7) {
            if ((ctx->m_flags & 0x5000) != 0 || entry->cfg.subType == 1) {
                MeterBusDesc desc;
                desc.busIdx = i;
                desc.busId = entry->id;
                desc.channelCount = chunk->channelCount;
                if ((ctx->m_flags & 0x2000) != 0) {
                    uint8_t* capAligned = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(ptr) + 3) & ~static_cast<uintptr_t>(3));
                    uint32_t slotSz = GetMaxBlockFrames(48000) * 32;
                    LevelMonitor* dst = &m_levelMonitors[m_levelCount++];
                    new (dst) LevelMonitor(&desc, capAligned, slotSz, ctx);
                    ptr = capAligned + slotSz * 8;
                } else {
                    LevelMonitor* dst = &m_levelMonitors[m_levelCount++];
                    new (dst) LevelMonitor(&desc, NULL, 0, ctx);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140414f40
bool BusEffectControllerBase::IsPaused() {
    return (m_activeFlags & 1) != 0;
}

// FUNCTION: KTSL2 0x140414f50
template <> bool BusEffectControllerT<EffectParam20A>::IsFadeDone() { return m_elapsedSamples >= m_totalSamples; }
// FUNCTION: KTSL2 0x140414f60
template <> bool BusEffectControllerT<EffectParam20B>::IsFadeDone() { return m_elapsedSamples >= m_totalSamples; }
// FUNCTION: KTSL2 0x140414f70
template <> bool BusEffectControllerT<EffectParam08>::IsFadeDone()  { return m_elapsedSamples >= m_totalSamples; }
// FUNCTION: KTSL2 0x140414f80
template <> bool BusEffectControllerT<EffectParam40A>::IsFadeDone() { return m_elapsedSamples >= m_totalSamples; }
// FUNCTION: KTSL2 0x140414f90
template <> bool BusEffectControllerT<EffectParam2C>::IsFadeDone()  { return m_elapsedSamples >= m_totalSamples; }
// FUNCTION: KTSL2 0x140414fa0
template <> bool BusEffectControllerT<EffectParam40B>::IsFadeDone() { return m_elapsedSamples >= m_totalSamples; }

// FUNCTION: KTSL2 0x140414fb0
bool AudioEngineContext::CheckDeviceResetLocked() {
    ScopedLock lock(m_lock);
    MixerExtension* ext = m_ext;
    if (_InterlockedCompareExchange(&ext->m_notify.m_deviceChanged, 0, 0) != 0) {
        ext->m_deviceLost = true;
    }
    XAudioEngine* eng = m_mixer->GetEngineSafe();
    if (eng != NULL && !XAudioEngine_IsDeviceValid(eng)) {
        ext->m_deviceLost = true;
    }
    return ext->m_deviceLost ? true : false;
}

// FUNCTION: KTSL2 0x140415070
bool MixerExtension::IsDeviceChanged(AudioEngineContext* ctx) {
    if (_InterlockedCompareExchange(&m_notify.m_deviceChanged, 0, 0) != 0) {
        m_deviceLost = true;
    }
    XAudioEngine* eng = ctx->m_mixer->GetEngineSafe();
    if (eng != NULL && !XAudioEngine_IsDeviceValid(eng)) {
        m_deviceLost = true;
    }
    return m_deviceLost;
}

// FUNCTION: KTSL2 0x1404150e0
bool CheckXAudio2Installed(const uint32_t* flags) {
    HRESULT coHr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    IUnknown* factory = NULL;
    const GUID& clsid = ((reinterpret_cast<const uint8_t*>(flags)[2] & 1) != 0) ? kCLSID_XAudio2_Debug : kCLSID_XAudio2;
    HRESULT hr = CoGetClassObject(clsid, CLSCTX_INPROC_SERVER, NULL, kIID_IClassFactory, reinterpret_cast<void**>(&factory));
    if (SUCCEEDED(hr)) {
        factory->Release();
    }
    if (SUCCEEDED(coHr)) {
        CoUninitialize();
    }
    return SUCCEEDED(hr);
}

// FUNCTION: KTSL2 0x140415190
int32_t XAudioEngine_IsDeviceValid(XAudioEngine* eng) {
    int32_t valid = 0;
    eng->m_lock.Lock();
    if (eng->m_xaudio2 != NULL) {
        if (eng->m_deviceInvalid == 0) {
            valid = 1;
        }
        if (eng->m_restartFlag == 0) {
            valid = 0;
        }
    }
    eng->m_lock.Unlock();
    return valid;
}

// FUNCTION: KTSL2 0x140415210
bool MixerExtension::IsEngineReady(AudioEngineContext* ctx) {
    XAudioEngine* eng = ctx->m_mixer->GetEngineSafe();
    if (eng != NULL && XAudioEngine_IsDeviceValid(eng)) {
        return true;
    }
    return false;
}

// FUNCTION: KTSL2 0x140415250
template <> bool BusEffectControllerT<EffectParam20A>::NeedsInit() { return m_totalSamples > 0; }
// FUNCTION: KTSL2 0x140415260
template <> bool BusEffectControllerT<EffectParam20B>::NeedsInit() { return m_totalSamples > 0; }
// FUNCTION: KTSL2 0x140415270
template <> bool BusEffectControllerT<EffectParam08>::NeedsInit()  { return m_totalSamples > 0; }
// FUNCTION: KTSL2 0x140415280
template <> bool BusEffectControllerT<EffectParam40A>::NeedsInit() { return m_totalSamples > 0; }
// FUNCTION: KTSL2 0x140415290
template <> bool BusEffectControllerT<EffectParam2C>::NeedsInit()  { return m_totalSamples > 0; }
// FUNCTION: KTSL2 0x1404152a0
template <> bool BusEffectControllerT<EffectParam40B>::NeedsInit() { return m_totalSamples > 0; }

// FUNCTION: KTSL2 0x1404152b0
bool EffectCtrl5::NeedsInit() {
    return true;
}

// FUNCTION: KTSL2 0x1404152c0
void AudioEngineContext::NotifyListenersPost() {
    ScopedLock lock(m_listenerLock);
    for (EngineListenerNode* cur = m_listeners; cur != NULL; cur = cur->m_next) {
        cur->OnPostMix();
    }
}

// FUNCTION: KTSL2 0x140415340
void AudioEngineContext::NotifyListenersPre() {
    ScopedLock lock(m_listenerLock);
    for (EngineListenerNode* cur = m_listeners; cur != NULL; cur = cur->m_next) {
        cur->OnPreMix();
    }
}

// FUNCTION: KTSL2 0x1404153c0
void LoudnessMonitor::Dispatch(const LoudnessMeterData* data, MeterCallback* cb) {
    if (cb != NULL) {
        cb->OnLoudness(m_desc.busId, m_desc.channelCount, data->samples, data->peak, data->maxVal);
    }
}

// FUNCTION: KTSL2 0x140415410
void LevelMonitor::Dispatch(const LevelMeterData* data, MeterCallback* cb) {
    if (m_slotBufSize > 0) {
        while (m_freeCount < 8) {
            if (cb != NULL) {
                uint32_t flags = (m_slotDrop[m_readIdx] > 0) ? 0x1008u : 8u;
                cb->OnCapture(m_desc.busId, flags, m_slotBytes[m_readIdx], m_slotSamples[m_readIdx], m_slotPtr[m_readIdx]);
            }
            m_readIdx = (m_readIdx + 1) % 8;
            _InterlockedIncrement(&m_freeCount);
        }
    }
    if (cb != NULL) {
        cb->OnLevel(m_desc.busId, m_desc.channelCount, data->samples, data->peak, NULL);
    }
}

// FUNCTION: KTSL2 0x140415570
void RmsMonitor::Dispatch(const RmsMeterData* data, MeterCallback* cb) {
    if (m_slotBufSize > 0) {
        while (m_freeCount < 8) {
            if (cb != NULL) {
                uint32_t flags = (m_slotDrop[m_readIdx] > 0) ? 0x1008u : 8u;
                cb->OnCapture(m_desc.busId, flags, m_slotBytes[m_readIdx], m_slotSamples[m_readIdx], m_slotPtr[m_readIdx]);
            }
            m_readIdx = (m_readIdx + 1) % 8;
            _InterlockedIncrement(&m_freeCount);
        }
    }
    if (cb != NULL) {
        cb->OnLevel(m_desc.busId, m_desc.channelCount, data->samples, data->peak, data->rms);
    }
}

// FUNCTION: KTSL2 0x1404156d0
int32_t MixerExtension::ResetSync(AudioEngineContext* ctx) {
    if ((ctx->m_flags & 0x2000) != 0) {
        m_syncEvent.Reset();
    }
    return 0;
}

// FUNCTION: KTSL2 0x140415700
int32_t MixerExtension::WaitSync(AudioEngineContext* ctx) {
    if ((ctx->m_flags & 0x2000) != 0) {
        m_syncEvent.Wait(0);
    }
    return 0;
}

// FUNCTION: KTSL2 0x140415730
int32_t ExtStub_ReturnZeroC() {
    return 0;
}

// FUNCTION: KTSL2 0x140415740
int32_t MixerExtension::PreMix(AudioMixer* mixer, uint32_t step) {
    if (mixer != NULL) {
        mixer->GetEngineSafe();
        MixerRateParam rateParam;
        rateParam.id = 0x1000;
        rateParam.size = sizeof(MixerRateParam);
        rateParam.next = NULL;
        rateParam.sampleRate = 0;
        rateParam.samplesPer10ms = 0;
        rateParam.sampleRate = Bank_GetDefaultMixerConfig()->sampleRate;
        rateParam.samplesPer10ms = rateParam.sampleRate / 100;
        mixer->GetProperty(&rateParam);

        uint32_t samples = rateParam.samplesPer10ms * step;

        for (uint32_t i = 0; i < m_rmsCount; ++i) {
            RmsMonitor* m = &m_rmsMonitors[i];
            if (m->Poll(mixer, samples)) {
                RmsMeterData* nextBuf = static_cast<RmsMeterData*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m->m_freePtr), NULL));
                if (nextBuf != NULL) {
                    _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m->m_readyPtr), m->m_writePtr, NULL);
                    m->m_writePtr = nextBuf;
                }
            }
        }
        for (uint32_t i = 0; i < m_loudnessCount; ++i) {
            LoudnessMonitor* m = &m_loudnessMonitors[i];
            if (m->Poll(mixer, samples)) {
                LoudnessMeterData* nextBuf = static_cast<LoudnessMeterData*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m->m_freePtr), NULL));
                if (nextBuf != NULL) {
                    _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m->m_readyPtr), m->m_writePtr, NULL);
                    m->m_writePtr = nextBuf;
                }
            }
        }
        for (uint32_t i = 0; i < m_levelCount; ++i) {
            LevelMonitor* m = &m_levelMonitors[i];
            if (m->Poll(mixer, samples)) {
                LevelMeterData* nextBuf = static_cast<LevelMeterData*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m->m_freePtr), NULL));
                if (nextBuf != NULL) {
                    _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m->m_readyPtr), m->m_writePtr, NULL);
                    m->m_writePtr = nextBuf;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140415960
int32_t MixerExtension::SetMute(AudioEngineContext* ctx) {
    if (ctx->m_muted) {
        if ((ctx->m_flags & 0x2000) != 0) {
            for (uint32_t i = 0; i < m_levelCount; ++i) {
                LevelMonitor* m = &m_levelMonitors[i];
                m->FlushCapture(ctx->m_meterCb);
                m->DrainBusCapture(ctx->m_mixer);
            }
        }
        ctx->m_mixer->SetMute(true);
    } else {
        ctx->m_mixer->SetMute(false);
    }
    return 0;
}

// FUNCTION: KTSL2 0x140415a50
int32_t MixerExtension::PostMix(MeterCallback* cb) {
    for (uint32_t i = 0; i < m_rmsCount; ++i) {
        RmsMonitor* m = &m_rmsMonitors[i];
        RmsMeterData* data = static_cast<RmsMeterData*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m->m_readyPtr), NULL));
        if (data != NULL) {
            m->Dispatch(data, cb);
            data->Reset();
            _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m->m_freePtr), data, NULL);
        }
    }
    for (uint32_t i = 0; i < m_loudnessCount; ++i) {
        LoudnessMonitor* m = &m_loudnessMonitors[i];
        LoudnessMeterData* data = static_cast<LoudnessMeterData*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m->m_readyPtr), NULL));
        if (data != NULL) {
            m->Dispatch(data, cb);
            data->Reset();
            _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m->m_freePtr), data, NULL);
        }
    }
    for (uint32_t i = 0; i < m_levelCount; ++i) {
        LevelMonitor* m = &m_levelMonitors[i];
        LevelMeterData* data = static_cast<LevelMeterData*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&m->m_readyPtr), NULL));
        if (data != NULL) {
            m->Dispatch(data, cb);
            data->Reset();
            _InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&m->m_freePtr), data, NULL);
        }
    }
    m_syncEvent.Signal();
    return 0;
}

// FUNCTION: KTSL2 0x140415c20
void BusEffectControllerBase::Pause() {
    m_pendingFlags = static_cast<uint8_t>((m_pendingFlags & ~2) | 1);
}

// FUNCTION: KTSL2 0x140415c30
int32_t AudioEngineContext::GetBusEffectMemorySize(const BusEffectOwnerData* data, uint32_t) {
    switch (data->spec->effectHash) {
    case 0x5634f60e:
        return 0xc8;
    case 0x30471be3:
    case 0x5ea216d1:
        return 0xa0;
    case 0x0be05866:
    case 0xa6a39905:
        return 0x88;
    case 0xc28a0b3e:
        return 0x58;
    case 0xd31c2a3a:
        return 0xc8;
    default:
        return -54;
    }
}

// FUNCTION: KTSL2 0x140415cb0
int32_t MixerExtension_GetMemorySize() {
    return static_cast<int32_t>(sizeof(MixerExtension));
}

// FUNCTION: KTSL2 0x140415cc0
bool AudioEngineContext::RegisterListener(EngineListenerNode* node) {
    if (node == NULL) {
        return false;
    }
    ScopedLock lock(m_lock);
    m_listenerLock.Lock();
    EngineListenerNode** pp = &m_listeners;
    bool ok;
    while (*pp != NULL) {
        if (*pp == node) {
            ok = false;
            goto done;
        }
        pp = &(*pp)->m_next;
    }
    *pp = node;
    node->m_next = NULL;
    ok = true;
done:
    m_listenerLock.Unlock();
    return ok;
}

// FUNCTION: KTSL2 0x140415db0
void LevelMonitor::DrainBusCapture(AudioMixer* mixer) {
    IBusNode* bus = NULL;
    if (mixer->GetBus(m_desc.busIdx, &bus) != 0) {
        return;
    }
    for (;;) {
        BusCaptureProp prop;
        prop.id = 0x8001;
        prop.size = sizeof(BusCaptureProp);
        prop.next = NULL;
        prop.capturedBytes = 0;
        prop.capturedSamples = 0;
        prop.buffer = NULL;
        prop.bufferSize = 0;
        if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&prop) < 0 || prop.capturedSamples == 0) {
            break;
        }
    }
}

// FUNCTION: KTSL2 0x140415e80
void RmsMonitor::DrainBusCapture(AudioMixer* mixer) {
    IBusNode* bus = NULL;
    if (mixer->GetBus(m_desc.busIdx, &bus) != 0) {
        return;
    }
    for (;;) {
        BusCaptureProp prop;
        prop.id = 0x8005;
        prop.size = sizeof(BusCaptureProp);
        prop.next = NULL;
        prop.capturedBytes = 0;
        prop.capturedSamples = 0;
        prop.buffer = NULL;
        prop.bufferSize = 0;
        if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&prop) < 0 || prop.capturedSamples == 0) {
            break;
        }
    }
}

// FUNCTION: KTSL2 0x140415f50
void BusEffectControllerBase::Resume() {
    m_pendingFlags = static_cast<uint8_t>((m_pendingFlags & ~1) | 2);
}

template <typename ParamT>
static inline void EffectCtrl_ApplyCallbackImpl(BusEffectControllerT<ParamT>* self, AudioMixer* mixer) {
    uint8_t busIdx = self->m_owner->data->busIndices[self->m_busSlot];
    IBusNode* bus = NULL;
    if (mixer->GetBus(busIdx, &bus) != 0 ||

        self->WriteBusParam(bus, &self->m_curParam) != 0)
    {
        self->m_error = true;
    }
    self->m_inFlight = false;
}

// FUNCTION: KTSL2 0x140415f60
template <> void BusEffectControllerT<EffectParam20A>::ApplyCallback(void* self, AudioMixer* mixer) { EffectCtrl_ApplyCallbackImpl(static_cast<BusEffectControllerT<EffectParam20A>*>(self), mixer); }
// FUNCTION: KTSL2 0x140415fe0
template <> void BusEffectControllerT<EffectParam20B>::ApplyCallback(void* self, AudioMixer* mixer) { EffectCtrl_ApplyCallbackImpl(static_cast<BusEffectControllerT<EffectParam20B>*>(self), mixer); }
// FUNCTION: KTSL2 0x140416060
template <> void BusEffectControllerT<EffectParam08>::ApplyCallback(void* self, AudioMixer* mixer)  { EffectCtrl_ApplyCallbackImpl(static_cast<BusEffectControllerT<EffectParam08>*>(self), mixer); }
// FUNCTION: KTSL2 0x1404160e0
template <> void BusEffectControllerT<EffectParam40A>::ApplyCallback(void* self, AudioMixer* mixer) { EffectCtrl_ApplyCallbackImpl(static_cast<BusEffectControllerT<EffectParam40A>*>(self), mixer); }
// FUNCTION: KTSL2 0x140416160
template <> void BusEffectControllerT<EffectParam2C>::ApplyCallback(void* self, AudioMixer* mixer)  { EffectCtrl_ApplyCallbackImpl(static_cast<BusEffectControllerT<EffectParam2C>*>(self), mixer); }
// FUNCTION: KTSL2 0x1404161e0
template <> void BusEffectControllerT<EffectParam40B>::ApplyCallback(void* self, AudioMixer* mixer) { EffectCtrl_ApplyCallbackImpl(static_cast<BusEffectControllerT<EffectParam40B>*>(self), mixer); }

// FUNCTION: KTSL2 0x140416260
int32_t AudioEngineContext::SetMixerCallback(
    void (*func)(AudioEngineContext*, uint32_t, void*, void*, void*, void*),
    void* userData)
{
    ScopedLock lock(m_lock);
    MixerExtension* ext = m_ext;
    if (ext == NULL) {
        return -27;
    }
    MixerCallbackSlot newSlot;
    newSlot.func = func;
    newSlot.userData = userData;

    MixerCallbackSlot* slot;
    for (;;) {
        slot = static_cast<MixerCallbackSlot*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&ext->m_freeCb), NULL));
        if (slot != NULL) {
            break;
        }
        Ktsl2Thread::SleepMs(0);
    }
    *slot = newSlot;
    MixerCallbackSlot* prev = static_cast<MixerCallbackSlot*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&ext->m_activeCb), slot));
    if (prev != NULL) {
        _InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&ext->m_freeCb), prev);
    }
    return 0;
}

// FUNCTION: KTSL2 0x140416350
bool AudioEngineContext::UnregisterListener(EngineListenerNode* node) {
    if (node == NULL) {
        return false;
    }
    ScopedLock lock(m_lock);
    m_listenerLock.Lock();
    EngineListenerNode** pp = &m_listeners;
    bool found;
    while (*pp != NULL) {
        if (*pp == node) {
            *pp = node->m_next;
            node->m_next = NULL;
            found = true;
            goto done;
        }
        pp = &(*pp)->m_next;
    }
    found = false;
done:
    m_listenerLock.Unlock();
    return found;
}

template <typename ParamT>
static inline int32_t EffectCtrl_ProcessImpl(
    BusEffectControllerT<ParamT>* self,
    uint32_t samples,
    ChainProcessOut* out,
    void (*initCb)(void*, AudioMixer*),
    void (*applyCb)(void*, AudioMixer*))
{
    if (self->m_error) {
        if (!self->m_inFlight) {
            self->m_state = 2;
        }
        return self->m_state;
    }
    if (self->m_stopping) {
        if (!self->m_inFlight) {
            self->m_state = 2;
        }
        return self->m_state;
    }
    if ((self->m_activeFlags & 1) != 0 || out == NULL) {
        return self->m_state;
    }
    if (self->NeedsInit() && !self->m_initialized) {
        if (!self->m_inFlight) {
            out->ptr0 = self;
            out->val8 = reinterpret_cast<uint64_t>(initCb);
            self->m_inFlight = true;
            return self->m_state;
        }
    } else {
        self->m_elapsedSamples += samples;
        self->ComputeParam();
        out->ptr0 = self;
        out->val8 = reinterpret_cast<uint64_t>(applyCb);
        self->m_inFlight = true;
        if (self->m_elapsedSamples >= self->m_totalSamples) {
            self->m_stopping = true;
        }
    }
    return self->m_state;
}

// FUNCTION: KTSL2 0x140416450
template <> int32_t BusEffectControllerT<EffectParam20A>::Process(uint32_t samples, ChainProcessOut* out) { return EffectCtrl_ProcessImpl(this, samples, out, &InitCallback, &ApplyCallback); }
// FUNCTION: KTSL2 0x140416560
template <> int32_t BusEffectControllerT<EffectParam20B>::Process(uint32_t samples, ChainProcessOut* out) { return EffectCtrl_ProcessImpl(this, samples, out, &InitCallback, &ApplyCallback); }
// FUNCTION: KTSL2 0x140416670
template <> int32_t BusEffectControllerT<EffectParam08>::Process(uint32_t samples, ChainProcessOut* out)  { return EffectCtrl_ProcessImpl(this, samples, out, &InitCallback, &ApplyCallback); }
// FUNCTION: KTSL2 0x140416780
template <> int32_t BusEffectControllerT<EffectParam40A>::Process(uint32_t samples, ChainProcessOut* out) { return EffectCtrl_ProcessImpl(this, samples, out, &InitCallback, &ApplyCallback); }
// FUNCTION: KTSL2 0x140416890
template <> int32_t BusEffectControllerT<EffectParam2C>::Process(uint32_t samples, ChainProcessOut* out)  { return EffectCtrl_ProcessImpl(this, samples, out, &InitCallback, &ApplyCallback); }
// FUNCTION: KTSL2 0x1404169a0
template <> int32_t BusEffectControllerT<EffectParam40B>::Process(uint32_t samples, ChainProcessOut* out) { return EffectCtrl_ProcessImpl(this, samples, out, &InitCallback, &ApplyCallback); }

// FUNCTION: KTSL2 0x140416ab0
bool LoudnessMonitor::Poll(AudioMixer* mixer, uint32_t samples) {
    IBusNode* bus = NULL;
    if (mixer->GetBus(m_desc.busIdx, &bus) != 0) {
        return false;
    }
    BusLoudnessProp prop;
    prop.id = 0x8002;
    prop.size = sizeof(BusLoudnessProp);
    prop.next = NULL;
    for (int i = 0; i < 8; ++i) {
        prop.peak[i] = 0.0f;
    }
    prop.maxVal = 1.0f;
    if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&prop) != 0) {
        return false;
    }
    LoudnessMeterData* dst = m_writePtr;
    dst->samples += samples;
    for (uint32_t i = 0; i < m_desc.channelCount; ++i) {
        if (prop.peak[i] > dst->peak[i]) {
            dst->peak[i] = prop.peak[i];
        }
        dst->maxVal = prop.maxVal;
    }
    return true;
}

// FUNCTION: KTSL2 0x140416be0
bool LevelMonitor::Poll(AudioMixer* mixer, uint32_t samples) {
    IBusNode* bus = NULL;
    if (mixer->GetBus(m_desc.busIdx, &bus) != 0) {
        return false;
    }
    BusMeterProp prop;
    prop.id = 0x8000;
    prop.size = sizeof(BusMeterProp);
    prop.next = NULL;
    for (int i = 0; i < 8; ++i) {
        prop.rms[i] = 0.0f;
        prop.peak[i] = 0.0f;
    }
    if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&prop) != 0) {
        memset(prop.peak, 0, sizeof(prop.peak) + sizeof(prop.rms));
    }
    LevelMeterData* dst = m_writePtr;
    dst->samples += samples;
    for (uint32_t i = 0; i < m_desc.channelCount; ++i) {
        if (prop.peak[i] > dst->peak[i]) {
            dst->peak[i] = prop.peak[i];
        }
    }
    if (m_slotBufSize > 0) {
        if (m_freeCount != 0) {
            do {
                BusCaptureProp cap;
                cap.bufferSize = m_slotBufSize;
                cap.buffer = m_slotPtr[m_writeIdx];
                cap.id = 0x8001;
                cap.size = sizeof(BusCaptureProp);
                cap.next = NULL;
                cap.capturedBytes = 0;
                cap.capturedSamples = 0;
                if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&cap) != 0 || cap.capturedBytes == 0) {
                    break;
                }
                m_slotBytes[m_writeIdx] = cap.capturedBytes;
                m_slotSamples[m_writeIdx] = cap.capturedSamples;
                m_slotDrop[m_writeIdx] = m_dropCount;
                m_writeIdx = (m_writeIdx + 1) % 8;
                m_dropCount = 0;
            } while (_InterlockedDecrement(&m_freeCount) > 0);
        } else {
            ++m_dropCount;
            m_ctx->m_captureOverflow = true;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x140416e50
bool RmsMonitor::Poll(AudioMixer* mixer, uint32_t samples) {
    IBusNode* bus = NULL;
    if (mixer->GetBus(m_desc.busIdx, &bus) != 0) {
        return false;
    }
    BusMeterProp prop;
    prop.id = 0x8004;
    prop.size = sizeof(BusMeterProp);
    prop.next = NULL;
    for (int i = 0; i < 8; ++i) {
        prop.rms[i] = 0.0f;
        prop.peak[i] = 0.0f;
    }
    if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&prop) != 0) {
        memset(prop.peak, 0, sizeof(prop.peak) + sizeof(prop.rms));
    }
    RmsMeterData* dst = m_writePtr;
    dst->samples += samples;
    for (uint32_t i = 0; i < m_desc.channelCount; ++i) {
        if (prop.peak[i] > dst->peak[i]) {
            dst->peak[i] = prop.peak[i];
        }
        dst->rms[i] = prop.rms[i] * prop.rms[i] * static_cast<float>(samples);
    }
    if (m_slotBufSize > 0) {
        if (m_freeCount != 0) {
            uint32_t bytesPerBlock = bus->GetChannelCount() * m_ctx->m_captureFrames * 4;
            do {
                BusCaptureProp cap;
                cap.buffer = m_slotPtr[m_writeIdx];
                cap.id = 0x8005;
                cap.size = sizeof(BusCaptureProp);
                cap.next = NULL;
                cap.capturedBytes = 0;
                cap.capturedSamples = 0;
                cap.bufferSize = bytesPerBlock;
                if (reinterpret_cast<PlatformBusNodeView*>(bus)->GetProperty(&cap) != 0 || cap.capturedBytes == 0) {
                    break;
                }
                m_slotBytes[m_writeIdx] = cap.capturedBytes;
                m_slotSamples[m_writeIdx] = cap.capturedSamples;
                m_slotDrop[m_writeIdx] = m_dropCount;
                m_writeIdx = (m_writeIdx + 1) % 8;
                m_dropCount = 0;
            } while (_InterlockedDecrement(&m_freeCount) > 0);
        } else {
            ++m_dropCount;
            m_ctx->m_captureOverflow = true;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x140417100
static void InvokeMixerCallbackThunk(void* unused1, uint32_t busIdx, float* buf, uint32_t channels, uint32_t frames, const void* params, AudioEngineContext* ctx) {
    (void)unused1;
    MixerExtension* ext = ctx->m_ext;
    MixerCallbackSlot* slot = static_cast<MixerCallbackSlot*>(_InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&ext->m_activeCb), NULL));
    MixerCallbackSlot copy = *slot;
    if (_InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&ext->m_activeCb), slot, NULL) != NULL) {
        _InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&ext->m_freeCb), slot);
    }
    typedef void (*MixerUserCb7)(AudioEngineContext*, uint32_t, float*, uint32_t, uint32_t, const void*, void*);
    if (copy.func != NULL) {
        reinterpret_cast<MixerUserCb7>(copy.func)(ctx, ctx->m_busTable[busIdx].id, buf, channels, frames, params, copy.userData);
    }
}

// FUNCTION: KTSL2 0x140417190
__declspec(noinline) const KtsrChunkHeader* FindKtsrChunk(const KtsrHeader* hdr, uint32_t tag, const KtsrChunkHeader* after) {
    const uint8_t* end = reinterpret_cast<const uint8_t*>(hdr) + hdr->fileSize;
    const KtsrChunkHeader* cur = reinterpret_cast<const KtsrChunkHeader*>(hdr + 1);
    while (reinterpret_cast<const uint8_t*>(cur) + 8 < end) {
        if (after != NULL) {
            if (after == cur) {
                after = NULL;
            } else {
                cur = reinterpret_cast<const KtsrChunkHeader*>(reinterpret_cast<const uint8_t*>(cur) + cur->size);
                continue;
            }
        }
        if (cur->tag == 0) {
            break;
        }
        if (cur->tag == tag) {
            return cur;
        }
        cur = reinterpret_cast<const KtsrChunkHeader*>(reinterpret_cast<const uint8_t*>(cur) + cur->size);
    }
    return NULL;
}

static inline uint32_t NextRng15(uint64_t* state) {
    uint64_t s = (*state) * 0x343fdULL + 0x269ec3ULL;
    *state = s;
    return static_cast<uint32_t>((s >> 16) & 0x7fff);
}

// Shuffle state handed to ShuffleState_Next (engine_core). The user constructor keeps it
// a non-aggregate; Evaluate builds it through a ?: of two by-value builders (one copy).
struct ShuffleDesc {
    uint16_t count;
    uint16_t pos;
    uint16_t a;
    uint16_t b;
    uint32_t seed;
    ShuffleDesc() {}
};

static inline ShuffleDesc ShuffleDesc_New(int32_t count, uint64_t* rngState) {
    ShuffleDesc d;
    d.count = static_cast<uint16_t>(count);
    uint32_t r1 = NextRng15(rngState);
    d.pos = 0;
    d.a = 0;
    d.b = static_cast<uint16_t>(static_cast<int32_t>(r1) % count);
    d.seed = NextRng15(rngState);
    return d;
}

static inline ShuffleDesc ShuffleDesc_Resume(int32_t count, uint32_t packed, uint32_t seed) {
    ShuffleDesc d;
    d.count = static_cast<uint16_t>(count);
    d.pos = 0;
    d.a = static_cast<uint16_t>((packed >> 16) % count);
    d.b = static_cast<uint16_t>((packed & 0xffff) % count);
    d.seed = seed;
    return d;
}

// Step code is written out per case on purpose (a shared helper merges the per-case tails).
// FUNCTION: KTSL2 0x1404171e0
float RandomParamEvaluator::Evaluate(uint64_t* rngState) {
    uint32_t count = m_count;
    switch (m_mode) {
    case 1: {
        if (m_lastIndex == -1) {
            uint32_t r = NextRng15(rngState);
            m_lastIndex = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(count)));
        }
        uint32_t idx = static_cast<uint32_t>(m_lastIndex);
        m_lastIndex = static_cast<int32_t>((idx + 1) % m_count);
        float base = (count > 1) ? reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_base.offset)[idx] : m_base.val;
        float range = (count > 1) ? reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_range.offset)[idx] : m_range.val;
        if (range > 0.0f) {
            uint32_t steps = (count > 1) ? reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + m_steps.offset)[idx] : m_steps.val;
            if (steps >= 2) {
                uint32_t r = NextRng15(rngState);
                int32_t s = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(steps)));
                return static_cast<float>(s) / static_cast<float>(steps - 1) * range + base;
            }
            uint32_t r = NextRng15(rngState);
            return static_cast<float>(static_cast<int32_t>(r)) / 32767.0f * ((base + range) - base) + base;
        }
        return base;
    }
    case 2: {
        ShuffleDesc shuf = (m_lastIndex == -1) ? ShuffleDesc_New(static_cast<uint16_t>(count), rngState) : ShuffleDesc_Resume(static_cast<uint16_t>(count), static_cast<uint32_t>(m_lastIndex), m_shuffleSeed);
        uint32_t idx = Shuffle_PickNext(&shuf, rngState);
        m_lastIndex = static_cast<int32_t>(shuf.seed);
        float base = (count > 1) ? reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_base.offset)[idx] : m_base.val;
        float range = (count > 1) ? reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_range.offset)[idx] : m_range.val;
        if (range > 0.0f) {
            uint32_t steps = (count > 1) ? reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + m_steps.offset)[idx] : m_steps.val;
            if (steps >= 2) {
                uint32_t r = NextRng15(rngState);
                int32_t s = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(steps)));
                return static_cast<float>(s) / static_cast<float>(steps - 1) * range + base;
            }
            uint32_t r = NextRng15(rngState);
            return static_cast<float>(static_cast<int32_t>(r)) / 32767.0f * ((base + range) - base) + base;
        }
        return base;
    }
    case 3: {
        if (count <= 1) {
            return 0.0f;
        }
        int32_t prev = m_lastIndex;
        int32_t idx;
        do {
            uint32_t n = m_count;
            uint32_t r = NextRng15(rngState);
            idx = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(n)));
            m_lastIndex = idx;
        } while (prev == idx);
        float base = reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_base.offset)[static_cast<uint32_t>(idx)];
        float range = reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_range.offset)[static_cast<uint32_t>(idx)];
        if (range > 0.0f) {
            uint32_t steps = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + m_steps.offset)[static_cast<uint32_t>(idx)];
            if (steps >= 2) {
                uint32_t r = NextRng15(rngState);
                int32_t s = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(steps)));
                return static_cast<float>(s) / static_cast<float>(steps - 1) * range + base;
            }
            uint32_t r = NextRng15(rngState);
            return static_cast<float>(static_cast<int32_t>(r)) / 32767.0f * ((base + range) - base) + base;
        }
        return base;
    }
    default: {
        uint32_t r0 = NextRng15(rngState);
        int32_t idx = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r0)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(count)));
        float base = (count > 1) ? reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_base.offset)[static_cast<uint32_t>(idx)] : m_base.val;
        float range = (count > 1) ? reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + m_range.offset)[static_cast<uint32_t>(idx)] : m_range.val;
        if (range > 0.0f) {
            uint32_t steps = (count > 1) ? reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + m_steps.offset)[static_cast<uint32_t>(idx)] : m_steps.val;
            if (steps >= 2) {
                uint32_t r = NextRng15(rngState);
                int32_t s = static_cast<int32_t>(static_cast<float>(static_cast<int32_t>(r)) * (1.0f / 32768.0f) * static_cast<float>(static_cast<int32_t>(steps)));
                return static_cast<float>(s) / static_cast<float>(steps - 1) * range + base;
            }
            uint32_t r = NextRng15(rngState);
            return static_cast<float>(static_cast<int32_t>(r)) / 32767.0f * ((base + range) - base) + base;
        }
        return base;
    }
    }
}

// ============================================================================
// Cluster C (0x140417870..0x14041ad80, 50 inv + 3 gap funcs)
// ============================================================================

static bool ValidateDelayParams(const DelayPresetParams* p);
static bool ValidateDelayModeParams(const DelayModePresetParams* p);
static bool ValidateEqParams(const EqBandSpec* bands);
static bool ValidateReverbParams(const ReverbPresetParams* p);
static bool ValidateFilteredDelayParams(const FilteredDelayPresetParams* p);

static int32_t CalcDelayKtsrSizeInternal(const DelayPresetInput* in);
static int32_t CalcDelayModeKtsrSizeInternal(const DelayModePresetInput* in);
static int32_t CalcSimpleEffectKtsrSizeInternal(const SimpleEffectInput* in);
static int32_t CalcEqKtsrSizeInternal(const EqPresetInput* in);
static int32_t CalcReverbKtsrSizeInternal(const ReverbPresetInput* in);
static int32_t CalcFilteredDelayKtsrSizeInternal(const FilteredDelayPresetInput* in);
static int32_t CalcMatrixKtsrSizeInternal(const MatrixPresetInput* in);

static int32_t BuildDelayKtsrImpl(const DelayPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static int32_t BuildDelayModeKtsrImpl(const DelayModePresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static int32_t BuildSimpleEffectKtsrImpl(const SimpleEffectInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static int32_t BuildEqKtsrImpl(const EqPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static int32_t BuildReverbKtsrImpl(const ReverbPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static int32_t BuildFilteredDelayKtsrImpl(const FilteredDelayPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static int32_t BuildMatrixKtsrImpl(const MatrixPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash);
static uint32_t DecodeXorString(char* dst, uint32_t maxLen, const char* src, bool encrypted, uint32_t seed);

// FUNCTION: KTSL2 0x140417870
int32_t ParseSoundResourceParams(const KtsrSoundResHeader* res, uint32_t out[5]) {
    if (res->count != 1) {
        return -53;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(res);
    uint32_t entryOff = *reinterpret_cast<const uint32_t*>(base + res->entryTableOff);
    const uint8_t* entry = base + entryOff;
    switch (*reinterpret_cast<const uint32_t*>(entry)) {
    case 0x27052510:
    case 0x2eb6ca6f:
    case 0x36686fce:
    case 0x434b42ab:
    case 0x4ebdfd41:
    case 0xe96fd86a:
    case 0xf973f26f:
    case 0xfa3dd12b:
        out[0] = *reinterpret_cast<const uint32_t*>(entry + 0x0c);
        out[1] = *reinterpret_cast<const uint32_t*>(entry + 0x14);
        out[2] = *reinterpret_cast<const uint32_t*>(entry + 0x18);
        out[3] = *reinterpret_cast<const uint32_t*>(entry + 0x1c);
        out[4] = *reinterpret_cast<const uint32_t*>(entry + 0x20);
        return 0;
    case 0x6cfcf4a0:
    case 0x7c002264:
    case 0x7d43d038:
    case 0x8d47ea3d:
    case 0x9f5292df:
        out[0] = *reinterpret_cast<const uint32_t*>(entry + 0x0c);
        out[1] = *reinterpret_cast<const uint32_t*>(entry + 0x18);
        out[2] = *reinterpret_cast<const uint32_t*>(entry + 0x1c);
        out[3] = *reinterpret_cast<const uint32_t*>(entry + 0x20);
        out[4] = *reinterpret_cast<const uint32_t*>(entry + 0x24);
        return 0;
    // Separate case with an identical body: gives the original binary-tree switch lowering.
    case 0xd71f3a79:
        out[0] = *reinterpret_cast<const uint32_t*>(entry + 0x0c);
        out[1] = *reinterpret_cast<const uint32_t*>(entry + 0x18);
        out[2] = *reinterpret_cast<const uint32_t*>(entry + 0x1c);
        out[3] = *reinterpret_cast<const uint32_t*>(entry + 0x20);
        out[4] = *reinterpret_cast<const uint32_t*>(entry + 0x24);
        return 0;
    case 0x807fd1fb:
        out[0] = *reinterpret_cast<const uint32_t*>(entry + 0x0c);
        out[1] = static_cast<uint32_t>(static_cast<int64_t>(*reinterpret_cast<const float*>(entry + 0x14)));
        out[2] = 0xffffffffu;
        out[3] = 0;
        out[4] = 0;
        return 0;
    default:
        return -54;
    }
}

// FUNCTION: KTSL2 0x1404179c0
uint32_t GetKtsrEntryType(const uint8_t* entry) {
    uint32_t tag = *reinterpret_cast<const uint32_t*>(entry);
    if (tag == 0x368c88bdu) {
        switch (*reinterpret_cast<const uint32_t*>(entry + 0x0c) & 0xf0000u) {
        case 0u: return 1u;
        case 0x10000u: return 2u;
        default: return 0u;
        }
    }
    if (tag == 0xc18ec4c9u) {
        switch (*reinterpret_cast<const uint32_t*>(entry + 0x10) & 0xf0000u) {
        case 0u: return 1u;
        case 0x10000u: return 2u;
        default: return 0u;
        }
    }
    if (tag == 0xcabe6f83u) {
        switch (*reinterpret_cast<const uint32_t*>(entry + 0x0c) & 0xf0000u) {
        case 0x10000u: return 1u;
        case 0x20000u: return 2u;
        case 0x40000u: return 4u;
        default: return 0u;
        }
    }
    if (tag == 0xf13bd2a9u) {
        return 4u;
    }
    return 0u;
}

template <typename InputT>
static __forceinline uint8_t* WriteEffectKtsrHeaders(
    const InputT* in,
    void* outBuf,
    uint32_t totalSize,
    uint32_t effectHash,
    uint32_t payloadSize)
{
    uint32_t i = 1;
    KtsrEffectFileHeader fileHdr;
    fileHdr.magic = 0x5253544bu;
    fileHdr.typeId = 0x414cf273u;
    fileHdr.versionFlags = 0x01000001u;
    fileHdr.id = in->fileId;
    fileHdr.reserved10 = 0;
    fileHdr.fileSize = totalSize;
    fileHdr.dataSize = totalSize;
    fileHdr.pad20 = 0;
    memset(fileHdr.pad22, 0, 7);
    memset(fileHdr.pad22 + 7, 0, 8);
    memset(fileHdr.pad31, 0, 15);
    *reinterpret_cast<KtsrEffectFileHeader*>(outBuf) = fileHdr;

    uint8_t* chunkDst = reinterpret_cast<uint8_t*>(outBuf) + sizeof(KtsrEffectFileHeader);
    uint32_t busCount = in->busCount;
    KtsrEffectChunkHeader chunkHdr;
    chunkHdr.tag = (busCount <= 1u) ? 0x6d8c8f46u : 0xbfc43b5du;
    size_t baseHdrSize;
    if (busCount > 1u) {
        baseHdrSize = static_cast<size_t>(busCount) * 4u + 0x24u;
    } else {
        baseHdrSize = 0x20u;
    }
    size_t alignedEnd = (baseHdrSize + 0x4fu) & ~static_cast<size_t>(0x0fu);
    uint32_t payloadOff = static_cast<uint32_t>(alignedEnd - 0x40u);
    chunkHdr.chunkSize = payloadOff + payloadSize;
    chunkHdr.entryId = in->entryId;
    chunkHdr.firstBusId = in->busIds[0];
    chunkHdr.effectHash = effectHash;
    chunkHdr.payloadOffset = payloadOff;
    chunkHdr.payloadSize = payloadSize;
    chunkHdr.reserved1c = 0;
    chunkHdr.extraBusCount = busCount - 1u;
    chunkHdr.extraBusOffset = 0x28u;

    struct ChunkHdr32 { uint32_t f[8]; };
    *reinterpret_cast<ChunkHdr32*>(chunkDst) = *reinterpret_cast<const ChunkHdr32*>(&chunkHdr);
    if (busCount > 1) {
        *reinterpret_cast<double*>(chunkDst + 0x20) = *reinterpret_cast<const double*>(&chunkHdr.extraBusCount);
        uint32_t* extraDst = reinterpret_cast<uint32_t*>(chunkDst + 0x28);
        for (; i < in->busCount; ++i) {
            extraDst[i - 1] = in->busIds[i];
        }
    }

    return chunkDst + payloadOff;
}

// FUNCTION: KTSL2 0x140417a70
static int32_t BuildDelayKtsrImpl(const DelayPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcDelayKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x18u);
    float* dst = reinterpret_cast<float*>(payload);
    dst[0] = in->params.p0;
    dst[1] = in->params.p1;
    dst[2] = in->params.p3;
    dst[3] = in->params.p4;
    dst[4] = in->params.p5;
    dst[5] = in->params.p2;
    return 0;
}

// FUNCTION: KTSL2 0x140417cb0
static int32_t BuildDelayModeKtsrImpl(const DelayModePresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcDelayModeKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x20u);
    float* fdst = reinterpret_cast<float*>(payload);
    uint32_t* udst = reinterpret_cast<uint32_t*>(payload);
    fdst[0] = in->params.p1;
    fdst[1] = in->params.p2;
    fdst[2] = in->params.p4;
    fdst[3] = in->params.p5;
    fdst[4] = in->params.p6;
    fdst[5] = in->params.p3;
    udst[6] = 0;
    fdst[7] = 1.0f;
    switch (in->params.mode) {
    case 1:
        udst[6] = 0x10u;
        break;
    case 2:
        udst[6] = 0x20u;
        break;
    default:
        udst[6] = 0;
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140417f90
static int32_t BuildSimpleEffectKtsrImpl(const SimpleEffectInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcSimpleEffectKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x08u);
    float* dst = reinterpret_cast<float*>(payload);
    dst[0] = in->p0;
    dst[1] = in->p1;
    return 0;
}

// FUNCTION: KTSL2 0x140418190
static int32_t BuildEqKtsrImpl(const EqPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcEqKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x40u);
    EqBandSpec* dst = reinterpret_cast<EqBandSpec*>(payload);
    for (int i = 0; i < 4; ++i) {
        dst[i].type = in->bands[i].type;
        dst[i].freq = in->bands[i].freq;
        dst[i].q = in->bands[i].q;
        dst[i].gain = in->bands[i].gain;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140418440
static int32_t BuildReverbKtsrImpl(const ReverbPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcReverbKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x2cu);
    ReverbPresetParams* dst = reinterpret_cast<ReverbPresetParams*>(payload);
    dst->p0 = in->params.p0;
    dst->p1 = in->params.p1;
    dst->p2 = in->params.p2;
    dst->p3 = in->params.p3;
    dst->p4 = in->params.p4;
    dst->p5 = in->params.p5;
    dst->p6 = in->params.p6;
    dst->p7 = in->params.p7;
    dst->p8 = in->params.p8;
    dst->p9 = in->params.p9;
    dst->p10 = in->params.p10;
    return 0;
}

// FUNCTION: KTSL2 0x1404186b0
static int32_t BuildFilteredDelayKtsrImpl(const FilteredDelayPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcFilteredDelayKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x20u);
    float* dst = reinterpret_cast<float*>(payload);
    dst[0] = in->params.p0;
    dst[1] = in->params.p1;
    dst[2] = in->params.p3;
    dst[3] = in->params.p4;
    dst[4] = in->params.p5;
    dst[5] = in->params.lpfFreq;
    dst[6] = in->params.hpfFreq;
    dst[7] = in->params.p2;
    return 0;
}

// FUNCTION: KTSL2 0x140418900
static int32_t BuildMatrixKtsrImpl(const MatrixPresetInput* in, void* outBuf, uint32_t outSize, uint32_t effectHash) {
    if (outBuf == NULL || outSize == 0 || in->entryId == 0) {
        return -1;
    }
    int32_t reqSize = CalcMatrixKtsrSizeInternal(in);
    if (reqSize < 0) {
        return reqSize;
    }
    if (outSize < static_cast<uint32_t>(reqSize)) {
        return -1;
    }
    uint8_t* payload = WriteEffectKtsrHeaders(in, outBuf, static_cast<uint32_t>(reqSize), effectHash, 0x40u);
    MatrixSendSpec* dst = reinterpret_cast<MatrixSendSpec*>(payload);
    for (int i = 0; i < 8; ++i) {
        dst[i].flags = in->sends[i].flags;
        dst[i].gain = in->sends[i].gain;
    }
    return 0;
}

static inline bool IsNaNFloat(float v) {
    union {
        float f;
        uint32_t u;
    } bits;
    bits.f = v;
    return (bits.u & 0x7fffffffu) > 0x7f800000u;
}

// FUNCTION: KTSL2 0x140418bb0
static __declspec(noinline) int32_t CalcDelayKtsrSizeInternal(const DelayPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateDelayParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x18u);
}

// FUNCTION: KTSL2 0x140418c10
static __declspec(noinline) int32_t CalcDelayModeKtsrSizeInternal(const DelayModePresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateDelayModeParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    int32_t blocks = static_cast<int32_t>((hdrSize + 0x0fu) >> 4);
    return (blocks + 2) * 16;
}

// FUNCTION: KTSL2 0x140418c70
static __declspec(noinline) int32_t CalcSimpleEffectKtsrSizeInternal(const SimpleEffectInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (in->p0 < 0.0f || in->p0 > 1.0f) {
        return -1;
    }
    if (in->p1 < 0.0f || in->p1 > 10.0f) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x08u);
}

// FUNCTION: KTSL2 0x140418ce0
static __declspec(noinline) int32_t CalcEqKtsrSizeInternal(const EqPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateEqParams(in->bands)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    int32_t blocks = static_cast<int32_t>((hdrSize + 0x0fu) >> 4);
    return (blocks + 4) * 16;
}

// FUNCTION: KTSL2 0x140418d40
static __declspec(noinline) int32_t CalcReverbKtsrSizeInternal(const ReverbPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateReverbParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x2cu);
}

// FUNCTION: KTSL2 0x140418da0
static __declspec(noinline) int32_t CalcFilteredDelayKtsrSizeInternal(const FilteredDelayPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateFilteredDelayParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    int32_t blocks = static_cast<int32_t>((hdrSize + 0x0fu) >> 4);
    return (blocks + 2) * 16;
}

// FUNCTION: KTSL2 0x140418e00
static __declspec(noinline) int32_t CalcMatrixKtsrSizeInternal(const MatrixPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    const MatrixSendSpec* send = in->sends;
    for (uint32_t i = 0; i < 8; ++i, ++send) {
        if (send->flags != 0 && IsNaNFloat(send->gain)) {
            return -1;
        }
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    int32_t blocks = static_cast<int32_t>((hdrSize + 0x0fu) >> 4);
    return (blocks + 4) * 16;
}

// FUNCTION: KTSL2 0x140418e80
static bool ValidateDelayParams(const DelayPresetParams* p) {
    if (p->p0 < 0.0f || p->p0 > 1.0f) return false;
    if (p->p1 < 0.0f || p->p1 > 1.0f) return false;
    if (p->p2 < 0.0f || p->p2 > 10.0f) return false;
    if (p->p3 < 0.0f || p->p3 > 10.0f) return false;
    if (p->p4 < 0.0f || p->p4 > 10.0f) return false;
    if (p->p5 < 0.0f || p->p5 > 2.0f) return false;
    return true;
}

// FUNCTION: KTSL2 0x140418f20
static bool ValidateDelayModeParams(const DelayModePresetParams* p) {
    if (p->mode > 2) return false;
    if (p->p1 < 0.0f || p->p1 > 1.0f) return false;
    if (p->p2 < 0.0f || p->p2 > 1.0f) return false;
    if (p->p3 < 0.0f || p->p3 > 10.0f) return false;
    if (p->p4 < 0.0f || p->p4 > 10.0f) return false;
    if (p->p5 < 0.0f || p->p5 > 10.0f) return false;
    if (p->p6 < 0.0f || p->p6 > 2.0f) return false;
    return true;
}

// FUNCTION: KTSL2 0x140418fc0
static bool ValidateEqParams(const EqBandSpec* bands) {
    for (uint32_t i = 0; i < 4; ++i) {
        int32_t t = bands[i].type;
        if (t < 0 || t >= 14) {
            return false;
        }
        if (t != 0) {
            if (bands[i].freq < 1.0f || bands[i].freq > 23990.0f) return false;
            if (bands[i].q < 0.05f || bands[i].q > 20.0f) return false;
            if (bands[i].gain < 1e-5f || bands[i].gain > 16.0f) return false;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x140419090
static bool ValidateReverbParams(const ReverbPresetParams* p) {
    if (p->p0 < -10000 || p->p0 > 0) return false;
    if (p->p1 < -10000 || p->p1 > 0) return false;
    if (p->p2 < 0.1f || p->p2 > 20.0f) return false;
    if (p->p3 < 0.1f || p->p3 > 2.0f) return false;
    if (p->p4 < -10000 || p->p4 > 1000) return false;
    if (p->p5 < 0.0f || p->p5 > 0.3f) return false;
    if (p->p6 < -10000 || p->p6 > 2000) return false;
    if (p->p7 < 0.0f || p->p7 > 0.1f) return false;
    if (p->p8 < 0.0f || p->p8 > 100.0f) return false;
    if (p->p9 < 0.0f || p->p9 > 100.0f) return false;
    if (p->p10 < 20.0f || p->p10 > 20000.0f) return false;
    return true;
}

// FUNCTION: KTSL2 0x1404191b0
static bool ValidateFilteredDelayParams(const FilteredDelayPresetParams* p) {
    if (p->p0 < 0.0f || p->p0 > 1.0f) return false;
    if (p->p1 < 0.0f || p->p1 > 1.0f) return false;
    if (p->p2 < 0.0f || p->p2 > 10.0f) return false;
    if (p->p3 < 0.0f || p->p3 > 10.0f) return false;
    if (p->p4 < 0.0f || p->p4 > 10.0f) return false;
    if (p->p5 < 0.0f || p->p5 > 2.0f) return false;
    if (p->lpfFreq > 0.0f) {
        if (p->lpfFreq < 1.0f || p->lpfFreq > 23990.0f) return false;
    }
    if (p->hpfFreq > 0.0f) {
        if (p->hpfFreq < 1.0f || p->hpfFreq > 23990.0f) return false;
    }
    return true;
}

// FUNCTION: KTSL2 0x140419290
static uint32_t DecodeXorString(char* dst, uint32_t maxLen, const char* src, bool encrypted, uint32_t seed) {
    uint64_t state = seed;
    uint32_t written = 0;
    for (uint32_t i = 0; i < maxLen; ++i) {
        uint8_t ch = static_cast<uint8_t>(src[i]);
        if (encrypted) {
            state = state * 0x343fdu + 0x269ec3u;
            ch ^= static_cast<uint8_t>(state >> 16);
        }
        dst[i] = static_cast<char>(ch);
        if (ch == 0) {
            break;
        }
        ++written;
    }
    return written;
}

// FUNCTION: KTSL2 0x140419310
int32_t BuildDelayKtsr(const DelayPresetInput* in, void* outBuf, uint32_t outSize) {
    return BuildDelayKtsrImpl(in, outBuf, outSize, 0xa6a39905u);
}

// FUNCTION: KTSL2 0x140419320
int32_t BuildDelayModeKtsr(const DelayModePresetInput* in, void* outBuf, uint32_t outSize) {
    return BuildDelayModeKtsrImpl(in, outBuf, outSize, 0xa6a39905u);
}

// FUNCTION: KTSL2 0x140419330
int32_t BuildSimpleEffectKtsr(const SimpleEffectInput* in, void* outBuf, uint32_t outSize) {
    return BuildSimpleEffectKtsrImpl(in, outBuf, outSize, 0xc28a0b3eu);
}

// FUNCTION: KTSL2 0x140419340
int32_t BuildEqKtsr(const EqPresetInput* in, void* outBuf, uint32_t outSize) {
    return BuildEqKtsrImpl(in, outBuf, outSize, 0x5634f60eu);
}

// FUNCTION: KTSL2 0x140419350
int32_t BuildReverbKtsr(const ReverbPresetInput* in, void* outBuf, uint32_t outSize) {
    return BuildReverbKtsrImpl(in, outBuf, outSize, in->altVariant != 0 ? 0x30471be3u : 0x5ea216d1u);
}

// FUNCTION: KTSL2 0x140419370
int32_t BuildFilteredDelayKtsr(const FilteredDelayPresetInput* in, void* outBuf, uint32_t outSize) {
    return BuildFilteredDelayKtsrImpl(in, outBuf, outSize, 0x0be05866u);
}

// FUNCTION: KTSL2 0x140419380
int32_t BuildDefaultSoundKtsr(const DefaultSoundParams* params, void* dst, uint32_t dstSize) {
    if (dst == NULL || dstSize == 0) {
        return -1;
    }
    if (dstSize < 0x170u) {
        return -1;
    }

    struct DefaultSoundKtsrBlob {
        KtsrEffectFileHeader fileHdr;   // +0x000..+0x03f
        uint32_t c1_tag;                // +0x040: 0x368c88bd
        uint32_t c1_size;               // +0x044: 0xd0
        uint32_t c1_soundId;            // +0x048: params->soundId
        uint32_t c1_flags;              // +0x04c: 0x10000
        uint32_t c1_z50;                // +0x050: 0
        uint32_t c1_z54;                // +0x054: 0
        uint32_t c1_z58;                // +0x058: 0
        uint32_t c1_z5c;                // +0x05c: 0
        uint32_t c1_count;              // +0x060: 1
        uint32_t c1_offTable;           // +0x064: 0x30
        uint32_t c1_z68;                // +0x068: 0
        uint32_t c1_z6c;                // +0x06c: 0
        uint32_t c1_subOff;             // +0x070: 0x34
        uint32_t sub_tag;               // +0x074: 0x51d25082
        uint32_t sub_size;              // +0x078: 0x58
        uint32_t sub_z7c;               // +0x07c: 0
        uint32_t sub_z80;               // +0x080: 0
        uint32_t sub_one;               // +0x084: 1
        uint32_t sub_off;               // +0x088: 0x58
        uint32_t sub_z8c;               // +0x08c: 0
        uint32_t sub_f08;               // +0x090: params->f08
        float sub_vol;                  // +0x094: 1.0f
        uint32_t sub_z98;               // +0x098: 0
        uint32_t sub_z9c;               // +0x09c: 0
        float sub_za0[4];               // +0x0a0..+0x0af: 0
        float sub_fb0;                  // +0x0b0: 1.0f
        float sub_fb4;                  // +0x0b4: 1.0f
        float sub_fb8;                  // +0x0b8: 1.0f
        uint32_t sub_zbc;               // +0x0bc: 0
        float sub_fc0;                  // +0x0c0: 1.0f
        uint32_t sub_zc4;               // +0x0c4: 0
        uint32_t sub_zc8;               // +0x0c8: 0
        uint32_t sub_off2;              // +0x0cc: 0x5c
        uint32_t sub2_tag;              // +0x0d0: 0x6282ca29
        uint32_t sub2_size;             // +0x0d4: 0x40
        uint32_t sub2_zd8;              // +0x0d8: 0
        uint32_t sub2_zdc;              // +0x0dc: 0
        uint32_t sub2_f0c;              // +0x0e0: params->f0c
        uint32_t sub2_soundId;          // +0x0e4: params->soundId
        uint32_t sub2_ze8;              // +0x0e8: 0
        float sub2_fec;                 // +0x0ec: 1.0f
        float sub2_zf0[4];              // +0x0f0..+0x0ff: 0
        uint32_t sub2_z100[4];          // +0x100..+0x10f: 0
        uint32_t c2_tag;                // +0x110: 0x70cbccc5
        uint32_t c2_size;               // +0x114: 0x60
        uint32_t c2_soundId;            // +0x118: params->soundId
        uint32_t c2_flags;              // +0x11c: 0x10000
        uint32_t c2_count;              // +0x120: 1
        uint32_t c2_offTable;           // +0x124: 0x1c
        uint32_t c2_z128;               // +0x128: 0
        uint32_t c2_entryOff;           // +0x12c: 0x20
        uint32_t res_tag;               // +0x130: 0x7d43d038
        uint32_t res_size;              // +0x134: 0x40
        uint32_t res_z138;              // +0x138: 0
        uint32_t res_f10;               // +0x13c: params->f10
        uint32_t res_f14;               // +0x140: params->f14
        uint32_t res_f18;               // +0x144: params->f18
        uint32_t res_f1c;               // +0x148: params->f1c
        uint32_t res_f20;               // +0x14c: params->f20
        uint32_t res_f24;               // +0x150: params->f24
        uint32_t res_f28;               // +0x154: params->f28
        uint32_t res_f2c;               // +0x158: params->f2c
        uint32_t res_z15c;              // +0x15c: 0
        uint32_t res_z160;              // +0x160: 0
        uint32_t res_f30;               // +0x164: params->f30
        uint32_t res_f34;               // +0x168: params->f34
        uint32_t res_f38;               // +0x16c: params->f38
    };
    static_assert(sizeof(DefaultSoundKtsrBlob) == 0x170, "DefaultSoundKtsrBlob size");

    DefaultSoundKtsrBlob blob;
    blob.fileHdr.magic = 0x5253544bu;
    blob.fileHdr.typeId = 0x1a487b77u;
    blob.fileHdr.versionFlags = 0x01000001u;
    blob.fileHdr.id = params->fileId;
    blob.fileHdr.reserved10 = 0;
    blob.fileHdr.fileSize = 0x170u;
    blob.fileHdr.dataSize = 0x170u;
    blob.fileHdr.pad20 = 0;
    memset(blob.fileHdr.pad22, 0, 7);
    memset(blob.fileHdr.pad22 + 7, 0, 8);
    memset(blob.fileHdr.pad31, 0, 15);

    blob.c1_tag = 0x368c88bdu;
    blob.c1_size = 0xd0u;
    blob.c1_soundId = params->soundId;
    blob.c1_flags = 0x10000u;
    blob.c1_z50 = 0;
    blob.c1_z54 = 0;
    blob.c1_z58 = 0;
    blob.c1_z5c = 0;
    blob.c1_count = 1u;
    blob.c1_offTable = 0x30u;
    blob.c1_z68 = 0;
    blob.c1_z6c = 0;
    blob.c1_subOff = 0x34u;

    blob.sub_tag = 0x51d25082u;
    blob.sub_size = 0x58u;
    blob.sub_z7c = 0;
    blob.sub_z80 = 0;
    blob.sub_one = 1u;
    blob.sub_off = 0x58u;
    blob.sub_z8c = 0;
    blob.sub_f08 = params->f08;
    blob.sub_vol = 1.0f;
    blob.sub_z98 = 0;
    blob.sub_z9c = 0;
    blob.sub_za0[0] = 0.0f;
    blob.sub_za0[1] = 0.0f;
    blob.sub_za0[2] = 0.0f;
    blob.sub_za0[3] = 0.0f;
    blob.sub_fb0 = 1.0f;
    blob.sub_fb4 = 1.0f;
    blob.sub_fb8 = 1.0f;
    blob.sub_zbc = 0;
    blob.sub_fc0 = 1.0f;
    blob.sub_zc4 = 0;
    blob.sub_zc8 = 0;
    blob.sub_off2 = 0x5cu;

    blob.sub2_tag = 0x6282ca29u;
    blob.sub2_size = 0x40u;
    blob.sub2_zd8 = 0;
    blob.sub2_zdc = 0;
    blob.sub2_f0c = params->f0c;
    blob.sub2_soundId = params->soundId;
    blob.sub2_ze8 = 0;
    blob.sub2_fec = 1.0f;
    blob.sub2_zf0[0] = 0.0f;
    blob.sub2_zf0[1] = 0.0f;
    blob.sub2_zf0[2] = 0.0f;
    blob.sub2_zf0[3] = 0.0f;
    blob.sub2_z100[0] = 0;
    blob.sub2_z100[1] = 0;
    blob.sub2_z100[2] = 0;
    blob.sub2_z100[3] = 0;

    blob.c2_tag = 0x70cbccc5u;
    blob.c2_size = 0x60u;
    blob.c2_soundId = params->soundId;
    blob.c2_flags = 0x10000u;
    blob.c2_count = 1u;
    blob.c2_offTable = 0x1cu;
    blob.c2_z128 = 0;
    blob.c2_entryOff = 0x20u;

    blob.res_tag = 0x7d43d038u;
    blob.res_size = 0x40u;
    blob.res_z138 = 0;
    blob.res_f10 = params->f10;
    blob.res_f14 = params->f14;
    blob.res_f18 = params->f18;
    blob.res_f1c = params->f1c;
    blob.res_f20 = params->f20;
    blob.res_f24 = params->f24;
    blob.res_f28 = params->f28;
    blob.res_f2c = params->f2c;
    blob.res_z15c = 0;
    blob.res_z160 = 0;
    blob.res_f30 = params->f30;
    blob.res_f34 = params->f34;
    blob.res_f38 = params->f38;

    memcpy(dst, &blob, sizeof(blob));
    return 0;
}

// FUNCTION: KTSL2 0x1404196e0
int32_t BuildMatrixKtsr(const MatrixPresetInput* in, void* outBuf, uint32_t outSize) {
    return BuildMatrixKtsrImpl(in, outBuf, outSize, 0xd31c2a3au);
}

// FUNCTION: KTSL2 0x1404196f0
float DbToLinearClamped(float db, float minDb) {
    if (db <= minDb) {
        return 0.0f;
    }
    return expf(db * 0.115129255f);
}

// FUNCTION: KTSL2 0x140419710
int32_t Ktsr_EnumEntriesSimple(const void* data, uint32_t size, KtsrEntryInfo* outInfo, const void** cursor) {
    return Ktsr_EnumEntries(data, size, outInfo, NULL, NULL, cursor);
}

static inline uint32_t StrLenU32(const char* s) {
    uint32_t len = 0;
    if (s != NULL) {
        while (*s != '\0') {
            ++s;
            ++len;
        }
    }
    return len;
}

// FUNCTION: KTSL2 0x140419740
int32_t Ktsr_EnumEntries(
    const void* data,
    uint32_t size,
    KtsrEntryInfo* outInfo,
    char* nameBuf,
    uint32_t* nameLen,
    const void** cursor)
{
    if (data == NULL || outInfo == NULL) {
        return -1;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
    if (size < 0x40u) {
        return -52;
    }
    if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
        return -52;
    }
    if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
        return -54;
    }
    if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
        return -1;
    }
    const uint8_t* end = base + *reinterpret_cast<const uint32_t*>(base + 0x1c);
    if (*cursor != NULL && (reinterpret_cast<const uint8_t*>(*cursor) < base || reinterpret_cast<const uint8_t*>(*cursor) >= end)) {
        return -1;
    }

    *reinterpret_cast<uint64_t*>(outInfo) = 0;
    const uint8_t* cur = reinterpret_cast<const uint8_t*>(*cursor);
    if (cur == NULL) {
        cur = base + 0x40;
    }
    while (cur + 8 < end) {
        uint32_t tag = *reinterpret_cast<const uint32_t*>(cur);
        if (tag == 0) {
            break;
        }
        if (tag == 0x368c88bdu) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = GetKtsrEntryType(cur);
            outInfo->isLoop = (*reinterpret_cast<const uint32_t*>(cur + 0x0c) >> 1) & 1u;
            outInfo->f0c = *reinterpret_cast<const uint32_t*>(cur + 0x2c);
            outInfo->f10 = *reinterpret_cast<const uint32_t*>(cur + 0x18);
            outInfo->variantCount = Ktsr_GetSoundVariantCount(cur);
            if (nameLen != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x28);
                const char* src = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
                uint32_t outLen = 0;
                if (nameBuf != NULL) {
                    if (*nameLen != 0) {
                        if (src != NULL) {
                            bool enc = ((*reinterpret_cast<const uint32_t*>(cur + 0x0c) >> 9) & 1u) != 0;
                            outLen = DecodeXorString(nameBuf, *nameLen, src, enc, *reinterpret_cast<const uint32_t*>(base + 0x0c));
                        }
                        *nameLen = outLen;
                    }
                } else {
                    *nameLen = StrLenU32(src);
                }
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        if (tag == 0xc18ec4c9u) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = GetKtsrEntryType(cur);
            outInfo->isLoop = (*reinterpret_cast<const uint32_t*>(cur + 0x10) >> 2) & 1u;
            outInfo->f0c = *reinterpret_cast<const uint32_t*>(cur + 0x2c);
            outInfo->f10 = *reinterpret_cast<const uint32_t*>(cur + 0x1c);
            outInfo->variantCount = Ktsr_GetLayerVariantCount(((*reinterpret_cast<const uint32_t*>(cur + 0x10) & 1u) == 0) ? (cur + 0x0c) : NULL);
            if (nameLen != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x38);
                const char* src = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
                uint32_t outLen = 0;
                if (nameBuf != NULL) {
                    if (*nameLen != 0) {
                        if (src != NULL) {
                            bool enc = ((*reinterpret_cast<const uint32_t*>(cur + 0x10) >> 10) & 1u) != 0;
                            outLen = DecodeXorString(nameBuf, *nameLen, src, enc, *reinterpret_cast<const uint32_t*>(base + 0x0c));
                        }
                        *nameLen = outLen;
                    }
                } else {
                    *nameLen = StrLenU32(src);
                }
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        if (tag == 0xcabe6f83u) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = GetKtsrEntryType(cur);
            outInfo->isLoop = 0;
            outInfo->f0c = 0;
            outInfo->f10 = 0;
            outInfo->variantCount = Ktsr_FindEntryVariantCount(data, size, *reinterpret_cast<const uint32_t*>(cur + 0x14), *reinterpret_cast<const uint32_t*>(cur + 0x18));
            if (nameLen != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x24);
                const char* src = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
                uint32_t outLen = 0;
                if (nameBuf != NULL) {
                    if (*nameLen != 0) {
                        if (src != NULL) {
                            bool enc = ((*reinterpret_cast<const uint32_t*>(cur + 0x0c) >> 10) & 1u) != 0;
                            outLen = DecodeXorString(nameBuf, *nameLen, src, enc, *reinterpret_cast<const uint32_t*>(base + 0x0c));
                        }
                        *nameLen = outLen;
                    }
                } else {
                    *nameLen = StrLenU32(src);
                }
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        if (tag == 0xf13bd2a9u) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = 4u;
            outInfo->isLoop = 0;
            outInfo->f0c = *reinterpret_cast<const uint32_t*>(cur + 0x14);
            outInfo->f10 = 0;
            outInfo->variantCount = 0;
            if (nameLen != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x34);
                const char* src = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
                uint32_t outLen = 0;
                if (nameBuf != NULL) {
                    if (*nameLen != 0) {
                        if (src != NULL) {
                            bool enc = ((*reinterpret_cast<const uint32_t*>(cur + 0x0c) >> 6) & 1u) != 0;
                            outLen = DecodeXorString(nameBuf, *nameLen, src, enc, *reinterpret_cast<const uint32_t*>(base + 0x0c));
                        }
                        *nameLen = outLen;
                    }
                } else {
                    *nameLen = StrLenU32(src);
                }
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        cur += *reinterpret_cast<const uint32_t*>(cur + 4);
    }
    *cursor = NULL;
    return -57;
}

// FUNCTION: KTSL2 0x140419bc0
int32_t Ktsr_EnumEntriesRawName(
    const void* data,
    uint32_t size,
    KtsrEntryInfo* outInfo,
    const char** outName,
    const void** cursor)
{
    if (data == NULL || outInfo == NULL) {
        return -1;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
    if (size < 0x40u) {
        return -52;
    }
    if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
        return -52;
    }
    if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
        return -54;
    }
    if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
        return -1;
    }
    const uint8_t* end = base + *reinterpret_cast<const uint32_t*>(base + 0x1c);
    if (*cursor != NULL && (reinterpret_cast<const uint8_t*>(*cursor) < base || reinterpret_cast<const uint8_t*>(*cursor) >= end)) {
        return -1;
    }

    *reinterpret_cast<uint64_t*>(outInfo) = 0;
    const uint8_t* cur = reinterpret_cast<const uint8_t*>(*cursor);
    if (cur == NULL) {
        cur = base + 0x40;
    }
    while (cur + 8 < end) {
        uint32_t tag = *reinterpret_cast<const uint32_t*>(cur);
        if (tag == 0) {
            break;
        }
        if (tag == 0x368c88bdu) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = GetKtsrEntryType(cur);
            outInfo->isLoop = (*reinterpret_cast<const uint32_t*>(cur + 0x0c) >> 1) & 1u;
            outInfo->f0c = *reinterpret_cast<const uint32_t*>(cur + 0x2c);
            outInfo->f10 = *reinterpret_cast<const uint32_t*>(cur + 0x18);
            outInfo->variantCount = Ktsr_GetSoundVariantCount(cur);
            if (outName != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x28);
                *outName = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        if (tag == 0xc18ec4c9u) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = GetKtsrEntryType(cur);
            outInfo->isLoop = (*reinterpret_cast<const uint32_t*>(cur + 0x10) >> 2) & 1u;
            outInfo->f0c = *reinterpret_cast<const uint32_t*>(cur + 0x2c);
            outInfo->f10 = *reinterpret_cast<const uint32_t*>(cur + 0x1c);
            outInfo->variantCount = Ktsr_GetLayerVariantCount(((*reinterpret_cast<const uint32_t*>(cur + 0x10) & 1u) == 0) ? (cur + 0x0c) : NULL);
            if (outName != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x38);
                *outName = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        if (tag == 0xcabe6f83u) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = GetKtsrEntryType(cur);
            outInfo->isLoop = 0;
            outInfo->f0c = 0;
            outInfo->f10 = 0;
            outInfo->variantCount = Ktsr_FindEntryVariantCount(data, size, *reinterpret_cast<const uint32_t*>(cur + 0x14), *reinterpret_cast<const uint32_t*>(cur + 0x18));
            if (outName != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x24);
                *outName = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        if (tag == 0xf13bd2a9u) {
            outInfo->id = *reinterpret_cast<const uint32_t*>(cur + 8);
            outInfo->type = 4u;
            outInfo->isLoop = 0;
            outInfo->f0c = *reinterpret_cast<const uint32_t*>(cur + 0x14);
            outInfo->f10 = 0;
            outInfo->variantCount = 0;
            if (outName != NULL) {
                uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x34);
                *outName = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
            }
            *cursor = cur + *reinterpret_cast<const uint32_t*>(cur + 4);
            return 0;
        }
        cur += *reinterpret_cast<const uint32_t*>(cur + 4);
    }
    *cursor = NULL;
    return -57;
}

// FUNCTION: KTSL2 0x140419ea0
int32_t Ktsr_GetCategoryIds(const void* data, uint32_t size, uint32_t* outIds, uint32_t maxCount) {
    // Body wrapped in `data != NULL` with the -1 return last: matches the original block layout.
    if (data != NULL) {
        const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
        if (size < 0x40u) {
            return -52;
        }
        if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
            return -52;
        }
        if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
            return -54;
        }
        if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
            return -1;
        }
        const uint8_t* chunk = reinterpret_cast<const uint8_t*>(FindKtsrChunk(reinterpret_cast<const KtsrHeader*>(data), 0xe0736214u, NULL));
        if (chunk == NULL) {
            return -63;
        }
        struct KtsrCategoryEntry {
            uint32_t id;
            uint32_t pad[8];
        };
        if (maxCount != 0) {
            if (outIds == NULL) {
                return -1;
            }
            uint32_t count = *reinterpret_cast<const uint32_t*>(chunk + 0x28);
            if (maxCount > count) {
                maxCount = count;
            }
            for (uint32_t i = 0; i < maxCount; ++i) {
                const KtsrCategoryEntry* entries = reinterpret_cast<const KtsrCategoryEntry*>(chunk + *reinterpret_cast<const uint32_t*>(chunk + 0x2c));
                outIds[i] = entries[i].id;
            }
        }
        return static_cast<int32_t>(*reinterpret_cast<const uint32_t*>(chunk + 0x28));
    }
    return -1;
}

static __forceinline uint32_t GetSubChunkVariantCountImpl(const uint8_t* sub) {
    switch (*reinterpret_cast<const uint32_t*>(sub)) {
    case 0x03260199u:
    case 0x0bdc8302u:
    case 0x29feb963u:
    case 0x4820efc4u:
    case 0x51d25082u:
    case 0x53cfdf9au:
    case 0x562fc4b9u:
    case 0x61d24597u:
    case 0xb27c2398u: {
        uint32_t mode = *reinterpret_cast<const uint32_t*>(sub + 0x0c) & 0xf0000u;
        return (mode == 0x10000u || mode == 0x20000u || mode == 0x30000u || mode == 0x40000u) ? *reinterpret_cast<const uint32_t*>(sub + 0x10) : 1u;
    }
    // Separate case with an identical body: gives the original binary-tree switch lowering.
    case 0xedba4ca1u: {
        uint32_t mode = *reinterpret_cast<const uint32_t*>(sub + 0x0c) & 0xf0000u;
        return (mode == 0x10000u || mode == 0x20000u || mode == 0x30000u || mode == 0x40000u) ? *reinterpret_cast<const uint32_t*>(sub + 0x10) : 1u;
    }
    default:
        return 1u;
    }
}

// FUNCTION: KTSL2 0x140419fb0
uint32_t Ktsr_GetSoundVariantCount(const uint8_t* entry) {
    uint32_t count = *reinterpret_cast<const uint32_t*>(entry + 0x20);
    uint32_t product = 1;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t* table = reinterpret_cast<const uint32_t*>(entry + *reinterpret_cast<const uint32_t*>(entry + 0x24));
        const uint8_t* sub = entry + table[i];
        if (sub != NULL) {
            product *= GetSubChunkVariantCountImpl(sub);
        }
    }
    return product;
}

// FUNCTION: KTSL2 0x14041a090
__declspec(noinline) uint32_t Ktsr_GetSubChunkVariantCount(const uint8_t* sub) {
    return GetSubChunkVariantCountImpl(sub);
}

// FUNCTION: KTSL2 0x14041a120
uint32_t Ktsr_GetLayerVariantCount(const uint8_t* layer) {
    if (layer == NULL) {
        return 1;
    }
    uint32_t count = *reinterpret_cast<const uint32_t*>(layer + 0x18);
    uint32_t product = 1;
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t* table = reinterpret_cast<const uint32_t*>(layer + *reinterpret_cast<const uint32_t*>(layer + 0x1c));
        const uint8_t* sub = layer + table[i];
        if (sub != NULL) {
            product *= Ktsr_GetSubChunkVariantCount(sub);
        }
    }
    return product;
}

// FUNCTION: KTSL2 0x14041a1b0
uint32_t Ktsr_FindEntryVariantCount(const void* data, uint32_t size, uint32_t id, uint32_t subId) {
    if (data == NULL || size < 0x40u) {
        return 1;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
    if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
        return 1;
    }
    if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
        return 1;
    }
    if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
        return 1;
    }
    const uint8_t* end = base + *reinterpret_cast<const uint32_t*>(base + 0x1c);
    const uint8_t* cur = base + 0x40;
    while (cur + 8 < end) {
        if (*reinterpret_cast<const uint32_t*>(cur) == 0) {
            break;
        }
        switch (*reinterpret_cast<const uint32_t*>(cur)) {
        case 0x368c88bdu:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return Ktsr_GetSoundVariantCount(cur);
            }
            break;
        case 0xc18ec4c9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                const uint8_t* layer = Ktsr_FindSubLayer(cur, subId);
                return Ktsr_GetLayerVariantCount(layer);
            }
            break;
        case 0xcabe6f83u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return 1;
            }
            break;
        // Kept as a separate case with an identical body: matches the original register allocation.
        case 0xf13bd2a9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return 1;
            }
            break;
        default:
            break;
        }
        cur += *reinterpret_cast<const uint32_t*>(cur + 4);
    }
    return 1;
}

// FUNCTION: KTSL2 0x14041a290
int32_t Ktsr_GetSubEntryCount(
    const void* data,
    uint32_t size,
    uint32_t id,
    uint32_t* outCount,
    const void* startCursor)
{
    if (data == NULL || outCount == NULL) {
        return -1;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
    if (size < 0x40u) {
        return -52;
    }
    if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
        return -52;
    }
    if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
        return -54;
    }
    if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
        return -1;
    }
    const uint8_t* end = base + *reinterpret_cast<const uint32_t*>(base + 0x1c);
    const uint8_t* cur = reinterpret_cast<const uint8_t*>(startCursor);
    if (cur != NULL) {
        if (cur < base || cur >= end) {
            return -1;
        }
    } else {
        cur = base + 0x40;
    }
    while (cur + 8 < end) {
        if (*reinterpret_cast<const uint32_t*>(cur) == 0) {
            break;
        }
        switch (*reinterpret_cast<const uint32_t*>(cur)) {
        case 0x368c88bdu:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                *outCount = 0;
                return 0;
            }
            break;
        // Kept as a separate case with an identical body: matches the original register allocation.
        case 0xf13bd2a9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                *outCount = 0;
                return 0;
            }
            break;
        case 0xc18ec4c9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                *outCount = *reinterpret_cast<const uint32_t*>(cur + 0x30);
                return 0;
            }
            break;
        case 0xcabe6f83u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                *outCount = *reinterpret_cast<const uint32_t*>(cur + 0x1c);
                return 0;
            }
            break;
        default:
            break;
        }
        cur += *reinterpret_cast<const uint32_t*>(cur + 4);
    }
    return -57;
}

// FUNCTION: KTSL2 0x14041a3a0
int32_t Ktsr_GetSubEntryInfoSimple(
    const void* data,
    uint32_t size,
    uint32_t id,
    uint32_t subIndex,
    KtsrEntryInfo* outInfo,
    const void* startCursor)
{
    return Ktsr_GetSubEntryInfo(data, size, id, subIndex, outInfo, NULL, NULL, startCursor);
}

// FUNCTION: KTSL2 0x14041a3e0
int32_t Ktsr_GetSubEntryInfo(
    const void* data,
    uint32_t size,
    uint32_t id,
    uint32_t subIndex,
    KtsrEntryInfo* outInfo,
    char* nameBuf,
    uint32_t* nameLen,
    const void* startCursor)
{
    if (data == NULL || outInfo == NULL) {
        return -1;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
    if (size < 0x40u) {
        return -52;
    }
    if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
        return -52;
    }
    if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
        return -54;
    }
    if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
        return -1;
    }
    const uint8_t* end = base + *reinterpret_cast<const uint32_t*>(base + 0x1c);
    const uint8_t* cur = reinterpret_cast<const uint8_t*>(startCursor);
    if (cur != NULL) {
        if (cur < base || cur >= end) {
            return -1;
        }
    } else {
        cur = base + 0x40;
    }
    while (cur + 8 < end) {
        uint32_t tag = *reinterpret_cast<const uint32_t*>(cur);
        if (tag == 0) {
            break;
        }
        switch (tag) {
        case 0x368c88bdu:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return -63;
            }
            break;
        // Kept as a separate case with an identical body: matches the original register allocation.
        case 0xf13bd2a9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return -63;
            }
            break;
        case 0xc18ec4c9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                if (subIndex >= *reinterpret_cast<const uint32_t*>(cur + 0x30)) {
                    return -63;
                }
                const uint32_t* tbl = reinterpret_cast<const uint32_t*>(cur + *reinterpret_cast<const uint32_t*>(cur + 0x34));
                const uint8_t* sub = cur + tbl[subIndex];
                if (sub == NULL) {
                    return -52;
                }
                outInfo->id = *reinterpret_cast<const uint32_t*>(sub);
                outInfo->type = GetKtsrEntryType(cur);
                outInfo->isLoop = (*reinterpret_cast<const uint32_t*>(sub + 4) >> 2) & 1u;
                outInfo->f0c = *reinterpret_cast<const uint32_t*>(sub + 0x20);
                outInfo->f10 = *reinterpret_cast<const uint32_t*>(sub + 0x10);
                outInfo->variantCount = Ktsr_GetLayerVariantCount(sub);
                if (nameLen != NULL) {
                    uint32_t flags = *reinterpret_cast<const uint32_t*>(sub + 4);
                    if ((flags & 0x100u) != 0) {
                        uint32_t off = *reinterpret_cast<const uint32_t*>(sub + 0x24);
                        const char* src = (off != 0) ? reinterpret_cast<const char*>(sub + off) : NULL;
                        if (nameBuf != NULL) {
                            if (*nameLen != 0) {
                                uint32_t outLen = 0;
                                if (src != NULL) {
                                    bool enc = ((flags >> 10) & 1u) != 0;
                                    outLen = DecodeXorString(nameBuf, *nameLen, src, enc, *reinterpret_cast<const uint32_t*>(base + 0x0c));
                                }
                                *nameLen = outLen;
                            }
                        } else {
                            *nameLen = StrLenU32(src);
                        }
                    } else {
                        *nameLen = 0;
                    }
                }
                return 0;
            }
            break;
        case 0xcabe6f83u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                if (subIndex >= *reinterpret_cast<const uint32_t*>(cur + 0x1c)) {
                    return -63;
                }
                const uint8_t* tbl = cur + *reinterpret_cast<const uint32_t*>(cur + 0x20);
                const uint8_t* sub = tbl + static_cast<size_t>(subIndex) * 12u;
                if (sub == NULL) {
                    return -52;
                }
                outInfo->id = *reinterpret_cast<const uint32_t*>(sub);
                outInfo->type = GetKtsrEntryType(cur);
                outInfo->isLoop = 0;
                outInfo->f0c = 0;
                outInfo->f10 = 0;
                outInfo->variantCount = Ktsr_FindEntryVariantCount(data, size, *reinterpret_cast<const uint32_t*>(sub + 4), *reinterpret_cast<const uint32_t*>(sub + 8));
                if (nameLen != NULL) {
                    uint32_t flags = *reinterpret_cast<const uint32_t*>(cur + 0x0c);
                    if ((flags & 0x100u) != 0) {
                        uint32_t nameTblOff = *reinterpret_cast<const uint32_t*>(cur + 0x28);
                        const char* src;
                        if (nameTblOff != 0) {
                            const uint32_t* nameTbl = reinterpret_cast<const uint32_t*>(cur + nameTblOff);
                            uint32_t off = nameTbl[subIndex];
                            src = (off != 0) ? reinterpret_cast<const char*>(cur + off) : NULL;
                        } else {
                            src = NULL;
                        }
                        if (nameBuf != NULL) {
                            if (*nameLen != 0) {
                                bool enc = ((flags >> 10) & 1u) != 0;
                                *nameLen = DecodeXorString(nameBuf, *nameLen, src, enc, *reinterpret_cast<const uint32_t*>(base + 0x0c));
                            }
                        } else {
                            uint32_t len = 0;
                            const char* p = src;
                            while (*p != '\0') {
                                ++p;
                                ++len;
                            }
                            *nameLen = len;
                        }
                    } else {
                        *nameLen = 0;
                    }
                }
                return 0;
            }
            break;
        default:
            break;
        }
        cur += *reinterpret_cast<const uint32_t*>(cur + 4);
    }
    return -57;
}

// FUNCTION: KTSL2 0x14041a7a0
int32_t Ktsr_GetSubEntryInfoRawName(
    const void* data,
    uint32_t size,
    uint32_t id,
    uint32_t subIndex,
    KtsrEntryInfo* outInfo,
    const char** outName,
    const void* startCursor)
{
    if (data == NULL || outInfo == NULL) {
        return -1;
    }
    const uint8_t* base = reinterpret_cast<const uint8_t*>(data);
    if (size < 0x40u) {
        return -52;
    }
    if (base[0] != 'K' || base[1] != 'T' || base[2] != 'S' || base[3] != 'R') {
        return -52;
    }
    if (*reinterpret_cast<const uint16_t*>(base + 8) != 1u) {
        return -54;
    }
    if (size < *reinterpret_cast<const uint32_t*>(base + 0x18)) {
        return -1;
    }
    const uint8_t* end = base + *reinterpret_cast<const uint32_t*>(base + 0x1c);
    const uint8_t* cur = reinterpret_cast<const uint8_t*>(startCursor);
    if (cur != NULL) {
        if (cur < base || cur >= end) {
            return -1;
        }
    } else {
        cur = base + 0x40;
    }
    while (cur + 8 < end) {
        uint32_t tag = *reinterpret_cast<const uint32_t*>(cur);
        if (tag == 0) {
            break;
        }
        switch (tag) {
        case 0x368c88bdu:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return -63;
            }
            break;
        // Kept as a separate case with an identical body: matches the original register allocation.
        case 0xf13bd2a9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                return -63;
            }
            break;
        case 0xc18ec4c9u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                if (subIndex >= *reinterpret_cast<const uint32_t*>(cur + 0x30)) {
                    return -63;
                }
                const uint32_t* tbl = reinterpret_cast<const uint32_t*>(cur + *reinterpret_cast<const uint32_t*>(cur + 0x34));
                const uint8_t* sub = cur + tbl[subIndex];
                if (sub == NULL) {
                    return -52;
                }
                outInfo->id = *reinterpret_cast<const uint32_t*>(sub);
                outInfo->type = GetKtsrEntryType(cur);
                outInfo->isLoop = (*reinterpret_cast<const uint32_t*>(sub + 4) >> 2) & 1u;
                outInfo->f0c = *reinterpret_cast<const uint32_t*>(sub + 0x20);
                outInfo->f10 = *reinterpret_cast<const uint32_t*>(sub + 0x10);
                outInfo->variantCount = Ktsr_GetLayerVariantCount(sub);
                if (outName != NULL) {
                    if ((*reinterpret_cast<const uint32_t*>(sub + 4) & 0x100u) != 0) {
                        uint32_t off = *reinterpret_cast<const uint32_t*>(sub + 0x24);
                        *outName = (off != 0) ? reinterpret_cast<const char*>(sub + off) : NULL;
                    } else {
                        *outName = NULL;
                    }
                }
                return 0;
            }
            break;
        case 0xcabe6f83u:
            if (*reinterpret_cast<const uint32_t*>(cur + 8) == id) {
                if (subIndex >= *reinterpret_cast<const uint32_t*>(cur + 0x1c)) {
                    return -63;
                }
                const uint8_t* tbl = cur + *reinterpret_cast<const uint32_t*>(cur + 0x20);
                const uint8_t* sub = tbl + static_cast<size_t>(subIndex) * 12u;
                if (sub == NULL) {
                    return -52;
                }
                outInfo->id = *reinterpret_cast<const uint32_t*>(sub);
                outInfo->type = GetKtsrEntryType(cur);
                outInfo->isLoop = 0;
                outInfo->f0c = 0;
                outInfo->f10 = 0;
                outInfo->variantCount = Ktsr_FindEntryVariantCount(data, size, *reinterpret_cast<const uint32_t*>(sub + 4), *reinterpret_cast<const uint32_t*>(sub + 8));
                if (outName != NULL) {
                    const char* src = NULL;
                    if ((*reinterpret_cast<const uint32_t*>(cur + 0x0c) & 0x100u) != 0) {
                        uint32_t nameTblOff = *reinterpret_cast<const uint32_t*>(cur + 0x28);
                        if (nameTblOff != 0) {
                            const uint32_t* nameTbl = reinterpret_cast<const uint32_t*>(cur + nameTblOff);
                            uint32_t off = nameTbl[subIndex];
                            if (off != 0) {
                                src = reinterpret_cast<const char*>(cur + off);
                            }
                        }
                    } else {
                        uint32_t off = *reinterpret_cast<const uint32_t*>(cur + 0x24);
                        if (off != 0) {
                            src = reinterpret_cast<const char*>(cur + off);
                        }
                    }
                    *outName = src;
                }
                return 0;
            }
            break;
        default:
            break;
        }
        cur += *reinterpret_cast<const uint32_t*>(cur + 4);
    }
    return -57;
}

// FUNCTION: KTSL2 0x14041aa80
float LinearToDbClamped(float linear, float minDb) {
    float minLinear;
    if (minDb == -100.0f) {
        minLinear = 1e-5f;
    } else {
        minLinear = expf(minDb / 20.0f * 2.30258512f);
    }
    if (linear <= minLinear) {
        return minDb;
    }
    float db = log10f(linear) * 20.0f;
    return (db > minDb) ? db : minDb;
}

// FUNCTION: KTSL2 0x14041ab20
int32_t GetDelayKtsrSize(const DelayPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateDelayParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x18u);
}

// FUNCTION: KTSL2 0x14041ab80
int32_t GetDelayModeKtsrSize(const DelayModePresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateDelayModeParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x20u);
}

// FUNCTION: KTSL2 0x14041abe0
int32_t GetSimpleEffectKtsrSize(const SimpleEffectInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (in->p0 < 0.0f || in->p0 > 1.0f) {
        return -1;
    }
    if (in->p1 < 0.0f || in->p1 > 10.0f) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x08u);
}

// FUNCTION: KTSL2 0x14041ac50
int32_t GetEqKtsrSize(const EqPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateEqParams(in->bands)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x40u);
}

// FUNCTION: KTSL2 0x14041acb0
int32_t GetReverbKtsrSize(const ReverbPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateReverbParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x2cu);
}

// FUNCTION: KTSL2 0x14041ad10
int32_t GetFilteredDelayKtsrSize(const FilteredDelayPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateFilteredDelayParams(&in->params)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x20u);
}

// FUNCTION: KTSL2 0x14041ad70
int32_t GetDefaultSoundKtsrSize() {
    return 0x170;
}

static inline bool ValidateMatrixSends(const MatrixSendSpec* sends) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (sends[i].flags != 0 && IsNaNFloat(sends[i].gain)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x14041ad80
int32_t GetMatrixKtsrSize(const MatrixPresetInput* in) {
    uint32_t busCount = in->busCount;
    if (busCount < 1 || busCount > 16) {
        return -1;
    }
    if (!ValidateMatrixSends(in->sends)) {
        return -1;
    }
    uint32_t hdrSize = (busCount > 1) ? (busCount * 4u + 0x64u) : 0x60u;
    return static_cast<int32_t>(((hdrSize + 0x0fu) & ~0x0fu) + 0x40u);
}

} // namespace ktsl2
