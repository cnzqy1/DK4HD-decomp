#pragma once

#include "BaseTypes.h"

class CConfig {
public:
    CConfig();
    ~CConfig();

    DWORD GetEnvironment();
    void CreateRegistry();
    void DeleteRegistryValues();
    void AdjustScreenMode();
    BOOL IsExistRegistry();
    static BOOL ReadRegDword(HKEY hKey, const char* pszName, DWORD* pdwOut);
    BOOL LoadRegistry();
    void InitDefault();
    static BOOL WriteRegDword(HKEY hKey, const char* pszName, DWORD dwData);
    BOOL SaveRegistry();

    int m_nScreenMode;    // +0x00
    int m_nScreenWidth;   // +0x04
    int m_nScreenHeight;  // +0x08
    int m_nBgmMode;       // +0x0C
    int m_nSeMode;        // +0x10
    int m_nCursorMode;    // +0x14
    int m_nField18;       // +0x18
    int m_nField1C;       // +0x1C
    int m_nField20;       // +0x20
    int m_nField24;       // +0x24
    int m_nFullScreen;    // +0x28
    int m_nField2C;       // +0x2C
    int m_nField30;       // +0x30
    UINT m_uCodePage;     // +0x34
};
static_assert(sizeof(CConfig) == 0x38, "CConfig size");

// Geometry & text measurement helpers (Base/Config.cpp)
int GetMaxInt(int a, int b);
int GetMinInt(int a, int b);

SIZE operator*(const SIZE& a, const SIZE& b);
RECT operator*(const RECT& rc, int n);
RECT operator+(const RECT& a, const RECT& b);
RECT operator&(const RECT& a, const RECT& b);
RECT operator/(const RECT& rc, int n);
RECT operator|(const RECT& a, const RECT& b);

int GetLineLength(const char* psz, int* pnLetter, int* pbExistKanji);
BOOL IntersectRectHelper(const RECT& a, const RECT& b, RECT& rOut);
RECT CalcTextCenterRect(const RECT& rcArea, const char* psz, const SIZE& sizeFont, BOOL bVertical);
BOOL IntersectRectEx(const RECT* pA, const RECT* pB, RECT* pOut);
RECT CalcAspectFitRect(const SIZE& sizeSrc, const RECT& rcArea, DWORD dwScale);
POINT MapPointBetweenRects(const RECT& rc1, const POINT& pt1, const RECT& rc2);
BOOL CalcClippedSubRect(const RECT& rc1, const RECT& rcSub1, const RECT& rc2, RECT* pOut);
SIZE CalcMultiLineTextSize(const char* psz, const SIZE& sizeFont, const SIZE& sizeSpace);
SIZE GetMultiLineTextExtent(const char* psz);
POINT LerpPoint(const POINT& pt1, const POINT& pt2, int nCur, int nMax);
RECT LerpRect(const RECT& rc1, const RECT& rc2, int nCur, int nMax);
BOOL IsValidRect(const RECT& rc);
RECT& InflateRectX(RECT& rc, int dx);
RECT& InflateRectSize(RECT& rc, const SIZE& sz);
RECT& InflateRectAll(RECT& rc, int d);
RECT& InflateRectY(RECT& rc, int dy);
