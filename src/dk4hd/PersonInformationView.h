#pragma once

#include "ItemInformationView.h"
#include "Base/Sprite.h"
#include "Character.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPerson;
class CSelectCharaSprite;
class CItemButton;
class CSkillView;
class CSkillValView;

struct SSimpleVertex {
    float x;
    float y;
    float z;
    DWORD color;
    float u;
    float v;
};
static_assert(sizeof(SSimpleVertex) == 0x18, "SSimpleVertex size");

class CHexagonSprite : public CSolidSprite {
public:
    CHexagonSprite();                                                  // 0x1401cc640
    virtual ~CHexagonSprite();                                         // 0x1401ce970
    virtual BOOL DrawSolid(CRenderTarget* pTgt);                       // 0x1401d7650

    BOOL DrawBody(CRenderTarget* pTgt);                                // 0x1401d77a0
    void SetPerson(CPerson* pPerson);                                  // 0x1401d9790
    void Attach(int nPriority);                                        // 0x1401d9e30
    void Detach();                                                     // 0x1401dc250

    SSimpleVertex m_aVerts[8]; // +0x38..+0xF7
};
static_assert(sizeof(CHexagonSprite) == 0xF8, "CHexagonSprite size");
static_assert(offsetof(CHexagonSprite, m_aVerts) == 0x38, "CHexagonSprite::m_aVerts");

class CItemButton : public CPushButton {
public:
    virtual void OnMouseOver(BOOL bOver);                              // 0x1401db0d0
};
static_assert(sizeof(CItemButton) == 0xC8, "CItemButton size");

class CItemEquipView : public CItemInformationView {
public:
    CItemEquipView(EPerson ePerson);                                   // 0x1401cc830
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401d7840

    EPerson m_ePerson; // +0x128
};
static_assert(sizeof(CItemEquipView) == 0x228, "CItemEquipView size");
static_assert(offsetof(CItemEquipView, m_ePerson) == 0x128, "CItemEquipView::m_ePerson");

class CPersonInfoButton : public CPushButton {
public:
    CPersonInfoButton(CSelectCharaSprite* pOwner);                     // 0x1401cca50
    virtual void OnMouseOver(BOOL bOver);                              // 0x1401db420

    CSelectCharaSprite* m_pOwner; // +0x10
};
static_assert(sizeof(CPersonInfoButton) == 0xD0, "CPersonInfoButton size");
static_assert(offsetof(CPersonInfoButton, m_pOwner) == 0x10, "CPersonInfoButton::m_pOwner");

class CSkillView : public CRectView {
public:
    CSkillView();                                                      // 0x1401ce900
    virtual BOOL CanFocus() { return FALSE; }                          // 0x1401d9ec0
    virtual void OnMouseOver(BOOL bOver);                              // 0x1401db6b0
};
static_assert(sizeof(CSkillView) == 0x98, "CSkillView size");

class CSkillValView : public CSurfaceSpriteView {
public:
    CSkillValView();                                                   // 0x1401ce6e0
    virtual void OnMouseOver(BOOL bOver);                              // 0x1401db590
    virtual BOOL OnFocus(BOOL bFocus);                                 // 0x1401daea0

    BOOL Create(const char* pszName, int nVal, const POINT& ptPos,
                intptr_t nId, int nPriority, CView* pParent);          // 0x1401d3ae0

    const char* m_pszName; // +0xB0
    int         m_nVal;    // +0xB8
};
static_assert(sizeof(CSkillValView) == 0x1B8, "CSkillValView size");
static_assert(offsetof(CSkillValView, m_pszName) == 0xB0, "CSkillValView::m_pszName");
static_assert(offsetof(CSkillValView, m_nVal) == 0xB8, "CSkillValView::m_nVal");

class CPersonInformationView : public CView {
public:
    CPersonInformationView(BOOL bEnableEquip);                         // 0x1401ccc00
    virtual ~CPersonInformationView();                                 // 0x1401cea90

    virtual BOOL IsModalBarrier() { return TRUE; }                     // 0x1401da030
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401d7b90
    virtual void Release();                                            // 0x1401d40e0

    void ChangePerson(EPerson ePerson);                                // 0x1401cfc10
    BOOL Create(EPerson ePerson, int nPriority);                       // 0x1401d0080
    void CreateSkillVal(int nSkillIdx, const char* pszName, int nVal,
                        int* pnSkillValIndex, int nPriority);          // 0x1401d3d30
    void DrawContents();                                               // 0x1401d4ec0
    EPerson GetPersonID() const { return m_ePerson; }                  // 0x1401d9090
    void Hide();                                                       // 0x1401d94f0
    void Show();                                                       // 0x1401dbdc0

    POINT                     m_aPos[38];             // +0x080..+0x1AF
    POINT                     m_aSize[38];            // +0x1B0..+0x2DF
    POINT                     m_ptBase;               // +0x2E0
    CSurfaceSprite*           m_pFrameSprite;         // +0x2E8
    CCharacter*               m_pChara;               // +0x2F0
    BOOL                      m_bEnableEquip;         // +0x2F8
    CSkillView*               m_apSkillView[10];      // +0x300..+0x34F
    CItemButton*              m_apItemBtn[5];         // +0x350..+0x377
    CSkillValView*            m_apSkillValView[18];   // +0x378..+0x407
    CSurfaceSprite*           m_pBgSprite;            // +0x408
    CSurfaceSprite*           m_pTextSprite;          // +0x410
    CHexagonSprite*           m_pHexSprite;           // +0x418
    CSurface*                 m_pBarRawSurf;          // +0x420
    CSurface*                 m_pBarTotalSurf;        // +0x428
    EPerson                   m_ePerson;              // +0x430
    CStandardGraphicalButton* m_pCloseBtn;            // +0x438
};
static_assert(sizeof(CPersonInformationView) == 0x440, "CPersonInformationView size");
static_assert(offsetof(CPersonInformationView, m_aPos) == 0x80, "CPersonInformationView::m_aPos");
static_assert(offsetof(CPersonInformationView, m_aSize) == 0x1B0, "CPersonInformationView::m_aSize");
static_assert(offsetof(CPersonInformationView, m_pChara) == 0x2F0, "CPersonInformationView::m_pChara");
static_assert(offsetof(CPersonInformationView, m_apSkillValView) == 0x378, "CPersonInformationView::m_apSkillValView");
static_assert(offsetof(CPersonInformationView, m_ePerson) == 0x430, "CPersonInformationView::m_ePerson");

class CPersonSortView : public CSurfaceSpriteView {
public:
    CPersonSortView();                                                 // 0x1401cd940
    virtual ~CPersonSortView();                                        // 0x1401ceaf0

    virtual CView* GetFirstFocusView();                                // 0x1401d8f20
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401d7ff0
    virtual CView* GetCancelView();                                    // 0x1401d8c10
    virtual void Release();                                            // 0x1401d4790

    BOOL Create(int nPriority);                                        // 0x1401d1820
    const char* GetSortName(int nIdx);                                 // 0x1401d9460

    POINT                     m_aPos[15];    // +0x0B0..+0x127
    POINT                     m_aSize[15];   // +0x128..+0x19F
    CStandardGraphicalButton* m_apBtn[13];   // +0x1A0..+0x207
};
static_assert(sizeof(CPersonSortView) == 0x300, "CPersonSortView size");
static_assert(offsetof(CPersonSortView, m_aPos) == 0xB0, "CPersonSortView::m_aPos");
static_assert(offsetof(CPersonSortView, m_apBtn) == 0x1A0, "CPersonSortView::m_apBtn");

class CSelectCharaSprite : public CSurfaceSprite {
public:
    CSelectCharaSprite(int nSortType);                                 // 0x1401cdfe0
    virtual ~CSelectCharaSprite();                                     // 0x1401cec40

    virtual void Release();                                            // 0x1401d4820

    void ChangeMode();                                                 // 0x1401cf840
    void Create(int nPriority, CView* pParent);                        // 0x1401d1fb0
    const char* GetBalloonText(int nIdx);                              // 0x1401d90b0
    void MoveScroll();                                                 // 0x1401da050
    void PositionCharas();                                             // 0x1401db850
    void SortPersons();                                                // 0x1401dc0b0

    POINT                     m_aPos[10];        // +0x098..+0x0E7
    POINT                     m_aSize[10];       // +0x0E8..+0x137
    POINT                     m_ptCur;           // +0x138
    POINT                     m_ptPos0;          // +0x140
    POINT                     m_ptPos1;          // +0x148
    EPerson*                  m_pePerson;        // +0x150
    int                       m_nPersonNum;      // +0x158
    int                       m_nSortType;       // +0x15C
    int                       m_nCurIndex;       // +0x160
    CCharacterManager         m_CharaMgr;        // +0x168..+0x407
    BOOL                      m_bSelectMode;     // +0x408
    CSurfaceSprite*           m_pCursorSprite;   // +0x410
    CPersonInfoButton*        m_apBtn[27];       // +0x418..+0x4EF
    CStandardGraphicalButton* m_pSelectBtn;      // +0x4F0
    CStandardGraphicalButton* m_pInfoBtn;        // +0x4F8
    CStandardGraphicalButton* m_pSortBtn;        // +0x500
    CStandardGraphicalButton* m_pCancelBtn;      // +0x508
    CStandardGraphicalButton* m_pCloseBtn;       // +0x510
    CStandardGraphicalButton* m_pOkBtn;          // +0x518
};
static_assert(sizeof(CSelectCharaSprite) == 0x578, "CSelectCharaSprite size");
static_assert(offsetof(CSelectCharaSprite, m_aPos) == 0x98, "CSelectCharaSprite::m_aPos");
static_assert(offsetof(CSelectCharaSprite, m_CharaMgr) == 0x168, "CSelectCharaSprite::m_CharaMgr");
static_assert(offsetof(CSelectCharaSprite, m_bSelectMode) == 0x408, "CSelectCharaSprite::m_bSelectMode");
static_assert(offsetof(CSelectCharaSprite, m_apBtn) == 0x418, "CSelectCharaSprite::m_apBtn");
static_assert(offsetof(CSelectCharaSprite, m_pOkBtn) == 0x518, "CSelectCharaSprite::m_pOkBtn");

class CSelectPersonView : public CPersonInformationView, public CSelectCharaSprite {
public:
    CSelectPersonView(int nSortType, BOOL bEnableEquip);               // 0x1401ce540
    virtual ~CSelectPersonView();                                      // 0x1401ced10

    virtual CView* GetDefaultFocusView();                              // 0x1401d8fd0
    virtual BOOL IsModalBarrier() { return TRUE; }                     // 0x1401da040
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x1401d8130
    virtual void Release();                                            // 0x1401d49a0

    BOOL Create(EPerson* pePerson, int nPersonNum, BOOL bCanSwitch, int nPriority); // 0x1401d3830
    int FindCurPersonIndex();                                          // 0x1401d9370
    EPerson Select();                                                  // 0x1401dbbb0

    BOOL m_bCanSwitchMode; // +0x960
};
static_assert(sizeof(CSelectPersonView) == 0x9C0, "CSelectPersonView size");
static_assert(offsetof(CSelectPersonView, m_bCanSwitchMode) == 0x960, "CSelectPersonView::m_bCanSwitchMode");

#pragma warning(pop)

void DoItemEquip(EPerson ePerson, EItem eItem, const POINT* pPos, int nPriority); // 0x1401d4a30
void DoPersonInformation(EPerson* pePerson, int nPersonNum, int nSortType, BOOL bEnableEquip, int nPriority); // 0x1401d4c80
void DoPersonInformation(EPerson ePerson, BOOL bEnableEquip, int nPriority); // 0x1401d4db0
EPerson SelectPerson(EPerson* pePerson, int nPersonNum, int nSortType, BOOL bEnableEquip, int nPriority); // 0x1401dba40
