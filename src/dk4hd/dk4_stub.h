#pragma once
// Shared declarations for DK4HD_jp.exe (x64) matching decompilation.
//
// Annotation convention (compatible with reccmp):
//   // FUNCTION: DK4HD 0x140xxxxxx
//   // GLOBAL: DK4HD 0x140xxxxxx
//   // STUB: DK4HD 0x140xxxxxx

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <stdint.h>

// Globals referenced by starter matched function (0x1400251f0)
extern int g_ScreenHeight;
extern int g_ScaledHeight;

void ComputeScaledHeight();
