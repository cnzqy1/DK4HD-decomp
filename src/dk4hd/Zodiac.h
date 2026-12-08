#pragma once

class CSurface;

struct SZodiac {
    const char* pszName;
    int         anAbility[6];
};

extern SZodiac g_Zodiac[12];

const SZodiac* GetZodiac(int eZodiac);
CSurface* CreateZodiacSurface(int eZodiac);
