#pragma once

#include "Base/SurfaceSprite.h"

class CCaptionSurfaceSprite : public CSurfaceSprite {
public:
    CCaptionSurfaceSprite();
    virtual ~CCaptionSurfaceSprite();

    BOOL Create();
    const char* WriteText(const char* pszText);
    void Attach();
};
static_assert(sizeof(CCaptionSurfaceSprite) == 0xF0, "CCaptionSurfaceSprite size");
