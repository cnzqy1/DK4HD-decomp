#include "InputManager.h"

// GLOBAL: DK4HD 0x1442968f0
CInputManager g_DInputManager;

// FUNCTION: DK4HD 0x14004cff0
CInputManager::CInputManager() {
}

// FUNCTION: DK4HD 0x14004d050
CInputManager::~CInputManager() {
    Release();
}
