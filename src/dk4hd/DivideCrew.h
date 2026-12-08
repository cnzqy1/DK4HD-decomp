#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"
#include "Ship.h"

class CFleet;

struct SShipCrew {
    CShip* m_pShip;  // +0x00
    int    m_nCrew;  // +0x08
    int    m_pad0C;  // +0x0C
};
static_assert(sizeof(SShipCrew) == 0x10, "SShipCrew size");

class CCrewData {
public:
    CCrewData();                                // 0x1400b5280

    void AddCrew(int nIndex, int nDelta);          // 0x1400b6120
    void AssignMinAll();                           // 0x1400b6170
    void AssignMaxAll();                           // 0x1400b6200
    void ClearAll();                               // 0x1400b6290
    void ChangeCrew(int nIndex, int nCrew);        // 0x1400b6300
    void DivideAverage();                          // 0x1400b93a0
    void DivideFlagshipFirst();                    // 0x1400b95f0
    void DistributeRest(int nStart);               // 0x1400b97b0
    void DivideMin();                              // 0x1400b9f20
    BOOL Apply();                                  // 0x1400ba3d0
    int  GetTotalCrew() const;                     // 0x1400ba4d0
    int  GetRestCrew() const;                      // 0x1400ba590
    int  GetCrew(int nIndex) const;                // 0x1400ba5e0
    int  GetAssignedCrew() const;                  // 0x1400ba610
    int  GetMaxCrew(int nIndex) const;             // 0x1400ba6a0
    int  GetTotalMaxCrew() const;                  // 0x1400ba6f0
    int  GetMinCrew(int nIndex) const;             // 0x1400ba790
    int  GetTotalMinCrew() const;                  // 0x1400ba7e0
    int  GetShipCount() const;                     // 0x1400bab20
    void Init(int nExtraCrew);                     // 0x1400bab50
    void SetCrew(int nIndex, int nCrew);           // 0x1400bb830
    void SetMaxCrew(int nIndex);                   // 0x1400bb860
    void SetMinCrew(int nIndex);                   // 0x1400bb8d0
    void Reset();                                  // 0x1400bb940
    CShip* GetShip(int nIndex) const;              // 0x1400bb9f0

    int       m_nShipCount;                        // +0x00
    int       m_pad04;                             // +0x04
    SShipCrew m_aShips[5];                         // +0x08..+0x57
    int       m_nTotalCrew;                        // +0x58
    int       m_pad5C;                             // +0x5C
};
static_assert(sizeof(CCrewData) == 0x60, "CCrewData size");

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CCrewView : public CSurfaceSpriteView, public CCrewData {
public:
    CCrewView();                                   // 0x1400b5290
    virtual ~CCrewView();                          // 0x1400b5e50

    virtual void Release();                        // 0x1400b9230
    virtual BOOL IsModalBarrier();                 // 0x1400bacc0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1400b9fd0

    BOOL Create(int nExtraCrew, int nPriority);    // 0x1400b63c0
    RECT GetShipAreaRect(int nIndex);              // 0x1400ba880
    BOOL CheckApply();                             // 0x1400bad20
    void Redraw();                                 // 0x1400bae10

    POINT        m_aPos[32];                       // +0x110..+0x20F
    SIZE         m_aSize[32];                      // +0x210..+0x30F
    RECT         m_rcBottomArea;                   // +0x310..+0x31F
    CSurface*    m_apSurface[3];                   // +0x320..+0x337
};
static_assert(sizeof(CCrewView) == 0x430, "CCrewView size");
static_assert(offsetof(CCrewView, m_aPos) == 0x110, "CCrewView::m_aPos");
static_assert(offsetof(CCrewView, m_aSize) == 0x210, "CCrewView::m_aSize");
static_assert(offsetof(CCrewView, m_rcBottomArea) == 0x310, "CCrewView::m_rcBottomArea");
static_assert(offsetof(CCrewView, m_apSurface) == 0x320, "CCrewView::m_apSurface");

#pragma warning(pop)

BOOL DivideCrew(int nExtraCrew, int nPriority);    // 0x1400b9470
