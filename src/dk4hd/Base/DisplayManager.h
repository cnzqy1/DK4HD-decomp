#pragma once

#include "D3DManager.h"
#include "Sprite.h"

class CTexture;
class CKtglTexture;
class CKtglVertexBuffer;
struct SSimpleVertex;

class CRectLink : public CSimpleLink {
public:
    CRectLink(const RECT& rc); // 0x1400438c0
    virtual ~CRectLink();      // 0x140043d80

    RECT GetRect() const;      // 0x1400458c0

    RECT m_rc; // +0x18
};
static_assert(sizeof(CRectLink) == 0x28, "CRectLink size");

class CUpdateRectList : public CSimpleList {
public:
    CUpdateRectList();                       // 0x140043b00
    virtual ~CUpdateRectList();              // 0x140043ed0
    virtual BOOL IsForceFullUpdate() const;  // 0x140045fb0

    BOOL AddRect(const RECT& rc);                           // 0x140044560
    void Clear();                                           // 0x140044970
    BOOL IntersectUpdateRect(const RECT& rc, RECT* pOut);   // 0x140045630
    BOOL GetClipRect(const RECT& rc, RECT* pOut);           // 0x140045d10
    BOOL IsFullUpdate();                                    // 0x140045eb0
    void ResetBoundRect(const RECT& rc);                    // 0x140046520
    void SetFullUpdate();                                   // 0x140046970

    RECT m_rcBound;      // +0x18
    BOOL m_bFullUpdate;  // +0x28
};
static_assert(sizeof(CUpdateRectList) == 0x30, "CUpdateRectList size");

struct SSpriteScreenState {
    SSpriteScreenState(const SSpriteScreenState& other);                     // 0x140043bd0
    SSpriteScreenState(BOOL bForceFull, BOOL bFillBg, DWORD dwBgColor);      // 0x140043c40
    virtual ~SSpriteScreenState();                                           // 0x140043f40

    BOOL m_bForceFullUpdate; // +0x08
    BOOL m_bFillBg;          // +0x0C
    DWORD m_dwBgColor;       // +0x10
};
static_assert(sizeof(SSpriteScreenState) == 0x18, "SSpriteScreenState size");

class CSpriteScreen : public CSpriteManager, public CSimpleLink {
public:
    CSpriteScreen(const SSpriteScreenState& state); // 0x140043970
    virtual ~CSpriteScreen();                       // 0x140043dd0

    DWORD GetBgColor();                             // 0x140045850
    const SSpriteScreenState* GetState() const;     // 0x140045cd0

    SSpriteScreenState m_State;   // +0x30
    DWORD m_dwConvertedBgColor;   // +0x48
};
static_assert(sizeof(CSpriteScreen) == 0x50, "CSpriteScreen size");

class CSpriteScreenManager : public CSimpleList {
public:
    CSpriteScreenManager();                   // 0x140043a50
    virtual ~CSpriteScreenManager();          // 0x140043e60

    BOOL Push(CSpriteScreen* pScreen);        // 0x1400444a0
    CSpriteScreen* GetCurrent();              // 0x140045bf0
    const CSpriteScreen* GetCurrent() const;  // 0x140045c60
    BOOL Pop();                               // 0x140045fc0
};
static_assert(sizeof(CSpriteScreenManager) == 0x18, "CSpriteScreenManager size");

class CSylphid {
public:
    CSylphid();               // 0x140043ab0
    virtual void Update();    // slot 0 (0x140045420)
    virtual ~CSylphid();      // slot 1 (0x140043eb0)

    void ExecChain();         // 0x140045430
    void Register();          // 0x140045da0
    void Unregister();        // 0x140046990

    CSylphid* m_pNext;        // +0x08
    BOOL m_bRegistered;       // +0x10
};
static_assert(sizeof(CSylphid) == 0x18, "CSylphid size");

class CDisplayManager : public CD3DManager, public CUpdateRectList, public CRenderTarget {
public:
    CDisplayManager();                                // 0x1400437a0
    virtual ~CDisplayManager();                       // 0x140043cb0
    BOOL Is3D();                                      // 0x1401d9ed0 (PersonInformationView.cpp)
    virtual void Release();                           // CDDrawManager slot 2 (0x140044b10)
    virtual void OnActivate(BOOL bActive);            // CDDrawManager slot 6 (0x140046660)
    virtual void OnDisplayModeChange(BOOL bFlag);     // CDDrawManager slot 7 (0x140046880)

    // CUpdateRectList override
    virtual BOOL IsForceFullUpdate() const;           // slot 1 (0x140045f20)

    // CRenderTarget overrides
    virtual void SetTexture(CTexture* pTex, BOOL bColorKey);                                          // slot 0 (0x1400467b0)
    virtual void ClearTexture();                                                                      // slot 1 (0x140046580)
    virtual BOOL DrawPrimitive(int nPrimType, int nVertType, const SSimpleVertex* pVerts, DWORD dwCount); // slot 2 (0x140044f40)
    virtual BOOL DrawMesh(const RECT* pRect, const SMeshDrawParam* pParam);                           // slot 3 (0x140044cc0)
    virtual BOOL SetRenderState(int nState);                                                          // slot 4 (0x140046790)
    virtual BOOL SetClipRect(const RECT* pRect);                                                      // slot 5 (0x140046730)
    virtual BOOL FillRect(const RECT* pRect, DWORD dwColor, int nAlpha);                              // slot 6 (0x140045350)
    virtual BOOL Blt(CSurfaceBase* pSurf, const RECT* pDst, const RECT* pSrc, DWORD dwFlags, void* pEx); // slot 7 (0x140044880)
    virtual BOOL AddUpdateRect(const RECT& rc);                                                       // slot 8 (0x1400443e0)
    virtual BOOL IntersectClipRect(const RECT& rcIn, RECT* pOut);                                     // slot 9 (0x140045900)

    BOOL Init(int nParam, const SSpriteScreenState* pState);                          // 0x140044a40
    void AddSylphid(CSylphid* pSylphid);                                              // 0x140044510
    void PopSpriteScreen();                                                           // 0x140044bf0
    BOOL PushSpriteScreen(const SSpriteScreenState* pState);                          // 0x1400454a0
    BOOL CopyScreenToSurface(CSurfaceBase* pDst, BOOL bPrimary, const RECT* pRcSrc);  // 0x140045960
    void RemoveSylphid(CSylphid* pSylphid);                                           // 0x140046070
    void Render();                                                                    // 0x140046180
    void SetForceFullUpdate(BOOL bForce);                                             // 0x1400465f0
    void Update();                                                                    // 0x1400469f0

    CRect GetPrimaryRect();                                                           // 0x140035770
    CSize GetPrimarySize();                                                           // 0x140092900

    CSpriteManager* GetCurrentSpriteScreen() {                                        // 0x14005f4b0
        return m_SpriteScreenManager.GetCurrent();
    }

    CSpriteScreenManager m_SpriteScreenManager; // +0xB0
    CSylphid* m_pSylphidHead;                   // +0xC8
    BOOL m_bForceFullUpdate;                    // +0xD0
    CKtglTexture* m_pCurrentTex;                // +0xD8
    BOOL m_bFieldE0;                            // +0xE0
};
static_assert(sizeof(CDisplayManager) == 0xE8, "CDisplayManager size");
static_assert(offsetof(CDisplayManager, m_SpriteScreenManager) == 0xB0, "CDisplayManager::m_SpriteScreenManager");
static_assert(offsetof(CDisplayManager, m_pSylphidHead) == 0xC8, "CDisplayManager::m_pSylphidHead");
static_assert(offsetof(CDisplayManager, m_bForceFullUpdate) == 0xD0, "CDisplayManager::m_bForceFullUpdate");
static_assert(offsetof(CDisplayManager, m_pCurrentTex) == 0xD8, "CDisplayManager::m_pCurrentTex");
static_assert(offsetof(CDisplayManager, m_bFieldE0) == 0xE0, "CDisplayManager::m_bFieldE0");

BOOL IsRectContained(const RECT& rcInner, const RECT& rcOuter); // 0x140045e00

extern CDisplayManager g_DisplayManager; // 0x1442967d0
