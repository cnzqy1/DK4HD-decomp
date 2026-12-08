#pragma once

#include "stdafx.h"

namespace Registry {

LONG DeleteRegSubKey(HKEY hKeyParent, const std::wstring& strSubKey);
void OpenBaseKey(CRegKey& rKey);
BOOL ReadBinary(HKEY hKeyParent, LPCTSTR lpszSubKey, LPCTSTR lpszEntry, void** ppData, DWORD* pBytes);
BOOL ReadBinary(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, void** ppData, DWORD* pBytes);
float ReadFloat(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, float fDefault);
int ReadInt(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, int nDefault);
CRect ReadRect(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, const CRect& rcDefault);
void ReadString(HKEY hKeyParent, LPCTSTR lpszSubKey, LPCTSTR lpszEntry, LPCTSTR lpszDefault, std::wstring& rStr);
void ReadString(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, LPCTSTR lpszDefault, std::wstring& rStr);
void OpenSubKey(CRegKey& rKey, LPCTSTR lpszSubKey);
void SetAppName(LPCTSTR lpszAppName);
void SetCompanyName(LPCTSTR lpszCompanyName);
BOOL WriteBinary(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, const void* pData, DWORD nBytes);
BOOL WriteFloat(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, float fValue);
BOOL WriteInt(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, int nValue);
BOOL WriteRect(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, const RECT& rcValue);
BOOL WriteString(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, LPCTSTR lpszValue);

} // namespace Registry
