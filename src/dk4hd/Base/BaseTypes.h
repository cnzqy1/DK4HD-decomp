#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <stdint.h>
#include <stddef.h>

// Shared geometry helpers used across Base/ engine classes.
struct CPoint : public tagPOINT {
    void Set(const RECT& rc) {
        x = rc.left;
        y = rc.top;
    }
    void Set(int nx, int ny) {
        x = nx;
        y = ny;
    }
};
static_assert(sizeof(CPoint) == 8, "CPoint size");

struct CSize : public tagSIZE {
    void Set(int ncx, int ncy) {
        cx = ncx;
        cy = ncy;
    }
};
static_assert(sizeof(CSize) == 8, "CSize size");

struct CRect : public tagRECT {
    POINT GetRectTopLeft() const;  // 0x14002fca0
    SIZE GetRectSize() const;      // 0x140035c20
};
static_assert(sizeof(CRect) == 16, "CRect size");

// 4-float viewport/UV rectangle
struct SKtglFloatRect {
    float left;
    float top;
    float right;
    float bottom;
};
static_assert(sizeof(SKtglFloatRect) == 0x10, "SKtglFloatRect size");

// 4-byte RGBA color (the ktgl colour, KtColor in ktgl's sources)
struct SKtglColor {
    union {
        struct {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            uint8_t a;
        };
        DWORD dw;
    };

    SKtglColor& Set(uint8_t nr, uint8_t ng, uint8_t nb, uint8_t na); // 0x1400466c0
};
static_assert(sizeof(SKtglColor) == 4, "SKtglColor size");

bool operator==(const RECT& a, const RECT& b); // 0x140043fc0
inline bool operator!=(const RECT& a, const RECT& b) {
    return !(a == b);
}
inline BOOL operator!=(const POINT& a, const POINT& b) {
    return (a.x != b.x || a.y != b.y) ? TRUE : FALSE;
}
