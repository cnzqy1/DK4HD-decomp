#include "DllManager.h"
#include "dk4_globals.h"

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};

// FUNCTION: DK4HD 0x1400bc580
CDllManager::CDllManager(int nWorld)
    : m_hModule(0) {
    Load(nWorld);
}

// FUNCTION: DK4HD 0x1400bc5f0
CDllManager::CDllManager()
    : m_hModule(0) {
}

// FUNCTION: DK4HD 0x1400bc630
CDllManager::~CDllManager() {
    Free();
}

// FUNCTION: DK4HD 0x1400bc700
const FixFleet* CDllManager::GetFixFleet(int nScenario) {
    typedef const FixFleet* (*ProcType)(int);
    ProcType pProc = (ProcType)GetProcAddress(m_hModule, "GetFixFleetProc");
    const FixFleet* pRet = pProc(nScenario);
    return pRet;
}

// FUNCTION: DK4HD 0x1400bc770
const FixForce* CDllManager::GetFixForce(int nScenario) {
    typedef const FixForce* (*ProcType)(int);
    ProcType pProc = (ProcType)GetProcAddress(m_hModule, "GetFixForceProc");
    const FixForce* pRet = pProc(nScenario);
    return pRet;
}

// FUNCTION: DK4HD 0x1400bc7e0
const FixItem* CDllManager::GetFixItem(int nScenario) {
    typedef const FixItem* (*ProcType)(int);
    ProcType pProc = (ProcType)GetProcAddress(m_hModule, "GetFixItemProc");
    const FixItem* pRet = pProc(nScenario);
    return pRet;
}

// FUNCTION: DK4HD 0x1400bc850
const FixPerson* CDllManager::GetFixPerson(int nScenario) {
    typedef const FixPerson* (*ProcType)(int);
    ProcType pProc = (ProcType)GetProcAddress(m_hModule, "GetFixPersonProc");
    const FixPerson* pRet = pProc(nScenario);
    return pRet;
}

// FUNCTION: DK4HD 0x1400bc8c0
const FixTown* CDllManager::GetFixTown(int nScenario) {
    typedef const FixTown* (*ProcType)(int);
    ProcType pProc = (ProcType)GetProcAddress(m_hModule, "GetFixTownProc");
    const FixTown* pRet = pProc(nScenario);
    return pRet;
}

// FUNCTION: DK4HD 0x1400bc930
void CDllManager::Load(int nWorld) {
    const char* pszName = g_RingStringBuffer.Format("JP/World%d.DLL", nWorld);
    m_hModule = LoadLibraryA(pszName);
}

// FUNCTION: DK4HD 0x1400bc9a0
void CDllManager::Free() {
    if (m_hModule) {
        FreeLibrary(m_hModule);
        m_hModule = 0;
    }
}
