#pragma once

// Both the request table and extra-speaker records begin with this name.
struct SRequestPersonName {
    const char* GetName() const { return m_szName; }
    char m_szName[18];
};
