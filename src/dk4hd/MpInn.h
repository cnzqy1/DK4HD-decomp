#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Town.h"

class CTownScene;
class CBattleResult;
class CForceFailure;

class CInn {
public:
    CInn();                                                       // 0x14015eae0
    virtual ~CInn();                                              // 0x14015eb10

    void Enter(CTownScene* pTownScene, int* pbHeardRumor);        // 0x1401602e0

private:
    const char* FormatResultMonth(CBattleResult* pResult, int nCurMonth); // 0x14015edb0
    uint32_t ReportSeaBattleRumor(ESeaArea eSeaArea);             // 0x14015efa0
    uint32_t ReportTownAttackRumor(ESeaArea eSeaArea);            // 0x14015f330
    void ReportForceFailure(CForceFailure* pFailure);             // 0x14015f6c0
    void CheckMorningRumor();                                     // 0x14015f860
    uint32_t ReportUnknownForceRumor(ESeaArea eSeaArea);          // 0x14015fa30
    uint32_t ReportTownCaptureRumor(ESeaArea eSeaArea);           // 0x14015fd60
    void StayOneDay();                                            // 0x140160470
    void RecoverFleetTired(int bSingleDay);                       // 0x140160590
    void RecoverCompanions(int bSingleDay);                       // 0x140160660
    void ExecuteStayDay(int bSingleDay);                          // 0x140160b50
    void StayMultiDays();                                         // 0x140160be0

public:
    CTownScene* m_pTownScene; // +0x08
};
static_assert(sizeof(CInn) == 0x10, "CInn size must be 0x10");
static_assert(offsetof(CInn, m_pTownScene) == 0x08, "CInn::m_pTownScene offset");
