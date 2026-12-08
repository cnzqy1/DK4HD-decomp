#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SceneManager.h"

class CSaveDataFile;

struct SGameSeed {
    SGameSeed(int nArg);
    virtual ~SGameSeed();

    int32_t m_bFairData;     // +0x08
    int32_t m_eScenario;   // +0x0C
    uint8_t m_abData[0x60];// +0x10
    void*   m_pUnk70;      // +0x70
};
static_assert(sizeof(SGameSeed) == 0x78, "SGameSeed size must be 0x78");

class CDk4Game : public CSceneManager {
public:
    CDk4Game();
    virtual ~CDk4Game();

    int ProcessTitleMenu();
    void CleanupGame();
    int Run();
    void InitGame(const SGameSeed& rSeed);
    BOOL IsPkScenario() const;
    BOOL LoadGame();
    BOOL LoadFromSaveFile(CSaveDataFile* pSaveFile);
    void GameLoop(BOOL bNewGame);
    void StartPlaying();
    BOOL SaveGame(int* pbUnk);
    int WriteToSaveFile(CSaveDataFile* pSaveFile);
    int ShowTitleMenu();
    BOOL SelectLoadSlot();
    int SelectSaveSlot(BOOL bLoad);

    BOOL IsQuit() const;             // 0x1400a8b10 (DeckRemodel.cpp, inline)
    BOOL IsRunning() const;          // 0x1400a8ba0 (DeckRemodel.cpp, inline)
    int GetCurrentFacility() const;  // 0x1400a7e40 (DeckRemodel.cpp, inline)
    BOOL IsExiting() const;
    BOOL IsPlaying() const;          // 0x140084cb0 (CombatCrew.cpp, inline)
    int GetScenario() const;
    void RequestExit();
    void SetEndMode(int nReason); // 0x1400c44e0 (EventScript.cpp)

    int32_t m_bFairData;          // +0x78
    int32_t m_eScenario;        // +0x7C
    int32_t m_nLoadSlot;        // +0x80
    int32_t m_bClearFlagOnLoad; // +0x84
    int32_t m_eState;           // +0x88
    int32_t m_nSaveCount;       // +0x8C
    int32_t m_nGameOverReason;  // +0x90
    int32_t m_bMuseumMode;      // +0x94
};
static_assert(sizeof(CDk4Game) == 0x98, "CDk4Game size must be 0x98");
static_assert(offsetof(CDk4Game, m_bFairData) == 0x78, "m_bFairData offset");
static_assert(offsetof(CDk4Game, m_eState) == 0x88, "m_eState offset");
static_assert(offsetof(CDk4Game, m_bMuseumMode) == 0x94, "m_bMuseumMode offset");

CDk4Game* GetDk4Game();
