#pragma once

#include "Base/BaseTypes.h"

struct SWorldPos;

class COceanMapData {
public:
    COceanMapData();
    virtual ~COceanMapData();

    BOOL Load();
    void Release();
    WORD GetChip(const POINT& ptChip);
    BOOL GetChipRect(RECT& rc, const POINT& ptChip, BOOL* pbCoast);
    BOOL SearchOceanChip(const POINT& ptStart, POINT& ptResult, int nDir, int nDist);
    BOOL SearchOceanPos(const POINT& ptPos, POINT& ptResult, int nDir, int nDist);
    BOOL IsCoast(WORD wChip);
    BOOL IsCoastChip(const POINT& pt);
    BOOL IsLandPos(const POINT& ptPos);
    BOOL IsLandChip(const POINT& ptChip);
    BOOL IsNotOceanPos(const POINT& ptPos);
    BOOL IsLand(WORD wChip);
    BOOL IsNearCoastPos(const POINT& ptPos);
    BOOL IsOpenSeaChip(POINT& ptChip);
    BOOL IsOpenSeaPos(const POINT& ptPos);
    BOOL IsOcean(WORD wChip);
    BOOL IsOceanChip(const POINT& pt);
    BOOL SearchOceanAndCoastChip(POINT& ptChip);
    BOOL AdjustToCoastPos(POINT& ptPos);
    BOOL AdjustToCoastWorldPos(SWorldPos& rPos);

    WORD* m_pMapData; // +0x08
};
static_assert(sizeof(COceanMapData) == 0x10, "COceanMapData size must be 0x10");
