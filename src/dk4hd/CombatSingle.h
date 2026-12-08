#pragma once

#include "View.h"

class CCombatSingleScreen;
class CCharacter;
class CPerson;

struct SSingleEvent;
struct SSingleMove;

class CCombatSingle : public CView {
public:
    CCombatSingle();
    virtual ~CCombatSingle();
    virtual void Release();

    void PlayAction(const SSingleEvent* pEvents, const SSingleMove* pMovePlayer, const SSingleMove* pMoveEnemy, int nFrames, int nAct, int nMesID);
    void PlaySpecialAttack(int nAct);
    int DecideTurnResult();
    BOOL Run(int nPlayerID, int nEnemyID);
    BOOL Init(int nPlayerID, int nEnemyID);
    void CalcDamage(int nAct);
    void CheckInjury(int nAct);
    void BattleLoop();
    BOOL ApplyDamage(int nAct);
    void PlayFinish();
    BOOL CheckCounter(int* pbPlyrWin);
    void StepWalk(int nAct);
    void PlayIntro();

    CCombatSingleScreen* m_pScreen;        // +0x80
    int32_t              m_nPlayerCounter; // +0x88
    int32_t              m_nEnemyCounter;  // +0x8C
    int32_t              m_nDamage;        // +0x90
    int32_t              m_bPlayerSpecial; // +0x94
    int32_t              m_bEnemySpecial;  // +0x98
    int32_t              m_pad9C;          // +0x9C
    CCharacter*          m_pPlayerChara;   // +0xA0
    CCharacter*          m_pEnemyChara;    // +0xA8
    int32_t              m_nEnemyCharaID;  // +0xB0
    int32_t              m_padB4;          // +0xB4
    CPerson*             m_pPlayerPerson;  // +0xB8
    CPerson*             m_pEnemyPerson;   // +0xC0
};
static_assert(sizeof(CCombatSingle) == 0xC8, "CCombatSingle size");

BOOL RunCombatSingle(int nPlayerID, int nEnemyID);
