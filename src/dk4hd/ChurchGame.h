#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250)
class CSelectPushButton : public CPushButton {
public:
    CSelectPushButton();
    virtual ~CSelectPushButton();

    BOOL Toggle();

    BOOL            m_bSelected; // +0x10
    int32_t         m_pad14;     // +0x14
    CIndicateMarker m_Marker;    // +0x18
};
static_assert(sizeof(CSelectPushButton) == 0x150, "CSelectPushButton size");

class CChurchGameView : public CSurfaceSpriteView {
public:
    CChurchGameView();
    virtual ~CChurchGameView();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    BOOL Init();
    void CheckResult();

    int   m_nMaruCount;    // +0xB0
    int   m_nTargetCount;  // +0xB4
    POINT m_aptPos[26];    // +0xB8
    POINT m_aptSize[26];   // +0x188
    int   m_nRightCount;   // +0x258
    int   m_nWrongCount;   // +0x25C
};
static_assert(sizeof(CChurchGameView) == 0x358, "CChurchGameView size");
#pragma warning(pop)

BOOL RunChurchGame();

// Climate helpers (0x140078660..0x1400789cd, tail of ChurchGame.cpp range in inventory)
class CAngle {
public:
    CAngle(int nAngle);
    void Set(int nAngle);

    uint8_t m_byAngle;
};

struct SClimateStream {
    SClimateStream();

    CAngle m_cAngle; // +0x00
    int    m_nPower; // +0x04
};
static_assert(sizeof(SClimateStream) == 0x08, "SClimateStream size");

class CClimate {
public:
    SClimateStream GetCurrent(const POINT& ptWorld) const;
    SClimateStream GetWind(const POINT& ptWorld, int nMonth) const;
};
