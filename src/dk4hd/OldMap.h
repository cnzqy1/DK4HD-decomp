#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"
#include "Base/Sprite.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CSaveDataFile;

struct SOldMapData {
    void SetParams(int nText1Idx, int nText2Idx, int nTreasureIdx); // 0x14017b830
    int GetPieceCount();                                            // 0x14017cc60
    const char* GetHintText(int nPiece);                            // 0x14017d030
    int PickRandomMissingPiece();                                   // 0x14017dd30
    void Reset();                                                   // 0x14017dff0
    void SetPiece(int nPiece, BOOL bHas);                           // 0x14017f4e0

    int m_nText1Idx;     // +0x00
    int m_nText2Idx;     // +0x04
    int m_nTreasureIdx;  // +0x08
    BOOL m_bCompleted;   // +0x0C
    BOOL m_abPiece[4];   // +0x10
};
static_assert(sizeof(SOldMapData) == 0x20, "SOldMapData size");

class COldMapManager {
public:
    COldMapManager();                                // 0x140178f10
    ~COldMapManager();                               // 0x140179710

    BOOL CanFindTreasure(int nMapIdx);               // 0x140179d40
    void Init();                                     // 0x140179df0
    void EventGetOldMap();                           // 0x14017c150
    void GiveTreasure(int nMapIdx);                  // 0x14017c550
    POINT GetTreasureCenterPos(int nMapIdx);         // 0x14017ca80
    void TalkFollowUpPiece();                        // 0x14017cce0
    int GetPieceItemIndex(int nPiece);               // 0x14017d000
    void TalkFirstPiece();                           // 0x14017d130
    int PickRandomUncompletedMap();                  // 0x14017d6b0
    void ResetCooldown();                            // 0x14017d850
    int GetMapRegionFlag(int nMapIdx);               // 0x14017d8d0
    RECT GetTreasureRect(int nMapIdx);               // 0x14017d940
    BOOL Load(CSaveDataFile* pFile);                 // 0x14017ef10
    BOOL LoadCount(CSaveDataFile* pFile);            // 0x14017f0c0
    BOOL Save(CSaveDataFile* pFile);                 // 0x14017f280
    BOOL SaveCount(CSaveDataFile* pFile);            // 0x14017f430

    SOldMapData m_aMap[20]; // +0x000
    int m_nDaysUntilNext;   // +0x280
    BOOL m_bHasActiveMap;   // +0x284
    int m_nActiveMapIdx;    // +0x288
    int m_nPieceGetCount;   // +0x28C
};
static_assert(sizeof(COldMapManager) == 0x290, "COldMapManager size");

class COldMapSprite : public CFlatSimpleSprite {
public:
    COldMapSprite();                                                                  // 0x140179570
    virtual ~COldMapSprite();                                                         // 0x1401799d0

    virtual BOOL Draw(CRenderTarget* pTarget);                                        // 0x14017c020

    int GetPieceCount();                                                              // 0x14017cc40
    int GetMapIdx();                                                                  // 0x14017d110
    RECT GetPieceRect(int nPiece);                                                    // 0x14017da60
    BOOL HasPiece(int nPiece);                                                        // 0x14017dfd0
    void Open(int nPriority, int nMapIdx, const BOOL* abPiece, BOOL bCenter);         // 0x14017e100
    void Release();                                                                   // 0x14017f580

    POINT m_aPos[4];             // +0x38
    SIZE m_aSize[4];             // +0x58
    int m_nMapIdx;               // +0x78
    BOOL m_abPiece[4];           // +0x7C
    int m_nPieceCount;           // +0x8C
    BOOL m_bCenterMode;          // +0x90
    CSurfaceSprite* m_pBg;       // +0x98
    CSurfaceSprite* m_pTitle;    // +0xA0
    CSurfaceSprite* m_pMap;      // +0xA8
    CSurfaceSprite* m_pFrame;    // +0xB0
};
static_assert(sizeof(COldMapSprite) == 0xB8, "COldMapSprite size");

class CGetOldMapWindow : public COldMapSprite {
public:
    CGetOldMapWindow();                                                 // 0x140178eb0
    virtual ~CGetOldMapWindow();                                        // 0x1401796c0

    virtual BOOL Draw(CRenderTarget* pTarget);                          // 0x14017bff0

    void Open(int nPriority, int nMapIdx, const BOOL* abPiece);         // 0x14017e090
    void Close();                                                       // 0x14017f530
};
static_assert(sizeof(CGetOldMapWindow) == 0xB8, "CGetOldMapWindow size");

class COldMapButton : public CPushButton {
public:
    COldMapButton();                                // 0x140178f50
    virtual ~COldMapButton();                       // 0x140179720

    virtual BOOL OnFocus(BOOL bFocus);              // 0x14017f150

    void SetIndex(int nIndex);                      // 0x14017f510

    int m_nIndex; // +0x10
};
static_assert(sizeof(COldMapButton) == 0xD0, "COldMapButton size");

class COldMapInfomationView : public CSurfaceSpriteView {
public:
    COldMapInfomationView();                                            // 0x1401790f0
    virtual ~COldMapInfomationView();                                   // 0x140179820

    virtual void Release();                                             // 0x14017b890
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14017c800
    virtual CView* GetCancelView();                                     // 0x14017c9d0
    virtual CView* GetFirstFocusView();                                 // 0x14017cb90

    BOOL Create(int nMapIdx, const BOOL* abPiece, int nPriority, intptr_t nId = -1, CView* pParent = NULL); // 0x14017a090
    CView* SeekNextFocusView(CView* pStart, EFocusDir eDir);            // 0x14017d770
    RECT GetPieceRect(int nPiece);                                      // 0x14017d990
    const char* GetSeaAreaMessage(int nMapIdx);                         // 0x14017ddd0
    void SetSelectedPiece(int nPiece);                                  // 0x14017f4b0
    void UpdateHintText();                                              // 0x14017f9f0

    COldMapSprite m_MapSprite;          // +0xB0
    COldMapButton m_aButton[4];         // +0x168
    POINT m_aPos[6];                    // +0x4A8
    SIZE m_aSize[6];                    // +0x4D8
    CSurfaceSprite* m_pBgSprite;        // +0x508
    CSurfaceSprite* m_pTitleSprite;     // +0x510
    CSurfaceSprite* m_pHintSprite;      // +0x518
    CSurfaceSprite* m_pPosTitleSprite;  // +0x520
    CSurfaceSprite* m_pPosValueSprite;  // +0x528
    int m_nSelectedPiece;               // +0x530
    int m_nPriority;                    // +0x534
};
static_assert(sizeof(COldMapInfomationView) == 0x630, "COldMapInfomationView size");

extern COldMapManager g_OldMap; // 0x14429cc10

#pragma warning(pop)
