#include "Base/UiLayout.h"

#include "Message.h"
#include "Base/DisplayManager.h"
#include <stdarg.h>
#include <string.h>

// External game objects & helpers
enum EPerson;
enum EPost;
enum ECharacterType;
enum ESex;

class CDk4Game;
extern CDk4Game g_Dk4Game; // 0x1442988f0
class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
};
#define g_Game g_Dk4Game
#define CGame_IsRunning(p) (reinterpret_cast<const CDk4Game*>(p)->IsRunning())

class CPerson {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual const char* GetFirstName();     // +0x40
    virtual const char* GetFamilyName();      // +0x48

    const char* GetFullName() const;        // 0x1401c8f40
    const char* GetDisplayName() const;     // 0x1401c9460
    ECharacterType GetCharacterType() const; // 0x1401c94f0
    ESex GetSex() const;                    // 0x1401c9f10
    BYTE GetBustupId() const;                 // 0x1400d6170
};

class CForce {
public:
    virtual void v00();
    virtual void v08();
    virtual const char* GetName();          // +0x10
};

class CFleet {
public:
    virtual void v00();
    virtual void v08();
    virtual const char* GetName();          // +0x10
};

class CPlayerFleetData {
public:
    EPerson GetPostSpeaker(EPost nPost);    // 0x1401deab0
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();     // 0x140084870
};


extern void* KtglLoadLinkBinEntry(const char* pszPath, int nEntryIdx, void* pBuf, int nMaxSize); // 0x140053b60
extern CSurfaceSprite* GetScreenEffectSprite(); // 0x1400be680
extern CPerson* GetPerson(int nPersonId); // 0x14002fdc0
extern CPerson* GetPlayerPersonLocal(); // 0x14009bde0
extern int GetPlayerPersonIDLocal(); // 0x14009be20
extern CForce* GetPlayerForce(); // 0x14008c850
extern int GetBustupIndex(BYTE byFace); // 0x1400d6190
extern CFleetElement* GetFleetElement(); // 0x1402a7c30
extern int GetCrtRandMod(int nBase); // 0x140140ab0
extern void WaitTrigger(); // 0x14029ffb0
extern SIZE MakeSize(int cx, int cy); // 0x1400360c0
extern POINT ScalePoint(POINT pt, BOOL bScale); // 0x14002efa0
extern RECT MakeRectWH(int x, int y, int w, int h); // 0x140036210
extern RECT MakeRectSize(const POINT& pos, const POINT& size); // 0x1400308a0

#define GetCaptionSprite() (reinterpret_cast<CCaptionSurfaceSprite*>(GetScreenEffectSprite()))
#define GetHeroPerson GetPlayerPersonLocal
#define GetHeroIndex GetPlayerPersonIDLocal
#define GetAnimWaitFrames GetCrtRandMod
#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakeRectSize(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))

// Tables & globals
extern SMessageBlockInfo g_aMesBlock[53]; // 0x140685930
extern WORD g_awMesOffset[];              // 0x140685a10

// GLOBAL: DK4HD 0x144299d00
CMessage g_Message;

// GLOBAL: DK4HD 0x14429bfe0
char g_MessageFormatBuf[0x130];

// GLOBAL: DK4HD 0x14429c110 (orig gap to next global 0x14429c9a8 is 0x898B; sized 0x800 to prevent tag-expansion overflow)
char g_MessageExpandedBuf[0x800];

static const POINT s_ptZeroMsg = { 0, 0 }; // 0x140562958

static BOOL IsSjisLeadByte(int ch); // 0x140146920

// FUNCTION: DK4HD 0x140144540
CMessage::CMessage() {
    m_byLruPrev = 54;
    m_byLruCur = 54;
    m_abyBlockId[0] = 54;
    m_abyBlockId[1] = 54;
}

// FUNCTION: DK4HD 0x1401445a0
CMessage::~CMessage() {
}

// FUNCTION: DK4HD 0x1401445b0
int CMessage::FindSlot(BYTE byBlock) {
    for (int i = 0; i < 2; ++i) {
        if (byBlock == m_abyBlockId[i]) {
            return i;
        }
    }
    m_byLruPrev = m_byLruCur;
    m_byLruCur = byBlock;
    if (m_byLruPrev == m_abyBlockId[0]) {
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140144680
BYTE CMessage::FindBlock(int nMsgId) {
    for (int i = 1; i < 53; ++i) {
        if (nMsgId < g_aMesBlock[i].wStartId) {
            return (BYTE)(i - 1);
        }
    }
    return 52;
}

// FUNCTION: DK4HD 0x140144700
const char* CMessage::GetMessage(int nMsgId) {
    BYTE byBlock = FindBlock(nMsgId);
    int nSlot = FindSlot(byBlock);
    if (m_abyBlockId[nSlot] != byBlock) {
        void* pBuf = m_achCache[nSlot];
        pBuf = KtglLoadLinkBinEntry("JP/mesfile.dk4", byBlock, m_achCache[nSlot], 0x1000);
        m_abyBlockId[nSlot] = byBlock;
    }
    int nOff = g_awMesOffset[nMsgId];
    int nLen = g_awMesOffset[nMsgId + 1] - nOff;
    if (nLen < 0) {
        nLen = g_aMesBlock[byBlock].wBlockSize - nOff;
    }
    memcpy(m_szDecoded, &m_achCache[nSlot][nOff], nLen);
    m_szDecoded[nLen] = '\0';
    return m_szDecoded;
}

// 0x1401448e0 is __vcrt_va_start_verify_argument_type<int> (<vcruntime.h>, emitted here by va_start), not a function
// of this source: the va_start of the message functions reaches it

// FUNCTION: DK4HD 0x140144940
CMessageSurfaceSprite::CMessageSurfaceSprite() {
    m_sizeFont = SIZE{ 20, 40 };
    m_sizeMargin = MakeSize(0, 14);
    m_pBgSurface = NULL;
}

// FUNCTION: DK4HD 0x140144ad0
CWaitAnimeSprite::CWaitAnimeSprite() {
    m_nPattern = 0;
    m_nDir = 0;
    m_nFrame = 0;
    m_nWait = 0;
}

// FUNCTION: DK4HD 0x140144c00
CYesNoMenuData::CYesNoMenuData()
    : CMenuData(NULL)
{
}

// FUNCTION: DK4HD 0x140144c60
CMessageSurfaceSprite::~CMessageSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140144f60
void ShowCaptionMessage(const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    wvsprintfA(g_MessageFormatBuf, pszFmt, vl);
    va_end(vl);

    ExpandMessageText(g_MessageExpandedBuf, g_MessageFormatBuf, NULL);
    CCaptionSurfaceSprite* pCaption = GetCaptionSprite();
    pCaption->Detach();
    pCaption->Attach();
    const char* pCur = g_MessageExpandedBuf;
    while (CGame_IsRunning(&g_Game)) {
        const char* pNext = pCaption->WriteText(pCur);
        if (pNext != pCur && *pNext != '\0') {
            WaitMessageInput(pCaption->CModelFlatSprite::GetRect(), 0, NULL);
        } else {
            break;
        }
        pCur = pNext;
    }
    WaitMessageInput(g_DisplayManager.GetPrimaryRect(), 0, NULL);
    pCaption->Detach();
}

// FUNCTION: DK4HD 0x140145190
void ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker) {
    while (*pszSrc) {
        if (IsSjisLeadByte(*pszSrc & 0xFF)) {
            *pszDst++ = *pszSrc++;
            *pszDst++ = *pszSrc++;
        } else if (*pszSrc == 'F') {
            ++pszSrc;
            const char* pInsert = "";
            switch (*pszSrc) {
            case 'I':
                pInsert = GetHeroPerson()->GetFirstName();
                goto L_copy_f;
            case 'A':
                pInsert = GetHeroPerson()->GetFamilyName();
                goto L_copy_f;
            case 'U':
                pInsert = GetHeroPerson()->GetFullName();
                goto L_copy_f;
            case 'O':
                pInsert = GetPlayerForce()->GetName();
            L_copy_f:
                while (*pInsert) {
                    *pszDst++ = *pInsert++;
                }
                ++pszSrc;
                break;
            }
        } else if (*pszSrc == 'I') {
            ++pszSrc;
            const char* pInsert = "\x96l";
            switch (*pszSrc) {
            case 'C':
                if (pSpeaker && static_cast<int>(pSpeaker->GetSex()) == 1) {
                    pInsert = "\x83" "A\x83^\x83V";
                }
                break;
            }
            while (*pInsert) {
                *pszDst++ = *pInsert++;
            }
            ++pszSrc;
        } else {
            *pszDst++ = *pszSrc++;
        }
    }
    *pszDst = '\0';
}

// FUNCTION: DK4HD 0x1401454f0
BOOL CMessageSurfaceSprite::CreatePerson(CPerson* pPerson, int nPosType) {
    POINT posWin = { 0x37, 0x209 };
    SIZE sizeWin = { 0x712, 0x226 };
    (void)posWin;
    Create(reinterpret_cast<const CSize*>(&sizeWin));
    RECT rcPerson;
    int nFrameIdx;
    POINT posName;
    RECT rcText;
    switch (nPosType) {
    case 1:
    case 3:
        rcPerson = MakeRectWH(0x597, 0x25, 0x15A, 0x1E0);
        nFrameIdx = 5;
        posName = POINT{ 0x5B, 0x9C };
        rcText = RECT{ 0x80, 0x11A, 0x444, 0x1BB };
        break;
    default:
        rcPerson = MakeRectWH(0x21, 0x25, 0x15A, 0x1E0);
        posName = POINT{ 0x1BC, 0x9C };
        nFrameIdx = 4;
        rcText = RECT{ 0x1E5, 0x11A, 0x5A9, 0x1BB };
        break;
    }
    LoadG1TEx("mainbox.dk4", 7, &rcPerson, NULL, 0, 0);
    LoadG1TEx("bustup.dk4", GetBustupIndex(pPerson->GetBustupId()), &rcPerson, NULL, 0, 0);
    RECT rcSerifuWin;
    rcSerifuWin = MakeRectSize(s_ptZeroMsg, sizeWin);
    m_pBgSurface = new CSurface();
    m_pBgSurface->LoadFromFile("mainbox.dk4", nFrameIdx, 0, 0);
    if (CopyFrom(m_pBgSurface, &rcSerifuWin, NULL)) {
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 20, 40 })));
        cWriter.SetTextColor(0xFFB0E2F5);
        cWriter.SetPos(posName);
        cWriter.DrawText(pPerson->GetDisplayName(), FALSE, NULL);
        m_rcText = rcText;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140145b20
BOOL CMessageSurfaceSprite::CreateExtra(const SExtraSpeaker* pSpeaker) {
    POINT posWin = { 0x37, 0x209 };
    SIZE sizeWin = { 0x712, 0x226 };
    (void)posWin;
    Create(reinterpret_cast<const CSize*>(&sizeWin));
    RECT rcPerson;
    rcPerson = MakeRectWH(0x21, 0x25, 0x15A, 0x1E0);
    LoadG1TEx("mainbox.dk4", 7, &rcPerson, NULL, 0, 0);
    LoadG1TEx("bustup.dk4", GetBustupIndex(pSpeaker->GetFace()), &rcPerson, NULL, 0, 0);
    RECT rcSerifuWin;
    rcSerifuWin = MakeRectSize(s_ptZeroMsg, sizeWin);
    m_pBgSurface = new CSurface();
    m_pBgSurface->LoadFromFile("mainbox.dk4", 4, 0, 0);
    if (CopyFrom(m_pBgSurface, &rcSerifuWin, NULL)) {
        POINT posName = { 0x1BC, 0x9C };
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 20, 40 })));
        cWriter.SetTextColor(0xFFB0E2F5);
        cWriter.SetPos(posName);
        cWriter.DrawText(pSpeaker->GetName(), FALSE, NULL);
        RECT rcText = { 0x1E5, 0x11A, 0x5A9, 0x1BB };
        m_rcText = rcText;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140145fc0
BOOL CMessageSurfaceSprite::CreateNarration() {
    POINT posWin = { 0x106, 0x2B3 };
    SIZE sizeWin = { 0x595, 0x158 };
    (void)posWin;
    Create(reinterpret_cast<const CSize*>(&sizeWin));
    RECT rcSerifuWin;
    rcSerifuWin = MakeRectSize(s_ptZeroMsg, sizeWin);
    m_pBgSurface = new CSurface();
    m_pBgSurface->LoadFromFile("mainbox.dk4", 6, 0, 0);
    if (CopyFrom(m_pBgSurface, &rcSerifuWin, NULL)) {
        RECT rcText = { 0x5B, 0x68, 0x515, 0x108 };
        m_rcText = rcText;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140146260
void CWaitAnimeSprite::Update() {
    if (m_nWait < ++m_nFrame) {
        m_nFrame = 0;
        m_nPattern += m_nDir;
        if (m_nPattern <= 0) {
            m_nDir = 1;
            m_nWait = GetAnimWaitFrames(7);
        } else if (m_nPattern >= 3) {
            m_nDir = -1;
            m_nWait = GetAnimWaitFrames(7);
        }
        SetPattern(m_nPattern, 4);
    }
}

// FUNCTION: DK4HD 0x1401463f0
CSurface* CScreenEffect::GetWaitAnimeSurface() {
    return *reinterpret_cast<CSurface**>(reinterpret_cast<char*>(this) + 0x710);
}

// FUNCTION: DK4HD 0x140146410
const char* GetMessageText(int nMsgId) {
    return g_Message.GetMessage(nMsgId);
}

// FUNCTION: DK4HD 0x140146450
int CYesNoMenuData::GetCount() {
    return 2;
}

// FUNCTION: DK4HD 0x140146460
int SelectPersonMessageId(CPerson* pPerson, const int* panMsgTable) {
    int nType = 0;
    if (pPerson) {
        nType = static_cast<int>(pPerson->GetCharacterType());
    }
    if (panMsgTable[nType] != -1) {
        return panMsgTable[nType];
    }
    for (int i = 0; i < 9; ++i) {
        if (panMsgTable[i] != -1) {
            return panMsgTable[i];
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x140146540
CPlayerFleetData* GetPlayerCrewTable() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140146580
int SelectHeroMessageId(const int* panMsgTable) {
    int nIdx = GetHeroIndex();
    if (panMsgTable[nIdx] != -1) {
        return panMsgTable[nIdx];
    }
    for (int i = 0; i < 7; ++i) {
        if (panMsgTable[i] != -1) {
            return panMsgTable[i];
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x140146630
int SelectHeroMessageIdByIdx(const int* panMsgTable, int nHeroIdx) {
    int nIdx = nHeroIdx;
    if (nIdx < 0 || nIdx >= 7) {
        nIdx = GetHeroIndex();
    }
    if (panMsgTable[nIdx] != -1) {
        return panMsgTable[nIdx];
    }
    for (int i = 0; i < 7; ++i) {
        if (panMsgTable[i] != -1) {
            return panMsgTable[i];
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x140146730
const char* CYesNoMenuData::GetText(int nIndex) {
    return (nIndex == 0) ? "\x82\xcd\x82\xa2" : "\x82\xa2\x82\xa2\x82\xa6";
}

// FUNCTION: DK4HD 0x140146790
void CSimpleFlatSprite::AttachSurface(const RECT& rcDest, CSurfaceBase* pSurface, int nPriority, const RECT* pSrcRect) {
    SetSurface(pSurface);
    CModelFlatSprite::Attach(rcDest, nPriority, pSrcRect);
}

// FUNCTION: DK4HD 0x140146820
void CWaitAnimeSprite::Attach(const RECT& rcDest, int nPriority) {
    static_cast<CSimpleFlatSprite*>(this)->AttachSurface(
        rcDest, g_ScreenEffect.GetWaitAnimeSurface(), nPriority, NULL);
    m_nPattern = 0;
    m_nDir = 1;
    m_nFrame = 0;
    m_nWait = 0;
    SetPattern(m_nPattern, 4);
}

// FUNCTION: DK4HD 0x140146910
BOOL CYesNoMenuData::UseSubButton() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140146920
static BOOL IsSjisLeadByte(int ch) {
    return ((ch >= 0x81 && ch <= 0x9F) || (ch >= 0xE0 && ch <= 0xFC)) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401469a0
BOOL CYesNoMenuData::HasDimBackground() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1401469b0
BOOL ShowYesNoMessage(CPerson* pPerson, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    BOOL bRet = ShowNarrationMessageV(reinterpret_cast<CMenuData*>(pPerson), pszFmt, vl);
    va_end(vl);
    return bRet;
}

// FUNCTION: DK4HD 0x140146a50
void CMessageSurfaceSprite::DrawMessage(const char* pszUnused, int nWaitPosType) {
    (void)pszUnused;
    CSurfaceTextArea cWriter(this);
    cWriter.SetTextColor(0xFF191919);
    cWriter.SetLineHeight(1);
    cWriter.SetMargin(reinterpret_cast<const CSize*>(&m_sizeMargin));
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&m_sizeFont));
    const char* pCur = g_MessageExpandedBuf;
    while (CGame_IsRunning(&g_Game)) {
        char buffer[0x121];
        cWriter.SetRect(m_rcText);
        const char* pNext = cWriter.DrawText(pCur, FALSE, NULL);
        memset(buffer, 0, sizeof(buffer));
        strcpy_s(buffer, pNext);
        if (pNext != pCur && *pNext != '\0') {
            WaitMessageInput(CModelFlatSprite::GetRect(), nWaitPosType, NULL);
            CopyFrom(m_pBgSurface, &m_rcText, &m_rcText);
            Invalidate();
        } else {
            break;
        }
        pCur = buffer;
    }
    if (m_pBgSurface) {
        m_pBgSurface->Release();
        delete m_pBgSurface;
        m_pBgSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x140146e50
void WaitMessageInput(const RECT& rcBox, int nWaitPosType, const SIZE* pSize) {
    SIZE sizeMainTexture = ScaleSize((SIZE{ 65, 65 }), TRUE);
    SIZE size = pSize ? *pSize : sizeMainTexture;
    POINT pos;
    switch (nWaitPosType) {
    case 0:
        pos.x = rcBox.left + (GetRectWidth(rcBox) - size.cx) / 2;
        pos.y = rcBox.bottom - size.cy;
        break;
    case 1:
        pos.x = 0x61E;
        pos.y = 0x3B1;
        pos = ScalePoint(pos, TRUE);
        break;
    case 2:
        pos.x = 0x6D2;
        pos.y = 0x3BC;
        pos = ScalePoint(pos, TRUE);
        break;
    case 3:
        pos.x = 0x56F;
        pos.y = 0x3BC;
        pos = ScalePoint(pos, TRUE);
        break;
    }
    RECT rcDest;
    rcDest = MakeRectSize(pos, size);
    CWaitAnimeSprite cWaitSprite;
    cWaitSprite.Attach(rcDest, 801);
    WaitTrigger();
    cWaitSprite.Detach();
}

// FUNCTION: DK4HD 0x1401471d0
SIZE CYesNoMenuData::GetMinButtonSize() {
    return { 300, 68 };
}

// ============================================================================
// Message Dialog Wrappers & Core Display Helpers (0x140147210..0x140148d30)
// ============================================================================

// FUNCTION: DK4HD 0x140147210
void ShowNarrationMessage(const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    ShowNarrationMessageV(NULL, pszFmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x1401472a0
void ShowNarrationMessageId(int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    ShowNarrationMessageV(NULL, GetMessageText(nMsgId), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147330
int ShowNarrationMessageV(CMenuData* pMenuData, const char* pszFmt, va_list vl) {
    int nResult = 0;
    wvsprintfA(g_MessageFormatBuf, pszFmt, vl);
    ExpandMessageText(g_MessageExpandedBuf, g_MessageFormatBuf, NULL);
    CMessageSurfaceSprite cMessageSurfaceSprite;
    cMessageSurfaceSprite.CreateNarration();
    POINT posSerifuWin = ScalePoint(POINT{ 0x106, 0x2B3 }, TRUE);
    SIZE sizeSerifuWin = ScaleSize((SIZE{ 0x595, 0x158 }), TRUE);
    cMessageSurfaceSprite.Attach(MakeRectSize(posSerifuWin, sizeSerifuWin), 701, NULL);
    cMessageSurfaceSprite.DrawMessage(g_MessageExpandedBuf, 1);
    if (pMenuData) {
        nResult = ShowMenu(pMenuData);
    } else {
        WaitMessageInput(cMessageSurfaceSprite.CModelFlatSprite::GetRect(), 1, NULL);
    }
    cMessageSurfaceSprite.Detach();
    cMessageSurfaceSprite.Release();
    return nResult;
}

// FUNCTION: DK4HD 0x140147620
void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    ShowPersonMessageV(NULL, 0, pPerson, pszFmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x1401476c0
void ShowPersonMessageTable(CPerson* pPerson, const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    ShowPersonMessageV(NULL, 0, pPerson, GetMessageText(SelectPersonMessageId(pPerson, panMsgTable)), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147770
void ShowPersonMessagePos(CPerson* pPerson, int nPosType, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    ShowPersonMessageV(NULL, nPosType, pPerson, pszFmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147810
void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    ShowPersonMessageV(NULL, 0, pPerson, GetMessageText(nMsgId), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x1401478b0
void ShowExtraMessageId(const SExtraSpeaker* pSpeaker, int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    ShowExtraMessageV(pSpeaker, GetMessageText(nMsgId), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147950
void ShowPostMessage(int nPost, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    int nPersonId = static_cast<int>(GetPlayerCrewTable()->GetPostSpeaker(static_cast<EPost>(nPost)));
    ShowPersonMessageV(NULL, 0, GetPerson(nPersonId), pszFmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147a10
void ShowPostMessageTable(int nPost, const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    CPerson* pPerson = GetPerson(static_cast<int>(GetPlayerCrewTable()->GetPostSpeaker(static_cast<EPost>(nPost))));
    ShowPersonMessageV(NULL, 0, pPerson, GetMessageText(SelectPersonMessageId(pPerson, panMsgTable)), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147ae0
void ShowPostMessageId(int nPost, int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    int nPersonId = static_cast<int>(GetPlayerCrewTable()->GetPostSpeaker(static_cast<EPost>(nPost)));
    ShowPersonMessageV(NULL, 0, GetPerson(nPersonId), GetMessageText(nMsgId), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140147bb0
int ShowPersonMessageV(CMenuData* pMenuData, int nPosType, CPerson* pPerson, const char* pszFmt, va_list vl) {
    if (!pPerson) {
        return ShowNarrationMessageV(pMenuData, pszFmt, vl);
    }
    int nResult = 0;
    wvsprintfA(g_MessageFormatBuf, pszFmt, vl);
    ExpandMessageText(g_MessageExpandedBuf, g_MessageFormatBuf, pPerson);
    POINT posWin = ScalePoint(POINT{ 0x37, 0x209 }, TRUE);
    SIZE sizeWin = ScaleSize((SIZE{ 0x712, 0x226 }), TRUE);
    RECT rcWin = MakeRectSize(posWin, sizeWin);
    CMessageSurfaceSprite cMessageSurfaceSprite;
    cMessageSurfaceSprite.CreatePerson(pPerson, nPosType);
    int nWaitPosType = 2;
    switch (nPosType) {
    case 1:
    case 3:
        nWaitPosType = 3;
        break;
    default:
        nWaitPosType = 2;
        break;
    }
    cMessageSurfaceSprite.Attach(rcWin, 701, NULL);
    cMessageSurfaceSprite.DrawMessage(g_MessageExpandedBuf, nWaitPosType);
    if (pMenuData) {
        nResult = ShowMenu(pMenuData);
    } else {
        WaitMessageInput(cMessageSurfaceSprite.CModelFlatSprite::GetRect(), nWaitPosType, NULL);
    }
    cMessageSurfaceSprite.Detach();
    cMessageSurfaceSprite.Release();
    return nResult;
}

// FUNCTION: DK4HD 0x140147f80
void ShowHeroMessageTable(const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    ShowPersonMessageV(NULL, 0, GetHeroPerson(), GetMessageText(SelectHeroMessageId(panMsgTable)), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140148040
void ShowHeroMessageId(int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    ShowPersonMessageV(NULL, 0, GetHeroPerson(), GetMessageText(nMsgId), vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x1401480f0
void ShowExtraMessageV(const SExtraSpeaker* pSpeaker, const char* pszFmt, va_list vl) {
    POINT posWin = ScalePoint(POINT{ 0x37, 0x209 }, TRUE);
    SIZE sizeWin = ScaleSize((SIZE{ 0x712, 0x226 }), TRUE);
    RECT rcWin = MakeRectSize(posWin, sizeWin);
    wvsprintfA(g_MessageFormatBuf, pszFmt, vl);
    ExpandMessageText(g_MessageExpandedBuf, g_MessageFormatBuf, NULL);
    CMessageSurfaceSprite cMessageSurfaceSprite;
    cMessageSurfaceSprite.CreateExtra(pSpeaker);
    cMessageSurfaceSprite.Attach(rcWin, 701, NULL);
    cMessageSurfaceSprite.DrawMessage(g_MessageExpandedBuf, 2);
    WaitMessageInput(cMessageSurfaceSprite.CModelFlatSprite::GetRect(), 2, NULL);
    cMessageSurfaceSprite.Detach();
    cMessageSurfaceSprite.Release();
}

// FUNCTION: DK4HD 0x1401483c0
void CSimpleFlatSprite::SetSurface(CSurfaceBase* pSurface) {
    m_pSurface = pSurface;
}

// FUNCTION: DK4HD 0x1401483f0
BOOL ShowYesNoNarration(const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    CYesNoMenuData cMenuData;
    int nRet = ShowNarrationMessageV(&cMenuData, pszFmt, vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401484c0
BOOL ShowYesNoNarrationId(int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    CYesNoMenuData cMenuData;
    int nRet = ShowNarrationMessageV(&cMenuData, GetMessageText(nMsgId), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401485a0
BOOL ShowYesNoPerson(CPerson* pPerson, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, pPerson, pszFmt, vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140148690
BOOL ShowYesNoPersonTable(CPerson* pPerson, const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, pPerson, GetMessageText(SelectPersonMessageId(pPerson, panMsgTable)), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401487a0
BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, pPerson, GetMessageText(nMsgId), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401488a0
BOOL ShowYesNoPost(int nPost, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    int nPersonId = static_cast<int>(GetPlayerCrewTable()->GetPostSpeaker(static_cast<EPost>(nPost)));
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, GetPerson(nPersonId), pszFmt, vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401489b0
BOOL ShowYesNoPostTable(int nPost, const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    CPerson* pPerson = GetPerson(static_cast<int>(GetPlayerCrewTable()->GetPostSpeaker(static_cast<EPost>(nPost))));
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, pPerson, GetMessageText(SelectPersonMessageId(pPerson, panMsgTable)), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140148ae0
BOOL ShowYesNoPostId(int nPost, int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    int nPersonId = static_cast<int>(GetPlayerCrewTable()->GetPostSpeaker(static_cast<EPost>(nPost)));
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, GetPerson(nPersonId), GetMessageText(nMsgId), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140148c10
BOOL ShowYesNoHeroTable(const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, GetHeroPerson(), GetMessageText(SelectHeroMessageId(panMsgTable)), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140148d30
BOOL ShowYesNoHeroId(int nMsgId, ...) {
    va_list vl;
    va_start(vl, nMsgId);
    CYesNoMenuData cMenuData;
    int nRet = ShowPersonMessageV(&cMenuData, 0, GetHeroPerson(), GetMessageText(nMsgId), vl);
    va_end(vl);
    return (nRet == 0) ? TRUE : FALSE;
}
