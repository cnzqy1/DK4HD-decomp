#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

struct SLocalFleet;

class CProxyFleetReportSurfaceSprite : public CSurfaceSprite {
public:
    CProxyFleetReportSurfaceSprite();
    virtual ~CProxyFleetReportSurfaceSprite();

    virtual void Release();

    BOOL Create(POINT posBase, int nPriority, SLocalFleet* pLocalFleet);
    void SlideOut();
    void SlideIn();

    POINT m_aPos[8] = {
        { 0x2E4, 0x07C },
        { 0x312, 0x0BD },
        { 0x312, 0x0F9 },
        { 0x312, 0x136 },
        { 0x39A, 0x136 },
        { 0x39A, 0x0FA },
        { 0x39A, 0x0C0 },
        { 0x1FB, 0x169 },
    };   // +0x98..+0xD7
    SIZE  m_aSize[8] = {
        { 0x1B8, 0x110 },
        { 0x066, 0x020 },
        { 0x066, 0x020 },
        { 0x066, 0x020 },
        { 0x0C2, 0x020 },
        { 0x0C2, 0x020 },
        { 0x0C2, 0x020 },
        { 0x38C, 0x270 },
    };  // +0xD8..+0x117
    POINT m_posOpen;   // +0x118..+0x11F
    POINT m_posClose;  // +0x120..+0x127
};
static_assert(sizeof(CProxyFleetReportSurfaceSprite) == 0x180, "CProxyFleetReportSurfaceSprite size must be 0x180");
static_assert(offsetof(CProxyFleetReportSurfaceSprite, m_aPos) == 0x98, "m_aPos offset");
static_assert(offsetof(CProxyFleetReportSurfaceSprite, m_aSize) == 0xD8, "m_aSize offset");
static_assert(offsetof(CProxyFleetReportSurfaceSprite, m_posOpen) == 0x118, "m_posOpen offset");
static_assert(offsetof(CProxyFleetReportSurfaceSprite, m_posClose) == 0x120, "m_posClose offset");

class CFleetInformationView : public CSurfaceSpriteView {
public:
    CFleetInformationView();
    virtual ~CFleetInformationView();

    virtual void Release();
    virtual BOOL IsModalBarrier() { return TRUE; }
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);

    void Close();
    void Open();
    BOOL Create(int eFleet, BOOL bAllowCommand, int nPriority, const POINT* pPos, intptr_t nId, CView* pParent);
    void DrawInfo();

    POINT m_aPos[15] = {
        { 0x1FB, 0x169 },
        { 0x451, 0x23C },
        { 0x451, 0x282 },
        { 0x482, 0x353 },
        { 0x3C6, 0x353 },
        { 0x3E5, 0x2DE },
        { 0x446, 0x31E },
        { 0x3D0, 0x31E },
        { 0x275, 0x1C4 },
        { 0x26B, 0x206 },
        { 0x265, 0x24F },
        { 0x265, 0x28F },
        { 0x265, 0x2CE },
        { 0x265, 0x311 },
        { 0x265, 0x352 },
    };                               // +0xB0..+0x127
    SIZE  m_aSize[15] = {
        { 0x38C, 0x270 },
        { 0x0D8, 0x040 },
        { 0x0D8, 0x040 },
        { 0x0A8, 0x040 },
        { 0x0A8, 0x040 },
        { 0x12E, 0x020 },
        { 0x0FE, 0x020 },
        { 0x04C, 0x020 },
        { 0x29E, 0x020 },
        { 0x2A6, 0x020 },
        { 0x130, 0x020 },
        { 0x130, 0x020 },
        { 0x130, 0x020 },
        { 0x130, 0x020 },
        { 0x130, 0x020 },
    };                              // +0x128..+0x19F
    int   m_eFleet;                                 // +0x1A0
    CProxyFleetReportSurfaceSprite* m_pProxyReport; // +0x1A8
};
static_assert(sizeof(CFleetInformationView) == 0x2A8, "CFleetInformationView size must be 0x2A8");
static_assert(offsetof(CFleetInformationView, m_aPos) == 0xB0, "m_aPos offset");
static_assert(offsetof(CFleetInformationView, m_aSize) == 0x128, "m_aSize offset");
static_assert(offsetof(CFleetInformationView, m_eFleet) == 0x1A0, "m_eFleet offset");
static_assert(offsetof(CFleetInformationView, m_pProxyReport) == 0x1A8, "m_pProxyReport offset");

void ShowFleetInformationView(int eFleet, BOOL bAllowCommand, const POINT* pPos, int nPriority);

#pragma warning(pop)
