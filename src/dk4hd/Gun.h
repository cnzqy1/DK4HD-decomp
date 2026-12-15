#pragma once

#include <stddef.h>
#include <stdint.h>

class CDllManager;
class CSurface;
class CFleet;
class CTown;

enum EForce {
    FORCE_MIN     = 0,
    NUM_FORCE     = 0x19,
    INVALID_FORCE = 0x1A,
};

enum ETown {
    TOWN_MIN     = 0,
    NUM_TOWN     = 0x61,
    INVALID_TOWN = 0x62,
};

enum EFleetShip {
    FLEETSHIP_MIN     = 0,
    NUM_FLEETSHIP     = 5,
    INVALID_FLEETSHIP = 6,
};

enum EShip {
    SHIP_MIN     = 0,
    NUM_SHIP     = 0xCF,
    INVALID_SHIP = 0xD0,
};

struct SGameSeed {
    SGameSeed(int nScenario);
    virtual ~SGameSeed();
    void Init(int nScenario, int bFairData);

    int          m_bFairData;         // +0x08
    int          m_nScenario;     // +0x0C
    char         m_szName1[17];   // +0x10..+0x20
    char         m_szName2[17];   // +0x21..+0x31
    char         m_szName3[17];   // +0x32..+0x42
    char         m_szName4[19];   // +0x43..+0x55
    int          m_nBirthMonth;   // +0x58
    int          m_nBirthDay;     // +0x5C
    int          m_anAnswer[3];   // +0x60..+0x6B
    CDllManager* m_pDllMgr;       // +0x70
};
static_assert(sizeof(SGameSeed) == 0x78, "SGameSeed size must be 0x78");

#pragma pack(push, 1)
struct SFixGun {
    char    m_szName[17];
    uint8_t m_byPower;
    uint8_t m_byPrice;
};
#pragma pack(pop)
static_assert(sizeof(SFixGun) == 0x13, "SFixGun size must be 0x13");

int GetGunRange(int nType);
const SFixGun* GetFixGun(int nType);
CSurface* CreateGunSurface(int nIndex);

void ExecAutoSeaBattle(CFleet* pInvadeFleet, CFleet* pTargetFleet);
void ExecAutoTownBattle(CFleet* pFleet, CTown* pTown, EForce eTargetForce);
