#include "Base/UiLayout.h"

#include "DivideCrew.h"

// ============================================================================
// External declarations for DivideCrew.cpp
// ============================================================================

extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...); // 0x140147a10
extern BOOL ShowYesNoPostTable(int nPost, const int* panMsgTable, ...);   // 0x1401489b0

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};
enum EMobileShip;
enum EVillage;

class CDisplayManager {
public:
    CSize GetPrimarySize(); // 0x140092900
};
extern CDisplayManager g_DisplayManager; // 0x1442967d0

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

class CEvent;
extern CEvent g_Event; // 0x144297880

extern const int g_anCrewZeroMsg[]; // 0x140560c10
extern const int g_anCrewRestMsg[]; // 0x14055e9c8

static const POINT s_ptColorKeyZero = { 0, 0 }; // 0x140541e08

POINT ScalePoint(POINT pt, BOOL bScale);                             // 0x14002efa0
SIZE  MakeSize(int cx, int cy);                                      // 0x1400360c0
POINT operator*(const POINT& ptIn, int nScale);                      // 0x14002c510
POINT operator/(const SIZE& szIn, int nDiv);                         // 0x140033f30
POINT operator-(const POINT& a, const POINT& b);                     // 0x14002c590
RECT  MakeRectSize(const POINT& pos, const POINT& size);             // 0x1400308a0
POINT operator+(const POINT& a, const POINT& b);                     // 0x14002c620

BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);          // 0x140034dc0
BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);// 0x140036de0

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakeRectSize(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define CSurfaceTextArea_SetFontSizeRef(pThis, sz) ((pThis)->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(sz))))


int DeckMinInt(int a, int b);                                        // 0x140094060
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
char* LongToString(int32_t nValue);                                  // 0x140246370

class CPerson {
public:
    virtual ~CPerson();
    virtual void vfn1();
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual const char* GetFirstName() const; // slot 8 (+0x40)
};

// Fleet slot + element types
class CFleetShip {
public:
    CShipObject* GetShipObject() const; // 0x1400f48b0 (Fleet.cpp): the mobile ship if any, else the ship

    uint8_t m_pad00[0x10];
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size");

class CFleet : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    CShipObject* GetShipObject(EFleetShip eSlot); // 0x1400ba4f0

    uint8_t        m_abyPad08[0x10]; // +0x08..+0x17
    CFleetShip     m_aShip[5];      // +0x18..+0x67
    uint8_t        m_abyPad68[0x60]; // +0x68..+0xC7
};
static_assert(sizeof(CFleet) == 0xC8, "CFleet size");

class CWorldData : public CSaveObject {};
class CEvent : public CSaveObject {};
class CItem : public CSaveObject {};
class CForce : public CSaveObject {};
class CTown : public CSaveObject {};
class CVillage : public CObject {};
class CAdman : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
};
class CPlayerFleetData : public CSaveObject {};

class CCulture : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_abyData[0xE0];
};
static_assert(sizeof(CCulture) == 0xE8, "CCulture size");

class CForceFailure : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_abyData[0x08];
};
static_assert(sizeof(CForceFailure) == 0x10, "CForceFailure size");

class CBattleResult : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_abyData[0x08];
};
static_assert(sizeof(CBattleResult) == 0x10, "CBattleResult size");

class CRemains : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_abyData[0x08];
};
static_assert(sizeof(CRemains) == 0x10, "CRemains size");

class CRequest : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_abyData[0x10];
};
static_assert(sizeof(CRequest) == 0x18, "CRequest size");

class CScheme : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_abyData[0x10];
};
static_assert(sizeof(CScheme) == 0x18, "CScheme size");

class CTradingItem : public CObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    uint8_t m_abyData[0x38];
};
static_assert(sizeof(CTradingItem) == 0x40, "CTradingItem size");

struct SPoint;
class CLocator {
public:
    virtual SPoint GetPos() const = 0;
    virtual SPoint GetHarbourPos() const;
    virtual SPoint GetLocatePos() const;
    virtual int GetLocatorObject() const = 0;
};

class CMobileShip : public CShipObject, public CLocator, public CSaveObject {};
static_assert(sizeof(CMobileShip) == 0x18, "CMobileShip prefix");

class CTownElement {
public:
    void*       m_pVtbl;             // +0x00
    uint8_t     m_abyPad08[0x2D78];  // +0x08..+0x2D7F
    CAdman m_cAdman;       // +0x2D80

    CAdman* GetAdman();    // 0x1400bba60
};

class CForceElement {
public:
    void*        m_pVtbl;            // +0x00
    uint8_t      m_abyPad08[0x898];  // +0x08..+0x89F
    CForceFailure m_aForceFailure[7];       // +0x8A0..+0x90F
    CBattleResult m_aBattleResult[5];       // +0x910..+0x95F

    CBattleResult* GetBattleResult(int nId); // 0x1400bbac0
    CForceFailure* GetForceFailure(int nId); // 0x1400bbc10
};

class CCultureElement {
public:
    void*    m_pVtbl;                // +0x00
    CCulture m_aCulture[1];          // +0x08

    CCulture* Get(int nId);          // 0x1400bbb30
};

class CFleetElement {
public:
    void*  m_pVtbl;                  // +0x00
    CFleet m_aFleet[1];              // +0x08

    class CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* Get(int nId);            // 0x1400bbba0
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CMobileShipElement {
public:
    CMobileShip* GetMobileShip(EMobileShip nId); // 0x140149f90
};

class CRemainsElement {
public:
    void*    m_pVtbl;                // +0x00
    CRemains m_aRemains[1];          // +0x08

    CRemains* Get(int nId);          // 0x1400bc390
};

class CRequestElement {
public:
    void*    m_pVtbl;                // +0x00
    CRequest m_aRequest[1];          // +0x08

    CRequest* Get(int nId);          // 0x1400bc400
};

class CSchemeElement {
public:
    void*   m_pVtbl;                 // +0x00
    CScheme m_aScheme[1];            // +0x08

    CScheme* Get(int nId);           // 0x1400bc470
};

class CTradingItemElement {
public:
    void*        m_pVtbl;            // +0x00
    CTradingItem m_aTradingItem[1];  // +0x08

    CTradingItem* Get(int nId);      // 0x1400bc550
};

extern CWorldData*          GetWorldData();              // 0x1402a8d50
extern CTownElement*        GetTownElement();            // 0x1402a8c30
extern CForceElement*       GetForceElement();           // 0x1402a7c90
extern CCultureElement*     GetCultureElement();         // 0x1402a7a90
extern CFleetElement*       GetFleetElement();           // 0x1402a7c30
extern CMobileShipElement*  GetMobileShipElement();      // 0x1402a8050
extern CRemainsElement*     GetRemainsElement();         // 0x1402a88e0
extern CRequestElement*     GetRequestElement();         // 0x1402a89a0
extern CSchemeElement*      GetSchemeElement();          // 0x1402a8a20
extern CShipTypeElement*    GetShipTypeElement();        // 0x1402a8b90
extern CTradingItemElement* GetTradingItemElement();     // 0x1402a8c90

extern CPerson*             GetPlayerPersonLocal();      // 0x14009bde0
extern CPerson*             GetPerson(int nId);          // 0x14002fdc0
extern CItem*               GetItem(int nId);            // 0x14006fe40
extern CForce*              GetForce(int nId);           // 0x14008c7a0
extern CTown*               GetTownByID(int nId);        // 0x1400a8330
extern CShip*               GetShipByID(int nId);        // 0x1400a8110
extern CVillage*            GetVillage(EVillage nId);    // 0x1400b5110

// Forward declarations for local helpers in DivideCrew.cpp
inline EFleetShip& operator++(EFleetShip& rVal);                // 0x1400b5fc0
CFleet* GetPlayerFleetHelper();                          // 0x1400ba550
CAdman* GetAdman();                            // 0x1400bba20
CBattleResult* GetBattleResult(int nId);                   // 0x1400bba80

// FUNCTION: DK4HD 0x1400b5280
CCrewData::CCrewData() {
}
CCulture* GetCulture(int nId);                           // 0x1400bbaf0
CFleet* GetFleet(int nId);                               // 0x1400bbb60
CForceFailure* GetForceFailure(int nId);                   // 0x1400bbbd0
CMobileShip* GetMobileShip(int nId);                     // 0x1400bbc40
int MakeObjectID(int eType, int nIndex);                 // 0x1400bbc80
int GetObjectIndex(int nObjId);                          // 0x1400bbf90
int GetObjectType(int nObjId);                           // 0x1400bbfb0
CObject* GetObjectByID(int nObjId);                      // 0x1400bbfd0
CPlayerFleetData* GetPlayerFleet2();                     // 0x1400bc310
CRemains* GetRemains(int nId);                           // 0x1400bc350
CRequest* GetRequest(int nId);                           // 0x1400bc3c0
CScheme* GetScheme(int nId);                             // 0x1400bc430
CShipType* GetShipType(int nId);                         // 0x1400bc4a0
CTradingItem* GetTradingItem(int nId);                   // 0x1400bc510

// ============================================================================
// CCrewView & CCrewData implementations
// ============================================================================

// FUNCTION: DK4HD 0x1400b5290
CCrewView::CCrewView()
    : m_aPos{
        { 0x76,  0x13  }, { 0x5f8, 0x13  }, { 0x76,  0x3af }, { 0xce,  0xeb  },
        { 0xce,  0x4f  }, { 0xd0,  0x35b }, { 0,     0     }, { 0x1e,  0x16  },
        { 0x2df, 0x5e  }, { 0x39b, 0x20  }, { 0x36a, 0x5e  }, { 0xab,  0x5a  },
        { 0xab,  0x22  }, { 0x13a, 0x22  }, { 0x284, 0x22  }, { 0x13a, 0x59  },
        { 0x296, 0x54  }, { 0x3da, 0x54  }, { 0x477, 0x50  }, { 0x477, 0x0e  },
        { 0,     0     }, { 0x499, 0x58  }, { 0x3de, 0x58  }, { 0x380, 0x0c  },
        { 0x2b2, 0x0c  }, { 0x1e4, 0x0c  }, { 0x1a,  0x1e  }, { 0x1a,  0x63  },
        { 0x12b, 0x1e  }, { 0x12b, 0x63  }, { 0x124, 0x17  }, { 0x124, 0x5c  },
    }
    , m_aSize{
        { 0x78,  0x78 }, { 0x78,  0x78 }, { 0x78,  0x78 }, { 0x546, 0x9c },
        { 0x546, 0x9c }, { 0x541, 0x9e }, { 0x546, 0x9c }, { 0x70,  0x70 },
        { 0x60,  0x20 }, { 0x7f,  0x20 }, { 0x60,  0x20 }, { 0x60,  0x20 },
        { 0x60,  0x20 }, { 0x122, 0x20 }, { 0xe0,  0x20 }, { 0xa0,  0x20 },
        { 0x36,  0x36 }, { 0x36,  0x36 }, { 0xa8,  0x40 }, { 0xa8,  0x40 },
        { 0x53c, 0x9e }, { 0xa8,  0x40 }, { 0xa8,  0x40 }, { 0xc0,  0x40 },
        { 0xc0,  0x40 }, { 0xc0,  0x40 }, { 0xe0,  0x20 }, { 0xe0,  0x20 },
        { 0x88,  0x20 }, { 0x88,  0x20 }, { 0x96,  0x2e }, { 0x96,  0x2e },
    }
{
    for (int i = 0; i < 3; ++i) {
        m_apSurface[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1400b5e50
CCrewView::~CCrewView() {
    Release();
}

// FUNCTION: DK4HD 0x1400b5fc0
inline EFleetShip& operator++(EFleetShip& rVal) {
    rVal = static_cast<EFleetShip>(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400b6120
void CCrewData::AddCrew(int nIndex, int nDelta) {
    m_aShips[nIndex].m_nCrew += nDelta;
}

// FUNCTION: DK4HD 0x1400b6170
void CCrewData::AssignMinAll() {
    for (int i = 0; i < m_nShipCount; ++i) {
        m_aShips[i].m_nCrew = GetShip(i)->GetMinCrew();
    }
}

// FUNCTION: DK4HD 0x1400b6200
void CCrewData::AssignMaxAll() {
    for (int i = 0; i < m_nShipCount; ++i) {
        m_aShips[i].m_nCrew = GetShip(i)->GetMaxCrew();
    }
}

// FUNCTION: DK4HD 0x1400b6290
void CCrewData::ClearAll() {
    for (int i = 0; i < m_nShipCount; ++i) {
        m_aShips[i].m_nCrew = 0;
    }
}

// FUNCTION: DK4HD 0x1400b6300
void CCrewData::ChangeCrew(int nIndex, int nCrew) {
    int nMax = DeckMinInt(GetRestCrew() + GetCrew(nIndex), GetMaxCrew(nIndex));
    SetCrew(nIndex, Clamp<int>(0, nCrew, nMax));
}

// FUNCTION: DK4HD 0x1400b63c0
BOOL CCrewView::Create(int nExtraCrew, int nPriority) {
    Init(nExtraCrew);

    int nWidth = m_aPos[1].x + m_aSize[1].cx - m_aPos[0].x;
    int nHeight = m_aPos[2].y + m_aSize[2].cy - m_aPos[0].y -
                  (5 - GetShipCount()) * (m_aPos[3].y - m_aPos[4].y);
    SIZE sizeFrame = ScaleSize(MakeSize(nWidth, nHeight), TRUE);
    POINT posFrame = (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(g_DisplayManager.GetPrimarySize())) - *reinterpret_cast<const POINT*>(&sizeFrame)))) / 2;

    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(posFrame, sizeFrame), -1, NULL);
    if (bRet) {
        CSurface* pBack = new CSurface();
        if (pBack->Create(reinterpret_cast<const CSize*>(&sizeFrame))) {
            RECT rc;
            SIZE size = ScaleSize(m_aSize[0], TRUE);
            DrawInfoBoxFrame(pBack);
            for (int i = 0; i < GetShipCount(); ++i) {
                rc = GetShipAreaRect(i);
                pBack->LoadG1TEx("InfoBox2.dk4", 0x28, &rc, NULL, 0, 0);
            }

            POINT posU = ScalePoint(m_aPos[5] - m_aPos[2], TRUE);
            SIZE sizeU = ScaleSize(m_aSize[20], TRUE);
            posU.y += sizeFrame.cy - size.cy;
            m_rcBottomArea = MakeRectSize(posU, ScaleSize(m_aSize[5], TRUE));
            posU += ScalePoint(m_aPos[20], TRUE);
            rc = MakeRectSize(posU, sizeU);
            pBack->LoadG1TEx("InfoBox2.dk4", 0x29, &rc, NULL, 0, 0);
        }
        SetBackSurface(pBack);
        m_apSurface[0] = pBack;

        m_apSurface[1] = new CSurface();
        m_apSurface[1]->LoadFromFile("InfoBox.dk4", 0, 0, 0);
        m_apSurface[2] = new CSurface();
        m_apSurface[2]->LoadFromFile("InfoBox.dk4", 1, 0, 0);

        for (int i = 0; i < GetShipCount(); ++i) {
            RECT rcArea = GetShipAreaRect(i);
            POINT posArea = GetRectTopLeft(rcArea);
            POINT pos;
            CSurfaceSpriteRepeatButton* pRepBtn = NULL;
            SIZE size;

            pRepBtn = new CSurfaceSpriteRepeatButton();
            pos = posArea + ScalePoint(m_aPos[16], TRUE);
            size = ScaleSize(m_aSize[16], TRUE);
            pRepBtn->Create(nPriority, MakeRectSize(pos, size), m_apSurface[1], NULL, i * 5 + 6, this, TRUE);
            pRepBtn->Open();

            pRepBtn = new CSurfaceSpriteRepeatButton();
            pos = posArea + ScalePoint(m_aPos[17], TRUE);
            size = ScaleSize(m_aSize[17], TRUE);
            pRepBtn->Create(nPriority, MakeRectSize(pos, size), m_apSurface[2], NULL, i * 5 + 7, this, TRUE);
            pRepBtn->Open();

            CStandardGraphicalButton* pBtn = NULL;
            pBtn = new CStandardGraphicalButton();
            pos = posArea + ScalePoint(m_aPos[19], TRUE);
            size = ScaleSize(m_aSize[19], TRUE);
            pBtn->Create(nPriority, MakeRectSize(pos, size), i * 5 + 9, this, "InfoBox.dk4", 0x26, "\x95K\x97v\x90\x94", TRUE, NULL, FALSE);
            pBtn->Open();

            pBtn = new CStandardGraphicalButton();
            pos = posArea + ScalePoint(m_aPos[18], TRUE);
            size = ScaleSize(m_aSize[18], TRUE);
            pBtn->Create(nPriority, MakeRectSize(pos, size), i * 5 + 10, this, "InfoBox.dk4", 0x26, "\x8d\xc5\x91\xe5", TRUE, NULL, FALSE);
            pBtn->Open();
        }

        POINT posBottomArea = GetRectTopLeft(m_rcBottomArea);
        CStandardGraphicalButton* pBtn = NULL;
        POINT pos;
        SIZE size;

        pos = posBottomArea + ScalePoint(m_aPos[24], TRUE);
        size = ScaleSize(m_aSize[24], TRUE);
        pBtn = new CStandardGraphicalButton();
        pBtn->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x2c, "\x95K\x97v\x8d\xc5\x8f\xac", TRUE, NULL, FALSE);
        pBtn->Open();

        pos = posBottomArea + ScalePoint(m_aPos[25], TRUE);
        size = ScaleSize(m_aSize[25], TRUE);
        pBtn = new CStandardGraphicalButton();
        pBtn->Create(nPriority, MakeRectSize(pos, size), 0, this, "InfoBox.dk4", 0x2c, "\x8a\xf8\x8a\xcd\x8f" "d\x8e\x8b", TRUE, NULL, FALSE);
        pBtn->Open();

        pos = posBottomArea + ScalePoint(m_aPos[23], TRUE);
        size = ScaleSize(m_aSize[23], TRUE);
        pBtn = new CStandardGraphicalButton();
        pBtn->Create(nPriority, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x2c, "\x95\xbd\x8b\xcf\x89\xbb", TRUE, NULL, FALSE);
        pBtn->Open();

        pos = posBottomArea + ScalePoint(m_aPos[21], TRUE);
        size = ScaleSize(m_aSize[21], TRUE);
        pBtn = new CStandardGraphicalButton();
        pBtn->Create(nPriority, MakeRectSize(pos, size), 4, this, "InfoBox.dk4", 0x3b, "\x82\xe2\x82\xe8\x92\xbc\x82\xb5", TRUE, NULL, FALSE);
        pBtn->Open();

        pos = posBottomArea + ScalePoint(m_aPos[22], TRUE);
        size = ScaleSize(m_aSize[22], TRUE);
        pBtn = new CStandardGraphicalButton();
        pBtn->Create(nPriority, MakeRectSize(pos, size), 3, this, "InfoBox.dk4", 0x35, "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
        pBtn->Open();

        CSurface_FillRectColor(this, NULL, 0xff00ff);
        CSurfaceBase_SetColorKeyPoint(this, &s_ptColorKeyZero, -1);

        for (int i = 0; i < GetShipCount(); ++i) {
            RECT rcArea = GetShipAreaRect(i);
            CSurface* pShipSurf = GetShip(i)->MakeStillSurface();
            pos = GetRectTopLeft(rcArea) + ScalePoint(m_aPos[7], TRUE);
            RECT rc = MakeRectSize(pos, ScaleSize(m_aSize[7], TRUE));
            CopyFrom(pShipSurf, &rc, NULL);
            pShipSurf->Release();
            delete pShipSurf;
        }

        {
            CSurfaceTextArea cWriter(this);
            CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x10, 0x20 }), TRUE));
            cWriter.SetTextColor(0xffeaeaea);
            for (int i = 0; i < GetShipCount(); ++i) {
                POINT posArea = GetRectTopLeft(GetShipAreaRect(i));
                cWriter.SetPos(posArea + ScalePoint(m_aPos[12], TRUE));
                cWriter.DrawText("\x8d\x86", FALSE, NULL);
                cWriter.SetPos(posArea + ScalePoint(m_aPos[11], TRUE));
                cWriter.DrawText("\x8a\xcd\x92\xb7", FALSE, NULL);
                cWriter.SetPos(posArea + ScalePoint(m_aPos[14], TRUE));
                cWriter.DrawText("\x95K\x97v\x90\x85\x95v\x90\x94", FALSE, NULL);
            }

            cWriter.SetTextColor(0xffb0e2f5);
            for (int i = 0; i < GetShipCount(); ++i) {
                const char* pszBuf;
                POINT posArea = GetRectTopLeft(GetShipAreaRect(i));
                cWriter.SetPos(posArea + ScalePoint(m_aPos[13], TRUE));
                cWriter.DrawText(GetShip(i)->GetName(), FALSE, NULL);

                CPerson* pCaptain = GetShip(i)->GetShip()->GetCaptain();
                if (pCaptain) {
                    cWriter.SetPos(posArea + ScalePoint(m_aPos[15], TRUE));
                    cWriter.DrawText(pCaptain->GetFirstName(), FALSE, NULL);
                }

                pos = posArea + ScalePoint(m_aPos[9], TRUE);
                size = ScaleSize(m_aSize[9], TRUE);
                cWriter.SetRect(MakeRectSize(pos, size));
                cWriter.SetPos(pos);
                pszBuf = g_RingStringBuffer.Format("%s", LongToString(GetMinCrew(i)));
                cWriter.DrawTextRight(pszBuf, NULL);

                pos = posArea + ScalePoint(m_aPos[10], TRUE);
                size = ScaleSize(m_aSize[10], TRUE);
                cWriter.SetRect(MakeRectSize(pos, size));
                cWriter.SetPos(pos);
                pszBuf = g_RingStringBuffer.Format("%s", LongToString(GetMaxCrew(i)));
                cWriter.DrawTextRight(pszBuf, NULL);
                cWriter.InitArea();
            }

            cWriter.SetTextColor(0xffeaeaea);
            pos = posBottomArea + ScalePoint(m_aPos[26], TRUE);
            cWriter.SetPos(pos);
            cWriter.DrawText("\x8a\xcd\x91\xe0\x90\x85\x95v\x90\x94", FALSE, NULL);

            pos = posBottomArea + ScalePoint(m_aPos[27], TRUE);
            cWriter.SetPos(pos);
            cWriter.DrawText("\x96\xa2\x95\xd2\x90\xac\x90\x85\x95v\x90\x94", FALSE, NULL);
        }

        Redraw();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400b9230
void CCrewView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
    for (int i = 0; i < 3; ++i) {
        if (m_apSurface[i]) {
            m_apSurface[i]->Release();
            delete m_apSurface[i];
            m_apSurface[i] = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x1400b93a0
void CCrewData::DivideAverage() {
    if (GetTotalMaxCrew() <= GetTotalCrew()) {
        AssignMaxAll();
    } else if (GetTotalMinCrew() <= GetTotalCrew()) {
        AssignMinAll();
        DistributeRest(0);
    } else {
        ClearAll();
        DistributeRest(0);
    }
}

// FUNCTION: DK4HD 0x1400b9470
BOOL DivideCrew(int nExtraCrew, int nPriority) {
    BOOL bRet = FALSE;
    CCrewView cCrewView;
    if (cCrewView.Create(nExtraCrew, nPriority)) {
        cCrewView.Open();
        bRet = static_cast<BOOL>(cCrewView.Modal(-1));
        cCrewView.Close();
    }
    cCrewView.Release();
    return bRet;
}

// FUNCTION: DK4HD 0x1400b95f0
void CCrewData::DivideFlagshipFirst() {
    if (GetTotalMaxCrew() <= GetTotalCrew()) {
        AssignMaxAll();
    } else if (GetTotalMinCrew() <= GetTotalCrew()) {
        AssignMinAll();
        if (GetCrew(0) + GetRestCrew() <= GetMaxCrew(0)) {
            AddCrew(0, GetRestCrew());
        } else {
            SetMaxCrew(0);
            DistributeRest(1);
        }
    } else if (GetTotalCrew() <= GetMinCrew(0)) {
        ClearAll();
        SetCrew(0, GetTotalCrew());
    } else {
        ClearAll();
        SetMinCrew(0);
        DistributeRest(1);
    }
}

// FUNCTION: DK4HD 0x1400b97b0
void CCrewData::DistributeRest(int nStart) {
    int nCount = m_nShipCount - nStart;
    if (nCount > 0) {
        int nNeed = 0;
        for (int i = nStart; i < m_nShipCount; ++i) {
            if (GetCrew(i) < GetMinCrew(i)) {
                nNeed += GetMinCrew(i) - GetCrew(i);
            }
        }
        if (nNeed <= GetRestCrew()) {
            for (int i = nStart; i < m_nShipCount; ++i) {
                SetMinCrew(i);
            }
        } else {
            int nAdd = GetRestCrew() / nCount;
            if (nAdd > 0) {
                int nRemain = 0;
                for (int i = nStart; i < m_nShipCount; ++i) {
                    int nNew = GetCrew(i) + nAdd;
                    if (nNew <= GetMinCrew(i)) {
                        AddCrew(i, nAdd);
                        ++nRemain;
                    } else {
                        SetMinCrew(i);
                    }
                }
                if (nRemain > 0) {
                    nAdd = GetRestCrew() / nRemain;
                    if (nAdd > 0) {
                        nRemain = 0;
                        for (int i = nStart; i < m_nShipCount; ++i) {
                            if (GetCrew(i) < GetMinCrew(i)) {
                                int nNew = GetCrew(i) + nAdd;
                                if (nNew <= GetMinCrew(i)) {
                                    AddCrew(i, nAdd);
                                    ++nRemain;
                                } else {
                                    SetMinCrew(i);
                                }
                            }
                        }
                    }
                    if (nRemain > 0) {
                        for (int i = nStart; GetRestCrew() > 0 && i < m_nShipCount; ++i) {
                            if (GetCrew(i) < GetMinCrew(i)) {
                                int nRest = GetRestCrew();
                                int nNew = GetCrew(i) + nRest;
                                if (nNew <= GetMinCrew(i)) {
                                    AddCrew(i, nRest);
                                } else {
                                    SetMinCrew(i);
                                }
                            }
                        }
                    }
                }
            }
        }

        int nAdd = GetRestCrew() / nCount;
        if (nAdd > 0) {
            for (int i = nStart; i < m_nShipCount; ++i) {
                if (GetCrew(i) + nAdd <= GetMaxCrew(i)) {
                    AddCrew(i, nAdd);
                } else {
                    SetMaxCrew(i);
                }
            }
        }
        if (GetRestCrew() > 0) {
            for (int i = nStart; i < m_nShipCount; ++i) {
                int nRest = GetRestCrew();
                if (nRest > 0) {
                    if (GetCrew(i) + nRest <= GetMaxCrew(i)) {
                        AddCrew(i, 1);
                    } else {
                        SetMaxCrew(i);
                    }
                } else {
                    break;
                }
            }
            if (GetRestCrew() > 0) {
                for (int i = nStart; i < m_nShipCount; ++i) {
                    int nRest = GetRestCrew();
                    if (GetCrew(i) + nRest <= GetMaxCrew(i)) {
                        AddCrew(i, nRest);
                        break;
                    } else {
                        SetMaxCrew(i);
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400b9f20
void CCrewData::DivideMin() {
    if (GetTotalMinCrew() <= GetTotalCrew()) {
        AssignMinAll();
    } else {
        ClearAll();
        DistributeRest(0);
    }
}

// FUNCTION: DK4HD 0x1400b9fd0
void CCrewView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 3:
        if (CheckApply()) {
            EndModal(Apply(), TRUE);
        }
        break;
    case 5:
        EndModal(0, TRUE);
        break;
    case 4:
        Reset();
        Redraw();
        break;
    case 0:
        DivideFlagshipFirst();
        Redraw();
        break;
    case 1:
        DivideAverage();
        Redraw();
        break;
    case 2:
        DivideMin();
        Redraw();
        break;
    default:
        if (nId >= 6 && nId < 31) {
            int nOff = static_cast<int>(nId - 6);
            int nShip = nOff / 5;
            int nCmd = nOff % 5;
            switch (nCmd) {
            case 0:
                ChangeCrew(nShip, GetCrew(nShip) - 1);
                break;
            case 1:
                ChangeCrew(nShip, GetCrew(nShip) + 1);
                break;
            case 2:
                ChangeCrew(nShip, 0);
                break;
            case 3:
                ChangeCrew(nShip, GetMinCrew(nShip));
                break;
            case 4:
                ChangeCrew(nShip, GetMaxCrew(nShip));
                break;
            }
            Redraw();
        }
        break;
    }
}

// FUNCTION: DK4HD 0x1400ba3d0
BOOL CCrewData::Apply() {
    BOOL bChanged = FALSE;
    for (int i = 0; i < m_nShipCount; ++i) {
        CShip* pShip = m_aShips[i].m_pShip;
        if (pShip->GetCrew() != m_aShips[i].m_nCrew) {
            bChanged = TRUE;
        }
        pShip->SetCrew(m_aShips[i].m_nCrew);
    }
    return bChanged;
}

// FUNCTION: DK4HD 0x1400ba4d0
int CCrewData::GetTotalCrew() const {
    return m_nTotalCrew;
}

// FUNCTION: DK4HD 0x1400ba4f0
CShipObject* CFleet::GetShipObject(EFleetShip eSlot) {
    return m_aShip[eSlot].GetShipObject();
}

// FUNCTION: DK4HD 0x1400ba550
CFleet* GetPlayerFleetHelper() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1400ba590
int CCrewData::GetRestCrew() const {
    return m_nTotalCrew - GetAssignedCrew();
}

// FUNCTION: DK4HD 0x1400ba5e0
int CCrewData::GetCrew(int nIndex) const {
    return m_aShips[nIndex].m_nCrew;
}

// FUNCTION: DK4HD 0x1400ba610
int CCrewData::GetAssignedCrew() const {
    int nTotal = 0;
    for (int i = 0; i < m_nShipCount; ++i) {
        nTotal += m_aShips[i].m_nCrew;
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400ba6a0
int CCrewData::GetMaxCrew(int nIndex) const {
    return GetShip(nIndex)->GetMaxCrew();
}

// FUNCTION: DK4HD 0x1400ba6f0
int CCrewData::GetTotalMaxCrew() const {
    int nTotal = 0;
    for (int i = 0; i < m_nShipCount; ++i) {
        nTotal += GetShip(i)->GetMaxCrew();
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400ba790
int CCrewData::GetMinCrew(int nIndex) const {
    return GetShip(nIndex)->GetMinCrew();
}

// FUNCTION: DK4HD 0x1400ba7e0
int CCrewData::GetTotalMinCrew() const {
    int nTotal = 0;
    for (int i = 0; i < m_nShipCount; ++i) {
        nTotal += GetShip(i)->GetMinCrew();
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400ba880
RECT CCrewView::GetShipAreaRect(int nIndex) {
    POINT pos = ScalePoint(m_aPos[4] - m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[4], TRUE);
    POINT dist = ScalePoint(m_aPos[3] - m_aPos[4], TRUE);
    pos += dist * nIndex;
    RECT rc = MakeRectSize(pos, size);
    return rc;
}

// FUNCTION: DK4HD 0x1400bab20
int CCrewData::GetShipCount() const {
    return m_nShipCount;
}

// FUNCTION: DK4HD 0x1400bab50
void CCrewData::Init(int nExtraCrew) {
    m_nTotalCrew = nExtraCrew;
    m_nShipCount = 0;
    CFleet* pFleet = GetPlayerFleetHelper();
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CShip*>(pFleet->GetShipObject(eFleetShip));
        if (pShip) {
            m_aShips[m_nShipCount].m_pShip = pShip;
            int nCrew = pShip->GetCrew();
            m_aShips[m_nShipCount].m_nCrew = nCrew;
            m_nTotalCrew += nCrew;
            ++m_nShipCount;
        }
    }
}

// FUNCTION: DK4HD 0x1400bacc0
BOOL CCrewView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400bad20
BOOL CCrewView::CheckApply() {
    if (GetAssignedCrew() <= 0 && GetRestCrew() > 0) {
        ShowPostMessageTable(1, g_anCrewZeroMsg);
        return FALSE;
    }
    if (GetRestCrew() > 0) {
        BOOL bRet = ShowYesNoPostTable(1, g_anCrewRestMsg, LongToString(GetRestCrew()));
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400bae10
void CCrewView::Redraw() {
    const char* pszBuf;
    CSurfaceTextArea cWriter(this);
    CSurfaceTextArea_SetFontSizeRef(&cWriter, ScaleSize((SIZE{ 0x10, 0x20 }), TRUE));

    for (int i = 0; i < GetShipCount(); ++i) {
        RECT rcArea = GetShipAreaRect(i);
        POINT pos = GetRectTopLeft(rcArea) + ScalePoint(m_aPos[8], TRUE);
        SIZE size = ScaleSize(m_aSize[8], TRUE);
        RECT rc = MakeRectSize(pos, size);
        CSurface_FillRectColor(this, &rc, 0xff00ff);
        cWriter.SetRect(rc);
        cWriter.SetPos(pos);
        cWriter.SetTextColor((GetMinCrew(i) <= GetCrew(i)) ? 0xffb0e2f5 : 0xff0000ff);
        pszBuf = g_RingStringBuffer.Format("%s", LongToString(GetCrew(i)));
        cWriter.DrawTextRight(pszBuf, NULL);
        cWriter.InitArea();
    }

    cWriter.SetTextColor(0xffb0e2f5);
    POINT posBottomArea = GetRectTopLeft(m_rcBottomArea);
    POINT pos1 = posBottomArea + ScalePoint(m_aPos[30], TRUE);
    SIZE size1 = ScaleSize(m_aSize[30], TRUE);
    POINT pos2 = posBottomArea + ScalePoint(m_aPos[31], TRUE);
    SIZE size2 = ScaleSize(m_aSize[31], TRUE);
    RECT rc = (MakeRectSize)(pos1, (pos2 + *reinterpret_cast<const POINT*>(&size2)) - pos1);
    CSurface_FillRectColor(this, &rc, 0xff00ff);

    pos1 = posBottomArea + ScalePoint(m_aPos[28], TRUE);
    size1 = ScaleSize(m_aSize[28], TRUE);
    pos2 = posBottomArea + ScalePoint(m_aPos[29], TRUE);
    size2 = ScaleSize(m_aSize[29], TRUE);

    cWriter.SetRect(MakeRectSize(pos1, size1));
    cWriter.SetPos(pos1);
    pszBuf = g_RingStringBuffer.Format("%s", LongToString(GetAssignedCrew()));
    cWriter.DrawTextRight(pszBuf, NULL);

    cWriter.SetRect(MakeRectSize(pos2, size2));
    cWriter.SetPos(pos2);
    pszBuf = g_RingStringBuffer.Format("%s", LongToString(GetRestCrew()));
    cWriter.DrawTextRight(pszBuf, NULL);
    cWriter.InitArea();

    Invalidate();
}

// FUNCTION: DK4HD 0x1400bb830
void CCrewData::SetCrew(int nIndex, int nCrew) {
    m_aShips[nIndex].m_nCrew = nCrew;
}

// FUNCTION: DK4HD 0x1400bb860
void CCrewData::SetMaxCrew(int nIndex) {
    m_aShips[nIndex].m_nCrew = GetShip(nIndex)->GetMaxCrew();
}

// FUNCTION: DK4HD 0x1400bb8d0
void CCrewData::SetMinCrew(int nIndex) {
    m_aShips[nIndex].m_nCrew = GetShip(nIndex)->GetMinCrew();
}

// FUNCTION: DK4HD 0x1400bb940
void CCrewData::Reset() {
    for (int i = 0; i < m_nShipCount; ++i) {
        m_aShips[i].m_nCrew = m_aShips[i].m_pShip->GetCrew();
    }
}

// FUNCTION: DK4HD 0x1400bb9f0
CShip* CCrewData::GetShip(int nIndex) const {
    return m_aShips[nIndex].m_pShip;
}

// ============================================================================
// Object / World element lookup helpers (0x1400bba20..0x1400bc56e)
// ============================================================================

// FUNCTION: DK4HD 0x1400bba20
CAdman* GetAdman() {
    return GetTownElement()->GetAdman();
}

// FUNCTION: DK4HD 0x1400bba60
CAdman* CTownElement::GetAdman() {
    return &m_cAdman;
}

// FUNCTION: DK4HD 0x1400bba80
CBattleResult* GetBattleResult(int nId) {
    return GetForceElement()->GetBattleResult(nId);
}

// FUNCTION: DK4HD 0x1400bbac0
CBattleResult* CForceElement::GetBattleResult(int nId) {
    return &m_aBattleResult[nId];
}

// FUNCTION: DK4HD 0x1400bbaf0
CCulture* GetCulture(int nId) {
    return GetCultureElement()->Get(nId);
}

// FUNCTION: DK4HD 0x1400bbb30
CCulture* CCultureElement::Get(int nId) {
    return &m_aCulture[nId];
}

// FUNCTION: DK4HD 0x1400bbb60
CFleet* GetFleet(int nId) {
    return GetFleetElement()->Get(nId);
}

// FUNCTION: DK4HD 0x1400bbba0
CFleet* CFleetElement::Get(int nId) {
    return &m_aFleet[nId];
}

// FUNCTION: DK4HD 0x1400bbbd0
CForceFailure* GetForceFailure(int nId) {
    return GetForceElement()->GetForceFailure(nId);
}

// FUNCTION: DK4HD 0x1400bbc10
CForceFailure* CForceElement::GetForceFailure(int nId) {
    return &m_aForceFailure[nId];
}

// FUNCTION: DK4HD 0x1400bbc40
CMobileShip* GetMobileShip(int nId) {
    return GetMobileShipElement()->GetMobileShip(static_cast<EMobileShip>(nId));
}

// FUNCTION: DK4HD 0x1400bbc80
int MakeObjectID(int eType, int nIndex) {
    switch (eType) {
    case 2:
    case 6:
    case 11:
    case 16:
        break;
    case 15:
        if (nIndex < 0 || nIndex >= 7) {
            return -1;
        }
        break;
    case 1:
        if (nIndex < 0 || nIndex >= 0xeb) {
            return -1;
        }
        break;
    case 3:
        if (nIndex < 0 || nIndex >= 0xe7) {
            return -1;
        }
        break;
    case 4:
        if (nIndex < 0 || nIndex >= 0x19) {
            return -1;
        }
        break;
    case 5:
        if (nIndex < 0 || nIndex >= 0x61) {
            return -1;
        }
        break;
    case 7:
        if (nIndex < 0 || nIndex >= 0x19) {
            return -1;
        }
        break;
    case 8:
        if (nIndex < 0 || nIndex >= 0x45) {
            return -1;
        }
        break;
    case 9:
        if (nIndex < 0 || nIndex >= 0xcf) {
            return -1;
        }
        break;
    case 10:
        if (nIndex < 0 || nIndex >= 0x27) {
            return -1;
        }
        break;
    case 12:
        if (nIndex < 0 || nIndex >= 0x15) {
            return -1;
        }
        break;
    case 13:
        if (nIndex < 0 || nIndex >= 0x18) {
            return -1;
        }
        break;
    case 14:
        if (nIndex < 0 || nIndex >= 0x14) {
            return -1;
        }
        break;
    case 17:
        if (nIndex < 0 || nIndex >= 0x69) {
            return -1;
        }
        break;
    case 18:
        if (nIndex < 0 || nIndex >= 5) {
            return -1;
        }
        break;
    case 19:
        if (nIndex < 0 || nIndex >= 0x18) {
            return -1;
        }
        break;
    case 20:
        if (nIndex < 0 || nIndex >= 0x46) {
            return -1;
        }
        break;
    }
    return (eType << 24) | nIndex;
}

// FUNCTION: DK4HD 0x1400bbf90
int GetObjectIndex(int nObjId) {
    return nObjId & 0x00ffffff;
}

// FUNCTION: DK4HD 0x1400bbfb0
int GetObjectType(int nObjId) {
    return static_cast<uint32_t>(nObjId) >> 24;
}

// FUNCTION: DK4HD 0x1400bbfd0
CObject* GetObjectByID(int nObjId) {
    switch (GetObjectType(nObjId)) {
    case 2:
        return reinterpret_cast<CObject*>(GetPlayerPersonLocal());
    case 6:
        return GetAdman();
    case 11:
        return GetPlayerFleet2();
    case 1:
        return reinterpret_cast<CObject*>(GetPerson(GetObjectIndex(nObjId)));
    case 3:
        return GetItem(GetObjectIndex(nObjId));
    case 4:
        return GetForce(GetObjectIndex(nObjId));
    case 5:
        return GetTownByID(GetObjectIndex(nObjId));
    case 7:
        return GetRemains(GetObjectIndex(nObjId));
    case 8:
        return GetFleet(GetObjectIndex(nObjId));
    case 9:
        return GetShipByID(GetObjectIndex(nObjId));
    case 10:
        return GetShipType(GetObjectIndex(nObjId));
    case 12:
        return GetCulture(GetObjectIndex(nObjId));
    case 13:
        return GetScheme(GetObjectIndex(nObjId));
    case 14:
        return GetMobileShip(GetObjectIndex(nObjId));
    case 17:
        return GetTradingItem(GetObjectIndex(nObjId));
    case 18:
        return GetBattleResult(GetObjectIndex(nObjId));
    case 19:
        return GetVillage(static_cast<EVillage>(GetObjectIndex(nObjId)));
    case 20:
        return GetRequest(GetObjectIndex(nObjId));
    case 0:
        return GetWorldData();
    case 16:
        return reinterpret_cast<CObject*>(&g_Event);
    case 15:
        return GetForceFailure(GetObjectIndex(nObjId));
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1400bc310
CPlayerFleetData* GetPlayerFleet2() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400bc350
CRemains* GetRemains(int nId) {
    return GetRemainsElement()->Get(nId);
}

// FUNCTION: DK4HD 0x1400bc390
CRemains* CRemainsElement::Get(int nId) {
    return &m_aRemains[nId];
}

// FUNCTION: DK4HD 0x1400bc3c0
CRequest* GetRequest(int nId) {
    return GetRequestElement()->Get(nId);
}

// FUNCTION: DK4HD 0x1400bc400
CRequest* CRequestElement::Get(int nId) {
    return &m_aRequest[nId];
}

// FUNCTION: DK4HD 0x1400bc430
CScheme* GetScheme(int nId) {
    return GetSchemeElement()->Get(nId);
}

// FUNCTION: DK4HD 0x1400bc470
CScheme* CSchemeElement::Get(int nId) {
    return &m_aScheme[nId];
}

// FUNCTION: DK4HD 0x1400bc4a0
CShipType* GetShipType(int nId) {
    return GetShipTypeElement()->GetShipType(nId);
}

// FUNCTION: DK4HD 0x1400bc4e0
CShipType* CShipTypeElement::GetShipType(int nId) {
    return &m_aShipType[nId];
}

// FUNCTION: DK4HD 0x1400bc510
CTradingItem* GetTradingItem(int nId) {
    return GetTradingItemElement()->Get(nId);
}

// FUNCTION: DK4HD 0x1400bc550
CTradingItem* CTradingItemElement::Get(int nId) {
    return &m_aTradingItem[nId];
}
