#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429d040
static const POINT s_layoutBoxSize = ScalePoint(POINT{ 114, 114 }, TRUE);

#include "RatGame.h"
#include "SurfaceSpriteView.h"
#include "Character.h"
#include "ViewManager.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"
#include "Base/TextArea.h"

extern char* LongToString(int32_t nVal); // 0x140246370

class CShip;

class CDeckCabinButton : public CPushButton {
public:
    uint8_t m_padC8[0x08];
};
static_assert(sizeof(CDeckCabinButton) == 0xD0, "CDeckCabinButton size");

#pragma warning(push)
#pragma warning(disable: 4250)
class CDeckShipView : public CSurfaceSpriteView {
public:
    CDeckShipView();
    virtual ~CDeckShipView();

    BOOL Create(CShip* pShip, int nMode, int nFlag, CView* pParent);
    void GetCabinNeighbors(EShipCabin eShipCabin, EShipCabin* aeOut);
    CDeckCabinButton* GetCabinButton(int nIdx); // 0x140092840

    uint8_t m_pad[0x488 - 0x1A8];
};
static_assert(sizeof(CDeckShipView) == 0x488, "CDeckShipView size");
#pragma warning(pop)

// CSurfaceTextArea is defined in Base/Surface.h
#define AS_CSIZE_PTR(expr) ((const CSize*)&(const SIZE&)(expr))
#define ZERO_CPOINT() (*(const CPoint*)&(const POINT&)POINT{ 0, 0 })
#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))

class CSound {
public:
    int PauseBgm();                                           // 0x140241a70
    void PlaySe(int nId, int nBus, int nLoop, float fFade);   // 0x140241d80
    void StopSe(int nId, int nFlag);                          // 0x140243100
    int ResumeBgm();                                          // 0x140242b50
    uint8_t m_pad[0x130];
};

class CDk4Game;
class CDk4Game {
public:
    BOOL IsPlaying() const; // 0x140084cb0
};

class CShip {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual int GetCabinKind(EShipCabin eShipCabin);
};

class CFleet {
public:
    CShip* GetFlagShip(); // 0x14009bc20
};

class CFleetElement {
public:
    class CPlayerFleetData* GetPlayerFleet();
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40 [DeckPersonnel.cpp]
};

extern CConfig g_Config;
extern CDisplayManager g_DisplayManager;
extern CSound g_Sound;
extern CDk4Game g_Dk4Game;
extern CViewManager g_ViewManager;

extern CFleetElement* GetFleetElement();
extern int GetCrtRandMod(int nMax);                                                        // 0x140140ab0
extern SIZE MakeSize(int cx, int cy);                                                      // 0x1400360c0
extern RECT MakeRect(const POINT& pt, const POINT& sz);                                    // 0x1400306d0
extern RECT MakeRectWH(int x, int y, int cx, int cy);                                      // 0x140036210
extern POINT ScalePoint(POINT pt, int bFlag);                                              // 0x14002efa0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);     // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern void ShowPostMessageTable(int nMode, const int* panMsgIDs, ...);                    // 0x140147a10
extern void ShowNarrationMessageId(int nMsgID, ...);                                       // 0x1401472a0

extern const int g_anMsgRatStart[];
extern const int g_anMsgRatLose[];
extern const int g_anMsgRatWin[];
extern const int g_anMsgRatCatch[];

static const POINT c_ptZero = { 0, 0 };

struct SRatData {
    DWORD dwHideTick;
    DWORD dwShowTick;
};

static int GetRatCount();
static CShip* GetPlayerFlagShip();
static int GetShipCabinCount();
static DWORD GetNextShowTick();
static DWORD GetNextHideTick();

// FUNCTION: DK4HD 0x1401ecb50
CRatGameView::CRatGameView() {
    m_pDeckShipView = NULL;
    m_nRatMax = 0;
    m_nRatRemain = 0;
    m_pTimerSprite = NULL;
    m_pRemainSprite = NULL;
    for (int i = 0; i < 20; ++i) {
        m_apRatChara[i] = NULL;
        m_aeRatCabin[i] = INVALID_SHIPCABIN;
    }
}

// FUNCTION: DK4HD 0x1401ecc80
CRatGameView::~CRatGameView() {
}

// FUNCTION: DK4HD 0x1401ecce0
static EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401ecd80
BOOL CRatGameView::Init() {
    CView::Create(0, NULL);

    m_pDeckShipView = new CDeckShipView;
    m_pDeckShipView->Create(GetPlayerFlagShip(), 4, 0, this);
    m_pDeckShipView->CView::Open();

    m_nRatMax = GetRatCount();
    m_nRatRemain = m_nRatMax;
    for (int i = 0; i < m_nRatMax; ++i) {
        m_apRatChara[i] = new CCharacter;
        m_apRatChara[i]->Create(0x36, 2);
    }

    CSize size;
    size.cx = 0x100;
    size.cy = 0x40;

    m_pTimerSprite = new CSurfaceSprite;
    m_pTimerSprite->Create(&size);
    m_pTimerSprite->Attach(MakeRect(c_ptZero, AS_PT(size)), 5, NULL);
    CSurface_FillRectColor(m_pTimerSprite, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pTimerSprite, &c_ptZero, -1);

    size = *(const CSize*)&MakeSize(0xA0, 0x20);
    m_pRemainSprite = new CSurfaceSprite;
    m_pRemainSprite->Create(&size);
    m_pRemainSprite->Attach(
        MakeRectWH(g_Config.m_nScreenWidth - size.cx, g_Config.m_nScreenHeight - size.cy, size.cx, size.cy),
        5, NULL);
    CSurface_FillRectColor(m_pRemainSprite, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pRemainSprite, &c_ptZero, -1);

    return TRUE;
}

// FUNCTION: DK4HD 0x1401ed420
void CRatGameView::Release() {
    for (int i = 0; i < 20; ++i) {
        if (m_apRatChara[i] != NULL) {
            m_apRatChara[i]->Destroy();
            delete m_apRatChara[i];
            m_apRatChara[i] = NULL;
        }
    }

    if (m_pTimerSprite != NULL) {
        m_pTimerSprite->Release();
        m_pTimerSprite->Detach();
        delete m_pTimerSprite;
        m_pTimerSprite = NULL;
    }

    if (m_pRemainSprite != NULL) {
        m_pRemainSprite->Release();
        m_pRemainSprite->Detach();
        delete m_pRemainSprite;
        m_pRemainSprite = NULL;
    }

    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x1401ed780
void CRatGameView::PlayLoop() {
    m_pTimerSprite->SetPos(AS_PT(MakeSize((g_Config.m_nScreenWidth - 0x100) / 2, 0x10)));

    CSurfaceTextArea cWriter(m_pTimerSprite);
    cWriter.SetFontSize(AS_CSIZE_PTR(MakeSize(0x18, 0x30)));

    int i;
    SRatData asRatData[20];
    for (i = 0; i < m_nRatMax; ++i) {
        asRatData[i].dwHideTick = 0;
        asRatData[i].dwShowTick = GetNextShowTick();
    }

    PlaceInitialRats();

    DWORD dwStart = g_ViewManager.GetTick();
    int nSec = 0;
    while (nSec < 30 && m_nRatRemain > 0 && reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        CSurface_FillRectColor(m_pTimerSprite, NULL, 0xFF00FF);
        cWriter.DrawTextCenter(LongToString(30 - nSec), 0, ZERO_CPOINT(), NULL);
        m_pTimerSprite->Invalidate();

        while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
            DWORD dwNow = g_ViewManager.GetTick();
            for (i = 0; i < m_nRatMax; ++i) {
                if (m_aeRatCabin[i] != INVALID_SHIPCABIN) {
                    if (m_apRatChara[i]->IsDrawable()) {
                        if (asRatData[i].dwHideTick <= dwNow) {
                            m_apRatChara[i]->SetVisible(FALSE);
                            asRatData[i].dwShowTick = GetNextShowTick();
                        }
                    } else {
                        if (asRatData[i].dwShowTick <= dwNow) {
                            m_apRatChara[i]->SetVisible(TRUE);
                            asRatData[i].dwHideTick = GetNextHideTick();
                            MoveRat(i);
                        }
                    }
                }
            }

            m_dwPauseTime = 0;
            g_ViewManager.PumpMessage();

            if (m_dwPauseTime > 0) {
                dwStart += m_dwPauseTime;
                for (i = 0; i < m_nRatMax; ++i) {
                    if (m_aeRatCabin[i] != INVALID_SHIPCABIN) {
                        m_apRatChara[i]->SetVisible(FALSE);
                        asRatData[i].dwHideTick = GetNextHideTick();
                    }
                }
            }

            DWORD dwElapsed = g_ViewManager.GetElapsedTime(dwStart);
            if (dwElapsed >= 1000) {
                dwStart = g_ViewManager.GetTick();
                break;
            }
        }
        ++nSec;
    }

    if (m_nRatRemain == 0) {
        ShowPostMessageTable(1, g_anMsgRatWin);
    } else {
        ShowPostMessageTable(1, g_anMsgRatLose);
    }
}

// FUNCTION: DK4HD 0x1401ede80
void CRatGameView::DrawRemainCount() {
    CSurface_FillRectColor(m_pRemainSprite, NULL, 0xFF00FF);

    CSurfaceTextArea cWriter(m_pRemainSprite);
    cWriter.SetFontSize(AS_CSIZE_PTR(MakeSize(0x10, 0x20)));
    cWriter.SetTextColor(0xFFEAEAEA);
    cWriter.Printf("\x8e""c\x82\xe8%4s\x95""C", LongToString(m_nRatRemain));
    m_pRemainSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1401ee050
void CRatGameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 0x37 && nId < 0x56) {
        EShipCabin eShipCabin = (EShipCabin)(nId - 0x37);
        if (HasRatInCabin(eShipCabin)) {
            int nTarget = -1;
            int i;
            for (i = 0; i < m_nRatMax; ++i) {
                if (m_aeRatCabin[i] == eShipCabin) {
                    nTarget = i;
                    break;
                }
            }
            if (nTarget < 0 || !m_apRatChara[i]->IsDrawable()) {
                return;
            }

            m_apRatChara[nTarget]->SetVisible(FALSE);
            m_aeRatCabin[nTarget] = INVALID_SHIPCABIN;

            DWORD dwStart = g_ViewManager.GetTick();
            ShowPostMessageTable(1, g_anMsgRatCatch);

            --m_nRatRemain;
            DrawRemainCount();

            m_dwPauseTime = g_ViewManager.GetElapsedTime(dwStart);
        }
    }
}

// FUNCTION: DK4HD 0x1401ee220
static int GetRatCount() {
    int nCount = GetShipCabinCount();
    nCount = (nCount / 4 < 1) ? 1 : (nCount / 4);
    return nCount;
}

// FUNCTION: DK4HD 0x1401ee320
static CShip* GetPlayerFlagShip() {
    return GetFleetElement()->GetPlayerFleetRaw()->GetFlagShip();
}

// FUNCTION: DK4HD 0x1401ee360
static int GetShipCabinCount() {
    int nCount = 0;
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        int nKind = GetPlayerFlagShip()->GetCabinKind(eShipCabin);
        if (nKind >= 0 && nKind < 0x15) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401ee420
static DWORD GetNextShowTick() {
    DWORD dwNow = g_ViewManager.GetTick();
    DWORD adwHide[4] = { 300, 500, 1000, 2000 };
    return dwNow + adwHide[GetCrtRandMod(4)];
}

// FUNCTION: DK4HD 0x1401ee4e0
static DWORD GetNextHideTick() {
    DWORD dwNow = g_ViewManager.GetTick();
    DWORD adwStay[3] = { 300, 500, 1000 };
    return dwNow + adwStay[GetCrtRandMod(3)];
}

// FUNCTION: DK4HD 0x1401ee590
void CRatGameView::PlaceInitialRats() {
    int nCabinCount = GetShipCabinCount();
    for (int i = 0; i < m_nRatMax; ++i) {
        do {
            EShipCabin eCabin = (EShipCabin)GetCrtRandMod(nCabinCount);
            if (!HasRatInCabin(eCabin)) {
                int nKind = GetPlayerFlagShip()->GetCabinKind(eCabin);
                if (nKind >= 0 && nKind < 0x15) {
                    m_aeRatCabin[i] = eCabin;
                }
            }
        } while (m_aeRatCabin[i] == INVALID_SHIPCABIN);
    }
}

// FUNCTION: DK4HD 0x1401ee6a0
BOOL CRatGameView::HasRatInCabin(EShipCabin eShipCabin) {
    for (int i = 0; i < m_nRatMax; ++i) {
        if (m_aeRatCabin[i] == eShipCabin) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401ee730
void CRatGameView::MoveRat(int nRatIndex) {
    EShipCabin aeShipCabin[4];
    m_pDeckShipView->GetCabinNeighbors(m_aeRatCabin[nRatIndex], aeShipCabin);

    int nCount = 0;
    for (int i = 0; i < 4; ++i) {
        if (!HasRatInCabin(aeShipCabin[i])) {
            aeShipCabin[nCount] = aeShipCabin[i];
            ++nCount;
        }
    }

    if (nCount > 0) {
        m_aeRatCabin[nRatIndex] = aeShipCabin[GetCrtRandMod(nCount)];
        CPoint pos = m_pDeckShipView->GetCabinButton(m_aeRatCabin[nRatIndex])->GetScreenPos();
        m_apRatChara[nRatIndex]->ShowAt(pos + ScalePoint(AS_PT(MakeSize(0, 50)), 1));
    }
}

// FUNCTION: DK4HD 0x1401ee980
BOOL RunRatGame() {
    g_DisplayManager.PushSpriteScreen(NULL);
    g_Sound.PauseBgm();
    g_Sound.PlaySe(0x42, 2, 1, 0.0f);

    CRatGameView cView;
    BOOL bResult = cView.Run();

    g_Sound.StopSe(0x42, 0);
    g_Sound.ResumeBgm();
    g_DisplayManager.PopSpriteScreen();

    return bResult;
}

// FUNCTION: DK4HD 0x1401eead0
BOOL CRatGameView::Run() {
    if (Init()) {
        CView::Open();
        ShowStartCountdown();
        PlayLoop();
        CView::Close();
    }
    Release();
    return (m_nRatRemain == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401eeb90
void CRatGameView::ShowStartCountdown() {
    ShowPostMessageTable(1, g_anMsgRatStart);
    ShowNarrationMessageId(0x14E);

    m_pTimerSprite->SetPos(AS_PT(MakeSize((g_Config.m_nScreenWidth - 0x100) / 2, (g_Config.m_nScreenHeight - 0x40) / 2)));

    CSurfaceTextArea cWriter(m_pTimerSprite);
    cWriter.SetFontSize(AS_CSIZE_PTR(MakeSize(0x20, 0x40)));

    cWriter.DrawTextCenter("\x83X\x83^\x81[\x83g", 0, ZERO_CPOINT(), NULL);
    g_ViewManager.Sleep(500);

    for (int i = 3; i > 0; --i) {
        CSurface_FillRectColor(m_pTimerSprite, NULL, 0xFF00FF);
        cWriter.DrawTextCenter(LongToString(i), 0, ZERO_CPOINT(), NULL);
        m_pTimerSprite->Invalidate();
        g_ViewManager.Sleep(1000);
    }

    CSurface_FillRectColor(m_pTimerSprite, NULL, 0xFF00FF);
    cWriter.DrawTextCenter("\x82""f\x82\x8f\x81@\x81I", 0, ZERO_CPOINT(), NULL);
    m_pTimerSprite->Invalidate();
    g_ViewManager.Sleep(500);

    DrawRemainCount();
}
