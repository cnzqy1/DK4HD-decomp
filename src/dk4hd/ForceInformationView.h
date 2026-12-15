#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"

enum EForce {
    FORCE_MIN     = 0,
    NUM_FORCE     = 25,
    INVALID_FORCE = 26,
};

enum EPerson {
    PERSON_MIN     = 0,
    PERSON_MONSTER = 197,
    NUM_PERSON     = 235,
    INVALID_PERSON = 236,
};

enum ESeaArea {
    SEAAREA_NORTH_EUROPE   = 0,
    SEAAREA_MEDITERRANEAN  = 1,
    SEAAREA_AFRICA         = 2,
    SEAAREA_INDIA          = 3,
    SEAAREA_SOUTHEAST_ASIA = 4,
    SEAAREA_EAST_ASIA      = 5,
    SEAAREA_NEW_WORLD      = 6,
    NUM_SEAAREA            = 7,
    INVALID_SEAAREA        = 8,
};

enum ETown {
    TOWN_MIN     = 0,
    NUM_TOWN     = 97,
    INVALID_TOWN = 98,
};

#pragma warning(push)
#pragma warning(disable: 4250)
class CFaceView : public CPushButton {
public:
    CFaceView(EPerson ePerson);                                               // 0x14010e630
    virtual ~CFaceView();                                                      // 0x14010ef40
    virtual void OnMouseOver(BOOL bOver);                                      // 0x140111610

    EPerson m_ePerson; // +0x10
};
static_assert(sizeof(CFaceView) == 0xD0, "CFaceView size");
static_assert(offsetof(CFaceView, m_ePerson) == 0x10, "CFaceView::m_ePerson");

class CForceInformationView : public CSurfaceSpriteView {
public:
    CForceInformationView();                                                   // 0x14010e7e0
    virtual ~CForceInformationView();                                          // 0x14010f040
    virtual void Release();                                                    // 0x140111110
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x1401113e0
    virtual BOOL IsDraggable();                                                // 0x140111530
    virtual BOOL IsModalBarrier();                                             // 0x140111570
    virtual void OnClose();                                                    // 0x140111590
    virtual void OnOpen();                                                     // 0x140111790

    BOOL Create(EForce eForce, ESeaArea eSeaArea, int nPriority,
                const POINT* pPos, intptr_t nId, CView* pParent);              // 0x14010f3d0

    POINT   m_aPos[18];  // +0x0B0..+0x13F
    POINT   m_aSize[18]; // +0x140..+0x1CF
    EForce m_eForce;    // +0x1D0
};
static_assert(sizeof(CForceInformationView) == 0x2D0, "CForceInformationView size");
static_assert(offsetof(CForceInformationView, m_aPos) == 0x0B0, "CForceInformationView::m_aPos");
static_assert(offsetof(CForceInformationView, m_aSize) == 0x140, "CForceInformationView::m_aSize");
static_assert(offsetof(CForceInformationView, m_eForce) == 0x1D0, "CForceInformationView::m_eForce");
#pragma warning(pop)

void ShowForceInformation(EForce eForce, const POINT* pPos, int nPriority, ESeaArea eSeaArea); // 0x140111180
