#pragma once

#include <stddef.h>
#include <stdint.h>

class CTownScene;
class CShip;
class CFleet;

enum EShip {
    SHIP_MIN     = 0,
    NUM_SHIP     = 0xCF,
    INVALID_SHIP = 0xD0,
};

class CShipyard {
public:
    CShipyard();                                                 // 0x140175ab0
    virtual ~CShipyard();                                        // 0x140175ae0

    void Enter(CTownScene* pTownScene);                          // 0x1401775e0

private:
    void AutoRepair();                                           // 0x140175cd0
    void BuyOrderShip();                                         // 0x140175fd0
    void BuyStandardShip();                                      // 0x140176390
    void BuyShip();                                              // 0x140176660
    int GetOrderShipTable(EShip* aeShipTable);                   // 0x140176a90
    int CalcOrderDays(CShip* pShip);                             // 0x140176ce0
    uint32_t GetDamagedShips(CFleet* pFleet, EShip* aeShip);     // 0x140177370
    void RemodelShip();                                          // 0x140177ab0
    void RepairShip();                                           // 0x140177cb0
    void SellShip();                                             // 0x140177fd0
    void RegisterNewShip(CShip* pShip, int eShipTypeOrShip);     // 0x140178a90

public:
    CTownScene* m_pTownScene; // +0x08
};
static_assert(sizeof(CShipyard) == 0x10, "CShipyard size must be 0x10");
static_assert(offsetof(CShipyard, m_pTownScene) == 0x08, "CShipyard::m_pTownScene offset");
