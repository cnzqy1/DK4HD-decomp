#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "Scheme.h"
int MaxInt(int a, int b);  // 0x14008d870 (inline, MenuBase.cpp)

enum ESkill : int;
enum ECabinKind : int;
enum EInfoLevel : int;
enum ESeaArea : int;
enum EForceKind : int;
enum EForceRelation : int;
enum ETownDevelop : int;
enum EPost : int;

class CPerson : public CObject {
public:
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual const char* GetFullName() const; // +0x48

    void AddMentalExp(uint32_t nExp, int nFlag);
    int GetSkill(ESkill eAbility) const;
    int GetSkillWithCabin(ESkill eAbility, ECabinKind eCabin) const;
    void SetInfoLevel(EInfoLevel nLevel, int nFlag);
};

// FUNCTION: DK4HD 0x140204c40
static EForce ForceFromByte(const uint8_t& r) {
    return (EForce)r;
}

// FUNCTION: DK4HD 0x140204c60
static uint8_t ForceToByte(const EForce& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140204c80
int ForceKindFromByte(const uint8_t& r) {  // external: emitted though unreferenced, as in the original
    return r;
}


class CForce : public CObject {
public:
    void SubMoney(uint32_t dwAmount);
    void AddAttitude(EForce eForce, int nDelta);
    void ReturnWarFleetsToHome();
    EForceKind GetKind() const; // 0x1400f2c00 (Fleet.cpp)
    EForce GetPolicyTarget() const;
    EForce GetPactTarget() const;
    ESeaArea GetHomeSeaArea() const;
    int GetAttitude(EForce eForce) const;
    EForceRelation GetRelation(EForce eForce) const;
    uint32_t GetMoney() const;
    EForce GetID() const;
    int GetSeaPower(ESeaArea eSeaArea) const;
    int GetTotalSeaPower() const;
    CPerson* GetLeader() const;
    EForce GetOverlord() const;
    int IsKnown() const;
    int IsPlayerForce() const;
    int IsProtagonistWorld0Force() const;
    void SetRelation(EForce eForce, EForceRelation eRelation, EForce eTarget);
    void SetOverlord(EForce eForce);

    uint8_t m_pad08;
    uint8_t m_byKind;
};

class CTown : public CObject {
public:
    uint32_t CanAddShare(EForce eForce) const;
    uint32_t ChangeShare(EForce eForce, int nDelta, int nArg4, int nArg5);
    ETown GetID() const;
    void* GetGuildPerson(int nArg) const;
    void* GetWaitress() const;
    int GetDevelop(ETownDevelop nIdx) const;
    void* GetFacilityPerson(int nFacility) const;
    int GetShare(EForce eForce) const;
};

class CFleet {
};

class CPlayerFleetData {
public:
    CPerson* GetPostPersonPtr(EPost nRole);
};


struct SCalendar {
public:
    uint8_t  m_pad00[0x18];
    uint32_t m_dwTotalTicks;
};

class CWorldData {
public:
    int GetTime() const;
    uint8_t  m_pad00[0x18];
    uint32_t m_dwNextWeatherTime;
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 (CombatCrew.cpp)
};

class CDk4Game {
public:
    int GetScenario() const;
};

class CMobileShipElement {
public:
    int HasFixedTargetFleet() const;
};

class CSound {
public:
    void PlaySe(int nId, int nArg2, int nArg3, float fArg4);
};

class CSaveDataFile {
public:
    uint64_t ReadByte(uint8_t* pVal, DWORD dwVersion);
    uint64_t WriteByte(const uint8_t* pVal, DWORD dwVersion);
    template <typename T> BOOL Read(T* pVal, DWORD dwVersion);
    template <typename T> BOOL Write(const T* pVal, DWORD dwVersion);
};

extern CDk4Game g_Dk4Game;
extern CSound g_Sound;

extern CPerson* GetPerson(int ePerson);
extern CForce* GetForce(int eForce);
extern CTown* GetTownByID(int eTown);
extern CFleet* GetFleet(int eFleet);
extern CPerson* GetPlayerPersonLocal();
extern int GetPlayerForceIdHelper();
extern CFleetElement* GetFleetElement();
extern CMobileShipElement* GetMobileShipElement();
extern CSchemeElement* GetSchemeElement();
extern CWorldData* GetWorldData();

extern int GetMaxInt(int a, int b);
extern int DeckMinInt(int a, int b);
extern uint32_t MaxUint32(uint32_t a, uint32_t b);
extern int GetCrtRandMod(int nMax);
extern void ShowNarrationMessageId(int nMsgId, ...);
extern void ShowPersonMessageTable(CPerson* pPerson, const int* panMsgId, ...);
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);
extern char* LongToString(int nVal);
extern int IsScenarioHomeTown(ETown eTown, int nScenario);
extern int fn_1400f27d0(void* pElem, int eForce, void* paeFleet);
extern void fn_1400ed120(void* pFleet, int nOrder, int eTown);

// GLOBAL: DK4HD 0x140689990
static const char* g_apszSchemeKindName[NUM_SCHEMEKIND] = {
    "\x90""e\x91P",
    "\x8b\xa6\x92\xe8\x92\xf7\x8c\x8b",
    "\x8b\xa6\x92\xe8\x94j\x96\xf1",
    "\x92\xe2\x90\xed",
    "\x90\xe9\x90\xed\x95z\x8d\x90",
    "\x88\xd0\x88\xb3",
    "\x8a\xcd\x91\xe0\x97U\x93\xb1",
    "\x8bU\x95\xb6\x8f\x91\x8d\xec\x90\xac",
    "\x88\xab\x82\xa2\x89\\",
    "\x94\x83\x8e\xfb",
};

static const int s_anGoodwillGreet[9] = { 2754, 2755, 2756, 2757, -1, -1, -1, -1, -1 };
static const int s_anGoodwillReject[9] = { 2758, 2759, 2760, 2761, -1, -1, -1, -1, -1 };
static const int s_anGoodwillAccept[9] = { 2762, 2763, 2764, 2765, -1, -1, -1, -1, -1 };
static const int s_anAllianceGreet[9] = { 2766, 2767, 2768, 2769, -1, -1, -1, -1, -1 };
static const int s_anAllianceAccept[9] = { 2770, 2771, 2772, 2773, 2774, -1, -1, -1, -1 };
static const int s_anAllianceReject[9] = { 2775, 2776, 2777, 2778, -1, -1, -1, -1, -1 };
static const int s_anBreakAlliance[9] = { 2779, 2780, 2781, 2782, -1, 2783, -1, -1, -1 };
static const int s_anCeasefireGreet[9] = { 2784, 2785, 2786, 2787, -1, -1, -1, -1, -1 };
static const int s_anCeasefireAccept[9] = { 2788, -1, 2789, 2790, 2791, -1, -1, -1, -1 };
static const int s_anCeasefireReject[9] = { 2792, -1, 2793, 2794, 2795, -1, -1, -1, -1 };
static const int s_anDeclareWar[9] = { 2796, -1, 2797, 2798, 2799, -1, -1, -1, -1 };
static const int s_anIntimidateGreet[9] = { 2800, 2801, 2802, 2803, -1, -1, -1, -1, -1 };
static const int s_anIntimidateAccept[9] = { 2804, 2805, 2806, 2807, 2808, -1, -1, -1, -1 };
static const int s_anIntimidateReject[9] = { 2809, 2810, 2811, 2812, -1, -1, -1, -1, -1 };
static const int s_anLureFleetGreetA[9] = { 2813, 2814, 2815, 2816, -1, -1, -1, -1, -1 };
static const int s_anLureFleetGreetB[9] = { 2817, 2818, -1, 2819, -1, -1, -1, -1, -1 };
static const int s_anLureFleetSuccess[9] = { 2820, 2821, 2822, 2823, -1, -1, -1, -1, -1 };
static const int s_anLureFleetFail[9] = { 2824, -1, 2825, 2826, -1, -1, -1, -1, -1 };
static const int s_anForgeDocGreet[9] = { 2827, -1, 2828, 2829, -1, -1, -1, -1, -1 };
static const int s_anForgeDocSuccess[9] = { 2830, -1, 2831, 2832, 2833, -1, -1, -1, -1 };
static const int s_anForgeDocFail[9] = { 2834, 2835, 2836, 2837, 2838, -1, -1, -1, -1 };
static const int s_anPreventRumor[9] = { 2849, 2850, 2851, 2852, 2853, 2854, 2855, 2856, 2857 };

// FUNCTION: DK4HD 0x1402056e0
static EPerson PersonFromByte(const uint8_t& r) {
    return (EPerson)r;
}

// FUNCTION: DK4HD 0x140205700
static uint8_t PersonToByte(const EPerson& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x1402059d0
static ESchemeKind SchemeKindFromByte(const uint8_t& r) {
    return (ESchemeKind)r;
}

// FUNCTION: DK4HD 0x1402059f0
static uint8_t SchemeKindToByte(const ESchemeKind& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140205a10
static ETown TownFromByte(const uint8_t& r) {
    return (ETown)r;
}

// FUNCTION: DK4HD 0x140205a30
static uint8_t TownToByte(const ETown& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140205120
static EScheme& operator++(EScheme& e) {
    e = (EScheme)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140204f20
static CPlayerFleetData* GetPlayerDeck() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140201020
int CScheme::Create(ESchemeKind eKind, EForce eActorForce, EPerson eActorPerson,
                    EForce eTargetForce, int nDays, ETown eTown, EForce eTargetForce2) {
    m_byKind = SchemeKindToByte(eKind);
    m_byActorForce = ForceToByte(eActorForce);
    m_byActorPerson = PersonToByte(eActorPerson);
    m_byTargetForce = ForceToByte(eTargetForce);
    m_byTown = TownToByte(eTown);
    m_byTargetForce2 = ForceToByte(eTargetForce2);
    m_dwDueTime = (uint32_t)((const CWorldData*)GetWorldData())->GetTime() + nDays * 48;
    return (0 <= m_byKind && m_byKind < NUM_SCHEMEKIND);
}

// FUNCTION: DK4HD 0x140201150
void CScheme::Execute() {
    switch (GetKind()) {
    case SCHEMEKIND_GOODWILL:
        ExecuteGoodwill();
        break;
    case SCHEMEKIND_MAKE_ALLIANCE:
        ExecuteMakeAlliance();
        break;
    case SCHEMEKIND_BREAK_ALLIANCE:
        ExecuteBreakAlliance();
        break;
    case SCHEMEKIND_CEASEFIRE:
        ExecuteCeasefire();
        break;
    case SCHEMEKIND_DECLARE_WAR:
        ExecuteDeclareWar();
        break;
    case SCHEMEKIND_INTIMIDATE:
        ExecuteIntimidate();
        break;
    case SCHEMEKIND_LURE_FLEET:
        ExecuteLureFleet();
        break;
    case SCHEMEKIND_FORGE_DOCUMENT:
        ExecuteForgeDocument();
        break;
    case SCHEMEKIND_SPREAD_RUMOR:
        ExecuteSpreadRumor();
        break;
    case SCHEMEKIND_BUY_SHARE:
        ExecuteBuyShare();
        break;
    }

    if (!IsCovertScheme(GetKind()) && GetTargetForce() == (EForce)GetPlayerForceIdHelper()) {
        CPerson* pLeader = GetForce(GetActorForce())->GetLeader();
        if (pLeader != 0) {
            pLeader->SetInfoLevel((EInfoLevel)1, 1);
        }
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x140201320
void CScheme::ExecuteBreakAlliance() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    if (pTargetForce->GetRelation(pActorForce->GetID()) == 1) {
        if (pActorForce->IsPlayerForce()) {
            ShowNarrationMessageId(373, pTargetForce->GetName());
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anBreakAlliance, GetPlayerPersonLocal()->GetFullName());
        } else if (pTargetForce->IsPlayerForce()) {
            g_Sound.PlaySe(0, 2, 1, 0.0f);
            ShowNarrationMessageId(375, pActorForce->GetName());
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            ShowNarrationMessageId(381, pActorForce->GetName());
        } else if (pActorForce->IsKnown() > 0 && pTargetForce->IsKnown() > 0) {
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            ShowNarrationMessageId(380, pActorForce->GetName(), pTargetForce->GetName());
        }

        pTargetForce->AddAttitude(pActorForce->GetID(), GetCrtRandMod(10) - 6);
        pTargetForce->SetRelation(pActorForce->GetID(), (EForceRelation)(0), INVALID_FORCE);
        pActorPerson->AddMentalExp(50, 1);
    }
}

// FUNCTION: DK4HD 0x140201650
void CScheme::ExecuteBuyShare() {
    if (IsScenarioHomeTown(GetTown(), g_Dk4Game.GetScenario()) && GetActorForce() != (EForce)GetPlayerForceIdHelper()) {
        return;
    }

    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    CTown* pTown = ::GetTownByID(GetTown());
    CPerson* pGuildMaster = (CPerson*)pTown->GetGuildPerson(1);
    int nTargetShare = pTown->GetShare(pTargetForce->GetID());
    if (nTargetShare > 0) {
        if (pActorForce->IsPlayerForce()) {
            ShowNarrationMessageId(401, pTown->GetName(), pTargetForce->GetName());
        }

        int nTargetAbility = 0;
        if (pTargetForce->GetLeader() != 0) {
            nTargetAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
        }

        int bSuccess = (GetCrtRandMod(120) + 50 < pActorPerson->GetSkill((ESkill)8) - nTargetAbility / 2);
        if (bSuccess) {
            uint32_t dwCost = MaxInt(1, pTown->GetDevelop((ETownDevelop)0) + pTown->GetDevelop((ETownDevelop)1));
            int nShare = GetCrtRandMod(5) + 1;
            int bFullOrOwn = (nTargetShare <= nShare || pTown->CanAddShare(pActorForce->GetID()));
            if (!bFullOrOwn) {
                dwCost = MaxUint32(1, dwCost / 2);
            }

            if (pActorForce->IsPlayerForce()) {
                if (!bFullOrOwn) {
                    ShowPersonMessageId(pGuildMaster, 2844, LongToString(dwCost), pTargetForce->GetName());
                } else {
                    ShowPersonMessageId(pGuildMaster, 2845, LongToString(dwCost));
                }
            }

            int bBuy = 0;
            if (dwCost <= pActorForce->GetMoney()) {
                if (pActorForce->IsPlayerForce()) {
                    bBuy = ShowYesNoNarrationId(402);
                } else {
                    bBuy = 1;
                }
            }

            if (bBuy) {
                if (pActorForce->IsPlayerForce()) {
                    ShowPersonMessageId(pGuildMaster, 2847);
                }

                char szDstForceName[19];
                lstrcpyA(szDstForceName, pTargetForce->GetName());
                int nPrevShare = pTown->GetShare(pActorForce->GetID());
                ((CForce*)pActorForce)->SubMoney(dwCost);
                pTown->ChangeShare(pTargetForce->GetID(), -nShare, 0, 1);
                pTargetForce->AddAttitude(pActorForce->GetID(), -nShare);
                pTown->ChangeShare(pActorForce->GetID(), nShare, 0, 0);
                int nAfterShare = pTown->GetShare(pActorForce->GetID());

                if (pActorForce->IsPlayerForce()) {
                    g_Sound.PlaySe(1, 2, 1, 0.0f);
                    if (nPrevShare < nAfterShare) {
                        ShowNarrationMessageId(403, szDstForceName);
                    } else {
                        ShowNarrationMessageId(404, szDstForceName);
                    }
                } else if (pTargetForce->IsPlayerForce()) {
                    g_Sound.PlaySe(2, 2, 1, 0.0f);
                    ShowNarrationMessageId(405, pTown->GetName(), pActorForce->GetName());
                }
            } else if (pActorForce->IsPlayerForce()) {
                ShowPersonMessageId(pGuildMaster, 2846);
            }
        } else if (pActorForce->IsPlayerForce()) {
            ShowPersonMessageId(pGuildMaster, 2848);
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            ShowNarrationMessageId(406);
        }

        pActorPerson->AddMentalExp(70, 1);
        if (pTargetForce->GetLeader() != 0) {
            pTargetForce->GetLeader()->AddMentalExp(70, 1);
        }
        if (pTargetForce->IsPlayerForce()) {
            CPerson* pStaff = GetPlayerDeck()->GetPostPersonPtr((EPost)2);
            if (pStaff != 0) {
                pStaff->AddMentalExp(70, 1);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140201ee0
void CScheme::ExecuteCeasefire() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    if (pTargetForce->GetRelation(pActorForce->GetID()) == 2) {
        int bAccept = 0;
        if (pTargetForce->IsPlayerForce()) {
            g_Sound.PlaySe(0, 2, 1, 0.0f);
            ShowNarrationMessageId(375, pActorForce->GetName());
            bAccept = ShowYesNoNarrationId(382, pActorForce->GetName());
            if (bAccept) {
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                ShowNarrationMessageId(383, pActorForce->GetName(), pTargetForce->GetName());
            } else {
                g_Sound.PlaySe(2, 2, 1, 0.0f);
                ShowNarrationMessageId(378);
            }
        } else {
            int nTargetPower = MaxInt(1, pTargetForce->GetTotalSeaPower());
            if (nTargetPower > 0) {
                int nPenalty = (pTargetForce->GetPolicyTarget() == pActorForce->GetPolicyTarget()) ? 0 : 100;
                int nBonus = pTargetForce->IsProtagonistWorld0Force() ? 50 : 0;
                bAccept = (GetCrtRandMod(200) + nPenalty <
                           pActorForce->GetTotalSeaPower() * 20 / nTargetPower +
                           pActorPerson->GetSkill((ESkill)7) / 5 +
                           pTargetForce->GetAttitude(pActorForce->GetID()) +
                           nBonus);
            } else {
                bAccept = 1;
            }

            if (pActorForce->IsPlayerForce()) {
                ShowNarrationMessageId(373, pTargetForce->GetName());
                ShowPersonMessageTable(pTargetForce->GetLeader(), s_anCeasefireGreet);
                if (bAccept) {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anCeasefireAccept);
                    g_Sound.PlaySe(1, 2, 1, 0.0f);
                    ShowNarrationMessageId(384, pTargetForce->GetName());
                } else {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anCeasefireReject);
                    g_Sound.PlaySe(2, 2, 1, 0.0f);
                    ShowNarrationMessageId(385, pTargetForce->GetName());
                }
            } else if (bAccept && pActorForce->IsKnown() > 0 && pTargetForce->IsKnown() > 0) {
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                ShowNarrationMessageId(383, pActorForce->GetName(), pTargetForce->GetName());
            }
        }

        if (bAccept) {
            pTargetForce->AddAttitude(pActorForce->GetID(), GetCrtRandMod(10) + 16);
            pTargetForce->SetRelation(pActorForce->GetID(), (EForceRelation)(0), INVALID_FORCE);
            if (pTargetForce->IsPlayerForce()) {
                pActorForce->ReturnWarFleetsToHome();
            }
        } else {
            pTargetForce->AddAttitude(pActorForce->GetID(), -1 - GetCrtRandMod(3));
        }

        if (pTargetForce->IsPlayerForce()) {
            GetPlayerPersonLocal()->AddMentalExp(150, 1);
        }
        pActorPerson->AddMentalExp(100, 1);
    }
}

// FUNCTION: DK4HD 0x1402025c0
void CScheme::ExecuteDeclareWar() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    if (pTargetForce->GetRelation(pActorForce->GetID()) != 2) {
        if (pActorForce->IsPlayerForce()) {
            ShowNarrationMessageId(373, pTargetForce->GetName());
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anDeclareWar, pActorForce->GetName());
        } else if (pTargetForce->IsPlayerForce()) {
            g_Sound.PlaySe(0, 2, 1, 0.0f);
            ShowNarrationMessageId(375, pActorForce->GetName());
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            ShowNarrationMessageId(387, pActorForce->GetName());
        } else if (pActorForce->IsKnown() > 0 && pTargetForce->IsKnown() > 0) {
            g_Sound.PlaySe(0, 2, 1, 0.0f);
            ShowNarrationMessageId(386, pActorForce->GetName(), pTargetForce->GetName());
        }

        pTargetForce->AddAttitude(pActorForce->GetID(), -16 - GetCrtRandMod(10));
        pTargetForce->SetRelation(pActorForce->GetID(), (EForceRelation)(2), INVALID_FORCE);
        pActorPerson->AddMentalExp(50, 1);
    }
}

// FUNCTION: DK4HD 0x1402028e0
void CScheme::ExecuteGoodwill() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    int nAttitude = pTargetForce->GetAttitude(pActorForce->GetID());
    if (pActorForce->IsPlayerForce()) {
        g_Sound.PlaySe(0, 2, 1, 0.0f);
        ShowNarrationMessageId(373, pTargetForce->GetName());
        ShowPersonMessageTable(pTargetForce->GetLeader(), s_anGoodwillGreet, pActorForce->GetName());
    }

    if (pTargetForce->GetRelation(pActorForce->GetID()) == 2 && nAttitude < 20 && GetCrtRandMod(2) == 0) {
        if (pActorForce->IsPlayerForce()) {
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anGoodwillReject);
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            ShowNarrationMessageId(372, pTargetForce->GetName());
        }
        pTargetForce->AddAttitude(pActorForce->GetID(), -1);
    } else {
        CPerson* pActorPerson = GetPerson(GetActorPerson());
        int nGain = (pActorPerson->GetSkill((ESkill)7) + GetCrtRandMod(200)) / 100 + 1;
        nGain = DeckMinInt(100 - nAttitude, nGain);
        if (pActorForce->IsPlayerForce()) {
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anGoodwillAccept);
            if (nGain > 0) {
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                ShowNarrationMessageId(374, LongToString(nGain));
            }
        } else if (pTargetForce->IsPlayerForce()) {
            g_Sound.PlaySe(0, 2, 1, 0.0f);
            ShowNarrationMessageId(375, pActorForce->GetName());
            ShowNarrationMessageId(394);
        }
        pTargetForce->AddAttitude(pActorForce->GetID(), nGain);
        pActorPerson->AddMentalExp(nGain * 10 + 10, 1);
    }
}

// FUNCTION: DK4HD 0x140202cd0
void CScheme::ExecuteIntimidate() {
    if (GetTargetForce() != (EForce)GetPlayerForceIdHelper()) {
        CForce* pActorForce = GetForce(GetActorForce());
        CForce* pTargetForce = GetForce(GetTargetForce());
        if (pTargetForce->GetOverlord() != GetActorForce()) {
            CPerson* pActorPerson = GetPerson(GetActorPerson());
            int bSuccess = 1;
            int nPowerScore = 0;
            int nTargetPower = MaxInt(1, pTargetForce->GetTotalSeaPower());
            if (nTargetPower > 0) {
                int eSeaArea = pTargetForce->GetHomeSeaArea();
                nPowerScore = DeckMinInt((pActorForce->GetSeaPower((ESeaArea)(eSeaArea)) * 20 + pActorForce->GetTotalSeaPower() * 5) / nTargetPower, 200);
            }
            bSuccess = (GetCrtRandMod(200) + 250 < nPowerScore + pActorPerson->GetSkill((ESkill)7) / 5 + pTargetForce->GetAttitude(pActorForce->GetID()));

            int bNoAttitudeDrop = 0;
            if (pActorForce->IsPlayerForce()) {
                ShowNarrationMessageId(373, pTargetForce->GetName());
                ShowPersonMessageTable(pTargetForce->GetLeader(), s_anIntimidateGreet, pActorForce->GetName());
                if (bSuccess) {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anIntimidateAccept);
                    g_Sound.PlaySe(1, 2, 1, 0.0f);
                    ShowNarrationMessageId(388, pTargetForce->GetName());
                } else if (GetCrtRandMod(2) == 0) {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anIntimidateReject);
                    g_Sound.PlaySe(2, 2, 1, 0.0f);
                    ShowNarrationMessageId(389, pTargetForce->GetName());
                } else {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anForgeDocFail);
                    g_Sound.PlaySe(2, 2, 1, 0.0f);
                    ShowNarrationMessageId(407, pTargetForce->GetName());
                    bNoAttitudeDrop = 1;
                }
            }

            if (bSuccess) {
                pTargetForce->AddAttitude(pActorForce->GetID(), GetCrtRandMod(10) + 16);
                pTargetForce->SetOverlord(pActorForce->GetID());
                if (pTargetForce->GetRelation(pActorForce->GetID()) == 2) {
                    pTargetForce->SetRelation(pActorForce->GetID(), (EForceRelation)(0), INVALID_FORCE);
                }
                pTargetForce->ReturnWarFleetsToHome();
            } else if (!bNoAttitudeDrop) {
                pTargetForce->AddAttitude(pActorForce->GetID(), -16 - GetCrtRandMod(10));
            }

            pActorPerson->AddMentalExp(70, 1);
        }
    }
}

// FUNCTION: DK4HD 0x140203230
void CScheme::ExecuteMakeAlliance() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    if (pActorForce == 0 || pTargetForce == 0) {
        return;
    }

    CForce* pThirdForce = GetForce(GetTargetForce2());
    int bAlreadyAllied = 0;
    if (pActorForce->GetRelation(GetTargetForce()) == 1) {
        bAlreadyAllied = 1;
        if (pActorForce->IsPlayerForce() || pTargetForce->IsPlayerForce()) {
            CForce* pOther = pActorForce->IsPlayerForce() ? pTargetForce : pActorForce;
            if (pOther->GetPactTarget() != GetTargetForce2()) {
                bAlreadyAllied = 0;
            }
        }
    }
    if (!bAlreadyAllied) {
        int bAccept = 1;
        CForce* pPlayerOther = 0;
        if (pTargetForce->IsPlayerForce()) {
            pPlayerOther = pActorForce;
            CPerson* pThirdLeader = pThirdForce->GetLeader();
            if (pThirdLeader != 0) {
                pThirdLeader->SetInfoLevel((EInfoLevel)1, 1);
            }
            g_Sound.PlaySe(0, 2, 1, 0.0f);
            ShowNarrationMessageId(375, pActorForce->GetName());
            bAccept = ShowYesNoNarrationId(376, pActorForce->GetName(), pThirdForce->GetName());
        } else {
            int nBonus = pTargetForce->IsProtagonistWorld0Force() ? 50 : 0;
            bAccept = (pTargetForce->GetAttitude(pActorForce->GetID()) -
                       pTargetForce->GetAttitude(pThirdForce->GetID()) * 2 +
                       pActorPerson->GetSkill((ESkill)7) +
                       nBonus > GetCrtRandMod(200));
            if (pActorForce->IsPlayerForce()) {
                pPlayerOther = pTargetForce;
                ShowNarrationMessageId(373, pTargetForce->GetName());
                ShowPersonMessageTable(pTargetForce->GetLeader(), s_anAllianceGreet);
                if (bAccept) {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anAllianceAccept, pThirdForce->GetName());
                } else {
                    ShowPersonMessageTable(pTargetForce->GetLeader(), s_anAllianceReject, pThirdForce->GetName());
                }
            }
        }

        if (bAccept) {
            if (pPlayerOther != 0 || (pActorForce->IsKnown() > 0 && pTargetForce->IsKnown() > 0)) {
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                if (pPlayerOther != 0 || pThirdForce->IsKnown() > 0) {
                    ShowNarrationMessageId(377, pActorForce->GetName(), pTargetForce->GetName(), pThirdForce->GetName());
                } else {
                    ShowNarrationMessageId(408, pActorForce->GetName(), pTargetForce->GetName());
                }
            }
        } else if (pPlayerOther != 0) {
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            if (pActorForce->IsPlayerForce()) {
                ShowNarrationMessageId(379, pTargetForce->GetName());
            } else if (pTargetForce->IsPlayerForce()) {
                ShowNarrationMessageId(378);
            }
        }

        if (bAccept) {
            pTargetForce->AddAttitude(pActorForce->GetID(), GetCrtRandMod(10) + 16);
            pTargetForce->SetRelation(pActorForce->GetID(), (EForceRelation)(1), pThirdForce->GetID());
        } else {
            pTargetForce->AddAttitude(pActorForce->GetID(), -1 - GetCrtRandMod(3));
        }

        pActorPerson->AddMentalExp(100, 1);
        if (pTargetForce->IsPlayerForce()) {
            GetPlayerPersonLocal()->AddMentalExp(150, 1);
        }
    }
}

// FUNCTION: DK4HD 0x140203a90
void CScheme::ExecuteLureFleet() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    if (pActorForce->IsPlayerForce()) {
        CTown* pTown = ::GetTownByID(GetTown());
        ShowNarrationMessageId(390, pTargetForce->GetName());
        switch (pTargetForce->GetKind()) {
        case 0:
        case 3:
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anLureFleetGreetA, pTown->GetName());
            break;
        case 1:
        case 2:
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anLureFleetGreetB, pTown->GetName());
            break;
        }

        int nTargetAbility = 0;
        if (pTargetForce->GetLeader() != 0) {
            nTargetAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
        }

        int bSuccess = (GetCrtRandMod(50) + 20 < pActorPerson->GetSkill((ESkill)8) - nTargetAbility / 2);
        EFleet aeFleet[NUM_FLEET];
        int nCount = fn_1400f27d0(GetFleetElement(), pTargetForce->GetID(), aeFleet);
        if (nCount <= 0) {
            bSuccess = 0;
        }

        if (bSuccess) {
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anLureFleetSuccess);
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ShowNarrationMessageId(391, pTown->GetName());
            CFleet* pFleet = GetFleet(aeFleet[GetCrtRandMod(nCount)]);
            fn_1400ed120(pFleet, 3, pTown->GetID());
        } else {
            g_Sound.PlaySe(2, 2, 1, 0.0f);
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anLureFleetFail);
        }

        pActorPerson->AddMentalExp(50, 1);
    }
}

// FUNCTION: DK4HD 0x140203f00
void CScheme::ExecuteForgeDocument() {
    if (GetTargetForce() != (EForce)GetPlayerForceIdHelper()) {
        CForce* pActorForce = GetForce(GetActorForce());
        CForce* pTargetForce = GetForce(GetTargetForce());
        CPerson* pActorPerson = GetPerson(GetActorPerson());
        CForce* pThirdForce = GetForce(GetTargetForce2());

        int nTargetAbility = 0;
        if (pTargetForce->GetLeader() != 0) {
            nTargetAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
        }

        int bSuccess = (GetCrtRandMod(70) + 30 < pActorPerson->GetSkill((ESkill)8) - nTargetAbility / 2);
        if (pActorForce->IsPlayerForce()) {
            ShowNarrationMessageId(392, pTargetForce->GetName());
            ShowPersonMessageTable(pTargetForce->GetLeader(), s_anForgeDocGreet, pThirdForce->GetName());
            if (bSuccess) {
                ShowPersonMessageTable(pTargetForce->GetLeader(), s_anForgeDocSuccess);
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                ShowNarrationMessageId(393, pTargetForce->GetName(), pThirdForce->GetName());
            } else {
                ShowPersonMessageTable(pTargetForce->GetLeader(), s_anForgeDocFail);
                g_Sound.PlaySe(2, 2, 1, 0.0f);
                ShowNarrationMessageId(397);
            }
        } else if (pThirdForce->IsPlayerForce() && bSuccess) {
            ShowNarrationMessageId(395, pTargetForce->GetName());
        }

        if (bSuccess) {
            int nDrop = (pActorPerson->GetSkill((ESkill)7) + GetCrtRandMod(200)) / 50 + 10;
            nDrop = DeckMinInt(nDrop, pTargetForce->GetAttitude(pThirdForce->GetID()));
            pTargetForce->AddAttitude(pThirdForce->GetID(), -nDrop);
            if (pTargetForce->GetRelation(pThirdForce->GetID()) != 2 &&
                GetCrtRandMod(30) < 30 - pTargetForce->GetAttitude(pThirdForce->GetID())) {
                pTargetForce->SetRelation(pThirdForce->GetID(), (EForceRelation)(2), INVALID_FORCE);
                if (pActorForce->IsPlayerForce()) {
                    g_Sound.PlaySe(1, 2, 1, 0.0f);
                    ShowNarrationMessageId(396, pTargetForce->GetName(), pThirdForce->GetName());
                }
                if (pThirdForce->IsPlayerForce()) {
                    g_Sound.PlaySe(2, 2, 1, 0.0f);
                    ShowNarrationMessageId(387, pTargetForce->GetName());
                }
            }

            pActorPerson->AddMentalExp(nDrop * 15, 1);
            if (pTargetForce->GetLeader() != 0) {
                pTargetForce->GetLeader()->AddMentalExp(nDrop * 15, 1);
            }
        } else {
            pActorPerson->AddMentalExp(50, 1);
            if (pTargetForce->GetLeader() != 0) {
                pTargetForce->GetLeader()->AddMentalExp(50, 1);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140204590
void CScheme::ExecuteSpreadRumor() {
    CForce* pActorForce = GetForce(GetActorForce());
    CForce* pTargetForce = GetForce(GetTargetForce());
    CPerson* pActorPerson = GetPerson(GetActorPerson());
    CTown* pTown = ::GetTownByID(GetTown());
    int nTargetShare = pTown->GetShare(pTargetForce->GetID());
    if (nTargetShare > 0) {
        int nTargetAbility = 0;
        if (pTargetForce->GetLeader() != 0) {
            nTargetAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
        }

        int bSuccess = (GetCrtRandMod(100) + 40 < pActorPerson->GetSkill((ESkill)8) - nTargetAbility / 2);
        if (pTargetForce->IsPlayerForce() && bSuccess) {
            CPerson* pStaff = GetPlayerDeck()->GetPostPersonPtr((EPost)2);
            if (pStaff != 0) {
                if (GetCrtRandMod(pActorPerson->GetSkill((ESkill)8)) < GetCrtRandMod(pStaff->GetSkillWithCabin((ESkill)8, (ECabinKind)19))) {
                    ShowPersonMessageTable(pStaff, s_anPreventRumor, pActorForce->GetName(), pTown->GetName());
                    bSuccess = 0;
                }
            }
        }

        if (pActorForce->IsPlayerForce() || pTargetForce->IsPlayerForce()) {
            if (bSuccess) {
                ShowNarrationMessageId(398, pTown->GetName(), pTargetForce->GetName());
                int nMsgId = 2840;
                if (pTargetForce->GetKind() == 0) {
                    nMsgId = 2839;
                }
                ShowPersonMessageId((CPerson*)pTown->GetFacilityPerson(12), nMsgId, pTargetForce->GetName());
                ShowPersonMessageId((CPerson*)pTown->GetWaitress(), 2841, pTargetForce->GetName());
                g_Sound.PlaySe(pActorForce->IsPlayerForce() ? 1 : 2, 2, 1, 0.0f);
                ShowNarrationMessageId(399);
            } else if (pActorForce->IsPlayerForce()) {
                ShowNarrationMessageId(398, pTown->GetName(), pTargetForce->GetName());
                int nMsgId = 2843;
                if (pTargetForce->GetKind() == 0) {
                    nMsgId = 2842;
                }
                ShowPersonMessageId((CPerson*)pTown->GetFacilityPerson(12), nMsgId, pTargetForce->GetName());
                g_Sound.PlaySe(2, 2, 1, 0.0f);
                ShowNarrationMessageId(400);
            }
        }

        if (bSuccess) {
            pTown->ChangeShare(pTargetForce->GetID(), -(GetCrtRandMod(5) + 2), 0, 1);
        }

        pActorPerson->AddMentalExp(70, 1);
        if (pTargetForce->GetLeader() != 0) {
            pTargetForce->GetLeader()->AddMentalExp(70, 1);
            if (pTargetForce->IsPlayerForce()) {
                CPerson* pStaff = GetPlayerDeck()->GetPostPersonPtr((EPost)2);
                if (pStaff != 0) {
                    pStaff->AddMentalExp(70, 1);
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140204ca0
EForce CScheme::GetTargetForce() const {
    return ForceFromByte(m_byTargetForce);
}

// FUNCTION: DK4HD 0x140204cf0
CScheme* CSchemeElement::GetFreeScheme(EScheme eMin, EScheme eMax) {
    for (EScheme eScheme = eMin; eScheme < eMax; ++eScheme) {
        if (!m_aScheme[eScheme].IsValid()) {
            return &m_aScheme[eScheme];
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140204dc0
EForce CScheme::GetActorForce() const {
    return ForceFromByte(m_byActorForce);
}

// FUNCTION: DK4HD 0x140204e10
uint32_t CScheme::GetDueTime() const {
    return m_dwDueTime;
}

// FUNCTION: DK4HD 0x140204e30
int CScheme::GetID() const {
    return GetSchemeElement()->GetID(this);
}

// FUNCTION: DK4HD 0x140204e80
const char* CScheme::GetName() const {
    return GetSchemeKindName(GetKind());
}

// FUNCTION: DK4HD 0x140204ed0
EPerson CScheme::GetActorPerson() const {
    return PersonFromByte(m_byActorPerson);
}

// FUNCTION: DK4HD 0x140204f60
int CSchemeElement::GetID(const CScheme* pScheme) const {
    int nID = (int)(pScheme - m_aScheme);
    return nID;
}

// FUNCTION: DK4HD 0x140204fc0
ESchemeKind CScheme::GetKind() const {
    return SchemeKindFromByte(m_byKind);
}

// FUNCTION: DK4HD 0x140205010
const char* GetSchemeKindName(ESchemeKind eKind) {
    return g_apszSchemeKindName[eKind];
}

// FUNCTION: DK4HD 0x140205030
int IsCovertScheme(ESchemeKind eKind) {
    return (eKind < 6) ? 0 : 1;
}

// FUNCTION: DK4HD 0x140205080
EForce CScheme::GetTargetForce2() const {
    return ForceFromByte(m_byTargetForce2);
}

// FUNCTION: DK4HD 0x1402050d0
ETown CScheme::GetTown() const {
    return TownFromByte(m_byTown);
}

// FUNCTION: DK4HD 0x140205150
void CScheme::Invalidate() {
    m_byKind = INVALID_SCHEMEKIND;
}

// FUNCTION: DK4HD 0x140205170
void CScheme::Init(SGameSeed* pInfo) {
    (void)pInfo;
    Invalidate();
}

// FUNCTION: DK4HD 0x1402051b0
void CSchemeElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_SCHEME; ++i) {
        m_aScheme[i].Init(pInfo);
    }
}

// FUNCTION: DK4HD 0x140205250
int64_t CSchemeElement::IsScheduled(ESchemeKind eKind, EForce eActorForce, EForce eTargetForce,
                                    EForce eTargetForce2, ETown eTown) {
    for (EScheme eScheme = SCHEME_MIN; eScheme < NUM_SCHEME; ++eScheme) {
        if (m_aScheme[eScheme].IsValid() &&
            m_aScheme[eScheme].GetKind() == eKind &&
            m_aScheme[eScheme].GetActorForce() == eActorForce &&
            m_aScheme[eScheme].GetTargetForce() == eTargetForce &&
            (eTargetForce2 == INVALID_FORCE || m_aScheme[eScheme].GetTargetForce2() == eTargetForce2) &&
            (eTown == INVALID_TOWN || m_aScheme[eScheme].GetTown() == eTown)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140205410
int CScheme::IsPlayerRelated() const {
    EForce ePlayerForce = (EForce)GetPlayerForceIdHelper();
    return (GetActorForce() == ePlayerForce ||
            GetTargetForce() == ePlayerForce ||
            GetTargetForce2() == ePlayerForce);
}

// FUNCTION: DK4HD 0x1402054a0
int CScheme::IsPlayerInvolved() const {
    EForce ePlayerForce = (EForce)GetPlayerForceIdHelper();
    return (GetActorForce() == ePlayerForce ||
            GetTargetForce() == ePlayerForce);
}

// FUNCTION: DK4HD 0x140205520
int CScheme::Load(CSaveDataFile* pFile) {
    pFile->ReadByte(&m_byKind, 0);
    pFile->ReadByte(&m_byActorForce, 0);
    pFile->ReadByte(&m_byActorPerson, 0);
    pFile->ReadByte(&m_byTargetForce, 0);
    pFile->ReadByte(&m_byTown, 0);
    pFile->ReadByte(&m_byTargetForce2, 0);
    pFile->Read<int>((int*)&m_dwDueTime, 0);
    return 1;
}

// FUNCTION: DK4HD 0x140205640
int CSchemeElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_SCHEME; ++i) {
        m_aScheme[i].Load(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140205720
void CSchemeElement::RemoveForce(EForce eForce) {
    for (EScheme eScheme = SCHEME_MIN; eScheme < NUM_SCHEME; ++eScheme) {
        CScheme* pScheme = Get(eScheme);
        if (pScheme->IsValid() &&
            (pScheme->GetActorForce() == eForce ||
             pScheme->GetTargetForce() == eForce ||
             pScheme->GetTargetForce2() == eForce)) {
            pScheme->Invalidate();
        }
    }
}

// FUNCTION: DK4HD 0x140205810
int CScheme::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte(&m_byKind, 0);
    pFile->WriteByte(&m_byActorForce, 0);
    pFile->WriteByte(&m_byActorPerson, 0);
    pFile->WriteByte(&m_byTargetForce, 0);
    pFile->WriteByte(&m_byTown, 0);
    pFile->WriteByte(&m_byTargetForce2, 0);
    pFile->Write<int>((const int*)&m_dwDueTime, 0);
    return 1;
}

// FUNCTION: DK4HD 0x140205930
int CSchemeElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_SCHEME; ++i) {
        m_aScheme[i].Save(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140205a50
void CSchemeElement::Update(const SCalendar& rCal) {
    int bEventActive = GetMobileShipElement()->HasFixedTargetFleet();
    for (EScheme eScheme = SCHEME_MIN; eScheme < NUM_SCHEME; ++eScheme) {
        if (m_aScheme[eScheme].IsValid() && m_aScheme[eScheme].GetDueTime() <= rCal.m_dwTotalTicks) {
            if (bEventActive && !IsCovertScheme(m_aScheme[eScheme].GetKind()) && m_aScheme[eScheme].IsPlayerInvolved()) {
                continue;
            }
            m_aScheme[eScheme].Execute();
        }
    }
}
