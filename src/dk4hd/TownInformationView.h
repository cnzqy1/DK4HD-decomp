#pragma once

#include "SurfaceSpriteView.h"
#include "Town.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CTownInformationView : public CSurfaceSpriteView {
public:
    CTownInformationView();                                                                   // 0x140268400
    virtual ~CTownInformationView();                                                          // 0x140268650

    virtual void Release();                                                                   // 0x140268e70
    virtual BOOL IsModalBarrier() { return TRUE; }                                            // 0x14026b160

    void ClearSprites();                                                                      // 0x140268960
    BOOL Create(ETown eTown, int nPriority, const POINT& pos, intptr_t nId, CView* pParent);  // 0x140268cb0
    void SetupSprites(ETown eTown, int nPriority);                                            // 0x14026b1a0

    ETown m_eTown;                  // +0xB0
    CSurfaceSprite* m_pBackSprite;  // +0xB8
    CSurfaceSprite* m_pInfoSprite;  // +0xC0
    CSurfaceSprite* m_pBarSprite;   // +0xC8
};
static_assert(sizeof(CTownInformationView) == 0x1C8, "CTownInformationView size");
static_assert(offsetof(CTownInformationView, m_eTown) == 0xB0, "CTownInformationView::m_eTown");
static_assert(offsetof(CTownInformationView, m_pBackSprite) == 0xB8, "CTownInformationView::m_pBackSprite");
static_assert(offsetof(CTownInformationView, m_pInfoSprite) == 0xC0, "CTownInformationView::m_pInfoSprite");
static_assert(offsetof(CTownInformationView, m_pBarSprite) == 0xC8, "CTownInformationView::m_pBarSprite");

#pragma warning(pop)

void DrawTownBaseMarkers(CTown* pTown, CSurface* pSurface, int nFlag);                                 // 0x140268ec0
void DrawTownStatusBar(CSurfaceSprite* pSprite, ETown eTown, int nOffsetY, int nPriority, BOOL bAttach); // 0x140269180
void DrawTownInformation(CSurface* pSurface, ETown eTown, BOOL bDrawBaseMarkers, BOOL bDrawFleet);     // 0x140269870
