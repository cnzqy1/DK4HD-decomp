#include "Base/UiLayout.h"

#include "SelectShip.h"
#include "AcrossGame.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"
#include "Sound.h"
#include <stdlib.h>

// ============================================================================
// External declarations and lightweight forward types
// ============================================================================

class CMobileShip : public CShipObject {};

class CTown {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;

    void ApplyStatePriceRate(uint32_t* pdwValue) const; // 0x140261ac0
};

class CPerson {
public:
    virtual void Vfn00();
    virtual void Vfn08();
    virtual void Vfn10();
    virtual void Vfn18();
    virtual void Vfn20();
    virtual void Vfn28();
    virtual void Vfn30();
    virtual void Vfn38();
    virtual const char* GetName() const; // +0x40
};

class CItem {
public:
    CSurface* CreateSurface32() const; // 0x1401288f0
};

class CTradingItem {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const; // +0x10

    int GetID() const;                // 0x1402903c0
    int GetGoldRoadState() const;     // 0x14011bcd0
    CSurface* CreateSmallIconSurface() const; // 0x140290c80

    uint32_t GetBuyPrice() const;     // 0x14022cb90
    int GetBuyTown() const;           // 0x14022cbb0
    uint32_t GetGoldRoadReward() const; // 0x14022d190
    uint32_t GetSellPrice() const;    // 0x14022d1b0
    int GetSellTown() const;          // 0x14022d1d0

    uint8_t  m_pad08[0x18];
    int      m_eBuyTown;              // +0x20
    int      m_eSellTown;             // +0x24
    uint32_t m_dwBuyPrice;            // +0x28
    uint32_t m_dwSellPrice;           // +0x2C
    uint32_t m_dwGoldRoadReward;      // +0x30
    uint8_t  m_pad34[0x0C];
};
static_assert(sizeof(CTradingItem) == 0x40, "CTradingItem size");

class CTradingItemElement {
public:
    CTradingItem* Get(int nId); // 0x1400bc550
};

class CWorld;
extern CWorld g_World; // 0x1442a9f80
#define g_WorldBytes (reinterpret_cast<uint8_t*>(&g_World))

class CFleet {
public:
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
};
class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

enum EFigureHead;
enum EItem;
enum EShip;

struct SFixGun {
    const char* GetName() const; // 0x1400a7fa0 (DeckRemodel.cpp)
};

extern CDisplayManager g_DisplayManager; // 0x1442967d0
extern CSound g_Sound;                   // 0x14429f990
extern CConfig g_Config;                 // 0x144296780
#define g_nScreenWidth g_Config.m_nScreenWidth
#define g_nScreenHeight g_Config.m_nScreenHeight
extern const POINT POS_ZERO;             // 0x140592f00

extern POINT ScalePoint(POINT pt, BOOL bScale);                     // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                        // 0x14002f050
extern RECT MakeRectLTRB(int l, int t, int r, int b);               // 0x1400307c0
extern RECT MakeRectSize(const POINT& pos, const POINT& size);      // 0x1400308a0
extern POINT GetRectTopLeft(const RECT& rc);                        // 0x14002fca0
extern POINT operator+(const POINT& a, const POINT& b);             // 0x14002c620
extern POINT operator-(const POINT& a, const POINT& b);             // 0x14002c590

extern int MakeObjectID(int eType, int nIndex);                     // 0x1400bbc80
extern int DeckMinInt(int a, int b);                                // 0x140094060
extern CMobileShip* GetMobileShip(int nId);                         // 0x1400bbc40
extern CTradingItem* GetTradingItem(int nId);                       // 0x1400bc510
extern CTown* GetTownByID(int eTown);                               // 0x1400a8330
extern CItem* GetItem(int nItemID);                                 // 0x14006fe40
extern EItem GetItemFromFigureHead(EFigureHead eFigureHead);        // 0x140127a50
extern CSurface* CreateGunSurface(int nType);                       // 0x140123380
extern const SFixGun* GetFixGun(int nType);                         // 0x140123340
extern char* LongToString(int32_t nValue);                          // 0x140246370
extern SIZE GetRectSize(const RECT& rc);                            // 0x140035c20
extern CFleetElement* GetFleetElement();                            // 0x1402a7c30
extern int GetTagManagerActiveTag(const CTagButtonManager* pMgr);   // 0x140134ce0

#define CFleet_GetShips(f, o, flt, b) ((f)->GetShipIDs((o), (flt), (b)))
#define CFleet_IsEmpty(f) ((f)->IsPlayerFleet())
#define CFleet_GetShip(f, i) ((f)->GetShipID((i)))
#define CFleet_GetAdmiral(f) ((f)->GetLeaderPerson())
#define CShip_GetLoad(s, i) (reinterpret_cast<SShipLoad*>((const_cast<CShip*>(s))->GetLoad((i))))
#define CTagButtonManager_GetActiveTag GetTagManagerActiveTag
#define CSurfaceTextArea_SetPos(a, pt) ((a)->SetPos(pt))
#define CTextArea_SetPosXY(a, x, y) (reinterpret_cast<CTextArea*>(a)->SetPosXY((x), (y)))
#define CSurfaceTextArea_SetFontSizeRef(a, sz) ((a)->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(sz))))
#define CSurfaceTextArea_DrawTextCenterPt(a, t, v, pt, st) ((a)->DrawTextCenter((t), (v), *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(pt)), (st)))

enum EMobileShip {
    MOBILESHIP_MIN = 0,
    NUM_MOBILESHIP = 0x14,
};

// ============================================================================
// Enum pre-increment operators
// ============================================================================

// FUNCTION: DK4HD 0x140226360
static EMobileShip& operator++(EMobileShip& rVal) {
    rVal = static_cast<EMobileShip>(static_cast<int>(rVal) + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140226390
static EShipLoad& operator++(EShipLoad& rVal) {
    rVal = static_cast<EShipLoad>(static_cast<int>(rVal) + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402263c0
static EShipMast& operator++(EShipMast& rVal) {
    rVal = static_cast<EShipMast>(static_cast<int>(rVal) + 1);
    return rVal;
}

// ============================================================================
// CGoldRoadInfomationView
// ============================================================================

// FUNCTION: DK4HD 0x1402238c0
CGoldRoadInfomationView::CGoldRoadInfomationView()
    : m_nMaxDisp(5),
      m_aSize{
          { 1920, 1080 },
          { 512, 130 },
          { 1405, 150 },
          { 172, 67 },
          { 112, 112 },
      },
      m_aRect{
          { 0, 0, 1920, 1080 },
          { 704, 20, 1216, 150 },
          { 254, 164, 1659, 314 },
          { 254, 315, 1659, 465 },
          { 254, 466, 1659, 616 },
          { 254, 617, 1659, 767 },
          { 254, 768, 1659, 918 },
          { 1699, 900, 1867, 964 },
          { 1699, 980, 1867, 1044 },
          { 32, 19, 144, 131 },
      },
      m_aTextPos{
          { 170, 28 },
          { 511, 28 },
          { 170, 84 },
          { 511, 84 },
          { 793, 28 },
          { 1055, 28 },
          { 793, 84 },
          { 1055, 84 },
      },
      m_pBackBtn(NULL),
      m_pRewardBtn(NULL),
      m_pProfitBtn(NULL),
      m_pTitleSprite(NULL),
      m_bRewardMode(1) {
    for (int i = 0; i < m_nMaxDisp; ++i) {
        m_apRowSprite[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140225810
CGoldRoadInfomationView::~CGoldRoadInfomationView() {
}

// FUNCTION: DK4HD 0x140226840
BOOL CGoldRoadInfomationView::Create(int nPriority) {
    m_nPriority = nPriority;
    m_nItemCount = 0;
    for (int i = 0; i < 0x69; ++i) {
        m_anItemId[i] = 0;
        m_anSortReward[i] = 0;
        m_anSortProfit[i] = 0;
    }
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = reinterpret_cast<CTradingItemElement*>(g_WorldBytes + 0x184E8)->Get(i);
        if (pItem->GetGoldRoadState() >= 4) {
            m_anItemId[m_nItemCount] = i;
            m_nItemCount++;
        }
    }
    SortItems();

    if (CSurfaceSpriteView::Create(m_nPriority, ScaleRect(m_aRect[0], TRUE), -1, NULL)) {
        LoadG1TEx("GoldRoad.dk4", 3, NULL, NULL, 0, 0);

        m_pTitleSprite = new CSurfaceSprite();
        m_pTitleSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(m_aSize[1], TRUE))));
        m_pTitleSprite->LoadG1TEx("GoldRoad.dk4", 4, NULL, NULL, 0, 0);

        CSurfaceTextArea cWriterTitle(m_pTitleSprite);
        CSurfaceTextArea_SetFontSizeRef(&cWriterTitle, ScalePoint((POINT{ 25, 50 }), TRUE));
        cWriterTitle.SetTextColor(0xFFB0E2F5);
        CSurfaceTextArea_DrawTextCenterPt(&cWriterTitle, "\x89\xa9\x8b\xe0\x8dq\x98H", FALSE, (POINT{ 0, 0 }), NULL);

        m_pTitleSprite->Attach(ScaleRect(m_aRect[1], TRUE), m_nPriority, NULL);
        m_pTitleSprite->Invalidate();

        POINT point = ScalePoint(POINT{ 18, 36 }, TRUE);
        (void)point;

        m_pRewardBtn = new CStandardGraphicalButton();
        m_pRewardBtn->Create(nPriority, ScaleRect(m_aRect[7], TRUE), 2, this,
                             "InfoBox.dk4", 0x3B, "\x95\xf1\x8f\xa7\x8b\xe0", TRUE, NULL, FALSE);
        if (!m_bRewardMode) {
            m_pRewardBtn->Open();
        }

        m_pProfitBtn = new CStandardGraphicalButton();
        m_pProfitBtn->Create(nPriority, ScaleRect(m_aRect[7], TRUE), 3, this,
                             "InfoBox.dk4", 0x3B, "\x97\x98\x89v\x97\xa6", TRUE, NULL, FALSE);
        if (m_bRewardMode) {
            m_pProfitBtn->Open();
        }

        m_pBackBtn = new CStandardGraphicalButton();
        m_pBackBtn->Create(nPriority, ScaleRect(m_aRect[8], TRUE), 1, this,
                           "InfoBox.dk4", 0x3B, "\x96\xdf\x82\xe9", TRUE, NULL, FALSE);
        m_pBackBtn->Open();

        UpdateRows();
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140228ce0
void CGoldRoadInfomationView::Release() {
    CView::Release();
    if (m_pTitleSprite) {
        m_pTitleSprite->Release();
        m_pTitleSprite->Detach();
        delete m_pTitleSprite;
        m_pTitleSprite = NULL;
    }
    for (int i = 0; i < m_nMaxDisp; ++i) {
        if (m_apRowSprite[i]) {
            m_apRowSprite[i]->Release();
            m_apRowSprite[i]->Detach();
            delete m_apRowSprite[i];
            m_apRowSprite[i] = NULL;
        }
    }
    DestroyChildren();
}

// FUNCTION: DK4HD 0x14022c6a0
void CGoldRoadInfomationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 1:
        g_Sound.PlaySe(0x10, 2, 1, 0.0f);
        EndModal(1, TRUE);
        break;
    case 2:
        m_bRewardMode = !m_bRewardMode;
        m_pRewardBtn->Close();
        m_pProfitBtn->Open();
        UpdateRows();
        break;
    case 3:
        m_bRewardMode = !m_bRewardMode;
        m_pProfitBtn->Close();
        m_pRewardBtn->Open();
        UpdateRows();
        break;
    }
}

// FUNCTION: DK4HD 0x14022cbe0
CView* CGoldRoadInfomationView::GetCancelView() {
    CView* pChild = GetChild(1);
    if (pChild) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14022cde0
CView* CGoldRoadInfomationView::GetFirstFocusView() {
    CView* pChild = GetChild(1);
    if (pChild) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14022dbb0
void CGoldRoadInfomationView::UpdateRows() {
    for (int i = 0; i < m_nMaxDisp; ++i) {
        if (m_apRowSprite[i]) {
            m_apRowSprite[i]->Release();
            m_apRowSprite[i]->Detach();
            delete m_apRowSprite[i];
            m_apRowSprite[i] = NULL;
        }
    }

    int nDisp = DeckMinInt(m_nItemCount, m_nMaxDisp);
    for (int i = 0; i < nDisp; ++i) {
        m_apRowSprite[i] = new CSurfaceSprite();
        m_apRowSprite[i]->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(m_aSize[2], TRUE))));
        m_apRowSprite[i]->LoadG1TEx("GoldRoad.dk4", 5, NULL, NULL, 0, 0);

        CTradingItem* pItem = reinterpret_cast<CTradingItemElement*>(g_WorldBytes + 0x184E8)->Get(
            m_bRewardMode ? m_anSortReward[i] : m_anSortProfit[i]);
        if (pItem) {
            RECT rect = ScaleRect(m_aRect[9], TRUE);
            m_apRowSprite[i]->LoadG1TEx("TItem48.dk4", pItem->GetID(), &rect, NULL, 0, 0);

            POINT tempPoint;
            CSurfaceTextArea cWriter(m_apRowSprite[i]);
            CSurfaceTextArea_SetFontSizeRef(&cWriter, ScalePoint((POINT{ 20, 40 }), TRUE));

            cWriter.SetTextColor(0xFFEAEAEA);
            tempPoint = ScalePoint(m_aTextPos[0], TRUE);
            CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
            cWriter.DrawText("\x8c\xf0\x88\xd5\x95i", FALSE, NULL);

            cWriter.SetTextColor(0xFFB0E2F5);
            tempPoint = ScalePoint(m_aTextPos[1], TRUE);
            CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
            cWriter.DrawText(pItem->GetName(), FALSE, NULL);

            if (m_bRewardMode) {
                cWriter.SetTextColor(0xFFEAEAEA);
                tempPoint = ScalePoint(m_aTextPos[2], TRUE);
                CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
                cWriter.DrawText("\x94\xad\x8c\xa9\x95\xf1\x8f\xa7\x8b\xe0", FALSE, NULL);

                cWriter.SetTextColor(0xFFB0E2F5);
                tempPoint = ScalePoint(m_aTextPos[3], TRUE);
                CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
                cWriter.DrawText(LongToString(pItem->GetGoldRoadReward()), FALSE, NULL);
            } else {
                cWriter.SetTextColor(0xFFEAEAEA);
                tempPoint = ScalePoint(m_aTextPos[2], TRUE);
                CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
                cWriter.DrawText("\x97\x98\x89v\x97\xa6", FALSE, NULL);

                cWriter.SetTextColor(0xFFB0E2F5);
                int nRate = static_cast<int>((static_cast<double>(pItem->GetSellPrice()) /
                                              static_cast<double>(pItem->GetBuyPrice())) * 100.0);
                tempPoint = ScalePoint(m_aTextPos[3], TRUE);
                CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
                cWriter.DrawText(LongToString(nRate), FALSE, NULL);
            }

            cWriter.SetTextColor(0xFFEAEAEA);
            tempPoint = ScalePoint(m_aTextPos[4], TRUE);
            CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
            cWriter.DrawText("\x8dw\x93\xfc\x93s\x8es", FALSE, NULL);

            cWriter.SetTextColor(0xFFB0E2F5);
            tempPoint = ScalePoint(m_aTextPos[5], TRUE);
            CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
            cWriter.DrawText(GetTownByID(pItem->GetBuyTown())->GetName(), FALSE, NULL);

            cWriter.SetTextColor(0xFFEAEAEA);
            tempPoint = ScalePoint(m_aTextPos[6], TRUE);
            CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
            cWriter.DrawText("\x94\x84\x8bp\x93s\x8es", FALSE, NULL);

            cWriter.SetTextColor(0xFFB0E2F5);
            tempPoint = ScalePoint(m_aTextPos[7], TRUE);
            CTextArea_SetPosXY(&cWriter, tempPoint.x, tempPoint.y);
            cWriter.DrawText(GetTownByID(pItem->GetSellTown())->GetName(), FALSE, NULL);
        }

        m_apRowSprite[i]->Attach(ScaleRect(m_aRect[i + 2], TRUE), m_nPriority, NULL);
        m_apRowSprite[i]->Invalidate();
    }
}

// FUNCTION: DK4HD 0x14022ee50
void CGoldRoadInfomationView::SortItems() {
    int nIndexBuf[0x69];
    for (int i = 0; i < 0x69; ++i) {
        nIndexBuf[i] = -1;
    }

    for (int i = 0; i < m_nItemCount; ++i) {
        CTradingItem* pItemI = reinterpret_cast<CTradingItemElement*>(g_WorldBytes + 0x184E8)->Get(m_anItemId[i]);
        int nLess = 0;
        for (int j = 0; j < m_nItemCount; ++j) {
            CTradingItem* pItemJ = reinterpret_cast<CTradingItemElement*>(g_WorldBytes + 0x184E8)->Get(m_anItemId[j]);
            if (pItemI->GetGoldRoadReward() > pItemJ->GetGoldRoadReward()) {
                nLess++;
            }
        }
        for (;;) {
            int nPos = (m_nItemCount - 1 - nLess < 0) ? 0 : (m_nItemCount - 1 - nLess);
            if (nIndexBuf[nPos] == -1) {
                nIndexBuf[nPos] = m_anItemId[i];
                break;
            } else {
                nLess++;
            }
        }
    }
    for (int i = 0; i < m_nItemCount; ++i) {
        m_anSortReward[i] = nIndexBuf[i];
    }

    for (int i = 0; i < 0x69; ++i) {
        nIndexBuf[i] = -1;
    }

    for (int i = 0; i < m_nItemCount; ++i) {
        CTradingItem* pItemI = reinterpret_cast<CTradingItemElement*>(g_WorldBytes + 0x184E8)->Get(m_anItemId[i]);
        int nLess = 0;
        for (int j = 0; j < m_nItemCount; ++j) {
            CTradingItem* pItemJ = reinterpret_cast<CTradingItemElement*>(g_WorldBytes + 0x184E8)->Get(m_anItemId[j]);
            if ((static_cast<double>(pItemI->GetSellPrice()) / static_cast<double>(pItemI->GetBuyPrice())) >
                (static_cast<double>(pItemJ->GetSellPrice()) / static_cast<double>(pItemJ->GetBuyPrice()))) {
                nLess++;
            }
        }
        for (;;) {
            int nPos = (m_nItemCount - 1 - nLess < 0) ? 0 : (m_nItemCount - 1 - nLess);
            if (nIndexBuf[nPos] == -1) {
                nIndexBuf[nPos] = m_anItemId[i];
                break;
            } else {
                nLess++;
            }
        }
    }
    for (int i = 0; i < m_nItemCount; ++i) {
        m_anSortProfit[i] = nIndexBuf[i];
    }
}

// ============================================================================
// CSelectShipDrawLine
// ============================================================================

// FUNCTION: DK4HD 0x140224050
CSelectShipDrawLine::CSelectShipDrawLine(CTagButtonManager* pTagMgr, CSelectShipPalam* pParam)
    : m_aPos{
          { 22, 14 },
          { 35, 142 },
          { 771, 32 },
          { 885, 32 },
          { 990, 32 },
          { 768, 124 },
          { 834, 124 },
          { 900, 124 },
          { 965, 124 },
          { 1032, 124 },
          { 643, 88 },
          { 654, 30 },
          { 773, 84 },
          { 385, 138 },
          { 385, 84 },
          { 385, 30 },
          { 151, 84 },
          { 151, 30 },
          { 560, 138 },
          { 560, 84 },
          { 560, 30 },
          { 305, 84 },
          { 305, 30 },
          { 415, 141 },
          { 960, 141 },
          { 879, 141 },
          { 789, 141 },
          { 1037, 123 },
          { 153, 54 },
          { 229, 54 },
          { 681, 54 },
          { 777, 85 },
          { 965, 83 },
          { 777, 31 },
          { 965, 29 },
          { 312, 14 },
          { 433, 14 },
          { 554, 14 },
      },
      m_aSize{
          { 112, 112 },
          { 313, 28 },
          { 83, 28 },
          { 75, 28 },
          { 79, 28 },
          { 51, 51 },
          { 51, 51 },
          { 51, 51 },
          { 51, 51 },
          { 51, 51 },
          { 67, 67 },
          { 83, 28 },
          { 313, 28 },
          { 154, 28 },
          { 154, 28 },
          { 154, 28 },
          { 133, 28 },
          { 133, 28 },
          { 78, 28 },
          { 78, 28 },
          { 78, 28 },
          { 65, 28 },
          { 65, 28 },
          { 304, 28 },
          { 48, 28 },
          { 48, 28 },
          { 90, 28 },
          { 51, 51 },
          { 67, 67 },
          { 67, 67 },
          { 67, 67 },
          { 159, 28 },
          { 117, 31 },
          { 159, 28 },
          { 117, 32 },
          { 115, 115 },
          { 115, 115 },
          { 115, 115 },
      },
      m_pTagMgr(pTagMgr),
      m_pTown(pParam->GetTown()),
      m_nMode(pParam->GetMode()),
      m_eFlagShip(INVALID_SHIP),
      m_pAdmiral(NULL) {
    CFleet* pFleet = pParam->GetFleet();
    if (pFleet && !CFleet_IsEmpty(pFleet)) {
        m_eFlagShip = CFleet_GetShip(pFleet, 0);
        m_pAdmiral = CFleet_GetAdmiral(pFleet);
    }

    CSurface** pp;
    for (pp = &m_apBg[0]; pp <= &m_apBg[1]; ++pp) {
        *pp = NULL;
    }
    for (pp = &m_apShip[0]; pp <= &m_apShip[0x21]; ++pp) {
        *pp = NULL;
    }
    for (pp = &m_apFigureHead[0]; pp <= &m_apFigureHead[0x0B]; ++pp) {
        *pp = NULL;
    }
    for (pp = &m_apEquip[0]; pp <= &m_apEquip[6]; ++pp) {
        *pp = NULL;
    }
    for (pp = &m_apLoad[0]; pp <= &m_apLoad[0x69]; ++pp) {
        *pp = NULL;
    }
    for (pp = &m_apMast[0]; pp <= &m_apMast[5]; ++pp) {
        *pp = NULL;
    }
    for (pp = &m_apGun[0]; pp <= &m_apGun[5]; ++pp) {
        *pp = NULL;
    }
}

// FUNCTION: DK4HD 0x140225960
CSelectShipDrawLine::~CSelectShipDrawLine() {
    CSurface** pp;
    for (pp = &m_apBg[0]; pp <= &m_apBg[1]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
    for (pp = &m_apShip[0]; pp <= &m_apShip[0x21]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
    for (pp = &m_apFigureHead[0]; pp <= &m_apFigureHead[0x0B]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
    for (pp = &m_apEquip[0]; pp <= &m_apEquip[6]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
    for (pp = &m_apLoad[0]; pp <= &m_apLoad[0x69]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
    for (pp = &m_apMast[0]; pp <= &m_apMast[5]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
    for (pp = &m_apGun[0]; pp <= &m_apGun[5]; ++pp) {
        if (*pp) {
            if (*pp) {
                (*pp)->Release();
                delete *pp;
                *pp = NULL;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1402291e0
void CSelectShipDrawLine::Draw(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                               const RECT& rcLine, BOOL bFocus, BOOL bSelect) {
    (void)bFocus;
    (void)bSelect;
    CShip* pShip = dynamic_cast<CShip*>(pObj);
    CMobileShip* pMobileShip = NULL;
    for (EMobileShip eMobileShip = MOBILESHIP_MIN; eMobileShip < NUM_MOBILESHIP; ++eMobileShip) {
        CMobileShip* pMS = GetMobileShip(eMobileShip);
        if (pMS->IsValid() && pMS->GetShipID() == pShip->GetShipID()) {
            pMobileShip = pMS;
            break;
        }
    }

    if (pShip) {

    RECT rcStill;
    CSurface** ppSurf;
    int nTag = CTagButtonManager_GetActiveTag(m_pTagMgr);
    ppSurf = &m_apBg[nTag];
    if (!*ppSurf) {
        *ppSurf = new CSurface();
        (*ppSurf)->LoadFromFile("InfoBox2.dk4", nTag + 10, 0, 0);
    }
    rcStill = rcLine;
    pSurf->CopyFrom(*ppSurf, &rcStill, NULL);

    CSurfaceTextArea_SetFontSizeRef(pWriter, ScalePoint((POINT{ 14, 28 }), TRUE));

    POINT POS_BASE = GetRectTopLeft(rcLine);
    POINT pos;
    POINT size;

    pos = ScalePoint(m_aPos[0], TRUE) + POS_BASE;
    size = ScalePoint(m_aSize[0], TRUE);
    rcStill = MakeRectSize(pos, size);

    int eShipType = pShip->GetShipTypeID();
    ppSurf = &m_apShip[eShipType];
    if (!*ppSurf) {
        *ppSurf = pShip->MakeStillSurface();
    }
    pSurf->CopyFrom(*ppSurf, &rcStill, NULL);

    CSurface* pFrame = new CSurface();
    pFrame->LoadFromFile("InfoBox2.dk4", 0x10, 0, 0);
    pSurf->CopyFrom(pFrame, &rcStill, NULL);
    if (pFrame) {
        pFrame->Release();
        delete pFrame;
        pFrame = NULL;
    }

    if (nTag == 0) {
        pWriter->SetTextColor(0xFFEAEAEA);

        pos = ScalePoint(m_aPos[17], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x90\x85", FALSE, NULL);

        pos = ScalePoint(m_aPos[16], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x90H\x97\xc6", FALSE, NULL);

        pos = ScalePoint(m_aPos[15], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x95\xa8\x8e\x91\x91q\x8c\xc9", FALSE, NULL);

        pos = ScalePoint(m_aPos[14], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x95\x90\x91\x95\x96" "C\x91\xe4", FALSE, NULL);

        pos = ScalePoint(m_aPos[13], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x8a" "C\x95\xba\x8bl\x8f\x8a", FALSE, NULL);

        pos = ScalePoint(m_aPos[11], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x90\x85\x95v", FALSE, NULL);

        pWriter->SetTextColor(0xFFB0E2F5);

        pos = ScalePoint(m_aPos[1], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText(pShip->GetName(), FALSE, NULL);

        pos = ScalePoint(m_aPos[22], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[22], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        pWriter->DrawTextRight(LongToString(pShip->GetSupply(0)), NULL);

        pos = ScalePoint(m_aPos[21], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[21], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        pWriter->DrawTextRight(LongToString(pShip->GetSupply(1)), NULL);
        pWriter->InitArea();

        pos = ScalePoint(m_aPos[20], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[20], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        pWriter->DrawTextRight(LongToString(pShip->GetCabinCount(9)), NULL);
        pWriter->InitArea();

        pos = ScalePoint(m_aPos[19], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[19], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        pWriter->DrawTextRight(LongToString(pShip->GetCabinCount(8)), NULL);

        pos = ScalePoint(m_aPos[18], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[18], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        pWriter->DrawTextRight(LongToString(pShip->GetCabinCount(7)), NULL);
        pWriter->InitArea();

        pos = ScalePoint(m_aPos[2], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[2], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        CSurfaceTextArea_DrawTextCenterPt(pWriter, LongToString(pShip->GetMinCrew()), FALSE, (POINT{ 0, 0 }), NULL);

        pos = ScalePoint(m_aPos[3], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[3], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        if (m_nMode == 2) {
            CSurfaceTextArea_DrawTextCenterPt(pWriter, LongToString(0), FALSE, (POINT{ 0, 0 }), NULL);
        } else if (pMobileShip) {
            CSurfaceTextArea_DrawTextCenterPt(pWriter, LongToString(pMobileShip->GetCrew()), FALSE, (POINT{ 0, 0 }), NULL);
        } else {
            CSurfaceTextArea_DrawTextCenterPt(pWriter, LongToString(pShip->GetCrew()), FALSE, (POINT{ 0, 0 }), NULL);
        }

        pos = ScalePoint(m_aPos[4], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[4], TRUE);
        pWriter->SetRect(MakeRectSize(pos, size));
        CSurfaceTextArea_DrawTextCenterPt(pWriter, LongToString(pShip->GetMaxCrew()), FALSE, (POINT{ 0, 0 }), NULL);
        pWriter->InitArea();

        int eGun = pShip->GetGunType();
        if (eGun != 7) {
            ppSurf = &m_apGun[eGun];
            if (!*ppSurf) {
                *ppSurf = CreateGunSurface(eGun);
            }
            pos = ScalePoint(m_aPos[10], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[10], TRUE);
            rcStill = MakeRectSize(pos, size);
            pSurf->CopyFrom(*ppSurf, &rcStill, NULL);

            pos = ScalePoint(m_aPos[12], TRUE) + POS_BASE;
            pWriter->SetTextColor(0xFFEAEAEA);
            CSurfaceTextArea_SetPos(pWriter, pos);
            pWriter->Printf("%s\x96" "C%s\x96\xe5", GetFixGun(eGun)->GetName(), LongToString(pShip->GetGunCountMax()));
        }

        int nCargoCabins = pShip->GetCabinCount(10);
        for (EShipLoad eShipLoad = SHIPLOAD_MIN; static_cast<int>(eShipLoad) < nCargoCabins; ++eShipLoad) {
            SShipLoad* pLoad = CShip_GetLoad(pShip, eShipLoad);
            if (pLoad->IsValid()) {
                ppSurf = &m_apLoad[pLoad->GetTradingItem()];
                if (!*ppSurf) {
                    *ppSurf = GetTradingItem(pLoad->GetTradingItem())->CreateSmallIconSurface();
                }
            } else {
                ppSurf = &m_apLoad[0x69];
                if (!*ppSurf) {
                    *ppSurf = new CSurface();
                    (*ppSurf)->LoadFromFile("InfoBox2.dk4", 0x0C, 0, 0);
                }
            }
            pos = ScalePoint(m_aPos[static_cast<int>(eShipLoad) + 5], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[static_cast<int>(eShipLoad) + 5], TRUE);
            rcStill = MakeRectSize(pos, size);
            pSurf->CopyFrom(*ppSurf, &rcStill, NULL);
        }
    } else {
        pWriter->SetTextColor(0xFFEAEAEA);

        pos = ScalePoint(m_aPos[33], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x89\xa1\x94\xbf\x90\xab\x94\\", FALSE, NULL);

        pos = ScalePoint(m_aPos[31], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x8f" "c\x94\xbf\x90\xab\x94\\", FALSE, NULL);

        pWriter->SetTextColor(0xFFB0E2F5);

        pos = ScalePoint(m_aPos[26], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->DrawText("\x91\xcf\x8bv\x93x", FALSE, NULL);

        pos = ScalePoint(m_aPos[1], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->Printf("%s\x8c^", pShip->GetShipType()->GetName());

        int eFigureHead = pShip->GetFigureHead();
        if (eFigureHead != 0x0D) {
            pos = ScalePoint(m_aPos[28], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[28], TRUE);
            rcStill = MakeRectSize(pos, size);

            ppSurf = &m_apFigureHead[eFigureHead];
            if (!*ppSurf) {
                *ppSurf = GetItem(static_cast<int>(GetItemFromFigureHead(static_cast<EFigureHead>(eFigureHead))))->CreateSurface32();
            }
            pSurf->CopyFrom(*ppSurf, &rcStill, NULL);
        }

        for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
            pos = ScalePoint(m_aPos[static_cast<int>(eShipMast) + 35], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[static_cast<int>(eShipMast) + 35], TRUE);
            rcStill = MakeRectSize(pos, size);
            if (pShip->HasMast(eShipMast)) {
                int nIdx = 0x21;
                if (pShip->IsLateenMast(eShipMast) == 1) {
                    nIdx += 2;
                }
                if (pShip->HasLateenTop(eShipMast)) {
                    nIdx++;
                }
                if (pShip->HasSquareTop(eShipMast)) {
                    nIdx += 2;
                }
                ppSurf = &m_apMast[nIdx - 0x21];
                if (!*ppSurf) {
                    *ppSurf = new CSurface();
                    (*ppSurf)->LoadFromFile("DeckScrn.dk4", nIdx, 0, 0);
                }
                pSurf->CopyFrom(*ppSurf, &rcStill, NULL);
            }
        }

        int nEquipIdx = 8;
        if (pShip->HasEquip(0)) {
            nEquipIdx = 0;
        } else if (pShip->HasEquip(6)) {
            nEquipIdx = 4;
        } else if (pShip->HasEquip(8)) {
            nEquipIdx = 6;
        }
        if (nEquipIdx != 8) {
            pos = ScalePoint(m_aPos[29], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[29], TRUE);
            rcStill = MakeRectSize(pos, size);
            ppSurf = &m_apEquip[nEquipIdx];
            if (!*ppSurf) {
                *ppSurf = new CSurface();
                (*ppSurf)->LoadFromFile("DeckScrn.dk4", nEquipIdx + 0x15, 0, 0);
            }
            pSurf->CopyFrom(*ppSurf, &rcStill, NULL);
        }

        nEquipIdx = 8;
        if (pShip->HasEquip(1)) {
            nEquipIdx = 1;
        } else if (pShip->HasEquip(7)) {
            nEquipIdx = 5;
        }
        if (nEquipIdx != 8) {
            pos = ScalePoint(m_aPos[30], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[30], TRUE);
            rcStill = MakeRectSize(pos, size);
            ppSurf = &m_apEquip[nEquipIdx];
            if (!*ppSurf) {
                *ppSurf = new CSurface();
                (*ppSurf)->LoadFromFile("DeckScrn.dk4", nEquipIdx + 0x15, 0, 0);
            }
            pSurf->CopyFrom(*ppSurf, &rcStill, NULL);
        }

        nEquipIdx = 8;
        if (pShip->HasEquip(3)) {
            nEquipIdx = 3;
        } else if (pShip->HasEquip(2)) {
            nEquipIdx = 2;
        }
        if (nEquipIdx != 8) {
            pos = ScalePoint(m_aPos[27], TRUE) + POS_BASE;
            size = ScalePoint(m_aSize[27], TRUE);
            rcStill = MakeRectSize(pos, size);
            ppSurf = &m_apEquip[nEquipIdx];
            if (!*ppSurf) {
                *ppSurf = new CSurface();
                (*ppSurf)->LoadFromFile("DeckScrn.dk4", nEquipIdx + 0x15, 0, 0);
            }
            pSurf->CopyFrom(*ppSurf, &rcStill, NULL);
        }

        pWriter->SetTextColor(0xFFB0E2F5);

        pos = ScalePoint(m_aPos[34], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->Printf("%3d\x81{%3d", pShip->GetMainLateenSpeed(), pShip->GetSubLateenSpeed());

        pos = ScalePoint(m_aPos[32], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->Printf("%3d\x81{%3d", pShip->GetMainSquareSpeed(), pShip->GetSubSquareSpeed());

        pos = ScalePoint(m_aPos[25], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        if (pMobileShip) {
            pWriter->Printf("%3d", pMobileShip->GetDurability());
        } else {
            pWriter->Printf("%3d", pShip->GetDurability());
        }

        pos = ScalePoint(m_aPos[24], TRUE) + POS_BASE;
        CSurfaceTextArea_SetPos(pWriter, pos);
        pWriter->Printf("%3d", pShip->GetMaxDurability());

        pos = ScalePoint(m_aPos[23], TRUE) + POS_BASE;
        size = ScalePoint(m_aSize[23], TRUE);
        CSurfaceTextArea_SetPos(pWriter, pos);
        if (m_pTown) {
            uint32_t ulPrice = pShip->GetPrice();
            if (m_nMode == 2) {
                ulPrice *= 2;
            }
            m_pTown->ApplyStatePriceRate(&ulPrice);
            pWriter->DrawText("\x89\xbf\x8ai", FALSE, NULL);
            pWriter->SetRect(MakeRectSize(pos, size));
            pWriter->DrawTextRight(LongToString(ulPrice), NULL);
            pWriter->InitArea();
        } else if (m_eFlagShip != INVALID_SHIP) {
            if (pShip->GetShipID() == m_eFlagShip) {
                pWriter->DrawText(m_pAdmiral->GetName(), FALSE, NULL);
            }
        } else if (pShip->GetTownID() != 0x62) {
            CTown* pTown = GetTownByID(pShip->GetTownID());
            pWriter->DrawText(pTown->GetName(), FALSE, NULL);
            pWriter->SetRect(MakeRectSize(pos, size));
            pWriter->DrawTextRight("\x8cW\x97\xaf", NULL);
            pWriter->InitArea();
        } else if (pShip->IsCaptured()) {
            pWriter->DrawText("\x89g\x8dq\x92\x86", FALSE, NULL);
        } else {
            CPerson* pCaptain = pShip->GetCaptain();
            if (pCaptain) {
                pWriter->DrawText(pCaptain->GetName(), FALSE, NULL);
            }
        }
    }
    }
}

// FUNCTION: DK4HD 0x14022cb40
int CSelectShipDrawLine::GetActiveTag() const {
    return CTagButtonManager_GetActiveTag(m_pTagMgr);
}

// ============================================================================
// CSelectShipFrameView
// ============================================================================

// FUNCTION: DK4HD 0x140224f40
CSelectShipFrameView::CSelectShipFrameView()
    : m_aPos{
          { 334, 95 },
          { 349, 15 },
          { 923, 15 },
          { 349, 50 },
          { 923, 50 },
          { 1675, 980 },
      },
      m_aSize{
          { 1198, 974 },
          { 588, 105 },
          { 588, 105 },
          { 588, 30 },
          { 588, 30 },
          { 195, 67 },
      },
      m_pTagMgr(NULL) {
}

// FUNCTION: DK4HD 0x140226170
CSelectShipFrameView::~CSelectShipFrameView() {
}

// FUNCTION: DK4HD 0x1402275e0
BOOL CSelectShipFrameView::Create(int nPriority, intptr_t nId, CView* pParent, int nInitTag) {
    if (CView::Create(nId, pParent)) {
        CStandardGraphicalButton* pCancelBtn = new CStandardGraphicalButton();
        POINT pos = ScalePoint(m_aPos[5], TRUE);
        POINT size = ScalePoint(m_aSize[5], TRUE);
        pCancelBtn->Create(nPriority + 3, MakeRectSize(pos, size), 1, this,
                           "InfoBox.dk4", 0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
        pCancelBtn->Open();

        {
            POINT pos = ScalePoint(m_aPos[0], TRUE);
            POINT size = ScalePoint(m_aSize[0], TRUE);
            CSurfaceSpriteView* pBg = new CSurfaceSpriteView();
            pBg->Create(nPriority + 1, MakeRectSize(pos, size), 0, this);
            RECT rc = MakeRectSize(POS_ZERO, size);
            pBg->LoadG1TEx("InfoBox2.dk4", 9, &rc, NULL, 0, 0);
            pBg->Open();
        }

        const char* szName[2] = {
            "\x91" "D\x93\xe0\x91\x95\x8f\xee\x95\xf1",
            "\x91" "D\x8aO\x91\x95\x8f\xee\x95\xf1",
        };
        m_pTagMgr = new CTagButtonManager();
        {
            POINT pos = ScalePoint(m_aPos[1], TRUE);
            POINT size = ScalePoint(m_aSize[1], TRUE);
            RECT rcTab = MakeRectSize(pos, size);
            int nStepX = ScalePoint(m_aPos[2] - m_aPos[1], TRUE).x - size.x;

            pos = ScalePoint(m_aPos[3], TRUE);
            size = ScalePoint(m_aSize[3], TRUE);
            RECT rcText = MakeRectSize(pos, size);
            int nTextStepX = ScalePoint(m_aPos[4] - m_aPos[3], TRUE).x - size.x;

            POINT sizeFont = ScalePoint(POINT{ 15, 30 }, TRUE);
            m_pTagMgr->Create(2, szName, 0, nPriority + 2, rcTab, 2, this,
                              nStepX, rcText, nTextStepX, reinterpret_cast<const SIZE*>(&sizeFont));
        }
        m_pTagMgr->SetActiveTag(nInitTag);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140228ff0
void CSelectShipFrameView::Release() {
    DestroyChildren();
    CView::Release();
    if (m_pTagMgr) {
        m_pTagMgr->Release();
        delete m_pTagMgr;
        m_pTagMgr = NULL;
    }
}

// FUNCTION: DK4HD 0x14022c960
void CSelectShipFrameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    if (nId >= 2) {
        m_pTagMgr->SetActiveTag(static_cast<int>(nId - 2));
    }
    NotifyParent(nId, pParam);
}

// FUNCTION: DK4HD 0x14022cc90
CView* CSelectShipFrameView::GetCancelView() {
    CView* pChild = GetChild(1);
    if (pChild) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14022ce90
CView* CSelectShipFrameView::GetFirstFocusView() {
    CView* pChild = GetChild(1);
    if (pChild) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14022d270
CTagButtonManager* CSelectShipFrameView::GetTagManager() const {
    return m_pTagMgr;
}

// FUNCTION: DK4HD 0x14022dad0
BOOL CSelectShipFrameView::OnDirKey(const DWORD* pKey) {
    return MoveFocusByDirKey(pKey);
}

// ============================================================================
// CSelectShipScrollView
// ============================================================================

// FUNCTION: DK4HD 0x14022d490
void CSelectShipScrollView::LoadSurfaces(const RECT& rcFrame) {
    POINT pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
    POINT size = ScalePoint(m_aSize[1], TRUE);
    m_rcBar = MakeRectSize(pos, size);
    m_sizeArrow = *reinterpret_cast<const SIZE*>(&POS_ZERO);
    m_nBoxCapHeight = ScalePoint(m_aSize[2], TRUE).y;
    m_nBoxMidHeight = ScalePoint(m_aSize[3], TRUE).y;

    m_apSurf[6] = new CSurface();
    m_apSurf[6]->LoadFromFile("FirstGrp.dk4", 0x20, 0, 0);

    m_apSurf[7] = new CSurface();
    m_apSurf[7]->LoadFromFile("FirstGrp.dk4", 0x21, 0, 0);

    m_apSurf[8] = new CSurface();
    m_apSurf[8]->LoadFromFile("FirstGrp.dk4", 0x22, 0, 0);

    m_pBackSprite->LoadG1TEx("FirstGrp.dk4", 0x1F, &m_rcBar, NULL, 0, 0);

    RECT rc = MakeRectSize(POS_ZERO, reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(rcFrame))));
    m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 0x1E, &rc, NULL, 0, 0);
}

// ============================================================================
// CSelectShipView
// ============================================================================

// FUNCTION: DK4HD 0x1402254a0
CSelectShipView::CSelectShipView(BOOL bAllowSelect)
    : m_aPos{
          { 334, 95 },
          { 379, 114 },
          { 379, 302 },
          { 1509, 68 },
      },
      m_aSize{
          { 1272, 974 },
          { 1111, 191 },
          { 1111, 191 },
          { 97, 997 },
      },
      m_bAllowSelect(bAllowSelect),
      m_panKeys(NULL),
      m_pDrawer(NULL) {
}

// FUNCTION: DK4HD 0x140226210
CSelectShipView::~CSelectShipView() {
}

// FUNCTION: DK4HD 0x140227ff0
BOOL CSelectShipView::Create(CSelectShipPalam* pParam, int nPriority) {
    int nCount = pParam->GetShipCount();
    if (nCount <= 0) {
        return FALSE;
    }

    m_panKeys = static_cast<int*>(malloc(sizeof(int) * nCount));
    if (!m_panKeys) {
        return FALSE;
    }

    for (int i = 0; i < nCount; ++i) {
        m_panKeys[i] = MakeObjectID(9, pParam->GetShip(i));
    }

    int nPage = DeckMinInt(pParam->GetShipCount(), 5);
    if (CSurfaceSpriteView::Create(nPriority, MakeRectLTRB(0, 0, g_nScreenWidth, g_nScreenHeight), -1, NULL)) {
        LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

        CSelectShipFrameView* pFrame = new CSelectShipFrameView();
        pFrame->Create(nPriority, 0x22, this, pParam->GetTag());
        pFrame->Open();

        m_pDrawer = new CSelectShipDrawLine(pFrame->GetTagManager(), pParam);
        CObjectListBox* pListBox = new CObjectListBox();
        m_pShipScroll = new CSelectShipScrollView;

        POINT pos = ScalePoint(m_aPos[1], TRUE);
        POINT dist = ScalePoint(m_aPos[2] - m_aPos[1], TRUE);
        POINT size = ScalePoint(m_aSize[1], TRUE);
        RECT rcLine = ScaleRect(MakeRectSize(m_aPos[1] - m_aPos[0], m_aSize[1]), TRUE);
        RECT rcArea = ScaleRect(MakeRectSize(m_aPos[0], m_aSize[0]), TRUE);
        POINT posScroll = ScalePoint(m_aPos[3] - m_aPos[1], TRUE);
        (void)pos;
        (void)size;
        (void)posScroll;

        pListBox->Create(m_panKeys, m_pDrawer,
                         rcLine, dist.y, nPage, pParam->GetShipCount(), 0,
                         nPriority + 3, rcArea, 0, this, m_pShipScroll);

        pos = ScalePoint(m_aPos[3] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[3], TRUE);
        RECT rcScroll = MakeRectSize(pos, size);
        m_pShipScroll->Create(0, pParam->GetShipCount(), nPage, 0, nPriority + 3, rcScroll, 0, pListBox);
        m_pShipScroll->Open();
        pListBox->Redraw();
        pListBox->Open();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1402290f0
void CSelectShipView::Release() {
    CSelectObjectView::Release();
    if (m_pDrawer) {
        delete m_pDrawer;
        m_pDrawer = NULL;
    }
    if (m_panKeys) {
        free(m_panKeys);
    }
}

// FUNCTION: DK4HD 0x14022ca00
void CSelectShipView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
        if (m_bAllowSelect) {
            EndModal(0, TRUE);
        }
        break;
    case 1:
        g_Sound.PlaySe(0x10, 2, 1, 0.0f);
        EndModal(1, TRUE);
        break;
    default:
        Redraw();
        break;
    }
}

// FUNCTION: DK4HD 0x14022cd10
CView* CSelectShipView::GetCancelView() {
    CView* pChild = GetChild(0x22);
    if (pChild) {
        return pChild->GetCancelView();
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14022cf10
CView* CSelectShipView::GetFirstFocusView() {
    CView* pChild = GetChild(0x22);
    if (pChild) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14022cfd0
CView* CSelectShipView::GetDefaultFocusView() {
    CView* pView = GetLastFocusView();
    if (pView) {
        return pView;
    }
    pView = GetChild(0x22);
    if (pView && pView->IsActive() && pView->CanFocus()) {
        return pView;
    }
    return GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14022edd0
void CSelectShipView::SaveTag(CSelectShipPalam* pParam) {
    pParam->SetTag(m_pDrawer->GetActiveTag());
}

// ============================================================================
// CTradingItem & CSelectShipPalam inline getters
// ============================================================================

// FUNCTION: DK4HD 0x14022cb90
uint32_t CTradingItem::GetBuyPrice() const {
    return m_dwBuyPrice;
}

// FUNCTION: DK4HD 0x14022cbb0
int CTradingItem::GetBuyTown() const {
    return m_eBuyTown;
}

// FUNCTION: DK4HD 0x14022d190
uint32_t CTradingItem::GetGoldRoadReward() const {
    return m_dwGoldRoadReward;
}

// FUNCTION: DK4HD 0x14022d1b0
uint32_t CTradingItem::GetSellPrice() const {
    return m_dwSellPrice;
}

// FUNCTION: DK4HD 0x14022d1d0
int CTradingItem::GetSellTown() const {
    return m_eSellTown;
}

// FUNCTION: DK4HD 0x14022d110
CFleet* CSelectShipPalam::GetFleet() const {
    return m_pFleet;
}

// FUNCTION: DK4HD 0x14022d170
int CSelectShipPalam::GetMode() const {
    return m_nMode;
}

// FUNCTION: DK4HD 0x14022d1f0
int CSelectShipPalam::GetShipCount() const {
    return m_nShipCount;
}

// FUNCTION: DK4HD 0x14022d210
int CSelectShipPalam::GetShip(int nIndex) const {
    return m_paeShip[nIndex];
}

// FUNCTION: DK4HD 0x14022d290
CTown* CSelectShipPalam::GetTown() const {
    return m_pTown;
}

// ============================================================================
// Global helper & entry points
// ============================================================================

// FUNCTION: DK4HD 0x14022d130
static CFleet* GetPlayerFleetHelper() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14022d2b0
void ShowShipList(CSelectShipPalam* pParam) {
    g_DisplayManager.PushSpriteScreen(NULL);
    CSelectShipView* pView = new CSelectShipView(FALSE);
    if (pView->Create(pParam, 1)) {
        pView->Exec();
        pView->SaveTag(pParam);
    }
    if (pView) {
        pView->Release();
        pView->Detach();
        delete pView;
        pView = NULL;
    }
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x14022eaa0
int SelectFleetShip(int nTag, int nFilter) {
    int aeShip[5];
    int nCount = CFleet_GetShips(GetPlayerFleetHelper(), aeShip, nFilter, 1);
    if (nCount > 0) {
        CSelectShipPalam cSelectShipPalam(reinterpret_cast<const EShip*>(aeShip), nCount, NULL, 0);
        cSelectShipPalam.SetTag(nTag);
        int nResult = SelectShip(&cSelectShipPalam);
        if (nResult != -1) {
            return aeShip[nResult];
        }
    }
    return INVALID_SHIP;
}

// FUNCTION: DK4HD 0x14022ebd0
int SelectShip(CSelectShipPalam* pParam) {
    int nResult = -1;
    g_DisplayManager.PushSpriteScreen(NULL);
    CSelectShipView* pView = new CSelectShipView(TRUE);
    if (pView->Create(pParam, 1)) {
        nResult = pView->Exec();
        pView->SaveTag(pParam);
    }
    if (pView) {
        pView->Release();
        pView->Detach();
        delete pView;
        pView = NULL;
    }
    g_DisplayManager.PopSpriteScreen();
    return nResult;
}

// ============================================================================
// Tail byte/word getter COMDATs (Ship.cpp head bleed 0x14022ee30, 0x14022f530..0x14022f570)
// ============================================================================

// FUNCTION: DK4HD 0x14022ee30
uint8_t ReadByteAt0_EE30(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14022f530
uint16_t ReadWordAt0_F530(const uint16_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14022f550
uint8_t ReadByteAt0_F550(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14022f570
uint8_t ReadByteAt0_F570(const uint8_t* p) {
    return *p;
}
