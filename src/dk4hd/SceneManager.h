#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Scene.h"

class COceanScene;
class CSeaAreaScene;
class CTownScene;

class CSceneManager {
public:
    CSceneManager();
    virtual ~CSceneManager();

    void CommitSceneChange();
    int OnSceneStart();
    int ChangeScene(const SSceneDesc& rDesc);
    int Create();
    void Destroy();
    int EnterScene(int bArg);
    CRect GetDisplayRect() const;
    void InitSceneDesc();
    int RequestSubScene(CScene* pScene, const SSceneDesc& rDesc, const SSceneOption& rOpt);
    void RestoreBgm();
    void OnTick(int nVal);

    SSceneDesc     m_curDesc;       // +0x08
    SSceneDesc     m_nextDesc;      // +0x30
    COceanScene*   m_pOceanScene;   // +0x58
    CSeaAreaScene* m_pSeaAreaScene; // +0x60
    CTownScene*    m_pTownScene;    // +0x68
    CScene*        m_pCurScene;     // +0x70
};
static_assert(sizeof(CSceneManager) == 0x78, "CSceneManager size must be 0x78");
static_assert(offsetof(CSceneManager, m_curDesc) == 0x08, "m_curDesc offset");
static_assert(offsetof(CSceneManager, m_nextDesc) == 0x30, "m_nextDesc offset");
static_assert(offsetof(CSceneManager, m_pOceanScene) == 0x58, "m_pOceanScene offset");
static_assert(offsetof(CSceneManager, m_pSeaAreaScene) == 0x60, "m_pSeaAreaScene offset");
static_assert(offsetof(CSceneManager, m_pTownScene) == 0x68, "m_pTownScene offset");
static_assert(offsetof(CSceneManager, m_pCurScene) == 0x70, "m_pCurScene offset");
