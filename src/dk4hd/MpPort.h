#pragma once

#include <stddef.h>
#include <stdint.h>

class CTownScene;

class CPort {
public:
    CPort();
    virtual ~CPort();

    uint32_t Enter(CTownScene* pTownScene);

private:
    int AskChangeRate();
    uint32_t CheckSail();
    int GetFoodPrice();
    int GetWaterPrice();
    void DistributeSupply(int nWater, int nFood);
    uint32_t AutoSupply();

public:
    CTownScene* m_pTownScene; // +0x08
};
static_assert(sizeof(CPort) == 0x10, "CPort size must be 0x10");
static_assert(offsetof(CPort, m_pTownScene) == 0x08, "CPort::m_pTownScene offset");
