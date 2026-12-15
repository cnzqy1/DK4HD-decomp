#include "ktsl2_engine_core.h"

namespace ktsl2 {

// Global SoundEngine registry & lock (0x14068b740..0x14068b797, VT 0x1405c1180)
SoundEngineListBase g_soundEngineList;

// Global active playback flag (0x1442ce654)
uint32_t g_activePlaybackFlag = 0;

// Atomic handle sequence counters (0x1442ce628..0x1442ce644)
volatile long g_handleSeq_group = 0;    // 0x1442ce628
volatile long g_handleSeq_emit = 0;     // 0x1442ce634
volatile long g_handleSeq_spatial = 0;  // 0x1442ce638
volatile long g_sfxHandleSeq = 0;       // 0x1442ce63c
volatile long g_memHandleSeq = 0;       // 0x1442ce640
volatile long g_streamHandleSeq = 0;    // 0x1442ce644

// Sentinel invalid position for Ktsl2FileCacher / Ktsl2MemCacher (ktsl2_mf_decoder.cpp)
extern const uint64_t kCacherInvalidPos = 0xffffffffffffffffULL;

} // namespace ktsl2
