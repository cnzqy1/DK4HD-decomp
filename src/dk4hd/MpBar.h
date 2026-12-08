#pragma once

#include <stdint.h>
#include "Town.h"

class CTownScene;
class CPerson;
class CForce;
class CScheme;
class CItem;

enum ESchemeKind {
    SCHEMEKIND_GOODWILL = 0,
};

class CBar {
public:
    CBar();
    virtual ~CBar();

    void Enter(CTownScene* pTownScene);

private:
    int TalkOtherTownFashion(CPerson* pPerson);
    int TalkFleetInfo(CPerson* pPerson);
    int TalkItemHint(CPerson* pPerson);
    int TalkTownFashion(CPerson* pPerson);

    int ExecBribeScheme(CScheme* pScheme, CForce* pTargetForce, ETown eTown);
    int ExecLureScheme(CScheme* pScheme, CForce* pTargetForce, ETown eTown);
    int ExecForgeDocScheme(CScheme* pScheme, CForce* pTargetForce);
    int ExecRumorScheme(CScheme* pScheme, CForce* pTargetForce, ETown eTown);

    void HaveDrink();
    void TreatDrinks();
    void HireSailors();
    void PlanScheme();

    int TellForceInfo();
    void CheckDiscoverableItem();
    int TellUndiscoveredTown();
    void TalkRandomBarmaid(CPerson* pPerson);

    int TellBonusItem(ETown eTown);
    int TellPirateFleet(ETown eTown);
    void TellVillageCoord(ETown eTown);
    int TellEnemyFleet();
    int TellActiveFleet(ETown eTown);
    int TellTownState(ETown eTown);

    void TalkBarmaidStage1(ETown eTown, CPerson* pBarmaid);
    int SelectSchemeTargetAndExec(CScheme* pScheme, ESchemeKind eKind);

    void TalkBarmaidFirstMeet(ETown eTown, CPerson* pBarmaid);
    int TalkBarmaidHint(ETown eTown, CPerson* pBarmaid, CItem* pItem);
    void GiveBarmaidItem(ETown eTown, CPerson* pBarmaid, CItem* pItem);
    void TalkBarmaidByHero(CPerson* pBarmaid);
    void TalkBarmaidByTown(ETown eTown, CPerson* pBarmaid);

    int ShowMainMenu(int* pnSelected);
    int ShowSchemeMenu();
    void TalkBarmaidStage2(ETown eTown, CPerson* pBarmaid);

    CTownScene* m_pTownScene;     // +0x08
    int         m_bHighClass;     // +0x10
    int         m_bTreatedDrinks; // +0x14
    int         m_nTalkGuard;     // +0x18
};
static_assert(sizeof(CBar) == 0x20, "CBar size");
