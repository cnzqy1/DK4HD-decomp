#include "Village.h"

extern int MakeLocatorKey(int eKind, int nID);
extern CVillageElement* GetVillageElement();

class CSaveDataFile {
public:
    int ReadDword(uint32_t* pVal, uint32_t dwVersion);
    int WriteDword(const uint32_t* pVal, uint32_t dwVersion);
};

// FUNCTION: DK4HD 0x14009f380
CObject::CObject() noexcept {
}

struct SFixVillage {
    const char* pszName;
    int         x;
    int         y;
    int         ax0, ay0, ax1, ay1;
    int         bx0, by0, bx1, by1;
    uint8_t     bySeaArea;
    uint8_t     byDifficulty;
};
static_assert(sizeof(SFixVillage) == 0x38, "SFixVillage size must be 0x38");

// GLOBAL: DK4HD 0x140689f30
static SFixVillage g_aFixVillage[24] = {
    { "\x83""C\x83k\x83r\x83N", 4880, 2304, 254, 0, 284, 188, 0, 0, 0, 0, 5, 10 },
    { "\x83n\x83\x8f\x83""C", 2256, 7536, 0, 325, 254, 331, 0, 0, 0, 0, 4, 9 },
    { "\x83\x8a\x83I\x83""f\x83W\x83\x83\x83l\x83""C\x83\x8d", 15120, 12544, 806, 720, 234, 118, 0, 0, 0, 0, 2, 4 },
    { "\x83`\x83\x83\x81[\x83`\x83\x8b", 9584, 3472, 538, 0, 282, 272, 0, 0, 0, 0, 6, 9 },
    { "\x83o\x83\x8b\x83o\x83\x89\x83""C\x83\x5c", 11824, 14272, 440, 838, 366, 412, 0, 0, 0, 0, 6, 5 },
    { "\x83m\x81[\x83\x80", 1600, 2416, 0, 0, 254, 325, 0, 0, 0, 0, 5, 9 },
    { "\x83R\x83""b\x83h", 12176, 5344, 538, 272, 502, 53, 0, 0, 0, 0, 6, 3 },
    { "\x83\x82\x83\x93\x83""e\x83r\x83""f\x83I", 13248, 14304, 806, 838, 234, 412, 0, 0, 0, 0, 2, 5 },
    { "\x83w\x83N\x83\x89", 17968, 2912, 1040, 0, 160, 240, 0, 0, 0, 0, 0, 2 },
    { "\x83J\x83\x8a\x83r\x83u", 21600, 12544, 1040, 900, 608, 350, 0, 0, 0, 0, 2, 1 },
    { "\x83t\x83H\x83\x8c\x83\x8b", 15584, 2688, 820, 0, 220, 272, 0, 0, 0, 0, 0, 7 },
    { "\x83^\x83q\x83`", 3568, 11648, 0, 656, 440, 594, 0, 0, 0, 0, 4, 10 },
    { "\x83""f\x83""B\x83N\x83\x5c\x83\x93", 28960, 1824, 1520, 0, 440, 370, 0, 0, 0, 0, 0, 10 },
    { "\x83""A\x83\x5c\x81[\x83\x8c\x83X", 16864, 5696, 1040, 240, 70, 260, 0, 0, 0, 0, 1, 1 },
    { "\x83T\x83\x93\x83^\x83o\x81[\x83o\x83\x89", 6608, 6144, 254, 188, 284, 137, 254, 325, 186, 331, 6, 8 },
    { "\x83i\x83\x8b\x83r\x83N", 22032, 2240, 1200, 0, 320, 170, 1430, 170, 90, 70, 0, 2 },
    { "\x83\x8c\x83o\x83L\x83\x85\x81[", 33648, 11824, 1648, 660, 262, 156, 1910, 700, 290, 116, 3, 4 },
    { "\x83J\x83\x8a\x83\x83\x83I", 11248, 10944, 440, 720, 366, 118, 0, 0, 0, 0, 6, 7 },
    { "\x83G\x83]", 35712, 5248, 1960, 180, 364, 136, 2240, 316, 84, 184, 5, 3 },
    { "\x83p\x81[\x83X", 32848, 13520, 1648, 816, 552, 434, 0, 0, 0, 0, 3, 5 },
    { "\x83O\x83""A\x83\x80", 36192, 8288, 2200, 500, 300, 316, 0, 0, 0, 0, 4, 7 },
    { "\x83`\x83N\x83V", 34336, 1920, 1960, 0, 540, 180, 0, 0, 0, 0, 5, 10 },
    { "\x83R\x83\x8b\x83t", 38368, 3280, 2324, 180, 176, 320, 0, 0, 0, 0, 5, 5 },
    { "\x83\x8f\x83\x93\x83K\x83k\x83""C", 39424, 14400, 2200, 816, 300, 434, 0, 0, 0, 0, 4, 9 },
};

// GLOBAL: DK4HD 0x1442a9720
static CVillage g_aVillage[24];

// FUNCTION: DK4HD 0x1402a0100
CVillage::CVillage() {
}

// FUNCTION: DK4HD 0x1402a0180
CVillage::~CVillage() {
}

// FUNCTION: DK4HD 0x1402a0220
int CVillage::GetAreaRect(int nIndex, SPoint* pMin, SPoint* pMax) const {
    if (nIndex == 0) {
        if (m_Area0.maxPos.x > 0) {
            *pMin = m_Area0.minPos;
            *pMax = m_Area0.maxPos;
            return 1;
        }
    } else {
        if (m_Area1.maxPos.x > 0) {
            *pMin = m_Area1.minPos;
            *pMax = m_Area1.maxPos;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402a02d0
SPoint CVillage::GetPos() const {
    return m_Pos;
}

// FUNCTION: DK4HD 0x1402a0300
int CVillage::GetID() const {
    return GetVillageElement()->GetID(this);
}

// FUNCTION: DK4HD 0x1402a0350
int CVillage::GetLocatorObject() const {
    return MakeLocatorKey(5, GetID());
}

// FUNCTION: DK4HD 0x1402a03b0
const char* CVillage::GetName() const {
    return m_pszName;
}

// FUNCTION: DK4HD 0x1402a03d0
int CVillage::GetNameLength() const {
    return 0x10;
}

// FUNCTION: DK4HD 0x1402a03e0
int CVillage::GetObjectID() const {
    return GetID();
}

// FUNCTION: DK4HD 0x1402a0420
int CVillage::GetObjectType() const {
    return 0x13;
}

// FUNCTION: DK4HD 0x1402a0430
CVillage* CVillageElement::GetAt(int eVillage) {
    return &g_aVillage[eVillage];
}

// FUNCTION: DK4HD 0x1402a0460
static uint32_t VillageBitMask(int eVillage) {
    return 1U << eVillage;
}

// FUNCTION: DK4HD 0x1402a04b0
int CVillageElement::GetID(const CVillage* pVillage) const {
    int nID = (int)(pVillage - g_aVillage);
    return nID;
}

// FUNCTION: DK4HD 0x1402a0510
void CVillageElement::Init(SGameSeed* pInfo) {
    (void)pInfo;
    m_dwDiscoveredFlags = 0;
}

// FUNCTION: DK4HD 0x1402a0530
void InitVillages() {
    for (int i = 0; i < 24; ++i) {
        const SFixVillage* pFix = &g_aFixVillage[i];
        CVillage* pVillage = &g_aVillage[i];
        pVillage->m_pszName = pFix->pszName;
        pVillage->m_Pos.x = pFix->x;
        pVillage->m_Pos.y = pFix->y;
        pVillage->m_Area0.minPos.x = pFix->ax0 * 16;
        pVillage->m_Area0.minPos.y = pFix->ay0 * 16;
        pVillage->m_Area0.maxPos.x = pFix->ax1 * 16;
        pVillage->m_Area0.maxPos.y = pFix->ay1 * 16;
        pVillage->m_Area1.minPos.x = pFix->bx0 * 16;
        pVillage->m_Area1.minPos.y = pFix->by0 * 16;
        pVillage->m_Area1.maxPos.x = pFix->bx1 * 16;
        pVillage->m_Area1.maxPos.y = pFix->by1 * 16;
        pVillage->m_bySeaArea = pFix->bySeaArea;
        pVillage->m_byDifficulty = pFix->byDifficulty;
    }
}

// FUNCTION: DK4HD 0x1402a06d0
int CVillage::IsDiscovered() const {
    return GetVillageElement()->IsDiscovered(GetID());
}

// FUNCTION: DK4HD 0x1402a0730
int CVillageElement::IsDiscovered(int eVillage) const {
    return ((m_dwDiscoveredFlags & VillageBitMask(eVillage)) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1402a07a0
int CVillage::IsValid() const {
    return 1;
}

// FUNCTION: DK4HD 0x1402a07b0
int CVillageElement::Load(CSaveDataFile* pFile) {
    pFile->ReadDword(&m_dwDiscoveredFlags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1402a0810
int CVillageElement::Save(CSaveDataFile* pFile) const {
    pFile->WriteDword(&m_dwDiscoveredFlags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1402a0870
void CVillage::SetDiscovered(int bFlag) {
    GetVillageElement()->SetDiscovered(GetID(), bFlag);
}

// FUNCTION: DK4HD 0x1402a08e0
void CVillageElement::SetDiscovered(int eVillage, int bFlag) {
    uint32_t dwBit = VillageBitMask(eVillage);
    if (bFlag) {
        m_dwDiscoveredFlags |= dwBit;
    } else {
        m_dwDiscoveredFlags &= ~dwBit;
    }
}