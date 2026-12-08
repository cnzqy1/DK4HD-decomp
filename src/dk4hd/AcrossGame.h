#pragma once

#include "SurfaceSpriteView.h"
#include "Character.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// Local declaration of CCharacterPushButton (compatible with CharacterPushButton.h + Character.h)
class CCharacterPushButton : public CPushButton, public CCharacter {
public:
    CCharacterPushButton();
    virtual ~CCharacterPushButton();

    virtual void Release();
    virtual void Move(const POINT& pos);

    BOOL Create(const POINT& pos, int nCharId, int nPriority, intptr_t nId, CView* pParent);
    BOOL Create(const RECT& rc, int nCharId, int nPriority, intptr_t nId, CView* pParent);

    POINT m_posOffset; // +0xA8
};
static_assert(sizeof(CCharacterPushButton) == 0x168, "CCharacterPushButton size");
static_assert(offsetof(CCharacterPushButton, m_posOffset) == 0xA8, "CCharacterPushButton::m_posOffset");

struct SAcrossCharacterData {
    int m_nCharaID;       // +0x00
    int m_nType;          // +0x04
    const char* m_pszName;// +0x08
};
static_assert(sizeof(SAcrossCharacterData) == 0x10, "SAcrossCharacterData size");

class CShipSurfaceSprite : public CSurfaceSprite {
public:
    CShipSurfaceSprite();                       // 0x14002c000
    virtual ~CShipSurfaceSprite();              // 0x14002c450

    virtual void Update();                      // 0x14002f7a0

    BOOL Create();                              // 0x14002e130
    int GetSide() const { return m_nSide; }     // 0x14002f980
    int* GetRiderCountPtr() { return &m_nRiderCount; } // 0x14002fda0
    BOOL HasRider() const { return m_nRiderCount > 0; } // 0x140030570
    void StartMove(const POINT& ptTarget);      // 0x140030ed0
    void Reset();                               // 0x140031380
    void Sail();                                // 0x140031790

    POINT m_aPos[2];        // +0x98
    POINT m_aSize[2];       // +0xA8
    int m_nRiderCount;      // +0xB8
    int m_nSide;            // +0xBC
    int m_nMoveFrame;       // +0xC0
    POINT m_ptTarget;       // +0xC4
};
static_assert(sizeof(CShipSurfaceSprite) == 0x128, "CShipSurfaceSprite size");
static_assert(offsetof(CShipSurfaceSprite, m_aPos) == 0x98, "CShipSurfaceSprite::m_aPos");
static_assert(offsetof(CShipSurfaceSprite, m_nRiderCount) == 0xB8, "CShipSurfaceSprite::m_nRiderCount");
static_assert(offsetof(CShipSurfaceSprite, m_ptTarget) == 0xC4, "CShipSurfaceSprite::m_ptTarget");

class CAcrossGameCharacterPushButton : public CCharacterPushButton {
public:
    CAcrossGameCharacterPushButton();           // 0x14002b8f0
    virtual ~CAcrossGameCharacterPushButton();  // 0x14002c1f0

    virtual void Update();                      // 0x14002f1d0
    virtual void OnMouseOver(BOOL bOver);       // 0x140031010

    void Create(const SAcrossCharacterData& rData, intptr_t nId, CView* pParent); // 0x14002cdc0
    void ShiftSeat();                           // 0x14002e490
    int GetSide() const { return m_nSide; }     // 0x14002f960
    int GetMaxCharIndex() const;                // 0x14002f9f0
    int GetType() const { return m_nType; }     // 0x14002fa60
    const char* GetTypeName() const;            // 0x14002fa80
    int GetSeat() const { return m_nSeat; }     // 0x14002fd80
    BOOL IsOnShip() const { return m_nSeat >= 0; } // 0x140030510
    void SetMoveTarget(BOOL bSail);             // 0x140030a00
    void Reset();                               // 0x1400311f0
    void Sail();                                // 0x140031710
    int ToggleBoard(int* pnRiderCount);         // 0x140031890

    POINT m_aPos[6];        // +0xB0
    POINT m_size;           // +0xE0
    POINT m_ptStep;         // +0xE8
    int m_nSide;            // +0xF0
    int m_nSeat;            // +0xF4
    BOOL m_bSailing;        // +0xF8
    int m_nMoveFrame;       // +0xFC
    POINT m_ptTarget;       // +0x100
    int m_nType;            // +0x108
    const char* m_pszName;  // +0x110
};
static_assert(sizeof(CAcrossGameCharacterPushButton) == 0x1D0, "CAcrossGameCharacterPushButton size");
static_assert(offsetof(CAcrossGameCharacterPushButton, m_aPos) == 0xB0, "CAcrossGameCharacterPushButton::m_aPos");
static_assert(offsetof(CAcrossGameCharacterPushButton, m_nSide) == 0xF0, "CAcrossGameCharacterPushButton::m_nSide");
static_assert(offsetof(CAcrossGameCharacterPushButton, m_pszName) == 0x110, "CAcrossGameCharacterPushButton::m_pszName");

class CAcrossGameView : public CSurfaceSpriteView {
public:
    CAcrossGameView();                          // 0x14002bc40
    virtual ~CAcrossGameView();                 // 0x14002c300

    virtual void Release();                     // 0x14002e510
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14002e6a0
    virtual void Update();                      // 0x14002f450

    BOOL CanSail();                             // 0x14002cc80
    BOOL Create();                              // 0x14002d030
    void CreateCharacters(const SAcrossCharacterData* pData, int nCount); // 0x14002e310
    int GetTurnCount() const { return m_nTurnCount; } // 0x14002fd30
    BOOL IsFailed();                            // 0x14002fff0
    BOOL IsCleared();                           // 0x1400305f0
    void Reset();                               // 0x140031470

    POINT m_aPos[5];        // +0xB0
    POINT m_aSize[5];       // +0xD8
    CShipSurfaceSprite* m_pShip; // +0x100
    int m_nWaitAfterSail;   // +0x108
    int m_nWaitAfterBoard;  // +0x10C
    int m_nTurnCount;       // +0x110
};
static_assert(sizeof(CAcrossGameView) == 0x210, "CAcrossGameView size");
static_assert(offsetof(CAcrossGameView, m_aPos) == 0xB0, "CAcrossGameView::m_aPos");
static_assert(offsetof(CAcrossGameView, m_pShip) == 0x100, "CAcrossGameView::m_pShip");
static_assert(offsetof(CAcrossGameView, m_nTurnCount) == 0x110, "CAcrossGameView::m_nTurnCount");

BOOL RunAcrossGame();                           // 0x14002c9d0

#pragma warning(pop)
