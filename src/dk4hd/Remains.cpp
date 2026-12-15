#include "Remains.h"
#include <windows.h>

enum ESeaArea : int;

class CTown {
public:
    ESeaArea GetSeaArea() const;
};

class CForce {
public:
    void AddSeaPower(ESeaArea eSeaArea, int nValue);
};

class CDk4Game {
public:
    int GetScenario() const;
};

class CSurfaceBase {
public:
    int LoadG1TEx(const char* pszFile, int nIdx, const RECT* pSrc, const RECT* pDst, int nFlag1, int nFlag2);
};
class CSurface : public CSurfaceBase {
};

class CSaveDataFile {
public:
    UINT_PTR ReadByte(uint8_t* pFlags, DWORD nArg);
    UINT_PTR WriteByte(const uint8_t* pFlags, DWORD nArg);
};

extern CDk4Game g_Dk4Game;
extern CRemainsElement* GetRemainsElement();
extern const FixRemains* GetFixRemains(int nID);
extern CTown* GetTownByID(int eTown);
extern CForce* GetPlayerForce();

static int s_aRemainsForceGain[3][4] = {
    { 3, 5, 10, 15 },
    { 1, 1, 1, 1 },
    { 5, 10, 15, 20 },
};

static const RECT s_rcRemainsFull = { 0, 0, 1920, 1080 };

// FUNCTION: DK4HD 0x1401ef030
int CRemains::Discover(int eTown, int nDifficulty) {
    if (!IsFlag0Set()) {
        m_Flags.SetFlag(0, 1);
        int nAreaIdx = 0;
        int eSeaArea = GetTownByID(eTown)->GetSeaArea();
        switch (eSeaArea) {
        case 0:
        case 1:
            nAreaIdx = 0;
            break;
        case 2:
            nAreaIdx = 1;
            break;
        case 3:
        case 6:
            nAreaIdx = 2;
            break;
        case 4:
        case 5:
            nAreaIdx = 3;
            break;
        }
        int nGain = s_aRemainsForceGain[nDifficulty - 9][nAreaIdx];
        if (!g_Dk4Game.GetScenario()) {
            nGain *= 2;
        }
        GetPlayerForce()->AddSeaPower((ESeaArea)eSeaArea, nGain);
        return nGain;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401ef1c0
void DrawRemainsImage(CSurface* pSurface, int nRemainsIdx, int bDrawFrame) {
    RECT rcSrc = { 0, 0, 1920, 1080 };
    if (bDrawFrame) {
        rcSrc = s_rcRemainsFull;
    }
    pSurface->LoadG1TEx("EvFrame.dk4", 0, &rcSrc, NULL, 0, 0);
    rcSrc = RECT{ 638, 151, 1282, 636 };
    pSurface->LoadG1TEx("Remains.dk4", nRemainsIdx, &rcSrc, NULL, 0, 0);
}

// FUNCTION: DK4HD 0x1401ef370
int CRemains::GetID() const {
    return GetRemainsElement()->GetID(this);
}

// FUNCTION: DK4HD 0x1401ef3c0
const char* CRemains::GetName() const {
    return GetFixRemains(GetID())->name;
}

// FUNCTION: DK4HD 0x1401ef410
int CRemainsElement::GetID(const CRemains* pRemains) const {
    int nID = (int)(pRemains - m_aRemains);
    return nID;
}

// FUNCTION: DK4HD 0x1401ef470
int SRemainsFlagByte::GetFlag(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1401ef4d0
void CRemainsElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_REMAINS; ++i) {
        m_aRemains[i].Init(pInfo);
    }
}

// FUNCTION: DK4HD 0x1401ef570
int CRemains::Load(CSaveDataFile* pFile) {
    pFile->ReadByte((uint8_t*)&m_Flags, 0);
    return 0;
}

// FUNCTION: DK4HD 0x1401ef5d0
int CRemainsElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_REMAINS; ++i) {
        m_aRemains[i].Load(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401ef670
uint8_t SRemainsFlagByte::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1401ef6c0
int CRemains::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte((const uint8_t*)&m_Flags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1401ef720
int CRemainsElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_REMAINS; ++i) {
        m_aRemains[i].Save(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401ef7c0
void SRemainsFlagByte::SetFlag(int nBit, int bVal) {
    if (bVal) {
        m_byFlags |= BitMask(nBit);
    } else {
        m_byFlags &= ~BitMask(nBit);
    }
}
