#pragma once

#include "Config.h"

extern CConfig g_Config;
POINT ScalePoint(POINT pt, BOOL bScale);
RECT ScaleRect(RECT rc, BOOL bScale);

// The game initializes a private copy of these layout values in each object
// that uses this header. The startup sequence reads the current configuration.
namespace UiLayout {
static const POINT baseInset = { 8, 8 };
static const POINT inset = ScalePoint(baseInset, TRUE);
static const int rowHeight = static_cast<int>(68.0f * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
}
