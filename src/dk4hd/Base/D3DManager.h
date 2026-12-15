#pragma once

#include "DDrawManager.h"

struct SViewportData {
    int nWidth;   // +0x00
    int nHeight;  // +0x04
    int nX;       // +0x08
    int nY;       // +0x0C
    float fMinZ;  // +0x10
    float fMaxZ;  // +0x14
};
static_assert(sizeof(SViewportData) == 0x18, "SViewportData size");

void* GetKtglContext(int nIdx);

class CD3DManager : public CDDrawManager {
public:
    CD3DManager();
    virtual ~CD3DManager();           // slot 0 (0x14003c860)
    virtual BOOL Init(int nParam);    // slot 1 (0x14003c940)
    virtual void Release();           // slot 2 (0x14003ca50)
    virtual BOOL IsInitialized();     // slot 5 (0x14003cb10)

    void InitRenderState();
    void* CreateTextureSurface(const CSize* pSize, int nFlag);
    void Present();
    void ApplyViewport();
    BOOL SetViewport(const RECT* pRect);

    // FUNCTION: DK4HD 0x140066240
    DWORD ConvertColor(DWORD dwColor) {
        return dwColor;
    }

    int m_bD3DInitialized; // +0x60
    RECT m_rcViewport;     // +0x64
};
static_assert(sizeof(CD3DManager) == 0x78, "CD3DManager size");
static_assert(offsetof(CD3DManager, m_bD3DInitialized) == 0x60, "CD3DManager::m_bD3DInitialized");
static_assert(offsetof(CD3DManager, m_rcViewport) == 0x64, "CD3DManager::m_rcViewport");
