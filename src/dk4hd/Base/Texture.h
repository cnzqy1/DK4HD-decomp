#pragma once

#include "Surface.h"

class CTextureSurface : public CSurfaceBase {
public:
    CTextureSurface();
    virtual ~CTextureSurface();                       // slot 0
    virtual BOOL Create(const CSize* pSize);          // slot 1 (0x140066010)
    virtual void Release();                           // slot 2 (0x1400660f0)
    virtual BOOL Restore();                           // slot 4 (0x1400663e0)
    virtual DWORD ConvertColor(DWORD dwColor);        // slot 9 (0x140065f50)
    virtual BOOL IsValid();                           // slot 10 (0x1400662d0)

    BOOL FillRect(const RECT* pRect, DWORD dwColor);
    BOOL LoadFromG1T(const char* pszPath, int nIdx);
};
static_assert(sizeof(CTextureSurface) == 0x78, "CTextureSurface size");

class CTexture : public CTextureSurface {
public:
    CTexture();
    virtual ~CTexture();                              // slot 0
    virtual BOOL Create(const CSize* pSize);          // slot 1 (0x140065fa0)
    virtual void Release();                           // slot 2 (0x1400660b0)
    virtual BOOL Restore();                           // slot 4 (0x140066380)
    virtual BOOL SetColorKey(DWORD dwColor);          // slot 6 (0x1400663f0)
    virtual BOOL ClearColorKey();                     // slot 7 (0x140066350)
    virtual BOOL GetColorKey(DWORD* pColor);          // slot 8 (0x140066200)
    virtual BOOL IsValid();                           // slot 10 (0x140066260)
    virtual BOOL IsTextureReady();                    // slot 11 (0x140066320)

    BOOL IsLost(); // 0x140066310
};
static_assert(sizeof(CTexture) == 0x78, "CTexture size");
