#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429d060
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);
// This translation unit contains two of the original object files.
namespace SecondaryUiLayout {
static const POINT baseInset = { 8, 8 };
static const POINT inset = ScalePoint(baseInset, TRUE);
static const int rowHeight = static_cast<int>(68.0f * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
}

#include "Request.h"
#include "Village.h"

struct SItemOwner {
    virtual ~SItemOwner();

    int m_nType;
    ETown m_eID; // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size must be 0x10");

class CTown : public CSaveObject {
public:
    int GetCultureID() const;
    ESeaArea GetSeaArea() const;
};

class CCulture : public CSaveObject {
public:
};

class CTradingItem : public CSaveObject {
public:
};

class CItem : public CSaveObject {
public:
    SItemOwner GetOwner() const;
    BOOL IsOwnedByPlayer() const;
};

class CPerson : public CSaveObject {
public:
    virtual const char* GetFullName() const; // slot 8 (+0x40)
};

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const; // 0x140135320
};

struct SSeaAreaData {
    const char* GetName() const; // 0x1401114f0 (ForceInformationView.cpp)
};

class CSaveDataFile {
public:
    uint64_t ReadByte(uint8_t* pDst, unsigned long nFlag);
    uint64_t WriteByte(const uint8_t* pSrc, unsigned long nFlag);
    uint64_t Read(uint16_t* pDst, uint32_t nFlag);
    uint64_t Write(const uint16_t* pSrc, uint32_t nFlag);
};

extern SRequestPerson g_aRequestPerson[NUM_REQUESTPERSON];

extern ETown GetCurrentTownID();
extern CTown* GetTownByID(int eTown);                // 0x1400a8330
extern CCulture* GetCulture(int eCulture);
extern CTradingItem* GetTradingItem(int eTradingItem);
extern CItem* GetItem(int eItem);
extern CVillage* GetVillage(EVillage eVillage);      // STATIC in DiscoverTitle
extern CPerson* GetPerson(int ePerson);
extern const SSeaAreaData* GetSeaAreaData(int eSeaArea);
extern CRequest* GetRequest(int eRequest);
extern CRequestElement* GetRequestElement();
class CPerson;
extern CPerson* GetPlayerPersonLocal();              // 0x14009bde0
extern int GetCrtRandMod(int nMax);
extern const char* GetMessageText(int nMsgId);
extern POINT ScalePoint(POINT pt, BOOL bScale);
extern char* LongToString(int32_t nValue);

#define AS_CSIZE_PTR(expr) ((const CSize*)&(const POINT&)(expr))

static const char* const s_apszRequestKindName[NUM_REQUESTKIND] = {
    "\x95\xb6\x8f\x91\x94z\x92""B",
    "\x8c\xf0\x88\xd5\x95i\x8dw\x93\xfc",
    "\x8c\xf0\x88\xd5\x95i\x97""A\x91\x97",
    "\x90l\x91{\x82\xb5",
    "\x8c\xec\x91\x97",
    "\x8e\xd8\x8b\xe0\x8e\xe6\x97\xa7",
    "\x94\xc6\x90l\x91{\x82\xb5",
    "\x83""A\x83""C\x83""e\x83\x80\x97""A\x91\x97",
    "\x83""A\x83""C\x83""e\x83\x80\x8dw\x93\xfc",
    "\x95\xf3\x91{\x82\xb5",
    "\x8a""C\x91\xaf\x93\xa2\x94\xb0",
    "\x91\xba\x92T\x8d\xf5",
    "\x8f\xd0\x89\xee\x8f\xf3\x8e\xe6\x93\xbe",
    "\x90\x84\x91""E\x8f\xf3\x8e\xe6\x93\xbe",
};

// FUNCTION: DK4HD 0x1401f03d0
static uint8_t EnumToByte(const EItem& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f05f0
static uint8_t EnumToByte(const EPerson& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f0610
static uint8_t EnumToByte(const ERequestKind& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f0630
static uint8_t EnumToByte(const ERequestPerson& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f0a50
static uint8_t EnumToByte(const ETown& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f0a70
static uint8_t EnumToByte(const ETradingItem& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f0b20
static uint8_t EnumToByte(const EVillage& eVal) { return *(const uint8_t*)&eVal; }

// FUNCTION: DK4HD 0x1401f03f0
template <>
ERequestPersonType TByteEnum<ERequestPersonType>::Get() const {
    return (ERequestPersonType)m_byValue;
}

// Request.obj keeps its own copies of these two getters (Item.cpp has 0x140128db0 / 0x140129170)
template <typename T>
struct TByteEnumC : TByteEnum<T> { T Get() const; };

// FUNCTION: DK4HD 0x1401f08a0
template <>
ESeaArea TByteEnumC<ESeaArea>::Get() const {
    return (ESeaArea)m_byValue;
}

// FUNCTION: DK4HD 0x1401f0a30
template <>
ETown TByteEnumC<ETown>::Get() const {
    return (ETown)m_byValue;
}

// Additional 16B TByteEnum/EnumToByte COMDATs emitted in Request.obj
struct SByteComdat1 { uint8_t v; int Get() const; };
struct SByteComdat2 { uint8_t v; int Get() const; };
struct SByteComdat3 { uint8_t v; int Get() const; };
struct SByteComdat4 { uint8_t v; int Get() const; };
struct SByteComdat5 { uint8_t v; int Get() const; };
struct SByteComdat6 { uint8_t v; int Get() const; };
struct SByteComdat7 { uint8_t v; int Get() const; };

// FUNCTION: DK4HD 0x1401f3310
int SByteComdat1::Get() const { return v; }
// FUNCTION: DK4HD 0x1401f3370
int SByteComdat2::Get() const { return v; }
// FUNCTION: DK4HD 0x1401f33e0
int SByteComdat3::Get() const { return v; }
// FUNCTION: DK4HD 0x1401f3400
int SByteComdat4::Get() const { return v; }
// FUNCTION: DK4HD 0x1401f3420
int SByteComdat5::Get() const { return v; }
// FUNCTION: DK4HD 0x1401f3440
int SByteComdat6::Get() const { return v; }
// FUNCTION: DK4HD 0x1401f3460
int SByteComdat7::Get() const { return v; }

// FUNCTION: DK4HD 0x1401ef860
ERequest& operator++(ERequest& eVal) {
    eVal = (ERequest)(eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x1401ef890
ERequestPerson& operator++(ERequestPerson& eVal) {
    eVal = (ERequestPerson)(eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x1401ef8c0
void CRequest::CreateBase(ERequestKind eKind) {
    Reset();
    m_eOriginTown.m_byValue = EnumToByte(GetCurrentTownID());
    m_eKind.m_byValue = EnumToByte(eKind);
}

// FUNCTION: DK4HD 0x1401ef940
void CRequest::CreateItemDeliver(ETown eTargetTown, EItem eItem) {
    CreateBase(REQUEST_KIND_ITEM_DELIVER);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
    m_eItem.m_byValue = EnumToByte(eItem);
}

// FUNCTION: DK4HD 0x1401ef9c0
void CRequest::CreateTradeDeliver(ETown eTargetTown, ETradingItem eTradingItem, uint16_t wCount) {
    CreateBase(REQUEST_KIND_TRADE_DELIVER);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
    m_eTradingItem.m_byValue = EnumToByte(eTradingItem);
    m_wCount = (uint16_t)(wCount <= 1 ? 1 : (wCount >= 25 ? 25 : wCount));
}

// FUNCTION: DK4HD 0x1401efaa0
void CRequest::CreateDebtCollect(ETown eTargetTown) {
    CreateBase(REQUEST_KIND_DEBT_COLLECT);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
    SelectRequestPerson(::GetTownByID(static_cast<const TByteEnumC<ETown>&>(m_eOriginTown).Get())->GetSeaArea(), REQUEST_PERSON_TYPE_CRIMINAL);
}

// FUNCTION: DK4HD 0x1401efb40
void CRequest::CreateLetter(ETown eTargetTown) {
    CreateBase(REQUEST_KIND_LETTER);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
}

// FUNCTION: DK4HD 0x1401efba0
void CRequest::CreateRecommend() {
    CreateBase(REQUEST_KIND_RECOMMEND);
}

// FUNCTION: DK4HD 0x1401efbe0
void CRequest::CreateItemBuy(EItem eItem) {
    CreateBase(REQUEST_KIND_ITEM_BUY);
    m_eItem.m_byValue = EnumToByte(eItem);
    CItem* pItem = ::GetItem(eItem);
    SItemOwner sItemOwner = pItem->GetOwner();
    m_eTargetTown.m_byValue = EnumToByte(sItemOwner.m_eID);
}

// FUNCTION: DK4HD 0x1401efcb0
void CRequest::CreateIntro() {
    CreateBase(REQUEST_KIND_INTRO);
}

// FUNCTION: DK4HD 0x1401efcf0
void CRequest::CreateTradeBuy(ETradingItem eTradingItem, uint16_t wCount) {
    CreateBase(REQUEST_KIND_TRADE_BUY);
    m_eTradingItem.m_byValue = EnumToByte(eTradingItem);
    m_wCount = (uint16_t)(wCount <= 1 ? 1 : (wCount >= 25 ? 25 : wCount));
}

// FUNCTION: DK4HD 0x1401efdb0
void CRequest::CreateEscort(ETown eTargetTown) {
    CreateBase(REQUEST_KIND_ESCORT);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
    SelectRequestPerson(::GetTownByID(static_cast<const TByteEnumC<ETown>&>(m_eOriginTown).Get())->GetSeaArea(), REQUEST_PERSON_TYPE_NORMAL);
}

// FUNCTION: DK4HD 0x1401efe50
void CRequest::CreateFindPerson(ETown eTargetTown) {
    CreateBase(REQUEST_KIND_FIND_PERSON);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
    SelectRequestPerson(::GetTownByID(eTargetTown)->GetSeaArea(), REQUEST_PERSON_TYPE_NORMAL);
}

// FUNCTION: DK4HD 0x1401efee0
void CRequest::CreateVillage(EVillage eVillage) {
    CreateBase(REQUEST_KIND_VILLAGE);
    m_eVillage.m_byValue = EnumToByte(eVillage);
}

// FUNCTION: DK4HD 0x1401eff40
void CRequest::CreateFindCriminal(ETown eTargetTown) {
    CreateBase(REQUEST_KIND_FIND_CRIMINAL);
    m_eTargetTown.m_byValue = EnumToByte(eTargetTown);
    SelectRequestPerson(::GetTownByID(eTargetTown)->GetSeaArea(), REQUEST_PERSON_TYPE_CRIMINAL);
}

// FUNCTION: DK4HD 0x1401effd0
void CRequest::CreatePirate(EPerson ePirate) {
    CreateBase(REQUEST_KIND_PIRATE);
    m_byPersonOrPirate = EnumToByte(ePirate);
}

// FUNCTION: DK4HD 0x1401f0030
void CRequest::CreateTreasure(EItem eItem) {
    CreateBase(REQUEST_KIND_TREASURE);
    m_eItem.m_byValue = EnumToByte(eItem);
}

// FUNCTION: DK4HD 0x1401f0090
CRequest* CRequestElement::GetFreeRequest() {
    for (ERequest eRequest = (ERequest)0; eRequest < REQUEST_CURRENT; ++eRequest) {
        if (!m_aRequest[eRequest].IsValid()) {
            return &m_aRequest[eRequest];
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401f0150
ERequest CRequest::GetID() const {
    return GetRequestElement()->GetID(this);
}

// FUNCTION: DK4HD 0x1401f01a0
ERequestPersonType SRequestPerson::GetType() const {
    return m_eType.Get();
}

// FUNCTION: DK4HD 0x1401f01f0
const char* CRequest::GetName() const {
    if (m_eKind.m_byValue >= 0 && m_eKind.m_byValue < NUM_REQUESTKIND) {
        return s_apszRequestKindName[m_eKind.m_byValue];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401f0240
ERequest CRequestElement::GetID(const CRequest* pRequest) const {
    ERequest eID = (ERequest)(pRequest - m_aRequest);
    return eID;
}

// FUNCTION: DK4HD 0x1401f02a0
ESeaArea SRequestPerson::GetSeaArea() const {
    return static_cast<const TByteEnumC<ESeaArea>&>(m_eSeaArea).Get();
}

// FUNCTION: DK4HD 0x1401f02f0
void CRequest::Init(SGameSeed* pInfo) {
    (void)pInfo;
    Reset();
}

// FUNCTION: DK4HD 0x1401f0330
void CRequestElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_REQUEST; ++i) {
        m_aRequest[i].Init(pInfo);
    }
}

// FUNCTION: DK4HD 0x1401f0410
int CRequest::Load(CSaveDataFile* pFile) {
    pFile->ReadByte((uint8_t*)&m_eOriginTown, 0);
    pFile->ReadByte((uint8_t*)&m_eKind, 0);
    pFile->ReadByte((uint8_t*)&m_eTradingItem, 0);
    pFile->Read((uint16_t*)&m_wCount, 0);
    pFile->ReadByte((uint8_t*)&m_eItem, 0);
    pFile->ReadByte((uint8_t*)&m_eTargetTown, 0);
    pFile->ReadByte((uint8_t*)&m_eVillage, 0);
    pFile->ReadByte((uint8_t*)&m_byPersonOrPirate, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1401f0550
int CRequestElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_REQUEST; ++i) {
        m_aRequest[i].Load(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401f0650
void CRequest::Reset() {
    m_eOriginTown.m_byValue = INVALID_TOWN;
    m_eKind.m_byValue = INVALID_REQUESTKIND;
    m_eTradingItem.m_byValue = INVALID_TRADINGITEM;
    m_wCount = 0;
    m_eItem.m_byValue = INVALID_ITEM;
    m_eTargetTown.m_byValue = INVALID_TOWN;
    m_eVillage.m_byValue = INVALID_VILLAGE;
    m_byPersonOrPirate = REQUEST_PERSON_INVALID;
}

// FUNCTION: DK4HD 0x1401f06c0
int CRequest::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte((const uint8_t*)&m_eOriginTown, 0);
    pFile->WriteByte((const uint8_t*)&m_eKind, 0);
    pFile->WriteByte((const uint8_t*)&m_eTradingItem, 0);
    pFile->Write((const uint16_t*)&m_wCount, 0);
    pFile->WriteByte((const uint8_t*)&m_eItem, 0);
    pFile->WriteByte((const uint8_t*)&m_eTargetTown, 0);
    pFile->WriteByte((const uint8_t*)&m_eVillage, 0);
    pFile->WriteByte((const uint8_t*)&m_byPersonOrPirate, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1401f0800
int CRequestElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_REQUEST; ++i) {
        m_aRequest[i].Save(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401f08c0
void CRequest::SelectRequestPerson(ESeaArea eSeaArea, ERequestPersonType eType) {
    ERequestPerson aeRequestPerson[NUM_REQUESTPERSON];
    int nCount = 0;
    for (ERequestPerson eRequestPerson = (ERequestPerson)0; eRequestPerson < NUM_REQUESTPERSON; ++eRequestPerson) {
        const SRequestPerson* pPerson = ::GetRequestPerson(eRequestPerson);
        if (pPerson->GetSeaArea() == eSeaArea && pPerson->GetType() == eType) {
            aeRequestPerson[nCount] = eRequestPerson;
            ++nCount;
        }
    }
    m_byPersonOrPirate = EnumToByte(aeRequestPerson[GetCrtRandMod(nCount)]);
}

// FUNCTION: DK4HD 0x1401f0a90
void CRequestElement::Update(const SCalendar& rCal) {
    (void)rCal;
    for (ERequest eRequest = (ERequest)0; eRequest < REQUEST_CURRENT; ++eRequest) {
        m_aRequest[eRequest].Clear();
    }
}

// FUNCTION: DK4HD 0x1401f0b40
CRequestInformationView::CRequestInformationView(BOOL bConfirm)
    : m_bConfirm(bConfirm)
    , m_eRequest(INVALID_REQUEST)
    , m_aPos{
          { 0x142, 0x105 },
          { 0x26B, 0x2DF },
          { 0x2FC, 0x2DF },
          { 0x2FC, 0x2DF },
          { 0x1F4, 0x14B },
      }
    , m_aSize{
          { 0x290, 0x254 },
          { 0x08C, 0x032 },
          { 0x08C, 0x032 },
          { 0x08C, 0x032 },
          { 0x12C, 0x03C },
      }
    , m_aTextPos{
          { 0x194, 0x1AB },
          { 0x194, 0x1EB },
          { 0x194, 0x22B },
          { 0x24C, 0x1AB },
          { 0x24C, 0x1EB },
          { 0x24C, 0x22B },
          { 0x18D, 0x282 },
      }
    , m_szDesc{ 0x200, 0x050 } {
}

// FUNCTION: DK4HD 0x1401f1010
CRequestInformationView::~CRequestInformationView() {
}

// FUNCTION: DK4HD 0x1401f1290
BOOL CRequestInformationView::Create(ERequest eRequest, const POINT* pPos, int nPriority) {
    (void)pPos;
    m_eRequest = eRequest;
    POINT pos = ScalePoint(m_aPos[0], TRUE);
    POINT size = ScalePoint(m_aSize[0], TRUE);
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), 0, NULL);
    if (bRet) {
        LoadG1TEx("InfoBox2.dk4", 0x2E, NULL, NULL, 0, 0);
        DrawContents();
        if (!m_bConfirm) {
            CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
            pos = ScalePoint(m_aPos[3] - m_aPos[0], TRUE);
            size = ScalePoint(m_aSize[3], TRUE);
            pBtn->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x11, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
            pBtn->Open();
        } else {
            CStandardGraphicalButton* pBtnOk = new CStandardGraphicalButton();
            pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
            size = ScalePoint(m_aSize[1], TRUE);
            pBtnOk->Create(nPriority, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x14, "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
            pBtnOk->Open();

            CStandardGraphicalButton* pBtnCancel = new CStandardGraphicalButton();
            pos = ScalePoint(m_aPos[2] - m_aPos[0], TRUE);
            size = ScalePoint(m_aSize[2], TRUE);
            pBtnCancel->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x11, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
            pBtnCancel->Open();
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1401f1cb0
void CRequestInformationView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1401f1d20
BOOL ShowRequestView(BOOL bConfirm, ERequest eRequest, const POINT* pPos, int nPriority) {
    CRequestInformationView cView(bConfirm);
    if (cView.Create(eRequest, pPos, nPriority)) {
        cView.Open();
        cView.Modal(-1);
        cView.Close();
    }
    BOOL bRet = (cView.GetModalResult() == 1);
    cView.Release();
    return bRet;
}

// FUNCTION: DK4HD 0x1401f1f10
void CRequestInformationView::DrawContents() {
    CRequest* pRequest = GetRequest(m_eRequest);
    BOOL bAchieved = ((CPlayerPerson*)GetPlayerPersonLocal())->IsTreasureMapFlag();
    CSurfaceTextArea cWriter(this);
    POINT tempFont = { 0x10, 0x20 };
    cWriter.SetFontSize(AS_CSIZE_PTR(ScalePoint(tempFont, TRUE)));
    POINT tempText;
    POINT tempSize;
    RECT tempRc;

    POINT pos = ScalePoint(m_aPos[4] - m_aPos[0], TRUE);
    POINT size = ScalePoint(m_aSize[4], TRUE);
    RECT rcTitle;
    rcTitle = MakeRectSize(pos, size);
    cWriter.SetRect(rcTitle);
    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.DrawTextCenter(
        bAchieved ? "\x92""B\x90\xac\x8d\xcf\x82\xdd"
                  : (pRequest->GetID() == REQUEST_CURRENT ? " \x88\xcb\x97\x8a\x92\x86 " : "\x88\xcb\x97\x8a\x93\xe0\x97""e"),
        FALSE,
        *(const CPoint*)&(const POINT&)(POINT{ 0, 0 }),
        NULL);

    cWriter.InitArea();
    cWriter.SetTextColor(0xFFEAEAEA);

    tempText = ScalePoint(m_aTextPos[0] - m_aPos[0], TRUE);
    cWriter.SetPos(tempText);
    cWriter.DrawText("\x93\xe0\x97""e", FALSE, NULL);

    tempText = ScalePoint(m_aTextPos[1] - m_aPos[0], TRUE);
    cWriter.SetPos(tempText);
    cWriter.DrawText("\x88\xcb\x97\x8a\x8aX", FALSE, NULL);

    tempText = ScalePoint(m_aTextPos[2] - m_aPos[0], TRUE);
    cWriter.SetPos(tempText);
    cWriter.DrawText("\x95\xf1\x8fV", FALSE, NULL);

    cWriter.SetTextColor(0xFFB0E2F5);

    tempText = ScalePoint(m_aTextPos[3] - m_aPos[0], TRUE);
    cWriter.SetPos(tempText);
    cWriter.DrawText(pRequest->GetName(), FALSE, NULL);

    tempText = ScalePoint(m_aTextPos[4] - m_aPos[0], TRUE);
    cWriter.SetPos(tempText);
    cWriter.DrawText(GetTownByID(pRequest->GetOriginTownID())->GetName(), FALSE, NULL);

    tempText = ScalePoint(m_aTextPos[5] - m_aPos[0], TRUE);
    cWriter.SetPos(tempText);
    cWriter.DrawText(LongToString((int)pRequest->CalcReward()), FALSE, NULL);

    cWriter.SetTextColor(0xFFEAEAEA);

    tempText = ScalePoint(m_aTextPos[6] - m_aPos[0], TRUE);
    tempSize = ScalePoint(m_szDesc, TRUE);
    tempRc = MakeRectSize(tempText, tempSize);
    cWriter.SetRect(tempRc);
    cWriter.SetPos(tempText);

    switch (((const CRequest*)pRequest)->GetKind()) {
    case REQUEST_KIND_LETTER:
        cWriter.Printf(GetMessageText(0x11A), GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetName());
        break;
    case REQUEST_KIND_TRADE_BUY:
        cWriter.Printf(
            GetMessageText(0x11B),
            LongToString(pRequest->GetCount()),
            GetTradingItem(pRequest->GetTradingItem())->GetName());
        break;
    case REQUEST_KIND_TRADE_DELIVER:
        cWriter.Printf(
            GetMessageText(0x11C),
            LongToString(pRequest->GetCount()),
            GetTradingItem(pRequest->GetTradingItem())->GetName(),
            GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetName());
        break;
    case REQUEST_KIND_FIND_PERSON:
        cWriter.Printf(
            GetMessageText(0x11D),
            GetCulture(GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetCultureID())->GetName(),
            GetRequestPerson((ERequestPerson)((const CRequest*)pRequest)->GetSubID())->GetName());
        break;
    case REQUEST_KIND_ESCORT:
        cWriter.Printf(
            GetMessageText(0x11E),
            GetRequestPerson((ERequestPerson)((const CRequest*)pRequest)->GetSubID())->GetName(),
            GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetName());
        break;
    case REQUEST_KIND_DEBT_COLLECT: {
        const SRequestPerson* pPerson = GetRequestPerson((ERequestPerson)((const CRequest*)pRequest)->GetSubID());
        cWriter.Printf(
            GetMessageText(0x11F),
            GetSeaAreaData(GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetSeaArea())->GetName(),
            pPerson->GetName(),
            LongToString(pPerson->GetReward()));
        break;
    }
    case REQUEST_KIND_FIND_CRIMINAL:
        cWriter.Printf(
            GetMessageText(0x120),
            GetSeaAreaData(GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetSeaArea())->GetName(),
            GetRequestPerson((ERequestPerson)((const CRequest*)pRequest)->GetSubID())->GetName());
        break;
    case REQUEST_KIND_ITEM_DELIVER:
        cWriter.Printf(
            GetMessageText(0x121),
            GetItem(((const CRequest*)pRequest)->GetItem())->GetName(),
            GetTownByID(((const CRequest*)pRequest)->GetTownID())->GetName());
        break;
    case REQUEST_KIND_ITEM_BUY: {
        CItem* pItem = GetItem(((const CRequest*)pRequest)->GetItem());
        SItemOwner sItemOwner = pItem->GetOwner();
        if (pItem->IsOwnedByPlayer()) {
            cWriter.Printf(GetMessageText(0x123), pItem->GetName());
        } else {
            cWriter.Printf(
                GetMessageText(0x122),
                GetSeaAreaData(GetTownByID(sItemOwner.m_eID)->GetSeaArea())->GetName(),
                pItem->GetName());
        }
        break;
    }
    case REQUEST_KIND_TREASURE:
        cWriter.Printf(GetMessageText(0x124), GetItem(((const CRequest*)pRequest)->GetItem())->GetName());
        break;
    case REQUEST_KIND_PIRATE:
        cWriter.Printf(GetMessageText(0x125), GetPerson(pRequest->GetPirateID())->GetFullName());
        break;
    case REQUEST_KIND_VILLAGE:
        cWriter.Printf(GetMessageText(0x126), GetVillage(pRequest->GetVillageID())->GetName());
        break;
    case REQUEST_KIND_INTRO:
        cWriter.DrawText(GetMessageText(0x127), FALSE, NULL);
        break;
    case REQUEST_KIND_RECOMMEND:
        cWriter.DrawText(GetMessageText(0x128), FALSE, NULL);
        break;
    }

    cWriter.InitArea();
}

// FUNCTION: DK4HD 0x1401f3270
uint32_t SRequestFlag32::GetFlag(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1401f3390
uint32_t SRequestFlag32::BitMask(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1401f3480
int SRequestPerson::GetReward() const {
    return (15 - m_eType.m_byValue) * 10000;
}

// FUNCTION: DK4HD 0x1401f34b0
const SRequestPerson* GetRequestPerson(ERequestPerson ePerson) {
    if (ePerson >= 0 && ePerson < NUM_REQUESTPERSON) {
        return &g_aRequestPerson[ePerson];
    }
    return NULL;
}
