#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "Town.h"

class CSaveDataFile;

enum ERoute {
    ROUTE_MIN     = 0,
    NUM_ROUTE     = 0xC8,
    INVALID_ROUTE = 0xC9,
};

enum ERouteLocator {
    ROUTELOCATOR_START   = 0,
    ROUTELOCATOR_END     = 5,
    NUM_ROUTELOCATOR     = 6,
    INVALID_ROUTELOCATOR = 7,
};

struct SRouteByte {
    uint8_t m_byVal;
    ERoute Get() const; // 0x1401f5c80
};
static_assert(sizeof(SRouteByte) == 1, "SRouteByte size");

struct SRouteLocatorByte {
    uint8_t m_byVal;
    ERouteLocator Get() const; // 0x1401f5cc0
};
static_assert(sizeof(SRouteLocatorByte) == 1, "SRouteLocatorByte size");

struct STownByte {
    uint8_t m_byVal;
    ETown Get() const; // 0x1401f5ec0
};
static_assert(sizeof(STownByte) == 1, "STownByte size");

struct SRoute {
    SRoute();                                                   // 0x1401f34f0

    BOOL IsPlayerShareBoth() const;                             // 0x1401f3fe0
    BOOL HasForceShareBoth(EForce eForce) const;                // 0x1401f4080
    ETown GetTownB() const;                                     // 0x1401f4620
    ETown GetTownA() const;                                     // 0x1401f4670
    ERoute GetID() const;                                       // 0x1401f46c0
    DWORD GetDist() const;                                      // 0x1401f4830
    CLocator* GetLocator(ERouteLocator eLoc) const;             // 0x1401f4850
    int GetLocatorID(ERouteLocator eLoc) const;                 // 0x1401f4920
    int GetPoints(SPoint* pOut) const;                          // 0x1401f4a10
    ERouteLocator GetNextLocator(ERouteLocator eCur, ERouteLocator eEnd) const; // 0x1401f4b00
    ETown GetOtherTown(ETown eTown) const;                      // 0x1401f4d30
    void CalcDist();                                            // 0x1401f52b0
    BOOL IsValidBoth() const;                                   // 0x1401f5770
    BOOL IsInSeaArea(ESeaArea eArea, BOOL bBoth) const;         // 0x1401f58c0
    void SetDist(DWORD dwDist);                                 // 0x1401f5d00

    DWORD m_dwDist;           // +0x00
    int   m_anLocator[6];     // +0x04..+0x1B
};
static_assert(sizeof(SRoute) == 0x1C, "SRoute size must be 0x1C");

struct SRouteArray {
    SRouteArray() noexcept;                                     // 0x1401f35f0

    virtual void Reset() = 0;                                   // slot 0 (+0x00)
    virtual ERoute GetRoute(int nIdx) const = 0;                // slot 1 (+0x08)
    virtual int GetCount() const = 0;                           // slot 2 (+0x10)
    virtual int GetMaxCount() const = 0;                        // slot 3 (+0x18)

    ERoute GetLastRoute() const;                                // 0x1401f45b0
    ERoute GetNextRoute(ERoute eRoute) const;                   // 0x1401f4bb0
    ERoute GetPrevRoute(ERoute eRoute) const;                   // 0x1401f4dc0
    ERoute GetFirstRoute() const;                               // 0x1401f4f70
};
static_assert(sizeof(SRouteArray) == 0x08, "SRouteArray size must be 0x08");

struct STownAccess : public SRouteArray {
    STownAccess() noexcept;                                     // 0x1401f3620

    virtual void Reset();                                       // 0x1401f5bf0
    virtual ERoute GetRoute(int nIdx) const;                    // 0x1401f4ef0
    virtual int GetCount() const;                               // 0x1401f4f40
    virtual int GetMaxCount() const;                            // 0x1401f4f60

    SRouteByte m_abyRoute[0x1C]; // +0x08..+0x23
    uint8_t    m_byCount;        // +0x24
    uint8_t    m_pad25[3];       // +0x25..+0x27
};
static_assert(sizeof(STownAccess) == 0x28, "STownAccess size must be 0x28");

class CRouteNavigator {
public:
    CRouteNavigator();                                          // 0x1401f3500
    virtual ~CRouteNavigator();                                 // 0x1401f3680

    virtual BOOL IsFinished() const;                            // slot 1 (+0x08) 0x1400f8690
    virtual ETown GetDestTown() const;                          // slot 2 (+0x10) 0x1401f4420
    virtual BOOL SetDirectTown(ETown eStartTown, ETown eDestTown); // slot 3 (+0x18) 0x1401f4120

    void Reset();                                               // 0x1400fccb0
    BOOL IsRouteFinished() const;                               // 0x1400f94f0
    ETown GetRouteDestTown() const;                             // 0x1400f43b0
    BOOL AdvanceLocator();                                      // 0x1401f3a10
    CLocator* GetCurLocator() const;                            // 0x1401f4720
    int GetCurLocatorID() const;                                // 0x1401f4780
    CLocator* GetNextLocatorObj() const;                        // 0x1401f48c0
    int GetNextLocatorID() const;                               // 0x1401f4940
    BOOL SetRoute(ERoute eRoute, ETown eStartTown);             // 0x1401f5d20

    SRouteByte        m_byRoute;       // +0x08
    SRouteLocatorByte m_byCurLocator;  // +0x09
    SRouteLocatorByte m_byNextLocator; // +0x0A
    SRouteLocatorByte m_byEndLocator;  // +0x0B
    uint8_t           m_pad0C[4];      // +0x0C..+0x0F
};
static_assert(sizeof(CRouteNavigator) == 0x10, "CRouteNavigator size must be 0x10");

class CTownNavigator : public CRouteNavigator {
public:
    CTownNavigator();                                           // 0x1401f3530
    virtual ~CTownNavigator();                                  // 0x1401f36a0

    virtual BOOL IsFinished() const;                            // slot 1 (+0x08) 0x1401f5620
    virtual ETown GetDestTown() const;                          // slot 2 (+0x10) 0x1401f44a0
    virtual SRouteArray* GetRouteArray();                       // slot 4 (+0x20) 0x1401f4ed0

    BOOL AdvanceRoute();                                        // 0x1401f3910
    BOOL Search(ETown eStartTown, ETown eDestTown, EForce eForce); // 0x1401f4200
    BOOL StartRoute(ETown eStartTown, ETown eDestTown);         // 0x1401f4330
    BOOL Load(CSaveDataFile* pFile);                            // 0x1401f59e0
    BOOL Save(CSaveDataFile* pFile) const;                      // 0x1401f5f00

    STownByte   m_byStartTown; // +0x10
    STownByte   m_byDestTown;  // +0x11
    uint8_t     m_pad12[6];    // +0x12..+0x17
    STownAccess m_Access;      // +0x18..+0x3F
};
static_assert(sizeof(CTownNavigator) == 0x40, "CTownNavigator size must be 0x40");

struct STownNeighbor {
    void Add(ETown eTown);                                      // 0x1401f3860
    int GetCount() const;                                       // 0x1401f4fc0
    BOOL Contains(ETown eTown) const;                           // 0x1401f5830
    void Reset();                                               // 0x1401f5b70

    STownByte m_aData[9]; // +0x00..+0x07 neighbors, +0x08 count
};
static_assert(sizeof(STownNeighbor) == 9, "STownNeighbor size must be 9");

class CTownRoute {
public:
    CTownRoute();                                               // 0x1401f35b0
    virtual ~CTownRoute();                                      // 0x1401f36f0

    int GetConnectTowns(ETown eTown, ETown* paeOut) const;      // 0x1401f44f0
    void Init();                                                // 0x1401f5070
    BOOL IsConnected(ETown eTownA, ETown eTownB) const;         // 0x1401f56c0

    BOOL          m_bInitialized;     // +0x08
    STownNeighbor m_aTown[NUM_TOWN];  // +0x0C..+0x374
    uint8_t       m_pad375[3];        // +0x375..+0x377
};
static_assert(sizeof(CTownRoute) == 0x378, "CTownRoute size must be 0x378");

// Global route data and helpers
extern SRoute     g_RouteArrays[NUM_ROUTE]; // 0x14429d090
extern CTownRoute g_TownRoute;                  // 0x14429e670

SRoute* GetRoute(ERoute eRoute);                // 0x1401f4e90
int GetTownRouteStepCount(ETown eStart, ETown eDest); // 0x1401f4c80
void InitRouteTables();                         // 0x1401f5460
