#pragma once

#include <stddef.h>
#include <stdint.h>

class CTownScene;
class CSurfaceSprite;

class CMpRemains {
public:
    CMpRemains();
    virtual ~CMpRemains();

    void Enter(CTownScene* pTownScene, int nType);

private:
    void DoRevisitEvent(int nType);
    void DoDiscoverEvent(int nType);
    void EventType10(int nDay, int nTargetDay);
    void EventType11(int nDay, int nTargetDay, int nSightId);
    void EventType9(int nDay, int nTargetDay);
    void SpreadFashion(int nType);
    void ApplyBonusToOfficers(int nBonusType);

public:
    CTownScene* m_pTownScene;   // +0x08
    CSurfaceSprite* m_pSprite;  // +0x10
};
static_assert(sizeof(CMpRemains) == 0x18, "CMpRemains size must be 0x18");
static_assert(offsetof(CMpRemains, m_pTownScene) == 0x08, "CMpRemains::m_pTownScene offset");
static_assert(offsetof(CMpRemains, m_pSprite) == 0x10, "CMpRemains::m_pSprite offset");
