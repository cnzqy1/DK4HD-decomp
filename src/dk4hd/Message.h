#pragma once

#include "MenuBase.h"
#include "RequestPersonName.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPerson;
class CFleet;
class CPlayerFleetData;

struct SMessageBlockInfo {
    WORD wStartId;      // +0x00
    WORD wBlockSize;    // +0x02
};
static_assert(sizeof(SMessageBlockInfo) == 4, "SMessageBlockInfo size");

struct SFaceId {
    BYTE GetValue() const { return m_byValue; } // 0x140144f40
    BYTE m_byValue;
};

struct SExtraSpeaker : SRequestPersonName {
    BYTE GetFace() const { return m_Face.GetValue(); }      // 0x1401463a0

    BYTE m_abAdditionalData[2]; // +0x12
    SFaceId m_Face;         // +0x14
};

class CMessage {
public:
    CMessage();                                             // 0x140144540
    ~CMessage();                                            // 0x1401445a0

    int FindSlot(BYTE byBlock);                             // 0x1401445b0
    BYTE FindBlock(int nMsgId);                             // 0x140144680
    const char* GetMessage(int nMsgId);                     // 0x140144700

    BYTE m_abyBlockId[2];       // +0x00
    BYTE m_byLruPrev;           // +0x02
    BYTE m_byLruCur;            // +0x03
    char m_achCache[2][0x1000]; // +0x04
    char m_szDecoded[0x2DC];    // +0x2004
};
static_assert(sizeof(CMessage) == 0x22E0, "CMessage size");

class CMessageSurfaceSprite : public CSurfaceSprite {
public:
    CMessageSurfaceSprite();                                // 0x140144940
    virtual ~CMessageSurfaceSprite();                       // 0x140144c60

    BOOL CreatePerson(CPerson* pPerson, int nPosType);      // 0x1401454f0
    BOOL CreateExtra(const SExtraSpeaker* pSpeaker);        // 0x140145b20
    BOOL CreateNarration();                                 // 0x140145fc0
    void DrawMessage(const char* pszUnused, int nWaitPosType); // 0x140146a50

    RECT m_rcText;          // +0x98
    SIZE m_sizeFont;        // +0xA8
    SIZE m_sizeMargin;      // +0xB0
    CSurface* m_pBgSurface; // +0xB8
};
static_assert(sizeof(CMessageSurfaceSprite) == 0x118, "CMessageSurfaceSprite size");

class CWaitAnimeSprite : public CSimpleFlatSprite {
public:
    CWaitAnimeSprite();                                     // 0x140144ad0

    virtual void Update();                                  // 0x140146260

    void Attach(const RECT& rcDest, int nPriority);         // 0x140146820

    int m_nPattern;         // +0x10
    int m_nDir;             // +0x14
    int m_nFrame;           // +0x18
    int m_nWait;            // +0x1C
};
static_assert(sizeof(CWaitAnimeSprite) == 0x78, "CWaitAnimeSprite size");

class CYesNoMenuData : public CMenuData {
public:
    CYesNoMenuData();                                       // 0x140144c00

    virtual int GetCount();                                 // 0x140146450
    virtual const char* GetText(int nIndex);                // 0x140146730
    virtual BOOL HasDimBackground();                        // 0x1401469a0
    virtual SIZE GetMinButtonSize();                        // 0x1401471d0
    virtual BOOL UseSubButton();                            // 0x140146910
};
static_assert(sizeof(CYesNoMenuData) == 0x10, "CYesNoMenuData size");

void ShowCaptionMessage(const char* pszFmt, ...);           // 0x140144f60
void ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker); // 0x140145190
const char* GetMessageText(int nMsgId);                     // 0x140146410
int SelectPersonMessageId(CPerson* pPerson, const int* panMsgTable); // 0x140146460
CPlayerFleetData* GetPlayerCrewTable();                     // 0x140146540
int SelectHeroMessageId(const int* panMsgTable);            // 0x140146580
int SelectHeroMessageIdByIdx(const int* panMsgTable, int nHeroIdx); // 0x140146630
BOOL ShowYesNoMessage(CPerson* pPerson, const char* pszFmt, ...); // 0x1401469b0
void WaitMessageInput(const RECT& rcBox, int nWaitPosType, const SIZE* pSize); // 0x140146e50

void ShowNarrationMessage(const char* pszFmt, ...);         // 0x140147210
void ShowNarrationMessageId(int nMsgId, ...);               // 0x1401472a0
int ShowNarrationMessageV(CMenuData* pMenuData, const char* pszFmt, va_list vl); // 0x140147330
void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...); // 0x140147620
void ShowPersonMessageTable(CPerson* pPerson, const int* panMsgTable, ...); // 0x1401476c0
void ShowPersonMessagePos(CPerson* pPerson, int nPosType, const char* pszFmt, ...); // 0x140147770
void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...); // 0x140147810
void ShowExtraMessageId(const SExtraSpeaker* pSpeaker, int nMsgId, ...); // 0x1401478b0
void ShowPostMessage(int nPost, const char* pszFmt, ...);   // 0x140147950
void ShowPostMessageTable(int nPost, const int* panMsgTable, ...); // 0x140147a10
void ShowPostMessageId(int nPost, int nMsgId, ...);         // 0x140147ae0
int ShowPersonMessageV(CMenuData* pMenuData, int nPosType, CPerson* pPerson, const char* pszFmt, va_list vl); // 0x140147bb0
void ShowHeroMessageTable(const int* panMsgTable, ...);     // 0x140147f80
void ShowHeroMessageId(int nMsgId, ...);                    // 0x140148040
void ShowExtraMessageV(const SExtraSpeaker* pSpeaker, const char* pszFmt, va_list vl); // 0x1401480f0
BOOL ShowYesNoNarration(const char* pszFmt, ...);           // 0x1401483f0
BOOL ShowYesNoNarrationId(int nMsgId, ...);                 // 0x1401484c0
BOOL ShowYesNoPerson(CPerson* pPerson, const char* pszFmt, ...); // 0x1401485a0
BOOL ShowYesNoPersonTable(CPerson* pPerson, const int* panMsgTable, ...); // 0x140148690
BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);  // 0x1401487a0
BOOL ShowYesNoPost(int nPost, const char* pszFmt, ...);     // 0x1401488a0
BOOL ShowYesNoPostTable(int nPost, const int* panMsgTable, ...); // 0x1401489b0
BOOL ShowYesNoPostId(int nPost, int nMsgId, ...);           // 0x140148ae0
BOOL ShowYesNoHeroTable(const int* panMsgTable, ...);       // 0x140148c10
BOOL ShowYesNoHeroId(int nMsgId, ...);                      // 0x140148d30

#pragma warning(pop)
