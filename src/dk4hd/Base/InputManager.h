#pragma once

#include "DInputManager.h"

class CInputManager : public CDInputManager {
public:
    CInputManager();
    virtual ~CInputManager();
};
static_assert(sizeof(CInputManager) == 0x98, "CInputManager size");
