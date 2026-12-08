#include "Zodiac.h"

#include <stdint.h>

class CSurfaceBase {
public:
    int LoadFromFile(const char* pszFileName, int nIndex, int nFlag1, int nFlag2);
};

class CSurface : public CSurfaceBase {
public:
    CSurface();
    uint8_t pad_00[0x90];
};
static_assert(sizeof(CSurface) == 0x90, "CSurface size must be 0x90");

// GLOBAL: DK4HD 0x14068ad60
SZodiac g_Zodiac[12] = {
    { "\x8e\x52\x97\x72\x8d\xc0", { 0, 2, 1, 2, 0, 1 } },
    { "\x90\x85\x95\x72\x8d\xc0", { 1, 1, 0, 1, 2, 1 } },
    { "\x8b\x9b\x8d\xc0",         { 1, 1, 1, 2, 1, 0 } },
    { "\x89\xb2\x97\x72\x8d\xc0", { 1, 1, 1, 0, 1, 2 } },
    { "\x89\xb2\x8b\x8d\x8d\xc0", { 2, 1, 1, 1, 1, 0 } },
    { "\x91\x6f\x8e\x71\x8d\xc0", { 1, 1, 1, 1, 0, 2 } },
    { "\x8a\x49\x8d\xc0",         { 0, 1, 2, 1, 1, 1 } },
    { "\x8e\x82\x8e\x71\x8d\xc0", { 1, 0, 2, 1, 2, 0 } },
    { "\x89\xb3\x8f\x97\x8d\xc0", { 2, 1, 0, 1, 1, 1 } },
    { "\x93\x56\x94\x89\x8d\xc0", { 2, 0, 1, 0, 1, 2 } },
    { "\xe5\xb6\x8d\xc0",         { 0, 1, 1, 1, 2, 1 } },
    { "\x8e\xcb\x8e\xe8\x8d\xc0", { 1, 2, 1, 1, 0, 1 } },
};

// FUNCTION: DK4HD 0x1402aef50
const SZodiac* GetZodiac(int eZodiac) {
    if (0 <= eZodiac && eZodiac < 12) {
        return &g_Zodiac[eZodiac];
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402aef90
CSurface* CreateZodiacSurface(int eZodiac) {
    CSurface* pSurface = new CSurface();
    pSurface->LoadFromFile("Zodiac.dk4", eZodiac, 0, 0);
    return pSurface;
}
