#pragma once
// Minimal matching Steamworks flat C declarations for DK4HD_jp.exe (x64) and DK4HDLauncher.exe (x86).
// The import libraries (lib/win64/steam_api64.lib, lib/win32/steam_api.lib) are generated from the
// complete export tables of the shipped original/steam_api64.dll and original/steam_api.dll
// (FileVersion 6.6.99.59, built 2020-08-30) via scripts/gen_steam_defs.py + scripts/gen_steam_libs.ps1,
// which reproduces every original Steam import hint (e.g. SteamAPI_Init = 879).

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t HSteamPipe;
typedef int32_t HSteamUser;

#if defined(_WIN32)
#define S_API __declspec(dllimport)
#else
#define S_API
#endif

// Core lifecycle APIs imported by DK4HD_jp.exe (x64) and DK4HDLauncher.exe (x86)
S_API bool __cdecl SteamAPI_Init();
S_API void __cdecl SteamAPI_Shutdown();
S_API bool __cdecl SteamAPI_RestartAppIfNecessary(uint32_t unOwnAppID);
S_API HSteamUser __cdecl SteamAPI_GetHSteamUser();
S_API HSteamPipe __cdecl SteamAPI_GetHSteamPipe();

// Internal interface accessors imported by DK4HDLauncher.exe (x86, SDK ~v1.50/v1.51)
S_API void* __cdecl SteamInternal_CreateInterface(const char* ver);
S_API void* __cdecl SteamInternal_ContextInit(void* pContextInitData);
S_API void* __cdecl SteamInternal_FindOrCreateUserInterface(HSteamUser hSteamUser, const char* pszVersion);

#define STEAMCLIENT_INTERFACE_VERSION "SteamClient020"
#define STEAMUSER_INTERFACE_VERSION   "SteamUser021"

#ifdef __cplusplus
}
#endif
