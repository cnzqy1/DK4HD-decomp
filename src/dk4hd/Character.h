#pragma once

#include <stddef.h>
#include <stdint.h>

#include "Base/SurfaceSprite.h"

class CAnimeSprite : public CModelFlatSprite {
public:
    CAnimeSprite();
    virtual ~CAnimeSprite();
    virtual void Update();
    virtual CSurfaceBase* GetSurface() {
        return m_pSurface;
    }

    void Init();
    void Attach(const RECT& rcDest, int nPriority);
    void ReleasePatternTable();
    void SetPatternTable(const int* pnTable);
    void SetFrame(int nFrame);
    void Destroy();
    CRect GetSrcRect() const;
    int GetFrameCount() const; // 0x140090490
    void ForceNextFrame() { m_nTick = m_nFrameInterval; } // 0x14002cda0

    CSurface* m_pSurface;      // +0x50
    int m_nPlayState;          // +0x58
    int m_nTick;               // +0x5C
    int m_nFrameIndex;         // +0x60
    int m_nFrameCount;         // +0x64
    int m_nDivCount;           // +0x68
    int m_nFrameInterval;      // +0x6C
    int m_nStopFrame;          // +0x70
    int m_nPad74;              // +0x74
    int* m_pnPatternTable;     // +0x78
};
static_assert(sizeof(CAnimeSprite) == 0x80, "CAnimeSprite size");
static_assert(offsetof(CAnimeSprite, m_pSurface) == 0x50, "CAnimeSprite::m_pSurface");
static_assert(offsetof(CAnimeSprite, m_pnPatternTable) == 0x78, "CAnimeSprite::m_pnPatternTable");

class CCharacter : public CAnimeSprite {
public:
    CCharacter();
    virtual ~CCharacter();

    void SetAction(int nAction);
    void Create(int nCharaID, int nPriority);
    void Destroy();
    void ShowAt(const POINT& pt);
    void ShowAt(int x, int y);
    void Resume();
    void Restart();
    void SetAction12Pattern();
    void SetActionPattern();
    void UpdateSrcDestRect();
    void SetGratSwordPattern();
    void SetFlip(int nFlip);
    int GetFlip() const;               // 0x14016a300 (MpPlaza.cpp)
    void SetAction21Pattern();
    void SetAction23Pattern();
    void SetSpecialPattern();
    void SetSpecialDamagePattern(int nSpecialKind);
    void Pause();
    void StopAtFrame(int nFrame);
    BOOL LoadSurface();

    int m_nCharaID;            // +0x80
    int m_nAction;             // +0x84
    int m_nFlip;               // +0x88
    int m_nSavedPlayState;     // +0x8C
    SIZE m_sizeFrame;          // +0x90
};
static_assert(sizeof(CCharacter) == 0x98, "CCharacter size");
static_assert(offsetof(CCharacter, m_nCharaID) == 0x80, "CCharacter::m_nCharaID");
static_assert(offsetof(CCharacter, m_sizeFrame) == 0x90, "CCharacter::m_sizeFrame");

class CCharacterManager {
public:
    CCharacterManager();
    virtual ~CCharacterManager();

    CCharacter* CreateAt(int nIndex, int nCharaID, int nPriority);
    CCharacter* AllocCharacter(int nCharaID, int nPriority);
    CCharacter* GetCharacterByIndex(int nIndex);
    CCharacter* GetCharacter(int nCharaID);
    CCharacter* GetCharacterByPerson(int nPersonID);
    void Create(int nCount);
    void Destroy();

    CCharacter* m_apChara[0x37]; // +0x008
    int m_anCharaID[0x37];       // +0x1C0
    int m_nCount;                // +0x29C
};
static_assert(sizeof(CCharacterManager) == 0x2A0, "CCharacterManager size");
static_assert(offsetof(CCharacterManager, m_anCharaID) == 0x1C0, "CCharacterManager::m_anCharaID");
static_assert(offsetof(CCharacterManager, m_nCount) == 0x29C, "CCharacterManager::m_nCount");

int CharaIDToPersonID(int nCharaID);
int PersonIDToCharaID(int nPersonID);
int GetSpecialKindFromPerson(int nPersonID);
BOOL HasSpecialAttack(int nPersonID);
