#pragma once

#include <stddef.h>
#include <stdint.h>

struct SCabinKind {
    SCabinKind(const char* pszName, uint8_t bySkill, uint16_t wPrice);
    virtual ~SCabinKind();

    int GetID() const;
    const char* GetName() const; // 0x14009bcb0 (DeckPersonnel.cpp)
    int GetSkill() const;        // 0x14009bea0 (DeckPersonnel.cpp)
    int GetPrice() const;        // 0x14009bcf0 (DeckPersonnel.cpp)

    const char* m_pszName; // +0x08
    uint8_t     m_bySkill; // +0x10
    uint8_t     m_pad11;   // +0x11
    uint16_t    m_wPrice;  // +0x12
    uint32_t    m_pad14;   // +0x14
};
static_assert(sizeof(SCabinKind) == 0x18, "SCabinKind size must be 0x18");
static_assert(offsetof(SCabinKind, m_pszName) == 0x08, "SCabinKind::m_pszName offset");
static_assert(offsetof(SCabinKind, m_bySkill) == 0x10, "SCabinKind::m_bySkill offset");
static_assert(offsetof(SCabinKind, m_wPrice) == 0x12, "SCabinKind::m_wPrice offset");

extern SCabinKind g_CabinKind[24];

int IsAssignableCabin(int eCabin);
SCabinKind* GetCabinKind(int eCabin);
int GetPostCabin(int ePost);
int GetCabinPost(int eCabin);
int IsValidCabinPos(int nCabinPos, int nShipGrade);
int IsRemodelableCabin(int eCabin);
