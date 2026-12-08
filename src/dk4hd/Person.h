#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/SurfaceSprite.h"
#include "WorldData.h"

class CSaveDataFile;
class CSurface;
struct SGameSeed;

// the bound of CPerson::m_byFaceLocation, as the World DLLs' asserts name it
enum { NUM_FACELOCATION = 7 };

enum EPerson {
    NUM_PERSON = 0xEB,
    INVALID_PERSON = 0xEC,
};

enum EPersonKind {
    PERSON_KIND_0 = 0,
    PERSON_KIND_1 = 1,
    PERSON_KIND_2 = 2,
    PERSON_KIND_3 = 3,
    PERSON_KIND_4 = 4,
    PERSON_KIND_5 = 5,
    PERSON_KIND_6 = 6,
    PERSON_KIND_7 = 7,
};

enum EForce {
    INVALID_FORCE = 0x1A,
};

enum EFleet {
    INVALID_FLEET = 0x46,
};

enum EFleetShip {
    NUM_FLEETSHIP = 5,
};

enum EShip {
    INVALID_SHIP = 0xD0,
};

enum EShipCabin {
    NUM_SHIPCABIN = 0x1F,
};

enum ECabinKind {
    INVALID_CABINKIND = 0x18,
};

enum EItem {
    INVALID_ITEM = 0xE8,
};

enum EPersonEquip {
    PERSON_EQUIP_WEAPON = 0,
    PERSON_EQUIP_ARMOR = 1,
    PERSON_EQUIP_ITEM0 = 2,
    PERSON_EQUIP_ITEM1 = 3,
    PERSON_EQUIP_ITEM2 = 4,
    NUM_PERSONEQUIP = 5,
    PERSON_EQUIP_NONE = 6,
};

enum EAbility {
    ABILITY_BODY = 0,
    ABILITY_AGILITY = 1,
    ABILITY_CHARM = 2,
    ABILITY_INTELLECT = 3,
    ABILITY_SPIRIT = 4,
    ABILITY_LUCK = 5,
    NUM_ABILITY = 6,
    ABILITY_INVALID = 7,
};

enum ESkill {
    SKILL_LIFE = 0,
    SKILL_LEADERSHIP = 1,
    SKILL_SAILING = 2,
    SKILL_SURVEY = 3,
    SKILL_ACCOUNTING = 4,
    SKILL_SWORDSMANSHIP = 5,
    SKILL_ACCURACY = 6,
    SKILL_PERSUASION = 7,
    SKILL_TACTICS = 8,
    SKILL_OBSERVATION = 9,
    NUM_SKILL = 10,
    INVALID_SKILL = 11,
};

enum ESex {
    SEX_MALE = 0,
    SEX_FEMALE = 1,
};

enum ECountry {
    COUNTRY_INVALID = 0xFF,
};

enum ECharacterType {
    CHARACTER_TYPE_INVALID = 0xFF,
};

enum EZodiac {
    ZODIAC_INVALID = 0xFF,
};

enum ECondition {
    CONDITION_HEALTHY = 0,
    CONDITION_TIRED = 1,
    CONDITION_LIGHT_INJURY = 2,
    CONDITION_HEAVY_INJURY = 3,
    CONDITION_DYING = 4,
    CONDITION_SICK = 5,
    CONDITION_DEAD = 6,
    NUM_CONDITION = 7,
};

enum EMood {
    MOOD_HIGH = 0,
    MOOD_FINE = 1,
    MOOD_RELAX = 2,
    MOOD_NORMAL = 3,
    MOOD_BAD = 4,
    MOOD_CONFUSED = 5,
    NUM_MOOD = 6,
};

enum EInfoLevel {
    INFO_LEVEL_NONE = 0,
};

template <typename T>
struct TByteEnumB {
    uint8_t m_byVal;

    T Get() const;
};

enum EPersonGrowthParam {
    PERSON_GROWTH_PARAM_NONE = 0,
};

#pragma pack(push, 1)
struct SPersonGrowthData {
    uint8_t m_byId;
    TByteEnumB<EPersonGrowthParam> m_aParam[13];

    int GetParamByMonth(int nMonth) const;
    int GetParamRaw(int nIdx) const;
};
#pragma pack(pop)
static_assert(sizeof(SPersonGrowthData) == 0x0E, "SPersonGrowthData size must be 0x0E");

// Opening / title screen sprite (Opening.obj merged into Person.cpp inventory range)
class CHitAnyKey : public CSurfaceSprite {
public:
    CHitAnyKey();
    virtual void Update();

    int m_nFrame; // +0x98
};
static_assert(sizeof(CHitAnyKey) == 0xF8, "CHitAnyKey size must be 0xF8");

void RunOpening();

class CPerson : public CSaveObject {
public:
    CPerson();
    ~CPerson();

    virtual int GetObjectType() const;          // slot  0 (+0x00)
    virtual int GetObjectID() const;            // slot  1 (+0x08)
    virtual const char* GetName() const;        // slot  2 (+0x10)
    virtual int GetNameLength() const;          // slot  3 (+0x18)
    virtual int IsValid() const;                // slot  4 (+0x20)
    virtual void Init(SGameSeed* pInfo);        // slot  5 (+0x28) (WorldData.cpp)
    virtual int Save(CSaveDataFile* pFile) const; // slot 6 (+0x30)
    virtual int Load(CSaveDataFile* pFile);     // slot  7 (+0x38)
    virtual const char* GetFirstName() const;   // slot  8 (+0x40)
    virtual const char* GetFamilyName() const;    // slot  9 (+0x48)
    virtual const char* GetMiddleName() const;  // slot 10 (+0x50)
    virtual EZodiac GetZodiac() const;          // slot 11 (+0x58)
    virtual BOOL IsPlayer() const;              // slot 12 (+0x60)

    BOOL AddAbility(EAbility eAbility, int nDelta);
    void AddExp(uint32_t dwPhysicalExp, uint32_t dwMentalExp, BOOL bShowEffect);
    void AddHP(int nDelta);
    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect);
    void AddMentalExpSilent(uint32_t dwMentalExp);
    void AddPhysicalExp(uint32_t dwPhysicalExp, BOOL bShowEffect);
    void AddPhysicalExpSilent(uint32_t dwPhysicalExp);
    BOOL CanCommandSubFleet() const;
    EPersonEquip FindEquipSlot(EItem eItem, BOOL bReplace) const;
    int GetAbility(EAbility eAbility) const;
    int GetBaseSkill(ESkill eSkill) const;
    ECountry GetCountry() const;
    class CItem* GetEquipItem(EPersonEquip eSlot) const;
    EItem GetEquipItemID(EPersonEquip eSlot) const;
    uint32_t GetTotalExp() const;
    POINT GetFaceOffset() const;
    const char* GetFirstAndLastName() const;
    const char* GetFirstAndMiddleName() const;
    EForce GetForce() const;
    const char* GetFullName() const;
    int GetHP() const;
    int GetMaxHP() const;
    EPerson GetID() const;
    int GetEquipSkillBonus(ESkill eSkill, ECabinKind eCabin) const;
    int GetEquipItemSkillBonus(ESkill eSkill, ECabinKind eCabin, EPersonEquip eSlot) const;
    int GetTotalLevel() const;
    uint32_t GetMentalExp() const;
    int GetMentalLevel() const;
    EMood GetMood() const;
    const char* GetMoodName() const;
    const char* GetDisplayName() const;
    ECharacterType GetCharacterType() const;
    uint32_t GetPhysicalExp() const;
    int GetPhysicalLevel() const;
    ECondition GetCondition() const;
    const char* GetConditionName() const;
    EInfoLevel GetInfoLevel() const;
    const char* GetRoleName(BOOL bDetailed) const;
    int GetSkillRaw(ESkill eSkill, BOOL bUseMood) const;
    ESex GetSex() const;
    const char* GetSexName() const;
    int GetSkill(ESkill eSkill) const;
    int GetMoodAdjustedAbility(EAbility eAbility) const;
    int GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const;
    const struct SZodiacData* GetZodiacData() const;
    BOOL IsInPlayerMainFleet() const;
    BOOL IsPlayerForce() const;
    BOOL IsQualifiedForCabin(ECabinKind eCabin) const;
    BOOL IsQualifiedForCabinWithoutEquip(ECabinKind eCabin, EPersonEquip eSlot) const;
    void LevelUp(const EAbility* aeAbility, int nCount, BOOL bShowEffect);
    CSurface* CreateFaceSurface() const;
    void SetAbility(EAbility eAbility, int nVal);
    void SetEquipItem(EPersonEquip eSlot, EItem eItem);
    void SetForce(EForce eForce);
    void SetHP(int nHP);
    void SetMood(EMood eMood);
    void SetCondition(ECondition eCondition);
    void SetInfoLevel(EInfoLevel eLevel, BOOL bOnlyUpgrade);
    EPersonEquip FindEquippedItem(EItem eItem) const;
    EPersonKind GetPersonKind() const;

    TByteEnumB<ESex> m_eSex;                   // +0x08
    TByteEnumB<ECountry> m_eCountry;           // +0x09
    TByteEnumB<ECharacterType> m_eCharType;    // +0x0A
    TByteEnumB<EZodiac> m_eZodiac;             // +0x0B
    TByteEnumB<EForce> m_eForce;               // +0x0C
    TByteEnumB<ECondition> m_eCondition;       // +0x0D
    TByteEnumB<EMood> m_eMood;                 // +0x0E
    TByteEnumB<int> m_aAbility[NUM_ABILITY]; // +0x0F..+0x14
    uint8_t m_byPad15[3];                       // +0x15..+0x17
    uint32_t m_dwPhysicalExp;                        // +0x18
    uint32_t m_dwMentalExp;                     // +0x1C
    uint16_t m_wHP;                             // +0x20
    TByteEnumB<EInfoLevel> m_eInfoLevel;       // +0x22
    TByteEnumB<EItem> m_aEquip[NUM_PERSONEQUIP]; // +0x23..+0x27
    uint8_t m_byBustup;                        // +0x28
    uint8_t m_byFaceLocation;                 // +0x29
    uint8_t m_byPad2A[6];                       // +0x2A..+0x2F
};
static_assert(sizeof(CPerson) == 0x30, "CPerson size must be 0x30");

class CPlayerPerson : public CPerson {
public:
};

class CPersonElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetGrowthParamByMonth(int nIdx, int nMonth) const;
    int GetGrowthParamRaw(int nIdx, int nParamIdx) const;
    const SPersonGrowthData* GetGrowthData(int nIdx) const;
    EPerson FindItemOwner(EItem eItem) const;
    CPerson* GetPersonRaw(EPerson ePerson);
    EPerson GetID(const CPerson* pPerson) const;
    CPerson* GetPerson(EPerson ePerson);
    CPerson* GetPerson(int ePerson);
    EPerson GetPlayerPersonID() const;
    CPlayerPerson* GetPlayer();
    virtual void Update(const SCalendar& rCal);

    CPerson m_aPerson[NUM_PERSON]; // +0x08..+0x2C17
    CPlayerPerson m_PlayerPerson;         // +0x2C18..
};
static_assert(offsetof(CPersonElement, m_PlayerPerson) == 0x2C18, "CPersonElement::m_PlayerPerson offset");

const char* GetAbilityName(EAbility eAbility);
EFleet GetPersonFleet(EPerson ePerson);
POINT GetRectCenter(const RECT& rc);
int GetCabinTitleMsgId(int nIdx);
EPersonKind GetPersonKindByID(EPerson ePerson);
const char* FormatPersonFullName(const char* pszFirst, const char* pszMiddle, const char* pszFamily);
EAbility GetSkillAbility(ESkill eSkill, int nSlot);
const char* GetSkillName(ESkill eSkill);
BOOL IsPersonAssignedToPlayerFleet(EPerson ePerson);
int ClampMonthIndex(int nMonth);
