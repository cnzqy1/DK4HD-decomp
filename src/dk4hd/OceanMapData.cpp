#include "Base/UiLayout.h"

#include "OceanMapData.h"
#include "Base/File.h"
#include "View.h"

struct SPoint {
    int x;
    int y;
};
static_assert(sizeof(SPoint) == 8, "SPoint size must be 8");

struct SWorldPos {
    int x;
    int y;
    SWorldPos() = default;
    SWorldPos(int nx, int ny) : x(nx), y(ny) {}
    SPoint ToCrustPos() const;
};
static_assert(sizeof(SWorldPos) == 8, "SWorldPos size must be 8");

struct CCrustPos : public tagPOINT {
    SPoint GetWorldPos() const;
};
static_assert(sizeof(CCrustPos) == 8, "CCrustPos size must be 8");

// FUNCTION: DK4HD 0x140183500
COceanMapData::COceanMapData()
{
    m_pMapData = NULL;
}

// FUNCTION: DK4HD 0x140183540
COceanMapData::~COceanMapData()
{
}

// FUNCTION: DK4HD 0x1401835d0
BOOL COceanMapData::Load()
{
    CFile cFile;
    if (!cFile.OpenRead("World.dat", TRUE)) {
        return FALSE;
    }

    DWORD dwSize = cFile.GetSize();
    m_pMapData = new WORD[dwSize / sizeof(WORD)];
    BOOL bRet = (BOOL)cFile.Read(m_pMapData, dwSize);
    cFile.Close();
    return bRet;
}

// FUNCTION: DK4HD 0x140183740
void COceanMapData::Release()
{
    if (m_pMapData != NULL) {
        delete m_pMapData;
        m_pMapData = NULL;
    }
}

// FUNCTION: DK4HD 0x1401837b0
WORD COceanMapData::GetChip(const POINT& ptChip)
{
    return m_pMapData[ptChip.x + ptChip.y * 2500];
}

// FUNCTION: DK4HD 0x1401837f0
BOOL COceanMapData::GetChipRect(RECT& rc, const POINT& ptChip, BOOL* pbCoast)
{
    WORD wChip = GetChip(ptChip);
    rc.left = (wChip % 16) * 16;
    rc.top = (wChip / 16) * 16;
    SetRectWidth(rc, 16);
    SetRectHeight(rc, 16);
    if (pbCoast != NULL) {
        *pbCoast = IsCoast(wChip);
    }
    return !IsOcean(wChip);
}

// FUNCTION: DK4HD 0x140183910
BOOL COceanMapData::SearchOceanChip(const POINT& ptStart, POINT& ptResult, int nDir, int nDist)
{
    int nCurDir = nDir;
    ptResult = ptStart;

    for (int d = nDist; d > 0; --d) {
        do {
            for (int i = 0; i < d; ++i) {
                switch (nCurDir) {
                case 0:
                case 6:
                case 7:
                    ptResult.x--;
                    if (ptResult.x == -1) {
                        ptResult.x = 2499;
                    }
                    break;
                case 2:
                case 3:
                case 4:
                    ptResult.x++;
                    if (ptResult.x == 2500) {
                        ptResult.x = 0;
                    }
                    break;
                }

                switch (nCurDir) {
                case 0:
                case 1:
                case 2:
                    ptResult.y--;
                    break;
                case 4:
                case 5:
                case 6:
                    ptResult.y++;
                    break;
                }

                WORD wChip = GetChip(ptResult);
                if (!IsOcean(wChip)) {
                    goto NEXT_DIR;
                }
            }
            return TRUE;

        NEXT_DIR:
            nCurDir++;
            if (nCurDir == 8) {
                nCurDir = 0;
            }
        } while (nCurDir != nDir);
    }

    return FALSE;
}

// FUNCTION: DK4HD 0x140183b40
BOOL COceanMapData::SearchOceanPos(const POINT& ptPos, POINT& ptResult, int nDir, int nDist)
{
    POINT ptCenter;
    ptCenter.x = ptPos.x / 16;
    ptCenter.y = ptPos.y / 16;

    POINT ptRet;
    if (SearchOceanChip(ptCenter, ptRet, nDir, nDist)) {
        ptResult.x = ptRet.x * 16 + 8;
        ptResult.y = ptRet.y * 16 + 8;
        return TRUE;
    }

    ptResult = ptPos;
    return FALSE;
}

// FUNCTION: DK4HD 0x140183c70
BOOL COceanMapData::IsCoast(WORD wChip)
{
    CPoint pt;
    reinterpret_cast<CSize&>(pt).Set(wChip % 16, wChip / 16);
    return IsCoastChip(pt);
}

// FUNCTION: DK4HD 0x140183d20
BOOL COceanMapData::IsCoastChip(const POINT& pt)
{
    if (pt.y >= 2 && pt.y <= 12) {
        return TRUE;
    }
    if (pt.y == 13 && (pt.x <= 4 || pt.x >= 13)) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140183d90
BOOL COceanMapData::IsLandPos(const POINT& ptPos)
{
    POINT ptWorldChip;
    ptWorldChip.x = ptPos.x / 16;
    ptWorldChip.y = ptPos.y / 16;

    WORD wChip = GetChip(ptWorldChip);
    if (IsOcean(wChip)) {
        return FALSE;
    } else {
        if (IsCoast(wChip)) {
            POINT ptChipIn;
            ptChipIn.x = ptPos.x - ptWorldChip.x * 16;
            ptChipIn.y = ptPos.y - ptWorldChip.y * 16;

            POINT ptChipNext;
            if (ptChipIn.x < 5) {
                ptChipNext = ptWorldChip;
                ptChipNext.x--;
                if (ptChipNext.x < 0) {
                    ptChipNext.x += 2500;
                }
                if (IsLand(GetChip(ptChipNext))) {
                    return TRUE;
                }
            } else if (ptChipIn.x >= 11) {
                ptChipNext = ptWorldChip;
                ptChipNext.x++;
                if (ptChipNext.x >= 2500) {
                    ptChipNext.x -= 2500;
                }
                if (IsLand(GetChip(ptChipNext))) {
                    return TRUE;
                }
            }

            if (ptChipIn.y < 5) {
                ptChipNext = ptWorldChip;
                ptChipNext.y--;
                if (ptChipNext.y < 0) {
                    ptChipNext.y += 1250;
                }
                if (IsLand(GetChip(ptChipNext))) {
                    return TRUE;
                }
            } else if (ptChipIn.y >= 11) {
                ptChipNext = ptWorldChip;
                ptChipNext.y++;
                if (ptChipNext.y >= 1250) {
                    ptChipNext.y -= 1250;
                }
                if (IsLand(GetChip(ptChipNext))) {
                    return TRUE;
                }
            }
            return FALSE;
        } else {
            return TRUE;
        }
    }
}

// FUNCTION: DK4HD 0x1401840c0
BOOL COceanMapData::IsLandChip(const POINT& ptChip)
{
    WORD wChip = GetChip(ptChip);
    return !IsOcean(wChip) && !IsCoast(wChip);
}

// FUNCTION: DK4HD 0x140184160
BOOL COceanMapData::IsNotOceanPos(const POINT& ptPos)
{
    POINT ptWorldChip;
    ptWorldChip.x = ptPos.x / 16;
    ptWorldChip.y = ptPos.y / 16;

    WORD wChip = GetChip(ptWorldChip);
    return !IsOcean(wChip);
}

// FUNCTION: DK4HD 0x140184230
BOOL COceanMapData::IsLand(WORD wChip)
{
    CPoint posChip;
    reinterpret_cast<CSize&>(posChip).Set(wChip % 16, wChip / 16);
    return !IsOceanChip(posChip) && !IsCoastChip(posChip);
}

// FUNCTION: DK4HD 0x140184310
BOOL COceanMapData::IsNearCoastPos(const POINT& ptPos)
{
    POINT ptWorldChip;
    ptWorldChip.x = ptPos.x / 16;
    ptWorldChip.y = ptPos.y / 16;

    if (IsCoast(GetChip(ptWorldChip))) {
        return TRUE;
    }

    POINT ptNextChip;
    ptNextChip.x = ptWorldChip.x;
    ptNextChip.y = ptWorldChip.y + 1;
    if (IsCoast(GetChip(ptNextChip))) {
        return TRUE;
    }

    ptNextChip.y = ptWorldChip.y - 1;
    if (IsCoast(GetChip(ptNextChip))) {
        return TRUE;
    }

    ptNextChip.y = ptWorldChip.y;
    ptNextChip.x = ptWorldChip.x + 1;
    if (ptNextChip.x >= 2500) {
        ptNextChip.x -= 2500;
    }
    if (IsCoast(GetChip(ptNextChip))) {
        return TRUE;
    }

    ptNextChip.x = ptWorldChip.x - 1;
    if (ptNextChip.x < 0) {
        ptNextChip.x += 2500;
    }
    if (IsCoast(GetChip(ptNextChip))) {
        return TRUE;
    }

    return FALSE;
}

// FUNCTION: DK4HD 0x140184510
BOOL COceanMapData::IsOpenSeaChip(POINT& ptChip)
{
    int nDir = 0;
    for (int i = 1; i <= 16; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < i; ++k) {
                switch (nDir) {
                case 0:
                    ptChip.x--;
                    if (ptChip.x == -1) {
                        ptChip.x = 2499;
                    }
                    break;
                case 1:
                    ptChip.y--;
                    break;
                case 2:
                    ptChip.x++;
                    if (ptChip.x == 2500) {
                        ptChip.x = 0;
                    }
                    break;
                default:
                    ptChip.y++;
                    break;
                }

                if (ptChip.y < 0 || ptChip.y >= 1250) {
                    return FALSE;
                } else {
                    WORD wChip = GetChip(ptChip);
                    if (IsLand(wChip)) {
                        return FALSE;
                    }
                }
            }
            nDir++;
            if (nDir == 4) {
                nDir = 0;
            }
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140184720
BOOL COceanMapData::IsOpenSeaPos(const POINT& ptPos)
{
    POINT ptWorldChip;
    ptWorldChip.x = ptPos.x / 16;
    ptWorldChip.y = ptPos.y / 16;

    WORD wChip = GetChip(ptWorldChip);
    if (IsLand(wChip)) {
        return FALSE;
    }
    return IsOpenSeaChip(ptWorldChip);
}

// FUNCTION: DK4HD 0x1401847f0
BOOL COceanMapData::IsOcean(WORD wChip)
{
    CPoint pt;
    reinterpret_cast<CSize&>(pt).Set(wChip % 16, wChip / 16);
    return IsOceanChip(pt);
}

// FUNCTION: DK4HD 0x1401848a0
BOOL COceanMapData::IsOceanChip(const POINT& pt)
{
    if (pt.y <= 1 && pt.x <= 1) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401848e0
BOOL COceanMapData::SearchOceanAndCoastChip(POINT& ptChip)
{
    int nDir = 0;
    for (int i = 1; i < 1250; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < i; ++k) {
                switch (nDir) {
                case 0:
                    ptChip.x--;
                    if (ptChip.x == -1) {
                        ptChip.x = 2499;
                    }
                    break;
                case 1:
                    ptChip.y--;
                    break;
                case 2:
                    ptChip.x++;
                    if (ptChip.x == 2500) {
                        ptChip.x = 0;
                    }
                    break;
                default:
                    ptChip.y++;
                    break;
                }

                if (ptChip.y >= 0 && ptChip.y < 1250) {
                    WORD wChip = GetChip(ptChip);
                    if (IsOcean(wChip) && IsCoast(wChip)) {
                        return TRUE;
                    }
                }
            }
            nDir++;
            if (nDir == 4) {
                nDir = 0;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140184b00
BOOL COceanMapData::AdjustToCoastPos(POINT& ptPos)
{
    POINT ptWorldChip;
    ptWorldChip.x = ptPos.x / 16;
    ptWorldChip.y = ptPos.y / 16;

    WORD wChip = GetChip(ptWorldChip);
    if (IsOcean(wChip)) {
        return FALSE;
    }
    if (IsCoast(wChip)) {
        ptPos.x = ptWorldChip.x * 16 + 8;
        ptPos.y = ptWorldChip.y * 16 + 8;
        return TRUE;
    }
    if (SearchOceanAndCoastChip(ptWorldChip)) {
        ptPos.x = ptWorldChip.x * 16 + 8;
        ptPos.y = ptWorldChip.y * 16 + 8;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140184c50
BOOL COceanMapData::AdjustToCoastWorldPos(SWorldPos& rPos)
{
    SPoint cpt = rPos.ToCrustPos();
    if (AdjustToCoastPos((POINT&)cpt)) {
        *(SPoint*)&rPos = ((CCrustPos&)cpt).GetWorldPos();
        return TRUE;
    }
    return FALSE;
}
