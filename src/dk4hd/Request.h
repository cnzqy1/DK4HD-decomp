#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"
#include "RequestPersonName.h"
#include "WorldData.h"

class CSaveDataFile;
struct SGameSeed;

enum ERequest {
    REQUEST_CURRENT = 0x45,
    NUM_REQUEST = 0x46,
    INVALID_REQUEST = 0x47,
};

enum ERequestKind {
    REQUEST_KIND_LETTER = 0,
    REQUEST_KIND_TRADE_BUY = 1,
    REQUEST_KIND_TRADE_DELIVER = 2,
    REQUEST_KIND_FIND_PERSON = 3,
    REQUEST_KIND_ESCORT = 4,
    REQUEST_KIND_DEBT_COLLECT = 5,
    REQUEST_KIND_FIND_CRIMINAL = 6,
    REQUEST_KIND_ITEM_DELIVER = 7,
    REQUEST_KIND_ITEM_BUY = 8,
    REQUEST_KIND_TREASURE = 9,
    REQUEST_KIND_PIRATE = 10,
    REQUEST_KIND_VILLAGE = 11,
    REQUEST_KIND_INTRO = 12,
    REQUEST_KIND_RECOMMEND = 13,
    NUM_REQUESTKIND = 0x0E,
    INVALID_REQUESTKIND = 0x0F,
};

enum ERequestPerson {
    NUM_REQUESTPERSON = 0x64,
    REQUEST_PERSON_INVALID = 0xFF,
};

enum ERequestPersonType {
    REQUEST_PERSON_TYPE_NORMAL = 0,
    REQUEST_PERSON_TYPE_CRIMINAL = 1,
};

enum ETown {
    INVALID_TOWN = 0x62,
};

enum ETradingItem {
    INVALID_TRADINGITEM = 0x6A,
};

enum EItem {
    INVALID_ITEM = 0xE8,
};

enum EVillage {
    INVALID_VILLAGE = 0x19,
};

enum EPerson {
    INVALID_PERSON = 0xEC,
};

enum ESeaArea {
    NUM_SEAAREA = 0x07,
};

enum ECulture {
    CULTURE_INVALID = 0xFF,
};

struct SRequestFlag32 {
    uint32_t m_dwFlags;

    static uint32_t BitMask(int nBit);
    uint32_t GetFlag(int nBit) const;
};
static_assert(sizeof(SRequestFlag32) == 4, "SRequestFlag32 size must be 4");

ERequest& operator++(ERequest& eVal);
ERequestPerson& operator++(ERequestPerson& eVal);

#pragma pack(push, 1)
struct SRequestPerson : SRequestPersonName {
    TByteEnum<ESeaArea> m_eSeaArea;         // +0x12
    TByteEnum<ERequestPersonType> m_eType;  // +0x13
    uint8_t m_byPad14;                      // +0x14

    ERequestPersonType GetType() const;
    ESeaArea GetSeaArea() const;
    int GetReward() const;
};
#pragma pack(pop)
static_assert(sizeof(SRequestPerson) == 0x15, "SRequestPerson size must be 0x15");

const SRequestPerson* GetRequestPerson(ERequestPerson ePerson);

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

    void CreateBase(ERequestKind eKind);
    void CreateItemDeliver(ETown eTargetTown, EItem eItem);
    void CreateTradeDeliver(ETown eTargetTown, ETradingItem eTradingItem, uint16_t wCount);
    void CreateDebtCollect(ETown eTargetTown);
    void CreateLetter(ETown eTargetTown);
    void CreateRecommend();
    void CreateItemBuy(EItem eItem);
    void CreateIntro();
    void CreateTradeBuy(ETradingItem eTradingItem, uint16_t wCount);
    void CreateEscort(ETown eTargetTown);
    void CreateFindPerson(ETown eTargetTown);
    void CreateVillage(EVillage eVillage);
    void CreateFindCriminal(ETown eTargetTown);
    void CreatePirate(EPerson ePirate);
    void CreateTreasure(EItem eItem);

    ERequest GetID() const;
    void Reset();
    void SelectRequestPerson(ESeaArea eSeaArea, ERequestPersonType eType);
    void Clear();

    ETown GetOriginTownID() const;
    ERequestKind GetKind() const;           // 0x140135170 (ItemInformationView.cpp)
    ETradingItem GetTradingItem() const;
    uint16_t GetCount() const;
    EItem GetItem() const;                  // 0x1401351f0 (ItemInformationView.cpp)
    ETown GetTownID() const;                // 0x1401520c0 (MpBar.cpp): the target town
    EVillage GetVillageID() const;
    int GetSubID() const;                   // 0x140151c40 (MpBar.cpp): the request person or pirate
    EPerson GetPirateID() const;
    uint32_t CalcReward() const;

    TByteEnum<ETown> m_eOriginTown;               // +0x08
    TByteEnum<ERequestKind> m_eKind;        // +0x09
    TByteEnum<ETradingItem> m_eTradingItem; // +0x0A
    uint8_t m_byPad0B;                      // +0x0B
    uint16_t m_wCount;                      // +0x0C
    TByteEnum<EItem> m_eItem;               // +0x0E
    TByteEnum<ETown> m_eTargetTown;         // +0x0F
    TByteEnum<EVillage> m_eVillage;         // +0x10
    uint8_t m_byPersonOrPirate;             // +0x11
    uint8_t m_byPad12[6];                   // +0x12..+0x17
};
static_assert(sizeof(CRequest) == 0x18, "CRequest size must be 0x18");

class CRequestElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    CRequest* GetFreeRequest();
    ERequest GetID(const CRequest* pRequest) const;
    virtual void Update(const SCalendar& rCal);

    CRequest m_aRequest[NUM_REQUEST]; // +0x08..+0x697
};
static_assert(sizeof(CRequestElement) == 0x698, "CRequestElement size must be 0x698");

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance
class CRequestInformationView : public CSurfaceSpriteView {
public:
    CRequestInformationView(BOOL bConfirm);
    virtual ~CRequestInformationView();

    virtual BOOL IsModalBarrier() { return TRUE; }
    virtual void Release();

    BOOL Create(ERequest eRequest, const POINT* pPos, int nPriority);
    void DrawContents();

    BOOL m_bConfirm;       // +0xB0
    ERequest m_eRequest;   // +0xB4
    POINT m_aPos[5];       // +0xB8..+0xDF
    POINT m_aSize[5];      // +0xE0..+0x107
    POINT m_aTextPos[7];   // +0x108..+0x13F
    POINT m_szDesc;        // +0x140..+0x147
};
#pragma warning(pop)
static_assert(sizeof(CRequestInformationView) == 0x240, "CRequestInformationView size must be 0x240");

BOOL ShowRequestView(BOOL bConfirm, ERequest eRequest, const POINT* pPos, int nPriority);
