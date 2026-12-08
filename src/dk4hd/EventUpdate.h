#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "EventData.h"

struct SMemorySeeker {
    SMemorySeeker(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    uint32_t GetWord(int nIdx) const;
    uint32_t GetDword(int nIdx) const;

    const uint8_t* m_pData; // +0x08
};
static_assert(sizeof(SMemorySeeker) == 0x10, "SMemorySeeker size must be 0x10");

struct SEventDataElementMessage : public SMemorySeeker {
    SEventDataElementMessage(const SEventDataElementMessage& rOther);
    SEventDataElementMessage(const uint8_t* pData);

    const char* GetText() const;
    int GetTextOffset() const;
    int GetSpeaker() const;
    int GetFace() const;
    int GetPosition() const;
};
static_assert(sizeof(SEventDataElementMessage) == 0x10, "SEventDataElementMessage size must be 0x10");

struct SEventDataElementMessageTable : public SMemorySeeker {
    SEventDataElementMessageTable(const uint8_t* pData);

    SEventDataElementMessage GetElement(int nIdx) const;
    uint32_t GetElementOffset(int nIdx) const;
};
static_assert(sizeof(SEventDataElementMessageTable) == 0x10, "SEventDataElementMessageTable size must be 0x10");

struct SEventUpdateData : public SMemorySeeker {
    SEventUpdateData(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    BOOL Execute() const;

    BOOL ExecItemGive() const;
    BOOL ExecShipCreate() const;
    BOOL ExecCounter() const;
    BOOL ExecItemDiscover() const;
    BOOL ExecEventFlag() const;
    BOOL ExecPersonPost() const;
    BOOL ExecFleet() const;
    BOOL ExecForce() const;
    BOOL ExecAdvanceDays() const;
    BOOL ExecPerson() const;
    BOOL ExecSupply() const;
    BOOL ExecScheme() const;
    BOOL ExecTown() const;

    int GetKind() const;
    int GetEventFlagId() const;
    BOOL GetEventFlagVal() const;
    int GetDiscoverItemId() const;
    BOOL GetDiscoverFlag() const;
    int GetGiveItemId() const;
    int GetGiveItemFlag() const;
    int GetShipSlot() const;
    int GetShipTypeOffset() const;
    int GetShipTownId() const;
    int GetPostPersonId() const;
    int GetPostSlot() const;
    BOOL GetPostRecruitFlag() const;
    int GetFleetTargetKind() const;
    int GetFleetTargetId() const;
    int GetFleetSubOp() const;
    int GetFleetDelta() const;
    int GetFleetOrderType() const;
    int GetFleetOrderTown() const;
    int GetFleetFlagBit() const;
    BOOL GetFleetFlagVal() const;
    int GetFleetShipSlot() const;
    int GetFleetShipTypeOffset() const;
    int GetForceId() const;
    int GetForceSubOp() const;
    int GetForceMoneyVal() const;
    int GetForceMoneyMantissa() const;
    int GetForceMoneyExp() const;
    int GetForceTargetId() const;
    int GetForceRelKind() const;
    int GetForcePactTarget() const;
    int GetForceAttitudeDelta() const;
    int GetForcePolicyVal() const;
    int GetForceSeaArea() const;
    int GetForcePowerDeltaRaw() const;
    int GetForcePowerDelta() const;
    int GetAdvanceDays() const;
    int GetPersonId() const;
    int GetPersonSubOp() const;
    int GetPersonParamVal() const;
    int GetPersonExpVal() const;
    int GetSupplySubOp() const;
    int GetSupplyGoodsId() const;
    int GetSupplyDelta() const;
    int GetSchemeKind() const;
    int GetSchemeActorForce() const;
    int GetSchemeTargetForce() const;
    int GetSchemeDays() const;
    int GetSchemeTargetForce2() const;
    int GetSchemeTown() const;
    int GetTownId() const;
    int GetTownSubOp() const;
    int GetTownShareForce() const;
    int GetTownShareDelta() const;
    int GetTownFashionGoods() const;
    int GetTownFashionProgress() const;
    int GetTownFacilityId() const;
    BOOL GetTownFacilityFlag() const;
    int GetTownShopItemId() const;
    BOOL GetTownExistsFlag() const;
    int GetTownStateScope() const;
    int GetTownStateCond() const;
    int GetTownStateNew() const;
    int GetTownStateCulture() const;
    int GetTownStateSeaArea() const;
    int GetCounterSlot() const;
    BOOL IsCounterSetToday() const;
    BOOL IsCounterSetVal() const;
    int GetCounterDelta() const;
};
static_assert(sizeof(SEventUpdateData) == 0x10, "SEventUpdateData size must be 0x10");

class CFleet;
struct SEventReferenceData : public SMemorySeeker {
    SEventReferenceData(const uint8_t* pData);
    virtual size_t GetUnitSize() const;

    int Evaluate() const;

    int EvalCounter() const;
    int EvalItemDiscover() const;
    int EvalEventFlag() const;
    int EvalItemOwned() const;
    int EvalShipSlot() const;
    int EvalPersonPost() const;
    int EvalFleet() const;
    int EvalForce() const;
    int EvalPerson() const;
    int EvalSupply() const;
    int EvalRandom() const;
    int EvalGuild() const;
    int EvalScheme() const;
    int EvalDate() const;
    int EvalTown() const;
    int EvalFleetLocation(CFleet* pFleet) const;

    int GetKind() const;
    int GetRandomThreshold() const;
    int GetEventFlagId() const;
    int GetDiscoverItemId() const;
    int GetOwnedItemId() const;
    int GetShipSlotIndex() const;
    int GetShipTargetVal() const;
    int GetPostPersonId() const;
    int GetPostType() const;
    int GetFleetTargetKind() const;
    int GetFleetTargetId() const;
    int GetFleetSubOp() const;
    int GetFleetLocType() const;
    int GetFleetLocTown() const;
    int GetFleetLocCulture() const;
    int GetFleetLocSeaArea() const;
    int GetFleetFatigueVal() const;
    int GetFleetOrderVal() const;
    int GetFleetFlagBit() const;
    int GetForceId() const;
    int GetForceSubOp() const;
    int GetForceMoneyVal() const;
    int GetForceMoneyMantissa() const;
    int GetForceMoneyExp() const;
    int GetForceTargetId() const;
    int GetForceRelKind() const;
    int GetForcePactTarget() const;
    int GetForceAttitudeVal() const;
    int GetForcePowerSubOp() const;
    int GetForcePowerCulture() const;
    int GetForcePowerSeaArea() const;
    int GetForcePowerRaw() const;
    int GetForcePowerVal() const;
    int GetForcePolicyVal() const;
    int GetPersonId() const;
    int GetPersonSubOp() const;
    int GetPersonParamVal() const;
    int GetPersonSkillVal() const;
    int GetSupplySubOp() const;
    int GetSupplyGoodsId() const;
    int GetSupplyVal() const;
    int GetGuildId() const;
    int GetSchemeKind() const;
    int GetSchemeActorForce() const;
    int GetSchemeTargetForce() const;
    int GetSchemeTargetForce2() const;
    int GetSchemeTown() const;
    int GetDateYear() const;
    int GetDateMonth() const;
    int GetDateDay() const;
    int GetDateTick() const;
    int GetTownId() const;
    int GetTownSubOp() const;
    int GetTownShareForce() const;
    int GetTownShareVal() const;
    int GetTownFashionGoods() const;
    int GetTownFashionVal() const;
    int GetTownStateVal() const;
    int GetCounterSlot() const;
    int IsCounterRelative() const;
    uint16_t GetCounterVal() const;
};
static_assert(sizeof(SEventReferenceData) == 0x10, "SEventReferenceData size must be 0x10");

enum EScriptJump {
    SCRIPTJUMP_ZERO = 0,
};

enum EScriptBranch {
    SCRIPTBRANCH_ZERO = 0,
};

enum EScriptAction {
    SCRIPTACTION_END  = 0,
    SCRIPTACTION_JUMP = 1,
    SCRIPTACTION_BRANCH = 2,
    SCRIPTACTION_NEXT = 3,
};

struct SScriptResult {
    SScriptResult(EScriptJump eJump);
    SScriptResult(EScriptBranch eBranch);
    SScriptResult(EScriptAction eAction);

    int32_t m_eAction; // +0x00
    int32_t m_nParam;  // +0x04
};
static_assert(sizeof(SScriptResult) == 0x08, "SScriptResult size must be 0x08");

struct SEventScript : public SMemorySeeker {
    SEventScript(const SEventScript& rOther);
    SEventScript(const uint8_t* pData);

    SScriptResult Execute(int* pnStep, int nBranchResult) const;
    SScriptResult ExecControl(int* pnStep, int nBranchResult) const;
    SScriptResult ExecMenu(int* pnStep) const;
    SScriptResult ExecCheck(int* pnStep) const;
    SScriptResult ExecDisplay(int* pnStep) const;
    SScriptResult ExecSound(int* pnStep) const;
    SScriptResult ExecGame(int* pnStep) const;
    SScriptResult ExecUpdate(int* pnStep) const;

    // Instruction header accessors
    int GetOpGroup() const;
    int GetOpSub() const;

    // Control / flow accessors
    int IsJumpBranch() const;
    int GetJumpTarget() const;
    int GetSkipOffset() const;
    int GetWaitTime() const;

    // Menu accessors
    const char* GetMenuInlineText(int nIdx) const;
    uint32_t GetMenuEntryVal(int nIdx) const;
    BOOL IsMenuEntryRef(int nIdx) const;

    // Check / update accessors
    int GetCheckRefId() const;
    int GetUpdateRefId() const;
    const uint8_t* GetInlineCheckData() const;
    const uint8_t* GetInlineUpdateData() const;
    int GetEventId() const;

    // Display / message / still / fade / stripe accessors
    int GetMessageId() const;
    const uint8_t* GetInlineMessageText() const;
    int GetInlineMessagePos() const;
    int GetInlineMessageSpeaker() const;
    int GetInlineMessageFace() const;

    int GetCharaMsgPos() const;
    int GetCharaMsgSlot() const;
    const char* GetCharaMsgText(int nType) const;
    uint32_t GetCharaMsgEntryVal(int nType) const;
    BOOL IsCharaMsgEntryRef(int nType) const;

    int GetUnkDisplayArg1() const;
    int GetUnkDisplayArg2() const;

    int IsFadeIn() const;
    int GetFadeSpeed() const;

    int GetBgColorR() const;
    int GetBgColorG() const;
    int GetBgColorB() const;
    int GetBgDisp0() const;
    int GetBgDisp1() const;
    int GetBgDisp2() const;
    int GetBgFlag() const;

    int GetBackDisp0() const;
    int GetBackDisp1() const;
    int GetBackDisp2() const;
    int GetBackKind() const;
    int GetBackTownId() const;
    int GetBackMapPointId() const;
    int GetBackVillageId() const;
    int GetBackSeaAreaId() const;

    int GetClearDisp0() const;
    int GetClearDisp1() const;
    int GetClearDisp2() const;

    int IsStillTypeA() const;
    int GetStillDisp0() const;
    int GetStillDisp1() const;
    int GetStillDisp2() const;
    int GetStillParamA() const;
    int GetStillParam0() const;
    int GetStillParam1() const;
    int GetStillParam2() const;
    int GetStillParam3() const;

    int GetRemoveStillId() const;

    int GetStripe0() const;
    int GetStripe1() const;
    int GetStripe2() const;
    int GetStripe3() const;
    int GetStripe4() const;

    int GetTownInfoOp() const;

    // Sound accessors
    int GetBgmStopFade() const;
    int GetBgmId() const;
    int GetSeStopId() const;
    int GetSePlayId() const;

    // Game / scene / minigame accessors
    int GetMinigameKind() const;
    int IsTownMapPointSpecified() const;
    int GetTownMapPoint() const;
    int GetMoveTownId() const;
    int GetMovePersonId() const;
    int GetGameEndMode() const;
    int GetSpecialFleetParam() const;
};
static_assert(sizeof(SEventScript) == 0x10, "SEventScript size must be 0x10");

struct SMenuOption;

class CMenuData {
public:
    CMenuData(const SMenuOption* pOption);

    virtual int GetCount() = 0;
    virtual const char* GetText(int nIdx) = 0;
    virtual BOOL IsVisible(int nIdx);
    virtual BOOL IsEnabled(int nIdx);
    virtual int GetCancelIndex();
    virtual BOOL IsCancelIndex(int nIdx);
    virtual POINT GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize);
    virtual BOOL OnCancel(const POINT* pPos, int* pnResult);
    virtual BOOL IsCenterText();
    virtual BOOL HasDimBackground();
    virtual SIZE GetMinButtonSize();
    virtual BOOL UseSubButton();

    const SMenuOption* m_pOption; // +0x08
};
static_assert(sizeof(CMenuData) == 0x10, "CMenuData size must be 0x10");

class CScriptMenuData : public CMenuData {
public:
    CScriptMenuData(const SEventScript& rScript);

    virtual int GetCount();
    virtual const char* GetText(int nIdx);
    virtual int GetCancelIndex();

    SEventScript m_sScript; // +0x10
};
static_assert(sizeof(CScriptMenuData) == 0x20, "CScriptMenuData size must be 0x20");

uint32_t GetWordBit(const uint32_t& rVal, int nBit);
uint32_t GetWordBits(const uint32_t& rVal, int nStart, int nEnd);
int AlignEven(int nVal);
