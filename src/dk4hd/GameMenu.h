#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

extern const SIZE SIZE_ZERO; // 0x1405488b0

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2);      // 0x140111910

    BOOL m_bDisableCancel;  // +0x00
    int m_nDefaultIndex;    // +0x04
};
static_assert(sizeof(SMenuOption) == 0x08, "SMenuOption size");

struct SElementalMenuItem {
    const char* pszText;    // +0x00
    BOOL bVisible;          // +0x08
    BOOL bEnabled;          // +0x0C
    DWORD dwFlags;          // +0x10
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size");

class CMenuData {
public:
    CMenuData(const SMenuOption* pOption = NULL);                           // 0x1400dfce0

    virtual int GetCount() = 0;                                             // slot 0 (+0x00)
    virtual const char* GetText(int nIndex) = 0;                            // slot 1 (+0x08)
    virtual BOOL IsVisible(int nIndex) { (void)nIndex; return TRUE; }       // slot 2 (+0x10) 0x1400e45b0
    virtual BOOL IsEnabled(int nIndex) { (void)nIndex; return TRUE; }       // slot 3 (+0x18) 0x1400e45d0
    virtual int GetCancelIndex();                                           // slot 4 (+0x20) 0x140142d20
    virtual BOOL IsCancelIndex(int nIndex);                                 // slot 5 (+0x28) 0x1401432f0
    virtual POINT GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize); // slot 6 (+0x30) 0x140142ca0
    virtual BOOL OnCancel(const POINT* pPos, int* pnResult);                // slot 7 (+0x38) 0x140143950
    virtual BOOL IsCenterText() { return TRUE; }                            // slot 8 (+0x40) 0x1400e43a0
    virtual BOOL HasDimBackground() { return FALSE; }                       // slot 9 (+0x48) 0x1400e44e0
    virtual SIZE GetMinButtonSize() { return SIZE_ZERO; }                   // slot 10 (+0x50) 0x1400e45f0
    virtual BOOL UseSubButton() { return FALSE; }                           // slot 11 (+0x58) 0x1400e4410

    const SMenuOption* m_pOption;   // +0x08
};
static_assert(sizeof(CMenuData) == 0x10, "CMenuData size");

int ShowMenu(CMenuData* pMenuData);                                         // 0x1401439f0
int ShowStringMenu(const char** ppszItems, int nCount, const SMenuOption* pOption);     // 0x140144340
int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption); // 0x1401443f0

class CBackupMusic {
public:
    CBackupMusic();                         // 0x140113d20
    virtual ~CBackupMusic();                // 0x140114e30

    int GetCurrentMusicId();                // 0x14011bcf0

    int m_nMusicId;                         // +0x08
};
static_assert(sizeof(CBackupMusic) == 0x10, "CBackupMusic size");

class CEventBackEffect {
public:
    CEventBackEffect();                     // 0x1400c8f80
    virtual ~CEventBackEffect();            // 0x1400c9470
    virtual BOOL OnStartEffect();           // 0x1400d8fb0
    virtual BOOL OnStepFrame(int nFrame);   // 0x1400d5eb0
    virtual BOOL IsContinue();              // 0x1400d6ad0

    uint8_t m_abPad08[0x38];                 // +0x08..+0x3F
};
static_assert(sizeof(CEventBackEffect) == 0x40, "CEventBackEffect size");

class CEventAnimation : public CEventBackEffect {
public:
    CEventAnimation();                      // 0x1400c8eb0
    virtual ~CEventAnimation();             // 0x1400c9400
    virtual BOOL OnStartEffect();           // 0x1400d8c70
    virtual BOOL OnStepFrame(int nFrame);   // 0x1400d5b60
    virtual void PlayTrackBgm();            // 0x1400d6ee0
    virtual BOOL OnPlayFinish();            // 0x1400cef40

    BOOL Create(CSurfaceSprite* pBack, int nAnimId); // 0x1400d65e0
    BOOL Play();                                     // 0x1400ced30
    void Release();                                  // 0x1400ce670

    uint8_t m_abData[0x68];                 // +0x40..+0xA7
};
static_assert(sizeof(CEventAnimation) == 0xA8, "CEventAnimation size");

class CEventAnimOP : public CEventAnimation {
public:
    CEventAnimOP();                         // 0x140113d90
    virtual BOOL OnStartEffect();           // 0x1400d88a0
    virtual BOOL OnStepFrame(int nFrame);   // 0x1400d5770
    virtual BOOL IsContinue();              // 0x1400d6a70
    virtual void PlayTrackBgm();            // 0x1400d6e60
    virtual BOOL OnPlayFinish();            // 0x1400cee80

    void SetFieldAC(int nVal) {             // 0x14011f4d0
        m_nFieldAC = nVal;
    }

    int m_nFieldA8;                         // +0xA8
    int m_nFieldAC;                         // +0xAC
};
static_assert(sizeof(CEventAnimOP) == 0xB0, "CEventAnimOP size");

class CItemKindMenuData : public CMenuData {
public:
    CItemKindMenuData(const int* paItems, int nCount); // 0x140113e10

    virtual int GetCount();                 // 0x14011b710
    virtual const char* GetText(int nIdx);  // 0x14011c370
    virtual BOOL IsVisible(int nIdx);       // 0x14011dbf0

    BOOL m_abExist[13];                     // +0x10..+0x43
};
static_assert(sizeof(CItemKindMenuData) == 0x48, "CItemKindMenuData size");

class CShowPortrait : public CSurfaceSpriteView {
public:
    CShowPortrait();                        // 0x140113fc0
    virtual ~CShowPortrait();               // 0x140114fb0

    virtual void Release();                 // 0x140119130
    virtual BOOL IsModalBarrier() {         // 0x14011dbc0
        return TRUE;
    }
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14011a180

    BOOL Create(int nStart, int nEnd);      // 0x140115db0
    void DrawPortrait();                    // 0x1401193b0
    void Show(int nStart, int nEnd);        // 0x140120690

    POINT m_aptPos[10] = {
        { 0x2C4, 0x067 },
        { 0x672, 0x37C },
        { 0x582, 0x37C },
        { 0x37A, 0x37C },
        { 0x3F3, 0x37C },
        { 0x2F4, 0x121 },
        { 0x2C4, 0x0AE },
        { 0x2C4, 0x0E9 },
        { 0x046, 0x08D },
        { 0x012, 0x052 },
    };                                      // +0xB0..+0xFF
    POINT m_aptSize[10] = {
        { 0x4A4, 0x308 },
        { 0x0D8, 0x040 },
        { 0x0D8, 0x040 },
        { 0x068, 0x046 },
        { 0x068, 0x046 },
        { 0x444, 0x203 },
        { 0x4A4, 0x028 },
        { 0x4A4, 0x020 },
        { 0x247, 0x327 },
        { 0x2B0, 0x398 },
    };                                      // +0x100..+0x14F
    int m_nStartIdx;                        // +0x150
    int m_nEndIdx;                          // +0x154
    int m_nCurIdx;                          // +0x158
    int m_nExtraIdx;                        // +0x15C
    CSurfaceSprite* m_pPortraitSprite;      // +0x160
    CSurfaceSprite* m_pFrameSprite;         // +0x168
};
static_assert(sizeof(CShowPortrait) == 0x268, "CShowPortrait size");

class CSilentButton : public CSurfaceSpriteStringButton {
public:
    virtual void OnTrigger(const STriggerState* pState); // 0x14011ec50
};
static_assert(sizeof(CSilentButton) == 0x238, "CSilentButton size");

class CSoundBoard : public CSurfaceSpriteView {
public:
    CSoundBoard();                          // 0x140114790
    virtual ~CSoundBoard();                 // 0x140115140

    virtual BOOL IsModalBarrier() {         // 0x14011dbe0
        return TRUE;
    }
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14011a5b0

    void ChangeBgm(int nDelta);             // 0x140115860
    void OnPlayBgm();                       // 0x140115930
    void ChangeSe(int nDelta);              // 0x140115980
    void Create();                          // 0x1401170e0
    RECT GetBgmRect();                      // 0x14011b350
    RECT GetSeRect();                       // 0x14011bf60
    void Destroy();                         // 0x14011c600
    intptr_t Modal(intptr_t nDefaultResult);// 0x14011e7c0
    void PlayBgm();                         // 0x14011ed20
    void PlaySe();                          // 0x14011ee90
    void DrawBgmTitle();                    // 0x14011efa0
    void UpdateStopButton();                // 0x14011f1c0
    void DrawSeNumber();                    // 0x14011f290
    void StopBgm();                         // 0x140120c60

    POINT m_aptPos[13] = {
        { 0x224, 0x113 },
        { 0x278, 0x175 },
        { 0x278, 0x239 },
        { 0x277, 0x27A },
        { 0x2CB, 0x27A },
        { 0x277, 0x1B6 },
        { 0x2CB, 0x1B6 },
        { 0x47E, 0x2DB },
        { 0x3E2, 0x27A },
        { 0x3E2, 0x1B6 },
        { 0x47E, 0x1B6 },
        { 0x277, 0x155 },
        { 0x277, 0x219 },
    };                                      // +0xB0..+0x117
    POINT m_aptSize[13] = {
        { 0x338, 0x212 },
        { 0x293, 0x030 },
        { 0x293, 0x030 },
        { 0x044, 0x02E },
        { 0x044, 0x02E },
        { 0x044, 0x02E },
        { 0x044, 0x02E },
        { 0x08C, 0x02E },
        { 0x08C, 0x02E },
        { 0x08C, 0x02E },
        { 0x08C, 0x02E },
        { 0x046, 0x018 },
        { 0x046, 0x018 },
    };                                      // +0x118..+0x17F
    int m_nBgmIdx;                          // +0x180
    int m_nSeIdx;                           // +0x184
    BOOL m_bPlaying;                        // +0x188
    CSurface* m_pBgBgm;                     // +0x190
    CSurface* m_pBgSe;                      // +0x198
    CSurface* m_pBtnStopNormal;             // +0x1A0
    CSurface* m_pBtnStopOver;               // +0x1A8
    CSurface* m_pBtnStopPressed;            // +0x1B0
    CSurface* m_pBtnPlayNormal;             // +0x1B8
    CSurface* m_pBtnPlayOver;               // +0x1C0
    CSurface* m_pBtnPlayPressed;            // +0x1C8
};
static_assert(sizeof(CSoundBoard) == 0x2C8, "CSoundBoard size");

BOOL ConfirmQuitGame(HWND hWnd);            // 0x140115a30
void ShowSystemMenu(int nUnk);              // 0x14011a7a0
void ShowInfoMenu();                        // 0x14011aaa0
void ShowOptionMenu();                      // 0x14011b0e0
void ShowSoundBoard();                      // 0x14011e980
void ShowOpeningMovie(BOOL bShowTitleLogo); // 0x14011f7d0
void ShowGameOver();                        // 0x14011fbb0
void ShowTitleLogo();                       // 0x1401200e0
void ShowPortraitGallery(const BOOL* pbScenarioClear); // 0x140120410
void ShowEndingGallery(const BOOL* pbScenarioClear);   // 0x140120790
void ShowMuseumItems(const char* pszTitle, const int* paItems, int nCount); // 0x14011e0b0

#pragma warning(pop)
