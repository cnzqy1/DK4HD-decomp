#pragma once

#include "stdafx.h"

namespace CommonUtil {

BOOL StrToInt(LPCTSTR lpszStr, UINT* pVal, int* pSign) throw();
void CalcTextRect(LPCTSTR lpszText, CFont* pFont, int nUnused, LPRECT lpRect, CString* pOutStr, int nMaxWidth) throw();
DWORD CalcTickDiff(DWORD dwStart, DWORD dwEnd) throw();
RECT CenterRect(RECT rcBase, int nWidth, int nHeight) throw();
int ReturnZero() throw();
double PixelToInch(int nPixel, int nDpi) throw();
double PixelToMilli(int nPixel, int nDpi) throw();
int GetLongPathNameEx(LPCTSTR lpszShortPath, LPTSTR lpszLongPath) throw();
int InchToPixel(double dInch, int nDpi) throw();
int MilliToPixel(double dMilli, int nDpi) throw();
int GetRand(int nMax) throw();
SIZE CalcFitSize(int nSrcW, int nSrcH, int nDstW, int nDstH) throw();
void InitRand() throw();
BOOL StrToDouble(double* pOutVal, LPCTSTR lpszStr) throw();
void CalcSquareRect(int nWidth, int nHeight, LPRECT lpRect) throw();
BOOL WINAPI CreateHalftoneBrush(CBrush* pBrush, COLORREF cr1, COLORREF cr2) throw();
BOOL WINAPI FormatNumber(CString& rStr, int nValue, BOOL bZenkaku, BOOL bComma) throw();
BOOL WINAPI DrawTileBitmap(CDC* pDC, CBitmap* pBitmap, LPCRECT lpRect, int nOffsetX, int nOffsetY) throw();
BOOL WINAPI RegisterWindowClass(LPCTSTR lpszClassName, UINT nStyle, HCURSOR hCursor, HBRUSH hbrBackground, HICON hIcon, HICON hIconSm) throw();
int HexToInt(LPCSTR lpszHex) throw();

} // namespace CommonUtil
