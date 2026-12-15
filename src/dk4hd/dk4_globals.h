#pragma once
// Canonical extern declarations for DK4HD_jp.exe (x64) game singletons,
// global arrays, and static data tables.
//
// RULES:
//   - STRICTLY extern declarations only (never place non-const definitions here).
//   - Keep this header strictly 7-bit ASCII (/source-charset:.932).
//   - Every VA below is verified against DK4HD_jp.exe .CRT$XCU / .text$di,
//     .text$yd atexit destructors, and direct RIP-relative references.
//   - Do NOT use IDA's erroneous MFC/ATL FLIRT names (e.g. 0x1442a9650 is
//     CViewManager g_ViewManager, NOT MFC afxDump).

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include "dk4_types.h"

// ---------------------------------------------------------------------------
// 1. Win32 / application globals (src/dk4hd/Base/App.cpp)
// ---------------------------------------------------------------------------

// GLOBAL: DK4HD 0x140696700
extern HINSTANCE g_hInstance;

// GLOBAL: DK4HD 0x140696708
extern HACCEL g_hAccel;

// GLOBAL: DK4HD 0x140696720
// App focus/active state (ctor 0x140032360, .text$di 0x1400253d0).
extern CActiveManager g_ActiveManager;

// ---------------------------------------------------------------------------
// 2. Base engine singletons (src/dk4hd/Base/)
// ---------------------------------------------------------------------------

// GLOBAL: DK4HD 0x144296780
// Size 0x50 bytes (non-RTTI; ctor 0x140039dd0, dtor 0x140039e60, .text$yd 0x14051ef10).
// Note: +0x04 (0x144296784) = backbuffer width, +0x08 (0x144296788) = backbuffer height
// (referenced as g_ScreenHeight in starter main.cpp / per-TU scaling initializers).
extern CConfig g_Config;

// GLOBAL: DK4HD 0x1442967d0
// Size 0xE8 bytes (ctor 0x1400437a0, dtor 0x140043cb0, .text$yd 0x14051ef40).
// Inherits CD3DManager (+0x00), CUpdateRectList (+0x78), CRenderTarget (+0xA8).
extern CDisplayManager g_DisplayManager;

// GLOBAL: DK4HD 0x1442968f0
// Size 0x98 bytes (ctor 0x14004cff0, dtor 0x14004d050, .text$yd 0x14051ef70).
// Inherits CDInputManager (+0x00).
extern CInputManager g_InputManager;

// GLOBAL: DK4HD 0x1442969a8
// Size 0x28 bytes (non-RTTI; ctor 0x14004dd90, .text$di 0x1400255b0).
extern CKtglWrapper g_KtglWrapper;

// 0x1442969d8 (g_texCacheItor, ctor 0x1400529a0) and 0x1442969e0 (g_texCacheMap, ctor 0x140052c80, dtor
// 0x140052e50): a std::map iterator and the std::map of the texture cache, defined in Base/KtglWrapper.cpp.

// GLOBAL: DK4HD 0x1442969f8
// Size 0x28 bytes (ctor 0x140057110, dtor 0x140057160, .text$yd 0x14051efd0).
// Note: m_hWnd is at +0x08 (0x144296a00).
extern CMainWindow g_MainWindow;

// GLOBAL: DK4HD 0x144296a28
// Size 0x508 bytes (non-RTTI; ctor 0x1400592c0, dtor 0x140059540, .text$yd 0x14051f000).
extern CRenderQueue g_RenderQueue;

// ---------------------------------------------------------------------------
// 3. Core game, scene, UI, event & audio singletons (src/dk4hd/)
// ---------------------------------------------------------------------------

// GLOBAL: DK4HD 0x144297880
// Size 0xE8 bytes (ctor 0x1400bca00, dtor 0x1400bd3a0, .text$yd 0x14051f080).
// Inherits CSaveObject (+0x00), CEventSeeker (+0x08), CEventStillManager (+0x48).
extern CEvent g_Event;

// GLOBAL: DK4HD 0x1442988f0
// Size 0x98 bytes (ctor 0x140111880, dtor 0x140111950, .text$yd 0x14051f0b0).
// Inherits CSceneManager (+0x00); there is NO separate global CSceneManager.
extern CDk4Game g_Dk4Game;

// GLOBAL: DK4HD 0x144299d00
// Size 0x22E0 bytes (non-RTTI; ctor 0x140144540, dtor 0x1401445a0, .text$yd 0x14051f0e0).
// Manages JP/mesfile.dk4 two-slot 4 KB block cache and decoded message buffer.
extern CMessage g_Message;

// GLOBAL: DK4HD 0x14429bfe0
// Shared wvsprintfA formatting scratch buffer (Message.cpp).
extern char g_MessageFormatBuf[0x130];

// GLOBAL: DK4HD 0x14429cc10
// Size 0x290 bytes (non-RTTI; ctor 0x140178f10, dtor 0x140179710, .text$yd 0x14051f110).
extern COldMapManager g_OldMap;

// GLOBAL: DK4HD 0x14429e670
// Size 0x378 bytes (ctor 0x1401f35b0, dtor 0x1401f36f0, .text$yd 0x14051f140).
extern CTownRoute g_TownRoute;

// GLOBAL: DK4HD 0x14429f040
// Size 0x728 bytes (ctor 0x140205bd0, dtor 0x140205f60, .text$yd 0x14051f170).
extern CScreenEffect g_ScreenEffect;

// GLOBAL: DK4HD 0x14429f990
// Size 0x130 bytes (non-RTTI; ctor 0x140240720, dtor 0x140240930, .text$yd 0x14051f1a0).
extern CSound g_Sound;

// GLOBAL: DK4HD 0x14429fac0
// Size 0x8010 bytes (ctor 0x140246150, dtor 0x1402461a0, .text$yd 0x14051f1d0).
// 128 x 256-byte cyclic string formatting ring buffer.
extern CRingStringBuffer g_RingStringBuffer;

// GLOBAL: DK4HD 0x1442a95f8
// Size 0x18 bytes (init 0x14002a9d0, dtor 0x1402991d0, .text$yd 0x14051f230).
extern STriggerState g_TriggerState0;

// GLOBAL: DK4HD 0x1442a9610
// Size 0x18 bytes (init 0x14002a970, dtor 0x1402991d0, .text$yd 0x14051f200).
extern STriggerState g_TriggerState1;

// GLOBAL: DK4HD 0x1442a9650
// Size 0xA0 bytes (ctor 0x14029e6d0, dtor 0x14029e920, .text$yd 0x14051f260).
// Inherits CView (+0x00). (IDA FLIRT erroneously names this afxDump.)
extern CViewManager g_ViewManager;

// ---------------------------------------------------------------------------
// 4. World singleton & global entity/lookup arrays (src/dk4hd/)
// ---------------------------------------------------------------------------

// GLOBAL: DK4HD 0x144296f30
// 24 x 0x18 = 0x240 bytes (init 0x1400256d0, .text$yd 0x14051f030 via ??_M).
extern SCabinKind g_CabinKind[NUM_CABINKIND];

// GLOBAL: DK4HD 0x144299050
// 164 x 0x10 = 0xA40 bytes (init 0x140027050 via vector_ctor 0x1400338a0).
extern SJunction g_Junctions[NUM_JUNCTION];

// GLOBAL: DK4HD 0x14429d090
// 200 x 0x1C = 0x15E0 bytes (init 0x140029120 via vector_ctor; SRouteArray uses pack(4)!).
extern SRouteArray g_RouteArrays[NUM_ROUTE];

// GLOBAL: DK4HD 0x1442a9720
// 24 x 0x48 = 0x6C0 bytes (.text$yd 0x14051f290 via ??_M).
extern CVillage g_Villages[NUM_VILLAGE];

// GLOBAL: DK4HD 0x1442a9f50
// Size 0x28 bytes (ctor 0x1402ab440, dtor 0x1402ab670, .text$yd 0x14051f310).
extern SCalendar g_Calendar;

// GLOBAL: DK4HD 0x1442a9f80
// Size 0x1A5E0 bytes (ctor 0x1402a6b50, dtor 0x1402a7340, .text$yd 0x14051f2e0).
// 15-way multiple-inheritance root holding CWorldData + 14 *Element collections.
extern CWorld g_World;

// GLOBAL: DK4HD 0x1442c99d0
// Month start day-of-year lookup table (initialized by CWorldData helper 0x1402abed0).
extern int32_t g_MonthStartDay[12];

// GLOBAL: DK4HD 0x1442c9a00
// Day-of-year (0..364) -> month index (0..11) lookup table (0x1402abed0).
extern int32_t g_DayToMonth[365];
