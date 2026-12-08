#include "Base/UiLayout.h"

#include "DeckShip.h"
#include "Cabin.h"
#include "DeckCharaAnime.h"
#include "Base/DisplayManager.h"

// FUNCTION: DK4HD 0x1400ac1a0
static ECabinSurface& operator++(ECabinSurface& e) {
    e = (ECabinSurface)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400ac1d0
static EDeckAddParts& operator++(EDeckAddParts& e) {
    e = (EDeckAddParts)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400ac200
static EFocusDir& operator++(EFocusDir& e) {
    e = (EFocusDir)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400ac230
static EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400ac260
static EShipMast& operator++(EShipMast& e) {
    e = (EShipMast)(e + 1);
    return e;
}


#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

extern CConfig g_Config; // 0x144296780

class CRingStringBuffer {
public:
    char* GetBuffer(); // 0x1402462e0
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

class CPerson;
extern const char* GetMessageText(int nMsgId);                                       // 0x140146410
extern void ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker);  // 0x140145190

extern int ScaleInt(int nVal, BOOL bScale);                                                     // 0x140035190
extern POINT ScalePoint(POINT pt, BOOL bScale);                                                 // 0x14002efa0
extern SIZE MakeSize(int cx, int cy);                                                           // 0x1400360c0
extern RECT& OffsetRectX(RECT& rc, int dx);                                                     // 0x140034340
extern RECT& OffsetRectY(RECT& rc, int dy);                                                     // 0x140034390
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                                     // 0x1400308a0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);          // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);// 0x140036de0

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define CSurface_CreateRef(pThis, sz) ((pThis)->CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(sz))))

class CMesBalloon;
extern CBalloon* GetBalloon();          // 0x14002f9a0
extern CMesBalloon* GetMesBalloon();    // 0x1400847e0
#define GET_BALLOON_EXT() (GetBalloon())
#define GET_MES_BALLOON_EXT() (reinterpret_cast<CMesBalloon*>(GetMesBalloon()))

enum EPerson;

class CPerson {
public:
    virtual ~CPerson();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual const char* GetShortName() const; // slot 8 (+0x40)
};

class CItem {
public:
    virtual ~CItem();
    virtual void vfunc_08();
    virtual const char* GetName() const; // slot 2 (+0x10)

    CSurface* CreateSurface56() const;   // 0x1401289c0
};

extern CPerson* GetPerson(int ePerson); // 0x14002fdc0
extern CItem* GetItem(int eItem);       // 0x14006fe40

class CPlayerFleetData {
public:
    EPerson GetCabinPerson(EShipCabin eShipCabin); // 0x1401dd7a0
};

class CFleet;
class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870
};

extern CFleetElement* GetFleetElement(); // 0x1402a7c30

class CShipBase {
public:
    int GetEquipBack() const;        // 0x14023e380
    int GetEquipFront() const;       // 0x14023e8e0
    int GetGrade() const;            // 0x14023e980
    int IsLateenMast(int nMast) const; // 0x14023f570
    int HasEquip(int nEquip) const;  // 0x14023fd30
    int HasMast(int nMast) const;    // 0x14023fdb0
    int HasSquareTop(int nMast) const; // 0x14023fe50
    int HasLateenTop(int nMast) const; // 0x14023fef0
};

class CShip {
public:
    virtual ~CShip();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual int GetShipTypeID() const;                     // slot 3 (+0x18)
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual int GetCabinKind(EShipCabin eShipCabin) const; // slot 7 (+0x38)

    int GetFigureHeadItem() const;                         // 0x14022ff70
};

class CDeckRemodelView : public CView {
public:
    // FUNCTION: DK4HD 0x1400b0f00
    CShip* GetShip() const {
        return m_pWorkShip;
    }

    uint8_t m_pad80[0x2C0];
    CShip*  m_pWorkShip; // +0x340
};

class CDeckPersonnelView : public CView {
public:
    // FUNCTION: DK4HD 0x1400b0e60
    int GetCharaMsgMode() const {
        return m_nLoafNoticeState;
    }

    BOOL IsLoafPerson(int ePerson);       // 0x14009bfd0
    BOOL IsRatCabin(EShipCabin eCabin);   // 0x14009c4a0

    uint8_t m_pad80[0x1F4];
    int     m_nLoafNoticeState; // +0x274
};

// FUNCTION: DK4HD 0x1400b0e80
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400b1090
static EShipCabin& NextShipCabin(EShipCabin& eShipCabin) {
    eShipCabin = (EShipCabin)(eShipCabin + 1);
    return eShipCabin;
}

static const POINT g_aDeckPos[9] = {
    { 368,  140 },
    { 645,  254 },
    { 892,  254 },
    { 1290, 254 },
    { 346,  381 },
    { 507,  381 },
    { 346,  507 },
    { 346,  636 },
    { 461,  762 },
};

static const SIZE SIZE_CABIN_BOX = ScaleSize((SIZE{ 0x72, 0x72 }), TRUE); // 0x144297828

// FUNCTION: DK4HD 0x1400aa980
CCabinBoxSprite::CCabinBoxSprite() {
}

// FUNCTION: DK4HD 0x1400ab940
CCabinBoxSprite::~CCabinBoxSprite() {
}

// FUNCTION: DK4HD 0x1400aca40
BOOL CCabinBoxSprite::Create(const POINT& pos, int nPriority) {
    CSurface::Create((const CSize*)&SIZE_CABIN_BOX);
    CSurface_FillRectColor(this, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
    LoadG1TEx("DeckScrn.dk4", 0x2B, NULL, NULL, 0, 0);
    Attach(MakeRectSize(pos, *(const POINT*)&SIZE_CABIN_BOX), nPriority, NULL);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400afbb0
void CCabinBoxSprite::Release() {
    CSurface::Release();
    CModelFlatSprite::Detach();
}

// FUNCTION: DK4HD 0x1400aaaa0
CDeckAddPartsButton::CDeckAddPartsButton() {
    m_eDeckAddParts = DECKADDPARTS_NONE;
    m_eAddParts = ADDPARTS_NONE;
}

// FUNCTION: DK4HD 0x1400aba00
CDeckAddPartsButton::~CDeckAddPartsButton() {
}

// FUNCTION: DK4HD 0x1400acbc0
BOOL CDeckAddPartsButton::Create(EDeckAddParts eDeckAddParts, int nPriority, CView* pParent) {
    m_eDeckAddParts = eDeckAddParts;
    RECT rcArea = MakeRectSize(GetAddPartsPos(m_eDeckAddParts), *reinterpret_cast<const POINT*>(&SIZE_CABIN_BOX));
    CSurface_CreateRef(this, GetRectSize(rcArea));
    Attach(rcArea, nPriority, NULL);
    CRectView::Create(rcArea, (intptr_t)(eDeckAddParts + 0x60), pParent);
    SetVisible(FALSE);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400afc30
void CDeckAddPartsButton::Release() {
    CSurface::Release();
    CModelFlatSprite::Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x1400b1120
void CDeckAddPartsButton::OnMouseOver(BOOL bOver) {
    if (bOver && IsDrawable()) {
        if (m_eAddParts >= ADDPARTS_MIN && m_eAddParts < NUM_ADDPARTS) {
            CPoint pos = GetScreenPos();
            pos.y += ScaleInt(0x72, TRUE);
            GET_BALLOON_EXT()->Show(GetAddPartsName(m_eAddParts), pos, 2, 0, -4, NULL);
        }
    } else {
        GET_BALLOON_EXT()->Hide();
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x1400b1c30
void CDeckAddPartsButton::SetAddParts(EAddParts eAddParts) {
    m_eAddParts = eAddParts;
    if (m_eAddParts != ADDPARTS_NONE) {
        SetVisible(TRUE);
        CDeckShipView* pParent = dynamic_cast<CDeckShipView*>(GetParent());
        if (pParent != NULL) {
            CSurface* pSurf = pParent->GetAddPartsSurface(m_eAddParts);
            if (pSurf != NULL) {
                RECT rc = MakeRectSize(POS_ZERO, *(const POINT*)&SIZE_CABIN_BOX);
                CopyFrom(pSurf, &rc, NULL);
                g_DisplayManager.AddRect(rc);
            }
        }
    } else {
        SetVisible(FALSE);
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x1400aad70
CDeckAddSailButton::CDeckAddSailButton(BOOL bTopSail) {
    m_bTopSail = bTopSail;
}

// FUNCTION: DK4HD 0x1400abbb0
CDeckAddSailButton::~CDeckAddSailButton() {
}

// FUNCTION: DK4HD 0x1400acde0
BOOL CDeckAddSailButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    CSurface_CreateRef(this, GetRectSize(rc));
    Attach(rc, nPriority, NULL);
    BOOL bRet = CRectView::Create(rc, nId, pParent);
    if (bRet) {
        LoadG1TEx("DeckScrn.dk4", (m_bTopSail ? 0 : 1) + 0x1F, NULL, NULL, 0, 0);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400afce0
void CDeckAddSailButton::Release() {
    CSurface::Release();
    CModelFlatSprite::Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x1400b12d0
void CDeckAddSailButton::OnMouseOver(BOOL bOver) {
    if (bOver && IsDrawable()) {
        CPoint pos = GetScreenPos();
        pos.y += ScaleInt(0x72, TRUE);
        GET_BALLOON_EXT()->Show(
            m_bTopSail ? "\x83g\x83""b\x83v\x83Z\x83""C\x83\x8b" : "\x83X\x83""e\x83""C\x83Z\x83""C\x83\x8b",
            pos, 2, 0, -4, NULL);
    } else {
        GET_BALLOON_EXT()->Hide();
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x1400ab630
CFigureHeadButton::CFigureHeadButton() {
    m_eItem = 0xE8;
}

// FUNCTION: DK4HD 0x1400abfb0
CFigureHeadButton::~CFigureHeadButton() {
}

// FUNCTION: DK4HD 0x1400ae050
BOOL CFigureHeadButton::Create(int eItem, int nPriority, CView* pParent) {
    POINT pos = ScalePoint(g_aDeckPos[4], TRUE);
    RECT rcArea = MakeRectSize(pos, *(const POINT*)&SIZE_CABIN_BOX);
    BOOL bRet = CRectView::Create(rcArea, 0x57, pParent);
    if (bRet) {
        CSurface::Create((const CSize*)&SIZE_CABIN_BOX);
        Attach(rcArea, nPriority, NULL);
        SetFigureHead(eItem);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400b0050
void CFigureHeadButton::Release() {
    CSurface::Release();
    CModelFlatSprite::Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x1400b1a70
void CFigureHeadButton::OnMouseOver(BOOL bOver) {
    if (bOver) {
        if (m_eItem >= 0 && m_eItem < 0xE7) {
            CPoint pos = GetScreenPos();
            pos.y += ScaleInt(0x72, TRUE);
            GET_BALLOON_EXT()->Show(GetItem(m_eItem)->GetName(), pos, 2, 0, -4, NULL);
        }
    } else {
        GET_BALLOON_EXT()->Hide();
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x1400b2260
void CFigureHeadButton::SetFigureHead(int eItem) {
    m_eItem = eItem;
    if (m_eItem != 0xE8) {
        CSurface* pSurf = GetItem(m_eItem)->CreateSurface56();
        RECT rc = CSurfaceBase::GetRect();
        CopyFrom(pSurf, &rc, NULL);
        if (pSurf) {
            pSurf->Release();
            delete pSurf;
            pSurf = NULL;
        }
        Invalidate();
        SetVisible(TRUE);
    } else {
        SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x1400ab030
CDeckCabinButton::CDeckCabinButton() {
    m_eShipCabin = INVALID_SHIPCABIN;
    m_eCabinKind = INVALID_CABINKIND;
}

// FUNCTION: DK4HD 0x1400abd60
CDeckCabinButton::~CDeckCabinButton() {
}

// FUNCTION: DK4HD 0x1400acf50
BOOL CDeckCabinButton::Create(EShipCabin eShipCabin, ECabinKind eCabinKind, intptr_t nId, CView* pParent) {
    m_eShipCabin = eShipCabin;
    m_eCabinKind = eCabinKind;
    RECT rcArea = MakeRectSize(GetShipCabinPos(m_eShipCabin), *(const POINT*)&SIZE_CABIN_BOX);
    return CRectView::Create(rcArea, nId, pParent);
}

// FUNCTION: DK4HD 0x1400b1470
void CDeckCabinButton::OnMouseOver(BOOL bOver) {
    if (bOver) {
        CPoint pos = GetScreenPos();
        pos.y += ScaleInt(0x72, TRUE);
        CDeckShipView* pShipView = dynamic_cast<CDeckShipView*>(GetParent());
        if (pShipView != NULL && pShipView->GetMode() != DECKSHIPMODE_NOBALLOON) {
            char* pszBuf = g_RingStringBuffer.GetBuffer();
            if (pShipView->GetMode() == DECKSHIPMODE_REMODEL && m_eCabinKind == CABINKIND_MAST) {
                CDeckRemodelView* pRemodel = dynamic_cast<CDeckRemodelView*>(pShipView->GetParent());
                CShip* pShip = pRemodel->GetShip();
                if (pShip != NULL) {
                    int nSailType = reinterpret_cast<const CShipBase*>(pShip)->IsLateenMast((int)m_eShipCabin);
                    lstrcpyA(pszBuf, (nSailType == 0) ? "\x8eO\x8ap\x94\xbf" : "\x8el\x8ap\x94\xbf");
                }
            } else {
                lstrcpyA(pszBuf, GetCabinKind(m_eCabinKind)->GetName());
            }
            if (pShipView->GetMode() == DECKSHIPMODE_PERSONNEL) {
                int ePerson = static_cast<int>(GetPlayerFleetData()->GetCabinPerson(m_eShipCabin));
                if (ePerson != 0xEC) {
                    lstrcatA(pszBuf, "\n");
                    lstrcatA(pszBuf, GetPerson(ePerson)->GetShortName());
                    CDeckPersonnelView* pPersonnel = dynamic_cast<CDeckPersonnelView*>(pShipView->GetParent());
                    if (pPersonnel != NULL) {
                        int nMode = pPersonnel->GetCharaMsgMode();
                        if (nMode == 2 && !pPersonnel->IsLoafPerson(ePerson)) {
                            nMode = 0;
                        }
                        const char* pszMsg;
                        if (pPersonnel->IsRatCabin(m_eShipCabin)) {
                            pszMsg = GetMessageText(0x6B0);
                        } else {
                            pszMsg = GetDeckCharaMessage(ePerson, nMode);
                        }
                        char* pszExpanded = g_RingStringBuffer.GetBuffer();
                        ExpandMessageText(pszExpanded, pszMsg, GetPerson(ePerson));
                        GET_MES_BALLOON_EXT()->Show(pszExpanded, GetScreenRect(), 2, 0, NULL, -4);
                    }
                }
            }
            GET_BALLOON_EXT()->Show(pszBuf, pos, 2, 0, -4, NULL);
        }
    } else {
        GET_BALLOON_EXT()->Hide();
        GET_MES_BALLOON_EXT()->Hide();
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x1400b2030
void CDeckCabinButton::SetCabinKind(ECabinKind eCabinKind) {
    m_eCabinKind = eCabinKind;
    if (m_eCabinKind != INVALID_CABINKIND) {
        CDeckShipView* pParent = dynamic_cast<CDeckShipView*>(GetParent());
        pParent->DrawCabin(m_eShipCabin, m_eCabinKind);
    }
}

// FUNCTION: DK4HD 0x1400ab1e0
CDeckShipView::CDeckShipView() {
    m_pShip = NULL;
    m_pFigureHeadButton = NULL;
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        m_apCabinButton[eShipCabin] = NULL;
    }
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        m_apTopSailButton[eShipMast] = NULL;
        m_apStaySailButton[eShipMast] = NULL;
    }
}

// FUNCTION: DK4HD 0x1400abe60
CDeckShipView::~CDeckShipView() {
}

// FUNCTION: DK4HD 0x1400ad0c0
BOOL CDeckShipView::Create(CShip* pShip, int nMode, int nPriority, CView* pParent) {
    m_pShip = pShip;
    m_nMode = nMode;
    RECT rcArea = MakeRectSize(POS_ZERO, *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize(g_Config.m_nScreenWidth, g_Config.m_nScreenHeight))));
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, rcArea, 0x36, pParent);
    if (bRet) {
        for (ECabinSurface eCabinSurface = CABINSURFACE_FIRST; eCabinSurface < CABINSURFACE_COUNT; ++eCabinSurface) {
            m_apCabinSurface[eCabinSurface] = new CSurface();
            m_apCabinSurface[eCabinSurface]->LoadFromFile("DeckScrn.dk4", eCabinSurface, 0, 0);
        }
        for (int i = 0; i < 7; ++i) {
            m_apAddPartsSurface[i] = new CSurface();
            m_apAddPartsSurface[i]->LoadFromFile("DeckScrn.dk4", i + 0x15, 0, 0);
        }
        POINT pos = ScalePoint(m_aPos[0], TRUE);
        SIZE size = ScaleSize(m_aSize[0], TRUE);
        RECT rc = MakeRectSize(pos, *(const POINT*)&size);
        LoadG1TEx("InfoBox2.dk4", 8, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[1], TRUE);
        size = ScaleSize(m_aSize[1], TRUE);
        rc = MakeRectSize(pos, *(const POINT*)&size);
        LoadG1TEx("DeckShip.dk4", GetDeckShipGraphicIndex(m_pShip), &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[2], TRUE);
        size = ScaleSize(m_aSize[2], TRUE);
        rc = MakeRectSize(pos, *(const POINT*)&size);
        LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);

        if (nMode == DECKSHIPMODE_PERSONNEL) {
            CSurface* pSurf = new CSurface();
            pSurf->LoadFromFile("TownGrp.DK4", 1, 0, 0);
            CSurfaceBase_SetColorKeyPoint(pSurf, &POS_ZERO, -1);
            pos = ScalePoint(m_aPos[4], TRUE);
            size = ScaleSize(m_aSize[4], TRUE);
            rc = MakeRectSize(pos, *(const POINT*)&size);
            CopyFrom(pSurf, &rc, NULL);
            if (pSurf) {
                pSurf->Release();
                delete pSurf;
                pSurf = NULL;
            }

            pos = ScalePoint(m_aPos[3], TRUE);
            size = ScaleSize(m_aSize[3], TRUE);
            rc = MakeRectSize(pos, *(const POINT*)&size);
            pSurf = new CSurface();
            pSurf->Create((const CSize*)&size);
            DrawGoldRoadHeader(pSurf);
            CopyFrom(pSurf, &rc, NULL);
            if (pSurf) {
                pSurf->Release();
                delete pSurf;
                pSurf = NULL;
            }
        }

        for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
            int eCabinKind = m_pShip->GetCabinKind(eShipCabin);
            if (eCabinKind >= 0 && eCabinKind < CABINKIND_MAX) {
                m_apCabinButton[eShipCabin] = new CDeckCabinButton();
                m_apCabinButton[eShipCabin]->Create(eShipCabin, (ECabinKind)eCabinKind, eShipCabin + 0x37, this);
                m_apCabinButton[eShipCabin]->Open();
                DrawCabin(eShipCabin, (ECabinKind)eCabinKind);
            }
        }

        switch (m_nMode) {
        case DECKSHIPMODE_PERSONNEL:
        case DECKSHIPMODE_PERSONNEL2:
            CreatePersonnelParts();
            break;
        case DECKSHIPMODE_VIEW:
            CreateViewParts(nPriority);
            break;
        case DECKSHIPMODE_REMODEL:
            CreateRemodelParts(nPriority);
            break;
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400ae250
void CDeckShipView::CreateViewParts(int nPriority) {
    int nStep = ScaleInt(0x72, TRUE);
    RECT rc;
    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (reinterpret_cast<const CShipBase*>(m_pShip)->HasMast(eShipMast)) {
            if (reinterpret_cast<const CShipBase*>(m_pShip)->HasLateenTop(eShipMast)) {
                rc = MakeRectSize(m_apCabinButton[eShipMast]->GetPos(), *(const POINT*)&SIZE_CABIN_BOX);
                OffsetRectY(rc, -nStep);
                m_apTopSailButton[eShipMast] = new CDeckAddSailButton(TRUE);
                m_apTopSailButton[eShipMast]->Create(nPriority + 1, rc, eShipMast + 0x58, this);
                m_apTopSailButton[eShipMast]->Open();
                SetTopSailVisible(eShipMast, reinterpret_cast<const CShipBase*>(m_pShip)->HasLateenTop(eShipMast));
            }
            if (reinterpret_cast<const CShipBase*>(m_pShip)->HasSquareTop(eShipMast)) {
                rc = MakeRectSize(m_apCabinButton[eShipMast]->GetPos(), *(const POINT*)&SIZE_CABIN_BOX);
                OffsetRectX(rc, -nStep);
                m_apStaySailButton[eShipMast] = new CDeckAddSailButton(FALSE);
                m_apStaySailButton[eShipMast]->Create(nPriority + 1, rc, eShipMast + 0x5C, this);
                m_apStaySailButton[eShipMast]->Open();
                SetStaySailVisible(eShipMast, reinterpret_cast<const CShipBase*>(m_pShip)->HasSquareTop(eShipMast));
            }
            DrawMastSail(eShipMast, reinterpret_cast<const CShipBase*>(m_pShip)->IsLateenMast(eShipMast));
        }
    }
    EDeckAddParts eDeckAddParts;
    for (eDeckAddParts = DECKADDPARTS_FIRST; eDeckAddParts < DECKADDPARTS_COUNT; ++eDeckAddParts) {
        m_apAddPartsButton[eDeckAddParts] = new CDeckAddPartsButton();
        m_apAddPartsButton[eDeckAddParts]->Create(eDeckAddParts, nPriority + 1, this);
    }
    UpdateAddParts();
    for (eDeckAddParts = DECKADDPARTS_FIRST; eDeckAddParts < DECKADDPARTS_COUNT; ++eDeckAddParts) {
        if (m_apAddPartsButton[eDeckAddParts]->GetAddParts() != ADDPARTS_NONE) {
            m_apAddPartsButton[eDeckAddParts]->Open();
        }
    }
    int eFigureHead = m_pShip->GetFigureHeadItem();
    if (eFigureHead != 0xE8) {
        m_pFigureHeadButton = new CFigureHeadButton();
        m_pFigureHeadButton->Create(eFigureHead, nPriority + 1, this);
        m_pFigureHeadButton->Open();
    }
}

// FUNCTION: DK4HD 0x1400aed70
void CDeckShipView::CreatePersonnelParts() {
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (m_apCabinButton[eShipCabin] != NULL && !IsAssignableCabin(m_pShip->GetCabinKind(eShipCabin))) {
            m_apCabinButton[eShipCabin]->Close();
        }
    }
}

// FUNCTION: DK4HD 0x1400aee70
void CDeckShipView::CreateRemodelParts(int nPriority) {
    int nStep = ScaleInt(0x72, TRUE);
    m_apCabinButton[3]->Close();
    if (m_apCabinButton[4] != NULL) {
        m_apCabinButton[4]->Close();
    }
    m_apCabinButton[5]->Close();
    m_apCabinButton[6]->Close();
    m_apCabinButton[7]->Close();
    m_apCabinButton[8]->Close();
    m_apCabinButton[14]->Close();
    m_apCabinButton[15]->Close();

    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (reinterpret_cast<const CShipBase*>(m_pShip)->HasMast(eShipMast)) {
            RECT rc = MakeRectSize(m_apCabinButton[eShipMast]->GetPos(), *(const POINT*)&SIZE_CABIN_BOX);
            OffsetRectY(rc, -nStep);
            m_apTopSailButton[eShipMast] = new CDeckAddSailButton(TRUE);
            m_apTopSailButton[eShipMast]->Create(nPriority + 1, rc, eShipMast + 0x58, this);
            m_apTopSailButton[eShipMast]->Open();

            rc = MakeRectSize(m_apCabinButton[eShipMast]->GetPos(), *(const POINT*)&SIZE_CABIN_BOX);
            OffsetRectX(rc, -nStep);
            m_apStaySailButton[eShipMast] = new CDeckAddSailButton(FALSE);
            m_apStaySailButton[eShipMast]->Create(nPriority + 1, rc, eShipMast + 0x5C, this);
            m_apStaySailButton[eShipMast]->Open();

            DrawMastSail(eShipMast, reinterpret_cast<const CShipBase*>(m_pShip)->IsLateenMast(eShipMast));
            SetTopSailVisible(eShipMast, reinterpret_cast<const CShipBase*>(m_pShip)->HasLateenTop(eShipMast));
            SetStaySailVisible(eShipMast, reinterpret_cast<const CShipBase*>(m_pShip)->HasSquareTop(eShipMast));
        }
    }
    for (EDeckAddParts eDeckAddParts = DECKADDPARTS_FIRST; eDeckAddParts < DECKADDPARTS_COUNT; ++eDeckAddParts) {
        m_apAddPartsButton[eDeckAddParts] = new CDeckAddPartsButton();
        m_apAddPartsButton[eDeckAddParts]->Create(eDeckAddParts, nPriority + 1, this);
        m_apAddPartsButton[eDeckAddParts]->Open();
    }
    UpdateAddParts();

    int eFigureHead = m_pShip->GetFigureHeadItem();
    m_pFigureHeadButton = new CFigureHeadButton();
    m_pFigureHeadButton->Create(eFigureHead, nPriority + 1, this);
    m_pFigureHeadButton->Open();
}

// FUNCTION: DK4HD 0x1400afd90
void CDeckShipView::Release() {
    for (ECabinSurface eCabinSurface = CABINSURFACE_FIRST; eCabinSurface < CABINSURFACE_COUNT; ++eCabinSurface) {
        if (m_apCabinSurface[eCabinSurface]) {
            m_apCabinSurface[eCabinSurface]->Release();
            delete m_apCabinSurface[eCabinSurface];
            m_apCabinSurface[eCabinSurface] = NULL;
        }
    }
    for (int i = 0; i < 7; ++i) {
        if (m_apAddPartsSurface[i]) {
            m_apAddPartsSurface[i]->Release();
            delete m_apAddPartsSurface[i];
            m_apAddPartsSurface[i] = NULL;
        }
    }
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1400b0110
void CDeckShipView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    NotifyParent(nId, pParam);
}

// FUNCTION: DK4HD 0x1400b0190
const char* GetAddPartsName(EAddParts eAddParts) {
    const char* aszName[9] = {
        "\x83X\x83v\x83\x8a\x83""b\x83g\x83Z\x83""C\x83\x8b",
        "\x83W\x83K\x81[\x83X\x83p\x83\x93\x83J\x81[",
        "\x92\xc7\x89\xc1\x91\x95\x8d""b\x82P",
        "\x92\xc7\x89\xc1\x91\x95\x8d""b\x82Q",
        "\x92\xc7\x89\xc1\x91""D\x91q",
        "\x92\xc7\x89\xc1\x91""D\x91q",
        "\x91""D\x8e\xf1\x96""C",
        "\x91""D\x94\xf6\x96""C",
        "\x83\x89\x83\x80",
    };
    return aszName[eAddParts];
}

// FUNCTION: DK4HD 0x1400b02b0
POINT GetAddPartsPos(EDeckAddParts eDeckAddParts) {
    POINT pos;
    if (eDeckAddParts >= DECKADDPARTS_FIRST && eDeckAddParts < DECKADDPARTS_COUNT) {
        POINT dist = ScalePoint(g_aDeckPos[5] - g_aDeckPos[4], TRUE);
        switch (eDeckAddParts) {
        case 0:
            pos = ScalePoint(g_aDeckPos[0], TRUE);
            break;
        case 1:
            pos = ScalePoint(g_aDeckPos[3], TRUE);
            break;
        case 2:
            pos = ScalePoint(g_aDeckPos[4], TRUE);
            pos.x += dist.x * 7;
            break;
        case 3:
            pos = ScalePoint(g_aDeckPos[6], TRUE);
            pos.x += dist.x * 7;
            break;
        default:
            pos = POS_ZERO;
            break;
        }
        return pos;
    }
    return POS_ZERO;
}

// FUNCTION: DK4HD 0x1400b0520
CSurface* CDeckShipView::GetAddPartsSurface(EAddParts eAddParts) {
    int nIdx = 0;
    switch (eAddParts) {
    case 0: nIdx = 0; break;
    case 1: nIdx = 1; break;
    case 2: nIdx = 2; break;
    case 3: nIdx = 3; break;
    case 6: nIdx = 4; break;
    case 7: nIdx = 5; break;
    case 8: nIdx = 6; break;
    }
    if (nIdx >= 0 && nIdx < 7) {
        return m_apAddPartsSurface[nIdx];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1400b0630
CDeckAddSailButton* CDeckShipView::GetAddSailButton(EShipMast eShipMast, BOOL bTopSail) {
    if (bTopSail) {
        return m_apTopSailButton[eShipMast];
    }
    return m_apStaySailButton[eShipMast];
}

// FUNCTION: DK4HD 0x1400b0680
POINT GetShipCabinPos(EShipCabin eShipCabin) {
    POINT pos = POS_ZERO;
    POINT dist = ScalePoint(g_aDeckPos[5] - g_aDeckPos[4], TRUE);
    if (eShipCabin >= 0 && eShipCabin < 3) {
        pos = ScalePoint(g_aDeckPos[1], TRUE);
        dist = ScalePoint(g_aDeckPos[2] - g_aDeckPos[1], TRUE);
        pos.x += eShipCabin * dist.x;
    } else if (eShipCabin == 3) {
        pos = ScalePoint(g_aDeckPos[0], TRUE);
    } else if (eShipCabin >= 4 && eShipCabin < 11) {
        pos = ScalePoint(g_aDeckPos[4], TRUE);
        pos.x += (eShipCabin - 4) * dist.x;
    } else if (eShipCabin >= 11 && eShipCabin < 18) {
        pos = ScalePoint(g_aDeckPos[6], TRUE);
        pos.x += (eShipCabin - 11) * dist.x;
    } else if (eShipCabin >= 18 && eShipCabin < 25) {
        pos = ScalePoint(g_aDeckPos[7], TRUE);
        pos.x += (eShipCabin - 18) * dist.x;
    } else {
        pos = ScalePoint(g_aDeckPos[8], TRUE);
        pos.x += (eShipCabin - 25) * dist.x;
    }
    return pos;
}

// FUNCTION: DK4HD 0x1400b0a80
CView* CDeckShipView::GetCancelView() {
    CView* pChild = GetChild(2);
    if (pChild != NULL) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x1400b0b60
CView* CDeckShipView::GetFirstFocusView() {
    CView* pChild = GetChild(2);
    if (pChild != NULL) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x1400b0c10
CDeckCabinButton* CDeckShipView::GetFocusCabinButton() {
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; NextShipCabin(eShipCabin)) {
        if (IsFocusChild(m_apCabinButton[eShipCabin])) {
            return m_apCabinButton[eShipCabin];
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1400b0d60
CView* CDeckShipView::GetNextFocusView(CView* pStart, EFocusDir eDir) {
    CStraightViewSeeker cViewSeeker;
    return SeekFocusView(&cViewSeeker, pStart, eDir);
}

// FUNCTION: DK4HD 0x1400b0f20
int GetDeckShipGraphicIndex(CShip* pShip) {
    switch (pShip->GetShipTypeID()) {
    case 0x18: return 3;
    case 0x19: return 4;
    case 0x1A: return 5;
    case 0x1B: return 6;
    case 0x1C: return 7;
    case 0x1D: return 8;
    case 0x14: return 9;
    case 0x15: return 10;
    case 0x16: return 11;
    case 0x17: return 12;
    case 0x1E: return 13;
    case 0x1F: return 14;
    case 0x20: return 15;
    case 0x21: return 16;
    default:
        return reinterpret_cast<const CShipBase*>(pShip)->GetGrade();
    }
}

// FUNCTION: DK4HD 0x1400b1ef0
void CDeckShipView::UpdateAddParts() {
    m_apAddPartsButton[0]->SetAddParts(static_cast<EAddParts>(reinterpret_cast<const CShipBase*>(m_pShip)->GetEquipFront()));
    m_apAddPartsButton[1]->SetAddParts(static_cast<EAddParts>(reinterpret_cast<const CShipBase*>(m_pShip)->GetEquipBack()));
    if (reinterpret_cast<const CShipBase*>(m_pShip)->HasEquip(2)) {
        m_apAddPartsButton[2]->SetAddParts((EAddParts)2);
    }
    if (reinterpret_cast<const CShipBase*>(m_pShip)->HasEquip(3)) {
        m_apAddPartsButton[3]->SetAddParts((EAddParts)3);
    }
}

// FUNCTION: DK4HD 0x1400b2100
void CDeckShipView::GetCabinNeighbors(EShipCabin eShipCabin, EShipCabin* paNeighbors) {
    for (EFocusDir eFocus = FOCUS_DIR_UP; eFocus < FOCUS_DIR_COUNT; ++eFocus) {
        CView* pNext = GetNextFocusView(m_apCabinButton[eShipCabin], eFocus);
        paNeighbors[eFocus] = (EShipCabin)(pNext->GetId() - 0x37);
    }
}

// FUNCTION: DK4HD 0x1400b24c0
void CDeckShipView::SetStaySailVisible(EShipMast eShipMast, BOOL bVisible) {
    m_apStaySailButton[eShipMast]->SetVisible(bVisible);
}

// FUNCTION: DK4HD 0x1400b2550
void CDeckShipView::SetTopSailVisible(EShipMast eShipMast, BOOL bVisible) {
    m_apTopSailButton[eShipMast]->SetVisible(bVisible);
}

// FUNCTION: DK4HD 0x1400b25e0
void CDeckShipView::DrawCabin(EShipCabin eShipCabin, ECabinKind eCabinKind) {
    ECabinSurface eSurf = CABINSURFACE_NONE;
    if (eCabinKind >= 0 && eCabinKind < 0x15) {
        eSurf = (ECabinSurface)eCabinKind;
    }
    if (eCabinKind >= 0x15 && eCabinKind < 0x17) {
        eSurf = (ECabinSurface)0x1C;
    }
    if (eSurf != CABINSURFACE_NONE) {
        RECT rcArea = m_apCabinButton[eShipCabin]->GetLocalRect();
        CopyFrom(m_apCabinSurface[eSurf], &rcArea, NULL);
        g_DisplayManager.AddRect(rcArea);
    }
}

// FUNCTION: DK4HD 0x1400b2760
void CDeckShipView::DrawMastSail(EShipMast eShipMast, int nSailType) {
    ECabinSurface eSurf = (nSailType == 0) ? (ECabinSurface)0x1D : (ECabinSurface)0x1E;
    RECT rcArea = m_apCabinButton[eShipMast]->GetLocalRect();
    CopyFrom(m_apCabinSurface[eSurf], &rcArea, NULL);
    g_DisplayManager.AddRect(rcArea);
}

#pragma warning(pop)
