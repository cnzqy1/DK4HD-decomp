#include "Cabin.h"

// GLOBAL: DK4HD 0x144296f30
// Dynamic initializer: 0x1400256d0, atexit destructor: 0x14051f030
SCabinKind g_CabinKind[24] = {
    SCabinKind("\x83}\x83X\x83g", 2, 80),
    SCabinKind("\x8c\xa9\x92\xa3\x91\xe4", 9, 70),
    SCabinKind("\x8d""b\x94\xc2", 0, 30),
    SCabinKind("\x91\xaa\x97\xca", 3, 120),
    SCabinKind("\x91\xc7\x97\xd6", 2, 60),
    SCabinKind("\x8a\xcd\x92\xb7\x8e\xba", 1, 30),
    SCabinKind("\x95\x9b\x8a\xaf\x8e\xba", 7, 100),
    SCabinKind("\x8a""C\x95\xba\x8bl\x8f\x8a", 5, 90),
    SCabinKind("\x95\x90\x91\x95\x96""C\x91\xe4", 6, 90),
    SCabinKind("\x95\xa8\x8e\x91\x91q\x8c\xc9", 11, 0),
    SCabinKind("\x90\xcf\x89\xd7\x91q\x8c\xc9", 11, 0),
    SCabinKind("\x91\x86\x8e\xe8\x8e\xba", 11, 0),
    SCabinKind("\x8c\xc2\x8e\xba", 11, 0),
    SCabinKind("\x8d\xde\x96\xd8\x8e\xba", 3, 130),
    SCabinKind("\x90""f\x8e@\x8e\xba", 9, 150),
    SCabinKind("\x92\xb2\x97\x9d\x8e\xba", 6, 70),
    SCabinKind("\x8c\xe2\x8ay\x8e\xba", 11, 0),
    SCabinKind("\x8e\x94\x88\xe7\x8e\xba", 0, 130),
    SCabinKind("\x97\xe7\x94q\x8e\xba", 7, 160),
    SCabinKind("\x8eQ\x96""d\x8e\xba", 8, 120),
    SCabinKind("\x8e\xe5\x8cv\x8e\xba", 4, 100),
    SCabinKind("\x92\xc7\x89\xc1\x82P", 11, 0),
    SCabinKind("\x92\xc7\x89\xc1\x82Q", 11, 0),
    SCabinKind("\x82\xc8\x82\xb5", 11, 0),
};

// FUNCTION: DK4HD 0x140068fd0
SCabinKind::SCabinKind(const char* pszName, uint8_t bySkill, uint16_t wPrice)
    : m_pszName(pszName)
    , m_bySkill(bySkill)
    , m_wPrice(wPrice) {
}

// FUNCTION: DK4HD 0x140069040
SCabinKind::~SCabinKind() {
}

// FUNCTION: DK4HD 0x1400690d0
int IsAssignableCabin(int eCabin) {
    switch (eCabin) {
    case 9:
    case 10:
    case 11:
    case 21:
    case 22:
    case 24:
        return 0;
    default:
        return 1;
    }
}

// FUNCTION: DK4HD 0x140069140
SCabinKind* GetCabinKind(int eCabin) {
    if (eCabin >= 0 && eCabin < 23) {
        return &g_CabinKind[eCabin];
    }
    return 0;
}

// FUNCTION: DK4HD 0x140069180
int GetPostCabin(int ePost) {
    switch (ePost) {
    case 0:
        return 5;
    case 1:
        return 6;
    case 2:
        return 19;
    case 3:
        return 20;
    case 4:
        return 3;
    case 5:
        return 0;
    case 6:
        return 4;
    case 7:
        return 1;
    case 8:
        return 7;
    case 9:
        return 8;
    case 10:
        return 18;
    case 11:
        return 14;
    case 12:
        return 15;
    case 13:
        return 13;
    case 14:
        return 17;
    case 15:
        return 2;
    default:
        return 24;
    }
}

// FUNCTION: DK4HD 0x1400692c0
int SCabinKind::GetID() const {
    int nID = (int)(this - g_CabinKind);
    return nID;
}

// FUNCTION: DK4HD 0x140069320
int GetCabinPost(int eCabin) {
    switch (eCabin) {
    case 5:
        return 0;
    case 6:
        return 1;
    case 19:
        return 2;
    case 20:
        return 3;
    case 3:
        return 4;
    case 0:
        return 5;
    case 4:
        return 6;
    case 1:
        return 7;
    case 7:
        return 8;
    case 8:
        return 9;
    case 18:
        return 10;
    case 14:
        return 11;
    case 15:
        return 12;
    case 13:
        return 13;
    case 17:
        return 14;
    case 2:
        return 15;
    default:
        return 17;
    }
}

// FUNCTION: DK4HD 0x140069480
int IsValidCabinPos(int nCabinPos, int nShipGrade) {
    int s_abGradeShipCabin[31] = {
        0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
        0, 0, 2, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2
    };
    if (nCabinPos >= 0 && nCabinPos < 31) {
        return (s_abGradeShipCabin[nCabinPos] <= nShipGrade) ? 1 : 0;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400696c0
int IsRemodelableCabin(int eCabin) {
    switch (eCabin) {
    case 0:
    case 2:
    case 7:
    case 8:
    case 12:
        return 0;
    default:
        return 1;
    }
}
