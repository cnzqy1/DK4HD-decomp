#pragma once

#include <stdint.h>
#include "Town.h"

class CTownScene;
class CPerson;
class CForce;
class CScheme;

enum EItem {
    ITEM_MIN     = 0,
    NUM_ITEM     = 0xE7,
    INVALID_ITEM = 0xE8,
};

enum ERequest {
    REQUEST_MIN     = 0,
    NUM_REQUEST     = 0x46,
    REQUEST_CURRENT = 0x45,
};

class CGuild {
public:
    CGuild();
    virtual ~CGuild();

    void Enter(CTownScene* pTownScene);

private:
    void BuyItem();
    void CancelRequest();
    int HasDeclareWarTarget();
    void CheckRequest();
    void CreateRequests();
    void RemoveDeliverItem(EItem* paeItem, int* pnCount);
    int CleanupOwnedItemBuyRequests();
    int ExecIntimidateScheme(CScheme* pScheme, CForce* pTargetForce, CPerson* pMate);
    int ExecConcludeTreatyScheme(CScheme* pScheme, CForce* pTargetForce, CPerson* pMate);
    int GetSchemeTargetForces(int nKind, EForce* paeOut);
    void SendDocument();
    void ExecDocumentScheme(CScheme* pScheme, int nKind);
    int ShowMainMenu(int* pnSelected);
    int ShowDocumentMenu();
    void TakeRequest();
    void SellItem();
    void UpdateRequestList();

    CTownScene* m_pTownScene;   // +0x08
    ERequest    m_aeRequest[3]; // +0x10
    int         m_nRequestCount;// +0x1C
};
static_assert(sizeof(CGuild) == 0x20, "CGuild size");
