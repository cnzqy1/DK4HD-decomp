#include "Base/UiLayout.h"

#include "DeckPersonnel.h"
#include "Base/InputManager.h"
#include "Cabin.h"
#include "ViewManager.h"
#include "Base/DisplayManager.h"
#include <windows.h>

// FUNCTION: DK4HD 0x140095a00
static EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)(e + 1);
    return e;
}


#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

enum EPerson;
enum EMood;
enum ECondition;
enum ESkill;
enum EPost;
enum EWeather;
struct SMenuOption;
struct SPostInfo;


// Lightweight external declarations to avoid cross-header clashes
class CPerson {
public:
    virtual ~CPerson();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual const char* GetName(); // +0x40
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual BOOL IsPlayer();       // +0x60

    int GetHP() const;
    EPerson GetID() const;
    EMood GetMood() const;
    ECondition GetCondition() const;
    int GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const;
    BOOL IsQualifiedForCabin(ECabinKind eCabin) const;
    int GetMaxHP() const;
};

class CShipBase {
public:
    int GetGrade() const; // 0x14023e980
};

class CShip {
public:
    virtual ~CShip();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual int GetCabinKind(int eShipCabin); // +0x38
};

struct SPostInfo {
    const char* m_pszName; // +0x00

    // FUNCTION: DK4HD 0x14009bcd0
    const char* GetName() const {
        return m_pszName;
    }
};

struct SByteField {
    uint8_t m_byVal;

    // FUNCTION: DK4HD 0x14009ea80
    int Get() const {
        return m_byVal;
    }
};

struct SWordField {
    uint16_t m_wVal;

    // FUNCTION: DK4HD 0x14009eaa0
    int Get() const {
        return m_wVal;
    }
};

// FUNCTION: DK4HD 0x14009bcb0
inline const char* SCabinKind::GetName() const {
    return m_pszName;
}

// FUNCTION: DK4HD 0x14009bea0
inline int SCabinKind::GetSkill() const {
    return reinterpret_cast<const SByteField*>(&m_bySkill)->Get();
}

// FUNCTION: DK4HD 0x14009bcf0
inline int SCabinKind::GetPrice() const {
    return reinterpret_cast<const SWordField*>(&m_wPrice)->Get();
}

struct SEventFlags {
    BOOL GetFlag(int nFlag) const; // 0x1400c2620
};

class CEventData {
public:
    uint8_t m_pad00[8];
    SEventFlags m_sFlags; // +0x08

    // FUNCTION: DK4HD 0x14009bbd0
    BOOL GetEventFlag(int nFlag) const {
        return m_sFlags.GetFlag(nFlag);
    }
};

class CSaveObject {
public:
    void* m_pVtbl;
};
class CEvent : public CSaveObject, public CEventData {
};
extern CEvent g_Event; // 0x144297880

class CFleetShip {
public:
    CShip* GetShip() const; // 0x1400f4830 (Fleet.cpp)

    uint8_t m_pad00[0x10];
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size");

class CFleet {
public:
    uint8_t m_pad00[0x18];
    CFleetShip m_aShip[5]; // +0x18
    uint8_t m_pad68[0x60]; // +0x68..+0xC7

    // FUNCTION: DK4HD 0x14009bc20
    CShip* GetFlagShip() {
        return static_cast<CShip*>(m_aShip[0].GetShip());
    }
};
static_assert(sizeof(CFleet) == 0xC8, "CFleet size");

class CPlayerFleetData {
public:
    ECabinKind GetPersonCabinKind(EPerson ePerson);                   // 0x1401dd530
    EPerson GetCabinPerson(EShipCabin eShipCabin);                // 0x1401dd7a0
    EShipCabin FindEmptyCabin(ECabinKind eCabinKind);                 // 0x1401dd7f0
    EWeather GetWeather();                                        // 0x1401dd960
    int GetLastLogTime() const;                                    // 0x1401dda60
    int GetSeaAreaTime() const;                                    // 0x1401ddad0
    int CollectMemberPersons(uint8_t byMask, EPerson* pOut);      // 0x1401dddb0
    EPost GetPersonPost(EPerson ePerson);                         // 0x1401de7f0
    EShipCabin FindPersonCabin(EPerson ePerson);                  // 0x1401defe0
    BOOL HasPreset(int nIdx);                                     // 0x1401df3d0
    BOOL CanAssignCabin(EShipCabin eShipCabin, EPerson ePerson);  // 0x1401df660
    void LoadPreset(int nIdx);                                    // 0x1401df960
    void ClearCabin(EShipCabin eShipCabin);                       // 0x1401dfd20
    void SavePreset(int nIdx);                                    // 0x1401e00d0
    void SetCabinPerson(EShipCabin eShipCabin, EPerson ePerson);  // 0x1401e0280
    void UpdateLastLogTime();                                      // 0x1401e0490
};

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 (CombatCrew.cpp)

    uint8_t m_pad00[8];
    CFleet m_aFleet[1]; // +0x08

    // FUNCTION: DK4HD 0x14009bd40
    CFleet* GetPlayerFleetRaw() {
        return &m_aFleet[this->GetPlayerFleetID()];
    }
};

class CPersonElement {
public:
    CPerson* GetPlayerPerson();        // 0x14002fe70
    EPerson GetPlayerPersonID() const; // 0x1401cc130
};

class CWorldData {
public:
    uint8_t m_pad00[0x10];
    int m_nTime; // +0x10

    // FUNCTION: DK4HD 0x14009bc70
    int GetTime() const {
        return m_nTime;
    }
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

class CDk4Game;
class CDk4Game {
public:
    BOOL IsPlaying() const; // 0x140084cb0
};
extern CDk4Game g_Dk4Game; // 0x1442988f0

extern CInputManager g_DInputManager; // 0x1442968f0

// FUNCTION: DK4HD 0x14009bf80
inline BOOL CView::IsFocusDirect() {
    return m_pParent->IsFocusChild(this);
}

// External functions
extern POINT ScalePoint(POINT pt, BOOL bScale);                             // 0x14002efa0
extern int ScaleInt(int nVal, BOOL bScale);                                 // 0x140035190
extern SIZE MakeSize(int cx, int cy);                                       // 0x1400360c0
extern CBalloon* GetBalloon();                                              // 0x14002f9a0
class CMesBalloon;
extern CMesBalloon* GetMesBalloon();                                        // 0x1400847e0
extern CPerson* GetPerson(int nId);                                         // 0x14002fdc0
extern BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRc, DWORD dwColor); // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pSurf, const POINT* pPt, int nIdx); // 0x140036de0
extern POINT LerpPoint(const POINT& pt1, const POINT& pt2, int nCur, int nMax); // 0x14003c330
extern BOOL operator!=(const POINT& a, const POINT& b);                     // 0x140064d20
extern int DeckMinInt(int a, int b);                                        // 0x140094060
extern int GetCrtRandMod(int nMod);                                         // 0x140140ab0
extern int ShowStringMenu(const char** ppszItems, int nCount, const SMenuOption* pOpt); // 0x140144340
extern void ShowNarrationMessage(const char* pszFmt, ...);                  // 0x140147210
extern void ShowNarrationMessageId(int nMsgId, ...);                        // 0x1401472a0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);         // 0x140147810
extern void ShowHeroMessageTable(const int* panMsgTable, ...);              // 0x140147f80
extern const char* GetSkillName(ESkill eSkill);                             // 0x1401ca360
extern void DoPersonInformation(EPerson* paePerson, int nCount, BOOL bFlag1, BOOL bFlag2, int nPriority); // 0x1401d4c80
extern void DoPersonInformation(EPerson ePerson, BOOL bFlag, int nPriority);// 0x1401d4db0
extern EPerson SelectPerson(EPerson* paePerson, int nCount, BOOL bShowCancel, BOOL bFlag, int nPriority); // 0x1401dba40
extern const SPostInfo* GetPostInfo(int ePost);                             // 0x1401ecb10
extern char* LongToString(int32_t nValue);                                  // 0x140246370
extern CFleetElement* GetFleetElement();                                    // 0x1402a7c30
extern CPersonElement* GetPersonElement();                                  // 0x1402a87d0
extern CWorldData* GetWorldData();                                          // 0x1402a8d50
// GLOBAL: DK4HD 0x1442977e0
static const POINT g_sizeCabin = ScalePoint(POINT{ 114, 114 }, TRUE);

#define MakePoint(cx, cy) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((cx), (cy)))))
#define CBalloon_Show(b, t, p, d, c, pr, r) ((b)->Show((t), (p), (d), (c), (pr), (r)))
#define CBalloon_Hide(b) ((b)->Hide())
#define CMesBalloon_Hide(b) (reinterpret_cast<CMesBalloon*>(b)->Hide())
#define CDeckShipView_GetCabinButton(v, i) ((v)->GetCabinButton(i))
#define CSurfaceTextArea_SetFontSizeRef(a, sz) ((a)->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(sz))))
#define CSurfaceTextArea_DrawTextCenterPt(a, txt, v, px, py, st) ((a)->DrawTextCenter((txt), (v), *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(px, py)), (st)))
#define PointNotEqual(a, b) ((a) != (b))
#define ShowPersonListView(p, c, f1, f2, pr) DoPersonInformation(reinterpret_cast<EPerson*>(p), (c), (f1), (f2), (pr))
#define ShowPersonInfoView(p, f, pr) DoPersonInformation(static_cast<EPerson>(p), (f), (pr))
#define ShowPersonSelectList(p, c, f1, f2, pr) static_cast<int>(SelectPerson(reinterpret_cast<EPerson*>(p), (c), (f1), (f2), (pr)))

// Exported cross-TU helpers (non-static) + local helpers

// FUNCTION: DK4HD 0x14009bc90
int GetCharacterCharaID(const CCharacter* pChara) {
    return pChara->m_nCharaID;
}

// FUNCTION: DK4HD 0x14009bf10
static EShipCabin& IncShipCabin(EShipCabin& e) {
    e = static_cast<EShipCabin>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14009c070
BOOL CView::IsModal() const {
    return m_bModal;
}

// FUNCTION: DK4HD 0x14009bb80
BOOL CheckEventFlag(int nFlag) {
    return g_Event.GetEventFlag(nFlag);
}

// FUNCTION: DK4HD 0x14009bda0
static CPlayerFleetData* GetPlayerFleetLocal() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x14009bde0
CPerson* GetPlayerPersonLocal() {
    return GetPersonElement()->GetPlayerPerson();
}

// FUNCTION: DK4HD 0x14009be20
int GetPlayerPersonIDLocal() {
    return GetPersonElement()->GetPlayerPersonID();
}

// FUNCTION: DK4HD 0x14009be60
static CShip* GetPlayerFlagShipLocal() {
    return GetFleetElement()->GetPlayerFleetRaw()->GetFlagShip();
}

// FUNCTION: DK4HD 0x14009c0c0
static BOOL HasNoPostPerson() {
    int aePersonTable[0xEB];
    return GetPlayerFleetLocal()->CollectMemberPersons(0x0A, reinterpret_cast<EPerson*>(aePersonTable)) > 0;
}

// FUNCTION: DK4HD 0x14009b790
static int GetCabinWorkAction(int eCabinKind) {
    switch (eCabinKind) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 7: return 7;
    case 8: return 8;
    case 13: return 9;
    case 14: return 10;
    case 15: return 11;
    case 17: return 13;
    case 18: return 14;
    case 5:
    case 6:
    case 19:
    case 20: return 6;
    case 12:
    case 16: return 12;
    case 9:
    case 10:
    case 11:
    default: return 0;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14009c1e0
static BOOL CanPersonEnterCabin(CPerson* pPerson, int eCabinKind) {
    if (!pPerson->IsPlayer()) {
        int ePerson = pPerson->GetID();
        if ((ePerson >= 0x20 && ePerson <= 0x22) || ePerson == 0x26) {
            switch (eCabinKind) {
            case 1:
            case 12:
            case 16:
                return TRUE;
            }
        }
        switch (ePerson) {
        case 0x1B:
            return CheckEventFlag(2) && (eCabinKind == 0x0F || eCabinKind == 0x0C);
        case 0x0F:
        case 0x14:
        case 0x1C:
            return eCabinKind != 0x12 && eCabinKind != 5;
        case 0x20:
            switch (eCabinKind) {
            case 3:
            case 6:
            case 14:
            case 15:
                return TRUE;
            default:
                return FALSE;
            }
        case 0x21:
            switch (eCabinKind) {
            case 0:
            case 2:
            case 7:
            case 13:
                return TRUE;
            default:
                return FALSE;
            }
        case 0x22:
            switch (eCabinKind) {
            case 15:
            case 19:
                return TRUE;
            default:
                return FALSE;
            }
        case 0x26:
            return eCabinKind == 0x0F;
        default:
            return eCabinKind != 5;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14009b8e0
static int GetBestPersonsForCabin(int* paePerson, int eCabinKind) {
    int nCount = GetPlayerFleetLocal()->CollectMemberPersons(0x0F, reinterpret_cast<EPerson*>(paePerson));
    int i;
    for (i = 0; i < nCount; i++) {
        CPerson* pPerson = GetPerson(paePerson[i]);
        if (!CanPersonEnterCabin(pPerson, eCabinKind) || !pPerson->IsQualifiedForCabin(static_cast<ECabinKind>(eCabinKind))) {
            for (int j = i; j < nCount - 1; j++) {
                paePerson[j] = paePerson[j + 1];
            }
            i--;
            nCount--;
        }
    }
    int eSkill = GetCabinKind(eCabinKind)->GetSkill();
    if (nCount > 0 && eSkill != 0x0B) {
        for (i = 0; i < nCount; i++) {
            for (int j = i + 1; j < nCount; j++) {
                CPerson* pPerson1 = GetPerson(paePerson[i]);
                CPerson* pPerson2 = GetPerson(paePerson[j]);
                if (pPerson1->GetSkillWithCabin(static_cast<ESkill>(eSkill), static_cast<ECabinKind>(eCabinKind)) < pPerson2->GetSkillWithCabin(static_cast<ESkill>(eSkill), static_cast<ECabinKind>(eCabinKind))) {
                    int nTmp = paePerson[i];
                    paePerson[i] = paePerson[j];
                    paePerson[j] = nTmp;
                }
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14009c630
static void MoveCharaSmooth(CCharacter* pChara, const POINT& ptEnd) {
    POINT start = static_cast<CModelFlatSprite*>(pChara)->GetPos();
    for (int i = 0; i <= 7; i++) {
        pChara->ShowAt(LerpPoint(start, ptEnd, i, 7));
        g_DisplayManager.Update();
    }
}

// FUNCTION: DK4HD 0x14009d890
static void AssignBestSkillPerson(int* pnNumPerson, int* paePerson, int eShipCabin, int eCabinKind) {
    int nMaxSkill = 0;
    int nBestIdx = -1;
    int eSkill = GetCabinKind(eCabinKind)->GetSkill();
    for (int i = 0; i < *pnNumPerson; i++) {
        if (CanPersonEnterCabin(GetPerson(paePerson[i]), eCabinKind)) {
            int nVal = GetPerson(paePerson[i])->GetSkillWithCabin(static_cast<ESkill>(eSkill), static_cast<ECabinKind>(eCabinKind));
            if (nVal > nMaxSkill) {
                nMaxSkill = nVal;
                nBestIdx = i;
            }
        }
    }
    if (nBestIdx != -1) {
        if (GetPlayerFleetLocal()->CanAssignCabin(static_cast<EShipCabin>(eShipCabin), static_cast<EPerson>(paePerson[nBestIdx]))) {
            GetPlayerFleetLocal()->SetCabinPerson(static_cast<EShipCabin>(eShipCabin), static_cast<EPerson>(paePerson[nBestIdx]));
            (*pnNumPerson)--;
            paePerson[nBestIdx] = paePerson[*pnNumPerson];
        }
    }
}

// FUNCTION: DK4HD 0x14009dcb0
static void AssignRestCabinPerson(int* pnNumPerson, int* paePerson, int eShipCabin, int eCabinKind) {
    int i;
    BOOL bRemovedSpecial = FALSE;
    for (i = 0; i < *pnNumPerson; i++) {
        if (paePerson[i] == 0x1B) {
            if (!CanPersonEnterCabin(GetPerson(0x1B), eCabinKind)) {
                (*pnNumPerson)--;
                paePerson[i] = paePerson[*pnNumPerson];
                bRemovedSpecial = TRUE;
                break;
            }
        }
    }
    if (*pnNumPerson == 0) {
        return;
    }

    int nBestIdx = -1;
    int nMaxCond = 0;
    for (i = 0; i < *pnNumPerson; i++) {
        int nCond = GetPerson(paePerson[i])->GetCondition();
        if (nCond > nMaxCond) {
            nMaxCond = nCond;
            nBestIdx = i;
        }
    }
    if (nBestIdx == -1) {
        int nMaxDmg = 0;
        for (i = 0; i < *pnNumPerson; i++) {
            CPerson* pPerson = GetPerson(paePerson[i]);
            int nDmg = pPerson->GetMaxHP() - pPerson->GetHP();
            if (nDmg > nMaxDmg) {
                nMaxDmg = nDmg;
                nBestIdx = i;
            }
        }
    }
    if (nBestIdx == -1) {
        nBestIdx = GetCrtRandMod(*pnNumPerson);
    }

    GetPlayerFleetLocal()->SetCabinPerson(static_cast<EShipCabin>(eShipCabin), static_cast<EPerson>(paePerson[nBestIdx]));
    (*pnNumPerson)--;
    paePerson[nBestIdx] = paePerson[*pnNumPerson];

    if (bRemovedSpecial) {
        paePerson[*pnNumPerson] = 0x1B;
        (*pnNumPerson)++;
    }
}

static const int s_anAutoArrangeTable[25][3] = {
    { 3, 7, 0 },
    { 20, 8, 0 },
    { 0, 0, 0 },
    { 0, 0, 4 },
    { 0, 0, 1 },
    { 4, 4, 6 },
    { 6, 1, 3 },
    { 18, 13, 18 },
    { 14, 6, 14 },
    { 15, 7, 15 },
    { 17, 8, 17 },
    { 13, 7, 13 },
    { 1, 1, 8 },
    { 19, 7, 7 },
    { 7, 8, 19 },
    { 8, 2, 20 },
    { 7, 2, 8 },
    { 8, 2, 7 },
    { 7, 15, 8 },
    { 8, 18, 7 },
    { 7, 14, 8 },
    { 8, 17, 7 },
    { 2, 19, 2 },
    { 2, 3, 2 },
    { 2, 20, 2 },
};

// FUNCTION: DK4HD 0x14009a340
static void AutoArrangePersonnel(int nMode) {
    CPlayerFleetData* pFleet = GetPlayerFleetLocal();
    EShipCabin eShipCabin;
    for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
        pFleet->ClearCabin(static_cast<EShipCabin>(eShipCabin));
    }
    if (pFleet->CanAssignCabin(static_cast<EShipCabin>(0x0E), static_cast<EPerson>(GetPlayerPersonIDLocal()))) {
        pFleet->SetCabinPerson(static_cast<EShipCabin>(0x0E), static_cast<EPerson>(GetPlayerPersonIDLocal()));
    }
    int aePerson[0xEB];
    int nNumPerson = pFleet->CollectMemberPersons(8, reinterpret_cast<EPerson*>(aePerson));
    for (int i = 0; i < 25 && nNumPerson > 0; i++) {
        eShipCabin = static_cast<EShipCabin>(pFleet->FindEmptyCabin(static_cast<ECabinKind>(s_anAutoArrangeTable[i][nMode])));
        if (eShipCabin != INVALID_SHIPCABIN) {
            AssignBestSkillPerson(&nNumPerson, aePerson, eShipCabin, s_anAutoArrangeTable[i][nMode]);
        }
    }
    if (nNumPerson > 0) {
        eShipCabin = static_cast<EShipCabin>(GetPlayerFleetLocal()->FindEmptyCabin(static_cast<ECabinKind>(0x10)));
        if (eShipCabin != INVALID_SHIPCABIN) {
            AssignRestCabinPerson(&nNumPerson, aePerson, eShipCabin, 0x10);
        }
    }
    while (nNumPerson > 0) {
        eShipCabin = static_cast<EShipCabin>(pFleet->FindEmptyCabin(static_cast<ECabinKind>(0x0C)));
        if (eShipCabin != INVALID_SHIPCABIN) {
            AssignRestCabinPerson(&nNumPerson, aePerson, eShipCabin, 0x0C);
        } else {
            break;
        }
    }
}

// ============================================================================
// CCabinBestPersonView
// ============================================================================

// FUNCTION: DK4HD 0x1400940c0
CCabinBestPersonView::CCabinBestPersonView()
    : m_aPos{
        { 0x2B3, 0x0B5 },
        { 0x2AE, 0x032 },
        { 0x29E, 0x03B },
        { 0x304, 0x032 },
        { 0x4BF, 0x0E2 },
        { 0x3CA, 0x0F2 },
        { 0x3D3, 0x0FC },
        { 0x354, 0x0F6 },
        { 0x1FE, 0x0D9 },
        { 0x1EA, 0x01B },
        { 0x21C, 0x05C },
    }
    , m_aSize{
        { 0x04A, 0x018 },
        { 0x054, 0x07E },
        { 0x070, 0x060 },
        { 0x054, 0x07E },
        { 0x0A8, 0x040 },
        { 0x062, 0x02C },
        { 0x052, 0x018 },
        { 0x06F, 0x020 },
        { 0x0AA, 0x020 },
        { 0x3A2, 0x11A },
        { 0x070, 0x070 },
    }
    , m_nPersonCount(0)
{
}

// FUNCTION: DK4HD 0x140095350
CCabinBestPersonView::~CCabinBestPersonView() {
}

// FUNCTION: DK4HD 0x140096790
BOOL CCabinBestPersonView::Create(int eCabinKind, BOOL bRat, int nPriority) {
    POINT pos, size;
    int nStepX = ScalePoint(m_aPos[3] - m_aPos[1], TRUE).x;
    m_nPersonCount = GetBestPersonsForCabin(m_aePerson, eCabinKind);
    m_nPersonCount = DeckMinInt(m_nPersonCount, 8);

    SCabinKind* pCabinKind = GetCabinKind(eCabinKind);
    int eSkill = pCabinKind->GetSkill();
    if (eSkill == 0x0B) {
        return FALSE;
    }

    pos = ScalePoint(m_aPos[9], TRUE);
    size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[9]), TRUE);
    BOOL bRes = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), 0, NULL);
    if (bRes) {
        {
            RECT rect = MakeRectSize(POS_ZERO, size);
            LoadG1TEx("DeckScrn.dk4", 0x31, &rect, NULL, 0, 0);
        }

        pos = ScalePoint(m_aPos[10] - m_aPos[9], TRUE);
        size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[10]), TRUE);
        {
            RECT rect = MakeRectSize(pos, size);
            LoadG1TEx("DeckScrn.dk4", eCabinKind, &rect, NULL, 0, 0);
        }

        int i;
        {
            CSurfaceTextArea cWriter(this);

            pos = ScalePoint(m_aPos[8] - m_aPos[9], TRUE);
            size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[8]), TRUE);
            cWriter.SetRect(MakeRectSize(pos, size));
            CSurfaceTextArea_SetFontSizeRef(&cWriter, (ScalePoint(POINT{ 16, 32 }, TRUE)));
            CSurfaceTextArea_DrawTextCenterPt(&cWriter, pCabinKind->GetName(), FALSE, POINT{ 0, 0 }, NULL);

            pos = ScalePoint(m_aPos[7] - m_aPos[9], TRUE);
            size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[7]), TRUE);
            cWriter.SetRect(MakeRectSize(pos, size));
            CSurfaceTextArea_DrawTextCenterPt(&cWriter, GetSkillName(static_cast<ESkill>(eSkill)), FALSE, POINT{ 0, 0 }, NULL);

            pos = ScalePoint(m_aPos[6] - m_aPos[9], TRUE);
            size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[6]), TRUE);
            cWriter.SetRect(MakeRectSize(pos, size));
            cWriter.SetTextColor(0xFFB0E2F5);
            CSurfaceTextArea_DrawTextCenterPt(&cWriter, LongToString(pCabinKind->GetPrice()), FALSE, POINT{ 0, 0 }, NULL);

            pos = ScalePoint(m_aPos[0] - m_aPos[9], TRUE);
            size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[0]), TRUE);
            CPlayerFleetData* pFleet = GetPlayerFleetLocal();
            for (i = 0; i < m_nPersonCount; i++) {
                cWriter.SetTextColor(pFleet->FindPersonCabin(static_cast<EPerson>(m_aePerson[i])) != INVALID_SHIPCABIN ? 0xFFFFFF00 : 0xFFEAEAEA);
                int nVal = GetPerson(m_aePerson[i])->GetSkillWithCabin(static_cast<ESkill>(eSkill), static_cast<ECabinKind>(eCabinKind));
                cWriter.SetRect(MakeRectSize(pos + MakePoint(nStepX * i, 0), size));
                CSurfaceTextArea_DrawTextCenterPt(&cWriter, LongToString(nVal), FALSE, POINT{ 0, 0 }, NULL);
            }
            cWriter.InitArea();
        }

        pos = ScalePoint(m_aPos[2], TRUE);
        m_cCharaMgr.Create(m_nPersonCount);
        for (i = 0; i < m_nPersonCount; i++) {
            CCharacter* pChara = m_cCharaMgr.CreateAt(i, PersonIDToCharaID(m_aePerson[i]), nPriority);
            POINT posChara = pos + MakePoint(nStepX * i, 0);
            pChara->SetAction(bRat ? 0x10 : 0);
            pChara->ShowAt(posChara);
        }

        pos = ScalePoint(m_aPos[1] - m_aPos[9], TRUE);
        size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[1]), TRUE);
        for (i = 0; i < m_nPersonCount; i++) {
            m_apPersonBtn[i] = new CPersonButton(m_aePerson[i]);
            m_apPersonBtn[i]->Create(MakeRectSize(pos + MakePoint(nStepX * i, 0), size), i + 3, this);
            m_apPersonBtn[i]->Open();
        }

        CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
        pos = ScalePoint(m_aPos[4] - m_aPos[9], TRUE);
        size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[4]), TRUE);
        pCloseBtn->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x3B, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
        pCloseBtn->Open();
    }
    return bRes;
}

// FUNCTION: DK4HD 0x140099bc0
void CCabinBestPersonView::Release() {
    m_cCharaMgr.Destroy();
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x14009ae60
void CCabinBestPersonView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 3 && nId < 13) {
        EndModal(nId, TRUE);
    } else if (nId == 2) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x14009c0a0
BOOL CCabinBestPersonView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14009e900
int CCabinBestPersonView::Exec(int eCabinKind, BOOL bRat, int nPriority) {
    int ePerson = 0xEC;
    if (Create(eCabinKind, bRat, nPriority)) {
        Open();
        Modal(-1);
        Close();
        intptr_t nRes = GetModalResult();
        if (nRes >= 3 && nRes < 13) {
            ePerson = m_aePerson[nRes - 3];
        }
    }
    Release();
    return ePerson;
}

// ============================================================================
// CDeckModeButton
// ============================================================================

// FUNCTION: DK4HD 0x140094620
CDeckModeButton::CDeckModeButton()
    : m_pSurf0(NULL)
    , m_pSurf1(NULL)
{
}

// FUNCTION: DK4HD 0x1400954c0
CDeckModeButton::~CDeckModeButton() {
}

// FUNCTION: DK4HD 0x140096420
void CDeckModeButton::SetModeSurface(BOOL bAssignMode) {
    ChangeSurface(bAssignMode ? m_pSurf0 : m_pSurf1, NULL);
}

// FUNCTION: DK4HD 0x140097c80
BOOL CDeckModeButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    m_pSurf0 = new CSurface();
    m_pSurf0->LoadFromFile("DeckScrn.dk4", 0x2D, 0, 0);
    m_pSurf1 = new CSurface();
    m_pSurf1->LoadFromFile("DeckScrn.dk4", 0x2E, 0, 0);
    return CSurfaceSpriteModelButton::Create(nPriority, rc, m_pSurf0, NULL, nId, pParent, TRUE);
}

// FUNCTION: DK4HD 0x140099c60
void CDeckModeButton::Release() {
    CSurfaceSpriteModelButton::Release();
    if (m_pSurf0) {
        m_pSurf0->Release();
        delete m_pSurf0;
        m_pSurf0 = NULL;
    }
    if (m_pSurf1) {
        m_pSurf1->Release();
        delete m_pSurf1;
        m_pSurf1 = NULL;
    }
}

// FUNCTION: DK4HD 0x14009ce80
void CDeckModeButton::OnMouseOver(BOOL bOver) {
    CSurfaceSpritePushButton::OnMouseOver(bOver);
    if (bOver) {
        CBalloon_Show(GetBalloon(), "\x83\x82\x81[\x83h\x90\xd8\x82\xe8\x91\xd6\x82\xa6", GetScreenPos() + MakePoint(0, ScaleInt(0x60, TRUE)), 2, 0, -4, NULL);
    } else {
        CBalloon_Hide(GetBalloon());
    }
}

// ============================================================================
// CDeckNoPostButton
// ============================================================================

// FUNCTION: DK4HD 0x140094920
CDeckNoPostButton::CDeckNoPostButton()
    : m_pSurf0(NULL)
    , m_pSurf1(NULL)
{
}

// FUNCTION: DK4HD 0x1400956a0
CDeckNoPostButton::~CDeckNoPostButton() {
}

// FUNCTION: DK4HD 0x140096710
void CDeckNoPostButton::SetHasNoPost(BOOL bHasNoPost) {
    ChangeSurface(bHasNoPost ? m_pSurf0 : m_pSurf1, NULL);
}

// FUNCTION: DK4HD 0x140097e80
BOOL CDeckNoPostButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    m_pSurf0 = new CSurface();
    m_pSurf0->LoadFromFile("DeckScrn.dk4", 0x2F, 0, 0);
    m_pSurf1 = new CSurface();
    m_pSurf1->LoadFromFile("DeckScrn.dk4", 0x30, 0, 0);
    return CSurfaceSpriteModelButton::Create(nPriority, rc, m_pSurf0, NULL, nId, pParent, TRUE);
}

// FUNCTION: DK4HD 0x140099e00
void CDeckNoPostButton::Release() {
    CSurfaceSpriteModelButton::Release();
    if (m_pSurf0) {
        m_pSurf0->Release();
        delete m_pSurf0;
        m_pSurf0 = NULL;
    }
    if (m_pSurf1) {
        m_pSurf1->Release();
        delete m_pSurf1;
        m_pSurf1 = NULL;
    }
}

// FUNCTION: DK4HD 0x14009cfc0
void CDeckNoPostButton::OnMouseOver(BOOL bOver) {
    CSurfaceSpritePushButton::OnMouseOver(bOver);
    if (bOver) {
        CBalloon_Show(GetBalloon(), "\x96\xa2\x94z\x92u", GetScreenPos() + MakePoint(0, ScaleInt(0x60, TRUE)), 2, 0, -4, NULL);
    } else {
        CBalloon_Hide(GetBalloon());
    }
}

// ============================================================================
// CPersonButton
// ============================================================================

// FUNCTION: DK4HD 0x1400951a0
CPersonButton::CPersonButton(int ePerson)
    : m_ePerson(ePerson)
{
}

// FUNCTION: DK4HD 0x140095900
CPersonButton::~CPersonButton() {
}

// FUNCTION: DK4HD 0x14009d100
void CPersonButton::OnMouseOver(BOOL bOver) {
    if (bOver) {
        int ePost = GetPlayerFleetLocal()->GetPersonPost(static_cast<EPerson>(m_ePerson));
        char* pszText = g_RingStringBuffer.Format("%s", GetPerson(m_ePerson)->GetName());
        if (ePost != 0x11) {
            lstrcatA(pszText, "\n");
            lstrcatA(pszText, GetPostInfo(ePost)->GetName());
        }
        CBalloon_Show(GetBalloon(), pszText, GetScreenPos(), 0, 0, -4, NULL);
    } else {
        CBalloon_Hide(GetBalloon());
    }
    CButton::OnMouseOver(bOver);
}

// ============================================================================
// CDeckPersonnelView
// ============================================================================

// FUNCTION: DK4HD 0x140094c20
CDeckPersonnelView::CDeckPersonnelView()
    : m_aPos{
        { 0x2C3, 0x00B },
        { 0x30F, 0x02D },
        { 0x21A, 0x06A },
        { 0x515, 0x06A },
        { 0x174, 0x3A9 },
        { 0x23D, 0x3A9 },
        { 0x306, 0x3A9 },
        { 0x3CF, 0x3A9 },
        { 0x499, 0x3A9 },
        { 0x575, 0x3B3 },
    }
    , m_aSize{
        { 0x200, 0x06A },
        { 0x168, 0x028 },
        { 0x060, 0x060 },
        { 0x060, 0x060 },
        { 0x0B6, 0x04A },
        { 0x0B6, 0x04A },
        { 0x0B6, 0x04A },
        { 0x0B6, 0x04A },
        { 0x0B6, 0x04A },
        { 0x0C0, 0x040 },
    }
    , m_ptCursor(POS_ZERO)
    , m_pDeckShipView(NULL)
    , m_pListBtn(NULL)
    , m_pNoPostBtn(NULL)
    , m_pModeBtn(NULL)
    , m_pTitleSprite(NULL)
    , m_bAssignMode(TRUE)
    , m_nLoafNoticeState(0)
    , m_eHoldPerson(0xEC)
    , m_eHoldFromCabin(INVALID_SHIPCABIN)
    , m_nPersonCount(0)
    , m_nLoafCount(0)
    , m_pHoldChara(NULL)
{
    EShipCabin eShipCabin;
    for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        m_apCabinBox[eShipCabin] = NULL;
    }
    int i;
    for (i = 0; i < 5; i++) {
        m_apArrangeBtn[i] = NULL;
    }
    m_nRatCount = 0;
    for (i = 0; i < 3; i++) {
        m_apRatChara[i] = NULL;
        m_aeRatCabin[i] = INVALID_SHIPCABIN;
    }
}

// FUNCTION: DK4HD 0x140095880
CDeckPersonnelView::~CDeckPersonnelView() {
}

static const int s_anLoafMsgStart[8] = {
    2120, 2121, 2122, 2123, 2124, 2125, 2126, 0
};

static const int s_anLoafMsgEnd[8] = {
    2127, 2128, 2129, 2130, 2131, 2132, 2133, 0
};

// FUNCTION: DK4HD 0x140095f60
void CDeckPersonnelView::ShowLoafNotice() {
    CPlayerFleetData* pFleet = GetPlayerFleetLocal();
    ShowHeroMessageTable(s_anLoafMsgStart);
    WaitInputRelease();

    EShipCabin eShipCabin;
    CSelectSurfaceSprite* pSelect = new CSelectSurfaceSprite();
    pSelect->Create(MakeRectSize(POS_ZERO, g_sizeCabin), 5);

    for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
        int ePerson = pFleet->GetCabinPerson(static_cast<EShipCabin>(eShipCabin));
        if (ePerson != 0xEC && IsLoafPerson(ePerson)) {
            CDeckCabinButton* pBtn = CDeckShipView_GetCabinButton(m_pDeckShipView, eShipCabin);
            pSelect->SetPos(pBtn->GetScreenPos());
            pBtn->OnMouseOver(TRUE);
            g_ViewManager.SetLocked(TRUE);
            for (int i = 0; i <= 60; i++) {
                g_ViewManager.PumpMessage();
            }
            g_ViewManager.SetLocked(FALSE);
            pBtn->OnMouseOver(FALSE);
        }
    }

    if (pSelect) {
        pSelect->Release();
        delete pSelect;
        pSelect = NULL;
    }
    ShowHeroMessageTable(s_anLoafMsgEnd);
}

// FUNCTION: DK4HD 0x1400964a0
void CDeckPersonnelView::UpdateButtons() {
    if (m_bAssignMode) {
        if (m_eHoldPerson != 0xEC) {
            OpenArrangeButtons(FALSE);
        } else {
            OpenArrangeButtons(TRUE);
        }
        m_pListBtn->Close();
        m_pNoPostBtn->Open();
    } else {
        OpenArrangeButtons(FALSE);
        m_pListBtn->Open();
        m_pNoPostBtn->Close();
    }
}

// FUNCTION: DK4HD 0x140098080
BOOL CDeckPersonnelView::Create(int nPriority) {
    CView::Create(0, NULL);

    m_pDeckShipView = new CDeckShipView();
    m_pDeckShipView->Create(GetPlayerFlagShipLocal(), 0, nPriority, this);

    EShipCabin eShipCabin;
    for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        CDeckCabinButton* pBtn = CDeckShipView_GetCabinButton(m_pDeckShipView, eShipCabin);
        if (pBtn) {
            m_apCabinBox[eShipCabin] = new CCabinBoxSprite();
            m_apCabinBox[eShipCabin]->Create(pBtn->GetScreenPos(), nPriority + 1);
            m_apCabinBox[eShipCabin]->SetVisible(FALSE);
        }
    }

    POINT pos = ScalePoint(m_aPos[0], TRUE);
    POINT size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[0]), TRUE);
    m_pTitleSprite = new CSurfaceSprite();
    m_pTitleSprite->Create(reinterpret_cast<const CSize*>(&size));
    m_pTitleSprite->Attach(MakeRectSize(pos, size), nPriority, NULL);
    CSurface_FillRectColor(m_pTitleSprite, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pTitleSprite, &POS_ZERO, -1);
    DrawModeTitle();

    m_pModeBtn = new CDeckModeButton();
    pos = ScalePoint(m_aPos[2], TRUE);
    size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[2]), TRUE);
    m_pModeBtn->Create(nPriority, MakeRectSize(pos, size), 0x65, m_pDeckShipView);
    m_pModeBtn->Open();

    m_pListBtn = new CStandardGraphicalButton();
    pos = ScalePoint(m_aPos[4], TRUE);
    size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[4]), TRUE);
    m_pListBtn->Create(nPriority, MakeRectSize(pos, size), 0x6C, m_pDeckShipView, "InfoBox.dk4", 0x4A, "\x88\xea\x97\x97", TRUE, NULL, FALSE);

    const char* szArrange[5] = {
        "\x8c\xf0\x88\xd5",
        "\x90\xed\x93\xac",
        "\x92T\x8c\x9f",
        "\x83J\x83X\x83^\x83\x80",
        "\x93o\x98^",
    };

    RECT rcButton;
    for (int i = 0; i < 5; i++) {
        m_apArrangeBtn[i] = new CStandardGraphicalButton();
        pos = ScalePoint(m_aPos[i + 4], TRUE);
        size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[i + 4]), TRUE);
        rcButton = MakeRectSize(pos, size);
        if (i < 3) {
            if (!GetPlayerFleetLocal()->HasPreset(i)) {
                m_apArrangeBtn[i]->Create(nPriority, rcButton, i + 0x66, m_pDeckShipView, "InfoBox.dk4", 0x4A, szArrange[i], TRUE, NULL, FALSE);
            } else {
                m_apArrangeBtn[i]->Create(nPriority, rcButton, i + 0x66, m_pDeckShipView, "InfoBox.dk4", 0x4A, szArrange[i], TRUE, NULL, FALSE);
            }
        } else {
            m_apArrangeBtn[i]->Create(nPriority, rcButton, i + 0x66, m_pDeckShipView, "InfoBox.dk4", 0x4A, szArrange[i], TRUE, NULL, FALSE);
        }
    }

    m_pNoPostBtn = new CDeckNoPostButton();
    pos = ScalePoint(m_aPos[3], TRUE);
    size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[3]), TRUE);
    m_pNoPostBtn->Create(nPriority, MakeRectSize(pos, size), 3, m_pDeckShipView);
    m_pNoPostBtn->Open();
    m_pNoPostBtn->SetHasNoPost(HasNoPostPerson());

    CStandardGraphicalButton* pOkBtn = new CStandardGraphicalButton();
    pos = ScalePoint(m_aPos[9], TRUE);
    size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[9]), TRUE);
    pOkBtn->Create(nPriority, MakeRectSize(pos, size), 2, m_pDeckShipView, "InfoBox.dk4", 0x35, "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
    pOkBtn->Open();

    UpdateButtons();

    CPlayerFleetData* pFleet = GetPlayerFleetLocal();
    m_nPersonCount = pFleet->CollectMemberPersons(0x0F, reinterpret_cast<EPerson*>(m_aePerson));
    m_cCharaMgr.Create(m_nPersonCount);
    for (int i = 0; i < m_nPersonCount; i++) {
        m_cCharaMgr.CreateAt(i, PersonIDToCharaID(m_aePerson[i]), nPriority + 2);
    }

    if (pFleet->GetWeather() == 1) {
        EShipCabin eRatCabin = INVALID_SHIPCABIN;
        do {
            eRatCabin = static_cast<EShipCabin>(GetCrtRandMod(13) + 4);
        } while (GetPlayerFlagShipLocal()->GetCabinKind(eRatCabin) == INVALID_CABINKIND);
        m_aeRatCabin[0] = eRatCabin;

        if (reinterpret_cast<const CShipBase*>(GetPlayerFlagShipLocal())->GetGrade() >= 1) {
            do {
                eRatCabin = static_cast<EShipCabin>(GetCrtRandMod(6) + 18);
            } while (GetPlayerFlagShipLocal()->GetCabinKind(eRatCabin) == INVALID_CABINKIND);
            m_aeRatCabin[1] = eRatCabin;

            if (reinterpret_cast<const CShipBase*>(GetPlayerFlagShipLocal())->GetGrade() == 2) {
                do {
                    eRatCabin = static_cast<EShipCabin>(GetCrtRandMod(6) + 25);
                } while (GetPlayerFlagShipLocal()->GetCabinKind(eRatCabin) == INVALID_CABINKIND);
                m_aeRatCabin[2] = eRatCabin;
            }
        }

        m_nRatCount = reinterpret_cast<const CShipBase*>(GetPlayerFlagShipLocal())->GetGrade() + 1;
        for (int i = 0; i < m_nRatCount; i++) {
            m_apRatChara[i] = new CCharacter();
            m_apRatChara[i]->Create(0x36, nPriority + 2);
            pos = CDeckShipView_GetCabinButton(m_pDeckShipView, m_aeRatCabin[i])->GetScreenPos();
            m_apRatChara[i]->ShowAt(pos + ScalePoint(MakePoint(0, 50), TRUE));
        }
    }

    m_pDeckShipView->Open();
    return TRUE;
}

// FUNCTION: DK4HD 0x140099f90
void CDeckPersonnelView::Release() {
    DestroyChildren();
    EShipCabin eShipCabin;
    for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        if (m_apCabinBox[eShipCabin]) {
            m_apCabinBox[eShipCabin]->Release();
            delete m_apCabinBox[eShipCabin];
            m_apCabinBox[eShipCabin] = NULL;
        }
    }
    if (m_pTitleSprite) {
        m_pTitleSprite->Release();
        m_pTitleSprite->Detach();
        delete m_pTitleSprite;
        m_pTitleSprite = NULL;
    }
    m_cCharaMgr.Destroy();
    for (int i = 0; i < m_nRatCount; i++) {
        if (m_apRatChara[i]) {
            m_apRatChara[i]->Destroy();
            delete m_apRatChara[i];
            m_apRatChara[i] = NULL;
        }
    }
    CView::Release();
}

// FUNCTION: DK4HD 0x14009a5e0
void CDeckPersonnelView::Exec(int nPriority) {
    if (Create(nPriority)) {
        UpdateCharacters();
        Open();
        CheckLoafCharacters();
        UpdateCharacters();
        EndModal(-1, TRUE);
        SetModal(TRUE);
        while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && CView::IsModal()) {
            g_ViewManager.PumpMessage();
            if (m_pHoldChara) {
                POINT move = { -32, -32 };
                POINT pos = g_DInputManager.GetMousePos();
                if (PointNotEqual(pos, m_ptCursor)) {
                    m_pHoldChara->ShowAt(pos + move);
                }
                m_ptCursor = pos;
            }
        }
        Close();
    }
    Release();
}

// FUNCTION: DK4HD 0x14009a7c0
void CDeckPersonnelView::UpdateCharacters() {
    POINT posCabinChara = ScalePoint(POINT{ 1, 18 }, TRUE);
    for (int i = 0; i < m_nPersonCount; i++) {
        int ePerson = m_aePerson[i];
        CCharacter* pChara = m_cCharaMgr.GetCharacter(PersonIDToCharaID(ePerson));
        if (m_eHoldPerson != ePerson) {
            int eShipCabin = GetPlayerFleetLocal()->FindPersonCabin(static_cast<EPerson>(ePerson));
            if (eShipCabin != INVALID_SHIPCABIN) {
                POINT pos = CDeckShipView_GetCabinButton(m_pDeckShipView, eShipCabin)->GetScreenPos() + posCabinChara;
                pChara->ShowAt(pos);
                CPerson* pPerson = GetPerson(ePerson);
                if (pPerson->GetCondition() == 4) {
                    pChara->SetAction(0x11);
                } else if (pPerson->GetMood() == 5) {
                    pChara->SetAction(0x10);
                } else if (IsRatCabin(static_cast<EShipCabin>(eShipCabin))) {
                    pChara->SetAction(0x10);
                } else {
                    int eCabinKind = GetPlayerFlagShipLocal()->GetCabinKind(eShipCabin);
                    pChara->SetAction(GetCabinWorkAction(eCabinKind));
                }
            } else {
                pChara->SetVisible(FALSE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14009aab0
void CDeckPersonnelView::DrawModeTitle() {
    CSurface_FillRectColor(m_pTitleSprite, NULL, 0xFF00FF);
    CSurfaceTextArea cWriter(m_pTitleSprite);
    POINT pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
    POINT size = ScalePoint(*reinterpret_cast<POINT*>(&m_aSize[1]), TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    CSurfaceTextArea_SetFontSizeRef(&cWriter, (ScalePoint(POINT{ 20, 40 }, TRUE)));
    cWriter.SetTextColor(0xFFB0E2F5);
    CSurfaceTextArea_DrawTextCenterPt(&cWriter,
        m_bAssignMode ? "\x90l\x8e\x96\x94z\x92u\x83\x82\x81[\x83h" : "\x90l\x95\xa8\x8f\xee\x95\xf1\x83\x82\x81[\x83h",
        FALSE, POINT{ 0, 0 }, NULL);
    cWriter.InitArea();
    m_pTitleSprite->Invalidate();
}

// FUNCTION: DK4HD 0x14009af40
void CDeckPersonnelView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 0x37 && nId < 0x56) {
        EShipCabin eShipCabin = static_cast<EShipCabin>(nId - 0x37);
        if (m_bAssignMode) {
            OnClickCabin(eShipCabin);
            CDeckCabinButton* pBtn = CDeckShipView_GetCabinButton(m_pDeckShipView, eShipCabin);
            if (pBtn && g_ViewManager.IsHoverView(pBtn)) {
                pBtn->OnMouseOver(TRUE);
            }
        } else {
            int ePerson = GetPlayerFleetLocal()->GetCabinPerson(static_cast<EShipCabin>(eShipCabin));
            if (ePerson != 0xEC) {
                ShowPersonInfoView(ePerson, TRUE, 0x191);
            }
        }
    } else if (nId == 3) {
        if (m_eHoldPerson != 0xEC) {
            m_pHoldChara->SetVisible(FALSE);
            DropHoldPerson();
        } else {
            SelectNoPostPerson(TRUE, TRUE);
        }
    } else if (nId == 2) {
        EndModal(nId, TRUE);
        return;
    } else if (nId >= 0x66 && nId < 0x6A) {
        int nIdx = static_cast<int>(nId - 0x66);
        if (m_apArrangeBtn[nIdx]->IsActive()) {
            if (nIdx < 3 && !GetPlayerFleetLocal()->HasPreset(nIdx)) {
                AutoArrangePersonnel(nIdx);
            } else {
                GetPlayerFleetLocal()->LoadPreset(nIdx);
            }
            UpdateCharacters();
            m_pNoPostBtn->SetHasNoPost(HasNoPostPerson());
            CBalloon_Hide(GetBalloon());
            CMesBalloon_Hide(GetMesBalloon());
        }
    } else if (nId == 0x6A) {
        if (m_apArrangeBtn[4]->IsActive()) {
            RegisterArrange();
        }
    } else if (nId == 0x65) {
        if (m_eHoldPerson == 0xEC) {
            m_bAssignMode = !m_bAssignMode;
            m_pModeBtn->SetModeSurface(m_bAssignMode);
            DrawModeTitle();
            UpdateButtons();
        }
    } else if (nId == 0x6C) {
        if (m_pListBtn->IsActive()) {
            int aePerson[0xEB];
            int nCount = GetPlayerFleetLocal()->CollectMemberPersons(0x1F, reinterpret_cast<EPerson*>(aePerson));
            if (nCount > 0) {
                ShowPersonListView(aePerson, nCount, FALSE, TRUE, 0x191);
            }
        }
    }

    if (m_bAssignMode) {
        UpdateCabinBoxes();
        UpdateButtons();
    }

    if (m_eHoldPerson != 0xEC) {
        m_pHoldChara = m_cCharaMgr.GetCharacterByPerson(m_eHoldPerson);
        int nCharaID = GetCharacterCharaID(m_pHoldChara);
        int nPriority = m_pHoldChara->GetPriority();
        POINT pos = static_cast<CModelFlatSprite*>(m_pHoldChara)->GetPos();
        m_pHoldChara->Destroy();
        m_pHoldChara->Create(nCharaID, nPriority);
        m_pHoldChara->ShowAt(pos);
        m_pHoldChara->SetAction(0);
        CDeckCabinButton* pFocus = m_pDeckShipView->GetFocusCabinButton();
        if (pFocus) {
            m_pHoldChara->ShowAt(pFocus->GetScreenPos());
        }
    } else {
        m_pHoldChara = NULL;
    }
}

// FUNCTION: DK4HD 0x14009bfd0
BOOL CDeckPersonnelView::IsLoafPerson(int ePerson) {
    if (m_nLoafNoticeState == 0) {
        return FALSE;
    }
    for (int i = 0; i < m_nLoafCount; i++) {
        if (ePerson == m_aeLoafPerson[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14009c0b0
BOOL CDeckPersonnelView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14009c4a0
BOOL CDeckPersonnelView::IsRatCabin(EShipCabin eShipCabin) {
    for (int i = 0; i < m_nRatCount; i++) {
        if (eShipCabin == m_aeRatCabin[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14009c530
void CDeckPersonnelView::CheckLoafCharacters() {
    int nNow = GetWorldData()->GetTime();
    int nDiffCheck = nNow - GetPlayerFleetLocal()->GetSeaAreaTime();
    int nDiffLoaf = nNow - GetPlayerFleetLocal()->GetLastLogTime();
    if (static_cast<unsigned int>(nDiffLoaf) >= 0x3C0 && static_cast<unsigned int>(nDiffCheck) >= 0x3C0) {
        SetLoafCharacters();
    }
    GetPlayerFleetLocal()->UpdateLastLogTime();
    if (m_nLoafCount > 0) {
        m_nLoafNoticeState = 1;
        ShowLoafNotice();
        m_nLoafNoticeState = 2;
    }
}

// FUNCTION: DK4HD 0x14009c700
BOOL CDeckPersonnelView::OnDirKey(const DWORD* pKey) {
    BOOL bRes = MoveFocusByOrderKey(pKey);
    if (m_pHoldChara) {
        CDeckCabinButton* pBtn = m_pDeckShipView->GetFocusCabinButton();
        if (pBtn) {
            m_pHoldChara->ShowAt(pBtn->GetScreenPos());
        } else if (m_pModeBtn->IsFocusDirect()) {
            m_pHoldChara->ShowAt(m_pModeBtn->GetScreenPos() - MakePoint(4, 4));
        } else if (m_pNoPostBtn->IsFocusDirect()) {
            m_pHoldChara->ShowAt(m_pNoPostBtn->GetScreenPos() - MakePoint(4, 4));
        } else {
            m_pHoldChara->SetVisible(FALSE);
        }
    }
    return bRes;
}

// FUNCTION: DK4HD 0x14009ca10
BOOL CDeckPersonnelView::OnCancel() {
    if (IsModalBarrier() && m_eHoldPerson != 0xEC) {
        if (m_eHoldFromCabin != INVALID_SHIPCABIN &&
            GetPlayerFleetLocal()->GetCabinPerson(static_cast<EShipCabin>(m_eHoldFromCabin)) == m_eHoldPerson) {
            POINT posCabinChara = ScalePoint(POINT{ 1, 18 }, TRUE);
            MoveCharaSmooth(m_pHoldChara, CDeckShipView_GetCabinButton(m_pDeckShipView, m_eHoldFromCabin)->GetScreenPos() + posCabinChara);
            m_eHoldPerson = 0xEC;
            m_eHoldFromCabin = INVALID_SHIPCABIN;
            UpdateCharacters();
        } else {
            MoveCharaSmooth(m_pHoldChara, m_pNoPostBtn->GetScreenPos());
            DropHoldPerson();
            m_pHoldChara->SetVisible(FALSE);
        }
        UpdateCabinBoxes();
        UpdateButtons();
        m_pHoldChara = NULL;
        WaitInputRelease();
        return TRUE;
    }
    return CView::OnCancel();
}

static int s_anFunctionKeyId[5] = { 0x66, 0x67, 0x68, 0x69, 0x6A };

// FUNCTION: DK4HD 0x14009cd10
BOOL CDeckPersonnelView::OnFunctionKey(EFunctionKey eKey) {
    int nId = s_anFunctionKeyId[eKey];
    int nIdx = nId - 0x66;
    if (m_apArrangeBtn[nIdx]->IsActive()) {
        WaitInputRelease();
        Notify(this, nId, NULL);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14009d310
void CDeckPersonnelView::OpenArrangeButtons(BOOL bOpen) {
    if (bOpen) {
        for (int i = 0; i < 5; i++) {
            switch (i) {
            case 3:
                if (GetPlayerFleetLocal()->HasPreset(i)) {
                    m_apArrangeBtn[i]->Open();
                }
                break;
            default:
                m_apArrangeBtn[i]->Open();
                break;
            }
        }
    } else {
        for (int i = 0; i < 5; i++) {
            m_apArrangeBtn[i]->Close();
        }
    }
}

// FUNCTION: DK4HD 0x14009d4c0
void CDeckPersonnelView::RegisterArrange() {
    const char* szArrange[5] = {
        "\x8c\xf0\x88\xd5",
        "\x90\xed\x93\xac",
        "\x92T\x8c\x9f",
        "\x83J\x83X\x83^\x83\x80",
        "\x83L\x83\x83\x83\x93\x83Z\x83\x8b",
    };
    int nSel = ShowStringMenu(szArrange, 5, NULL);
    if (nSel >= 0 && nSel < 4) {
        int nIdx = nSel;
        BOOL bHad = GetPlayerFleetLocal()->HasPreset(nIdx);
        GetPlayerFleetLocal()->SavePreset(nIdx);
        if (GetPlayerFleetLocal()->HasPreset(nIdx)) {
            ShowNarrationMessage("%s\x82\xc9\x93o\x98^\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", szArrange[nSel]);
            if (nIdx == 3) {
                m_apArrangeBtn[nSel]->Open();
            } else {
                m_apArrangeBtn[nSel]->SetHighlight(FALSE);
            }
        } else {
            if (bHad) {
                ShowNarrationMessage("%s\x82\xcc\x93o\x98^\x82\xf0\x89\xf0\x8f\x9c\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81" "B", szArrange[nSel]);
            } else {
                ShowNarrationMessage("\x92N\x82\xe0\x94z\x92u\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xc8\x82\xa2\x82\xcc\x82\xc5\n\x93o\x98^\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B");
            }
            if (nIdx == 3) {
                m_apArrangeBtn[nSel]->Close();
            } else {
                m_apArrangeBtn[nSel]->SetHighlight(TRUE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14009d760
void CDeckPersonnelView::SelectNoPostPerson(BOOL bShowCancel, BOOL bShowEmptyMsg) {
    int aePersonTable[0xEB];
    int nCount = GetPlayerFleetLocal()->CollectMemberPersons(0x0A, reinterpret_cast<EPerson*>(aePersonTable));
    if (nCount > 0) {
        m_eHoldPerson = ShowPersonSelectList(aePersonTable, nCount, bShowCancel, TRUE, 0x191);
        m_eHoldFromCabin = INVALID_SHIPCABIN;
    } else if (bShowEmptyMsg) {
        ShowNarrationMessage("\x96\xa2\x94z\x92u\x82\xcc\x90l\x95\xa8\x82\xcd\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81I");
    }
}

// FUNCTION: DK4HD 0x14009da60
void CDeckPersonnelView::SetLoafCharacters() {
    int aeLoafCharacter[8] = {
        0x12, 0x11, 0x19, 0x0E, 0x17, 0x09, 0x22, 0x25
    };
    CPlayerFleetData* pFleet = GetPlayerFleetLocal();
    for (int i = 0; i < 8; i++) {
        int ePerson = CharaIDToPersonID(aeLoafCharacter[i]);
        int eShipCabin = pFleet->FindPersonCabin(static_cast<EPerson>(ePerson));
        if (eShipCabin != INVALID_SHIPCABIN && GetCrtRandMod(3) == 0) {
            CCharacter* pChara = m_cCharaMgr.GetCharacter(aeLoafCharacter[i]);
            if (GetPerson(ePerson)->GetCondition() < 4) {
                int eCabinKind = GetPlayerFleetLocal()->GetPersonCabinKind(static_cast<EPerson>(ePerson));
                if (eCabinKind != 0x18 && eCabinKind != 0x0C && eCabinKind != 0x10) {
                    pChara->SetAction(0x0C);
                    m_aeLoafPerson[m_nLoafCount] = ePerson;
                    m_nLoafCount++;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14009dfb0
void CDeckPersonnelView::OnClickCabin(EShipCabin eShipCabin) {
    int eCabinKind = GetPlayerFlagShipLocal()->GetCabinKind(eShipCabin);
    if (m_eHoldPerson != 0xEC) {
        CPerson* pPerson = GetPerson(m_eHoldPerson);
        if (CanPersonEnterCabin(pPerson, eCabinKind)) {
            if (GetPlayerFleetLocal()->CanAssignCabin(static_cast<EShipCabin>(eShipCabin), static_cast<EPerson>(m_eHoldPerson))) {
                if (m_eHoldPerson == 0x1B) {
                    ShowPersonMessageId(pPerson, (eCabinKind == 0x0F) ? 0x634 : 0x635);
                }
                if (m_eHoldFromCabin != INVALID_SHIPCABIN &&
                    GetPlayerFleetLocal()->GetCabinPerson(static_cast<EShipCabin>(m_eHoldFromCabin)) == m_eHoldPerson) {
                    GetPlayerFleetLocal()->ClearCabin(static_cast<EShipCabin>(m_eHoldFromCabin));
                }
                int ePrevPerson = GetPlayerFleetLocal()->GetCabinPerson(static_cast<EShipCabin>(eShipCabin));
                GetPlayerFleetLocal()->SetCabinPerson(static_cast<EShipCabin>(eShipCabin), static_cast<EPerson>(m_eHoldPerson));
                m_eHoldPerson = ePrevPerson;
                m_eHoldFromCabin = eShipCabin;
            } else {
                ShowNarrationMessageId(0x5E, GetSkillName(static_cast<ESkill>(GetCabinKind(eCabinKind)->GetSkill())));
            }
        } else if (eCabinKind == 5) {
            if (pPerson->IsPlayer()) {
                ShowNarrationMessageId(0x5E, "\x93\x9d\x97\xa6\x97\xcd");
            } else {
                ShowNarrationMessage("\x8a\xcd\x92\xb7\x8e\xba\x82\xcd%s\x82\xb5\x82\xa9\x94z\x92u\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x81" "B", GetPlayerPersonLocal()->GetName());
            }
        } else {
            switch (m_eHoldPerson) {
            case 0x1B:
                ShowPersonMessageId(pPerson, CheckEventFlag(2) ? 0x636 : 0x637);
                break;
            case 0x0F:
                ShowPersonMessageId(pPerson, 0x6BB);
                break;
            case 0x14:
                ShowPersonMessageId(pPerson, 0x6B9);
                break;
            case 0x1C:
                ShowPersonMessageId(pPerson, 0x6BA);
                break;
            case 0x20:
                ShowPersonMessageId(pPerson, 0x6BC);
                break;
            case 0x21:
                ShowPersonMessageId(pPerson, 0x6BD);
                break;
            case 0x22:
                ShowPersonMessageId(pPerson, 0x6BE);
                break;
            case 0x26:
                ShowPersonMessageId(pPerson, 0x6BF);
                break;
            }
        }
    } else {
        m_eHoldPerson = GetPlayerFleetLocal()->GetCabinPerson(static_cast<EShipCabin>(eShipCabin));
        m_eHoldFromCabin = eShipCabin;
        if (m_eHoldPerson == 0xEC) {
            CCabinBestPersonView cView;
            int eBestPerson = cView.Exec(eCabinKind, IsRatCabin(eShipCabin), 0x191);
            if (eBestPerson != 0xEC) {
                eShipCabin = static_cast<EShipCabin>(GetPlayerFleetLocal()->FindPersonCabin(static_cast<EPerson>(eBestPerson)));
                if (eShipCabin != INVALID_SHIPCABIN) {
                    GetPlayerFleetLocal()->ClearCabin(static_cast<EShipCabin>(eShipCabin));
                }
                GetPlayerFleetLocal()->SetCabinPerson(static_cast<EShipCabin>(m_eHoldFromCabin), static_cast<EPerson>(eBestPerson));
            }
        }
    }
    UpdateCharacters();
    m_pNoPostBtn->SetHasNoPost(HasNoPostPerson());
}

// FUNCTION: DK4HD 0x14009e630
void CDeckPersonnelView::DropHoldPerson() {
    if (m_eHoldFromCabin != INVALID_SHIPCABIN &&
        GetPlayerFleetLocal()->GetCabinPerson(static_cast<EShipCabin>(m_eHoldFromCabin)) == m_eHoldPerson) {
        GetPlayerFleetLocal()->ClearCabin(static_cast<EShipCabin>(m_eHoldFromCabin));
    }
    m_eHoldPerson = 0xEC;
    m_eHoldFromCabin = INVALID_SHIPCABIN;
    m_pNoPostBtn->SetHasNoPost(HasNoPostPerson());
}

// FUNCTION: DK4HD 0x14009e700
void CDeckPersonnelView::UpdateCabinBoxes() {
    EShipCabin eShipCabin;
    for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
        if (CDeckShipView_GetCabinButton(m_pDeckShipView, eShipCabin)) {
            m_apCabinBox[eShipCabin]->SetVisible(FALSE);
        }
    }
    if (m_eHoldPerson != 0xEC) {
        for (eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; IncShipCabin(eShipCabin)) {
            int eCabinKind = GetPlayerFlagShipLocal()->GetCabinKind(eShipCabin);
            if (IsAssignableCabin(eCabinKind) &&
                CanPersonEnterCabin(GetPerson(m_eHoldPerson), eCabinKind) &&
                GetPlayerFleetLocal()->CanAssignCabin(static_cast<EShipCabin>(eShipCabin), static_cast<EPerson>(m_eHoldPerson))) {
                m_apCabinBox[eShipCabin]->SetVisible(TRUE);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140096640
void ExecDeckPersonnel() {
    g_DisplayManager.PushSpriteScreen(NULL);
    CDeckPersonnelView cView;
    cView.Exec(1);
    g_DisplayManager.PopSpriteScreen();
}

#pragma warning(pop)
