#include "Culture.h"

class CPersonElement {
public:
    int GetGrowthParamByMonth(int eCulture, int nArg) const;
};

extern CCultureElement* GetCultureElement();
extern CPersonElement* GetPersonElement();

class CFile {
public:
    uint64_t Read(void* pBuf, unsigned long dwSize, unsigned long* pdwResultSize);
    uint64_t Write(const void* pBuf, unsigned long dwSize, unsigned long* pdwResultSize);
};

class CSaveDataFile : public CFile {
public:
    uint64_t Read(uint16_t* pData, uint32_t dwVersion);
    uint64_t Write(const uint16_t* pData, uint32_t dwVersion);

    uint8_t  m_pad00[0x10];  // +0x00..+0x0F
    uint32_t m_dwDataSize;   // +0x10
    uint32_t m_dwChecksum;   // +0x14
    uint8_t  m_pad18[0x10];  // +0x18..+0x27
    uint32_t m_dwVersion;    // +0x28
};

// GLOBAL: DK4HD 0x140684a90
static const char* g_apszCountryName[19] = {
    "\x83""C\x83M\x83\x8a\x83X",
    "\x83t\x83\x89\x83\x93\x83X",
    "\x83I\x83\x89\x83\x93\x83_",
    "\x83X\x83y\x83""C\x83\x93",
    "\x83|\x83\x8b\x83g\x83K\x83\x8b",
    "\x83X\x83""E\x83""F\x81[\x83""f\x83\x93",
    "\x83W\x83""F\x83m\x83o",
    "\x83x\x83l\x83`\x83""A",
    "\x83h\x83""C\x83""c",
    "\x83\x8d\x83V\x83""A",
    "\x83""f\x83\x93\x83}\x81[\x83N",
    "\x83|\x81[\x83\x89\x83\x93\x83h",
    "\x83I\x83X\x83}\x83\x93\x83g\x83\x8b\x83R",
    "\x83""A\x83\x89\x83u",
    "\x83""C\x83\x93\x83h",
    "\x96\xbe(\x92\x86\x8d\x91)",
    "\x93\xfa\x96{",
    "\x83""A\x83X\x83""e\x83J",
    "\x83""C\x83\x93\x83J",
};

// FUNCTION: DK4HD 0x140091a50
const char* GetCountryName(int eCountry) {
    return g_apszCountryName[eCountry];
}

// FUNCTION: DK4HD 0x140091a70
uint64_t CSaveDataFile::Read(uint16_t* pData, uint32_t dwVersion) {
    if (dwVersion <= m_dwVersion) {
        unsigned long dwResultSize;
        uint32_t dwRet = (uint32_t)CFile::Read(pData, sizeof(uint16_t), &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pData;
        return dwRet;
    }
    return 1;
}

// FUNCTION: DK4HD 0x140091b40
uint64_t CSaveDataFile::Write(const uint16_t* pData, uint32_t dwVersion) {
    if (dwVersion <= m_dwVersion) {
        unsigned long dwResultSize;
        uint32_t dwRet = (uint32_t)CFile::Write(pData, sizeof(uint16_t), &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pData;
        return dwRet;
    }
    return 1;
}

// FUNCTION: DK4HD 0x140091c10
int CCulture::GetOfficerCount(int nArg) const {
    return GetPersonElement()->GetGrowthParamByMonth(GetID(), nArg);
}

// FUNCTION: DK4HD 0x140091c80
int CCultureElement::GetID(const CCulture* pCulture) const {
    int nID = (int)(pCulture - m_aCulture);
    return nID;
}

// FUNCTION: DK4HD 0x140091ce0
int CCulture::GetID() const {
    return GetCultureElement()->GetID(this);
}

// FUNCTION: DK4HD 0x140091d30
static ETradingItem& operator++(ETradingItem& e) {
    e = (ETradingItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140091d60
void CCultureElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < 0x15; ++i) {
        m_aCulture[i].Init(pInfo);
    }
}

// FUNCTION: DK4HD 0x140091e00
int CCulture::Load(CSaveDataFile* pFile) {
    for (ETradingItem eTradingItem = TRADINGITEM_MIN; eTradingItem < NUM_TRADINGITEM; ++eTradingItem) {
        pFile->Read(&m_awPrice[eTradingItem], 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140091ea0
int CCultureElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < 0x15; ++i) {
        m_aCulture[i].Load(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140091f40
int CCulture::Save(CSaveDataFile* pFile) const {
    for (ETradingItem eTradingItem = TRADINGITEM_MIN; eTradingItem < NUM_TRADINGITEM; ++eTradingItem) {
        pFile->Write(&m_awPrice[eTradingItem], 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x140091fe0
int CCultureElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < 0x15; ++i) {
        m_aCulture[i].Save(pFile);
    }
    return 1;
}