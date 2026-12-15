#pragma once

#include <stdint.h>

struct SPoint {
    int x;
    int y;
    SPoint() = default;
    constexpr SPoint(int _x, int _y) : x(_x), y(_y) {}
};
static_assert(sizeof(SPoint) == 8, "SPoint size must be 8");

class CLocator {
public:
    CLocator() noexcept;
    virtual SPoint GetPos() const = 0;
    virtual SPoint GetHarbourPos() const;
    virtual SPoint GetLocatePos() const;
    virtual int GetLocatorObject() const = 0;

    const char* GetCoordString() const; // 0x140150e10 (MpBar.cpp)
};
static_assert(sizeof(CLocator) == 8, "CLocator size must be 8");

struct SJunction : public CLocator {
    SPoint m_Pos;

    SJunction();
    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    int GetID() const;
};
static_assert(sizeof(SJunction) == 0x10, "SJunction size must be 0x10");

SJunction* GetJunction(int eJunction);
void InitJunctions();
