#pragma once

#include "ktsl2_mf_decoder.h"
#include <unknwn.h>

namespace ktsl2 {

// Forward-declared COM interfaces for 4 ComPtr destructors (0x14042fac0..0x14042fb50)
struct ComIfaceA : public IUnknown {};
struct ComIfaceB : public IUnknown {};
struct ComIfaceC : public IUnknown {};
struct ComIfaceD : public IUnknown {};

template <typename T>
struct DspComPtr {
    T* m_ptr;

    DspComPtr() : m_ptr(NULL) {}
    ~DspComPtr() noexcept(false);
};

} // namespace ktsl2
