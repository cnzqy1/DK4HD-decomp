#pragma once

#include "SimpleList.h"

class CSurfaceBase;
class CDk4Mouse;
class CKtglTexture;

class CSurfaceBaseManager : public CSimpleList {
public:
    CSurfaceBaseManager();
    virtual ~CSurfaceBaseManager();

    BOOL Add(CSurfaceBase* pSurf);    // 0x140060170
    BOOL CheckAll();                  // 0x1400601e0
    BOOL Remove(CSurfaceBase* pSurf); // 0x140063e90
    BOOL RestoreAll();                // 0x140063fb0
};
static_assert(sizeof(CSurfaceBaseManager) == 0x18, "CSurfaceBaseManager size");

class CDDrawManager : public CSurfaceBaseManager {
public:
    CDDrawManager();                                // 0x14003d0c0
    virtual ~CDDrawManager();                       // slot 0 (0x14003d330)
    virtual BOOL Init(int nParam);                  // slot 1 (0x14003d8c0)
    virtual void Release();                         // slot 2 (0x14003dba0)
    virtual void RestoreSurfaces(HWND hWnd);        // slot 3 (0x14003d790)
    virtual void OnDeactivate(HWND hWnd);           // slot 4 (0x14003e9e0)
    virtual BOOL IsInitialized();                   // slot 5 (0x14003e8a0)
    virtual void OnActivate(BOOL bActive);          // slot 6 (0x14003ead0)
    virtual void OnDisplayModeChange(BOOL bFlag);   // slot 7 (0x14003ebe0)

    // FUNCTION: DK4HD 0x140035b50
    DWORD ConvertColor(DWORD dwColor) {
        return dwColor;
    }
    BOOL CopyPrimaryToBack();                                                    // 0x14003d810
    CKtglTexture* CreateSurface(const CSize* pSize, int* pOutType, int nFlag); // 0x14003db10
    BOOL Flip();                                                                 // 0x14003df50
    void OnRestoreHelper(int nArg);                                              // 0x14003e5b0
    void UpdateCursor();                                                         // 0x14003efb0
    BOOL IsReady();                                                              // 0x140032d00
    BOOL IsFullscreenMode();                                                     // 0x140032e30

    BOOL m_bInitialized;             // +0x18
    BOOL m_bInactive;                // +0x1C
    BOOL m_bIconic;                  // +0x20
    int m_nWidth;                    // +0x24
    int m_nHeight;                   // +0x28
    int pad_2C;                      // +0x2C
    CKtglTexture* m_pPrimarySurface; // +0x30
    CKtglTexture* m_pBackBuffer;     // +0x38
    CDk4Mouse* m_pMouse;             // +0x40
    HCURSOR m_hCursor;               // +0x48
    BOOL m_bShowSystemCursor;        // +0x50
    int pad_54;                      // +0x54
    DWORD* m_pPalette;               // +0x58
};
static_assert(sizeof(CDDrawManager) == 0x60, "CDDrawManager size");
static_assert(offsetof(CDDrawManager, m_nWidth) == 0x24, "CDDrawManager::m_nWidth");
static_assert(offsetof(CDDrawManager, m_nHeight) == 0x28, "CDDrawManager::m_nHeight");
static_assert(offsetof(CDDrawManager, m_pPrimarySurface) == 0x30, "CDDrawManager::m_pPrimarySurface");
static_assert(offsetof(CDDrawManager, m_pBackBuffer) == 0x38, "CDDrawManager::m_pBackBuffer");
static_assert(offsetof(CDDrawManager, m_pMouse) == 0x40, "CDDrawManager::m_pMouse");
static_assert(offsetof(CDDrawManager, m_hCursor) == 0x48, "CDDrawManager::m_hCursor");
static_assert(offsetof(CDDrawManager, m_bShowSystemCursor) == 0x50, "CDDrawManager::m_bShowSystemCursor");
static_assert(offsetof(CDDrawManager, m_pPalette) == 0x58, "CDDrawManager::m_pPalette");
