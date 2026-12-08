#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250)
class CStonePushButton : public CSurfaceSprite, public CPushButton {
public:
    CStonePushButton();
    virtual ~CStonePushButton();
    virtual void Release();

    BOOL Create(int nPriority, const POINT* pPos, INT_PTR nId, CView* pParent);
};
static_assert(sizeof(CStonePushButton) == 0x1B8, "CStonePushButton size");

class CStoneWallGameView : public CSurfaceSpriteView {
public:
    CStoneWallGameView();
    virtual ~CStoneWallGameView();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    BOOL Init();
    void PlayEndEffect(BOOL bClear);

    POINT m_aptPos[4];   // +0xB0
    POINT m_aptSize[4];  // +0xD0
    int   m_nStep;       // +0xF0
    int   m_padF4;       // +0xF4
};
static_assert(sizeof(CStoneWallGameView) == 0x1F0, "CStoneWallGameView size");
#pragma warning(pop)

BOOL RunStoneWallGame();
