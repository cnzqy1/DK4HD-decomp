#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "Base/SimpleList.h"
#include "Base/Sprite.h"
#include "Base/Surface.h"
#include "Base/SurfaceSprite.h"
#include "Base/DisplayManager.h"
#include "View.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

struct SSimpleVertex {
    float fX;       // +0x00
    float fY;       // +0x04
    float fZ;       // +0x08
    SKtglColor color;   // +0x0C
    float fU;       // +0x10
    float fV;       // +0x14
};
static_assert(sizeof(SSimpleVertex) == 0x18, "SSimpleVertex size");

struct SDispState {
    int32_t m_nType;   // +0x00
    int32_t m_nParam1; // +0x04
    int32_t m_nParam2; // +0x08
};
static_assert(sizeof(SDispState) == 0x0C, "SDispState size");

struct SStripeState {
    int32_t m_n0; // +0x00
    int32_t m_n1; // +0x04
    int32_t m_n2; // +0x08
    int32_t m_n3; // +0x0C
    int32_t m_n4; // +0x10
};
static_assert(sizeof(SStripeState) == 0x14, "SStripeState size");

struct SWaveState {
    uint16_t m_w0; // +0x00
    uint16_t m_w1; // +0x02
    uint16_t m_w2; // +0x04
    uint16_t m_w3; // +0x06
    uint16_t m_w4; // +0x08
};
static_assert(sizeof(SWaveState) == 0x0A, "SWaveState size");

struct SStillKey {
    SStillKey(int nType, int nId); // 0x1400c90c0

    BOOL operator==(const SStillKey& rOther) const; // 0x1400c9690

    int GetType() const { // 0x1400d61f0
        return m_nType;
    }
    int GetId() const { // 0x1400d61d0
        return m_nId;
    }

    int32_t m_nType; // +0x00
    int32_t m_nId;   // +0x04
};
static_assert(sizeof(SStillKey) == 0x08, "SStillKey size");

struct SStillInformation : public SStillKey {
    SStillInformation(int nType, int nId, int nX, int nY); // 0x1400dfbd0
    SStillInformation(int nType, int nId, int nPosCode);   // 0x1400dfc60

    BOOL IsPresetPos() const { // 0x1400d6a50
        return m_bUsePresetPos;
    }
    int GetPosCode() const { // 0x1400d6150
        return m_nPosCode;
    }
    const POINT* GetPos() const { // 0x1400d6210
        return &m_ptPos;
    }

    BOOL m_bUsePresetPos; // +0x08
    union {
        int32_t m_nPosCode;
        POINT   m_ptPos;
    }; // +0x0C..+0x13
};
static_assert(sizeof(SStillInformation) == 0x14, "SStillInformation size");

struct SEventBgFile {
    SEventBgFile(int nCgId); // 0x1400c9360

    const char* m_pszFile; // +0x00
    int32_t     m_nIndex;  // +0x08
};
static_assert(sizeof(SEventBgFile) == 0x10, "SEventBgFile size");

struct SEvaTrackInfo {
    uint16_t  m_awCmdCount[4]; // +0x00..+0x07
    uint32_t* m_apCmdPtr[4];   // +0x08..+0x27
};
static_assert(sizeof(SEvaTrackInfo) == 0x28, "SEvaTrackInfo size");

class CEventStill : public CSimpleLink {
public:
    CEventStill();                                                      // 0x1400c9010
    virtual ~CEventStill();                                             // 0x1400c9490

    BOOL Create(const SStillInformation* pInfo);                        // 0x1400cc1c0
    void Release();                                                     // 0x1400ce920
    SIZE GetSize() const;                                               // 0x1400d6380
    void Attach(const POINT* pPos, int nPriority);                      // 0x1400d68b0
    void Show(const SDispState* pDisp);                                 // 0x1400d90f0
    void Detach();                                                      // 0x1400de810

    const SStillKey* GetKey() const {                                   // 0x1400d62d0
        return &m_sKey;
    }

    SStillKey       m_sKey;        // +0x18
    CSurfaceSprite* m_pSprite;     // +0x20
    CSurface*       m_pSrcSurface; // +0x28
};
static_assert(sizeof(CEventStill) == 0x30, "CEventStill size");

class CEventStillManager : public CSimpleList {
public:
    CEventStillManager();                                                                          // 0x1400c9100
    virtual ~CEventStillManager();                                                                 // 0x1400c9510

    CEventStill* AddStill(const SStillInformation* pInfo, const SDispState* pDisp, int nPriority); // 0x1400c9a20
    void ClearAll();                                                                               // 0x1400cac10
    CEventStill* FindStill(const SStillKey* pKey) const;                                           // 0x1400d6230
    BOOL RemoveStillByKey(const SStillKey* pKey);                                                  // 0x1400d6f60
    BOOL RemoveLink(CEventStill* pStill);                                                          // 0x1400d6fd0
};
static_assert(sizeof(CEventStillManager) == 0x18, "CEventStillManager size");

class CSlantSprite : public CSolidSprite {
public:
    CSlantSprite();                                         // 0x1400c9160
    virtual ~CSlantSprite();                                // 0x1400c9580
    virtual BOOL DrawSolid(CRenderTarget* pTgt);            // 0x1400d4f70

    BOOL Create(int nWidth, int nPriority);                 // 0x1400cc970
    void Release();                                         // 0x1400cea80
    void SetSlantDR(int nPos);                              // 0x1400d44a0
    void SetSlantUL(int nPos);                              // 0x1400d4760
    void SetSlantDL(int nPos);                              // 0x1400d4a20
    void SetSlantUR(int nPos);                              // 0x1400d4ce0
    static void SetVertex(SSimpleVertex* pVert, const POINT* pPt); // 0x1400d9010

    POINT         m_pt0;        // +0x38..+0x3F
    POINT         m_pt1;        // +0x40..+0x47
    POINT         m_pt2;        // +0x48..+0x4F
    POINT         m_pt3;        // +0x50..+0x57
    SSimpleVertex m_aVert1[3];  // +0x58..+0x9F
    SSimpleVertex m_aVert2[3];  // +0xA0..+0xE7
    int32_t       m_nWidth;     // +0xE8
    int32_t       m_padEC;      // +0xEC
};
static_assert(sizeof(CSlantSprite) == 0xF0, "CSlantSprite size");

class CTextAnimeSprite : public CSurfaceSprite {
public:
    CTextAnimeSprite();                                                                          // 0x1400c9210
    virtual ~CTextAnimeSprite();                                                                 // 0x1400c95d0
    virtual void Release();                                                                      // 0x1400ceac0

    void ClearText();                                                                            // 0x1400cb1c0
    BOOL Create(int nPriority);                                                                  // 0x1400ccae0
    void UpdateWipe(int nMode, int nFrame, int nTotal, BOOL bIn);                                // 0x1400cddf0
    void DrawTextToSurface(const char* pszText, const POINT* pPos, int nFontSize, BOOL bCenter); // 0x1400d50a0
    void UpdateFade(int nFrame, int nTotal, BOOL bIn);                                           // 0x1400d5330
    void UpdateSlide(int nMode, int nFrame, int nTotal, BOOL bIn);                               // 0x1400d7fb0

    CSurface* m_pTextSurf; // +0x98
    CSurface* m_pFadeSurf; // +0xA0
};
static_assert(sizeof(CTextAnimeSprite) == 0x100, "CTextAnimeSprite size");

class CEventBackEffect {
public:
    CEventBackEffect();                              // 0x1400c8f80
    virtual ~CEventBackEffect();                     // 0x1400c9470
    virtual BOOL OnStartEffect();                    // 0x1400d8fb0
    virtual BOOL OnStepFrame(int nFrame);            // 0x1400d5eb0
    virtual BOOL IsContinue();                       // 0x1400d6ad0

    void SetDestSprite(CSurfaceSprite* pSprite) {    // 0x1400d8770
        m_pDestSprite = pSprite;
    }
    void SetSrcSurface(CSurface* pSurf);             // 0x1400d8800
    DWORD GetTime();                                 // 0x1400d62f0
    BOOL CreateBackup(const RECT* pDst);             // 0x1400d6ba0
    void ReleaseBackup();                            // 0x1400cec80

    void DoEffect(const SDispState* pState);                           // 0x1400cf110
    void DoEffectById(int nId, const RECT* pDst, int nFrames);         // 0x1400cfa40
    void DoStripe(const SStripeState* pState, int nFrames);            // 0x1400dca30
    void DoWave(const SWaveState* pState);                             // 0x1400de890

    void EffectCross(const RECT* pDst, int nFrames);                   // 0x1400c9cd0
    void EffectGrid(const RECT* pDst, int nFrames);                    // 0x1400ca140
    void EffectCircleOut(const RECT* pDst, int nFrames);               // 0x1400ca6a0
    void EffectCircleIn(const RECT* pDst, int nFrames);                // 0x1400ca950
    void EffectMosaicIn(const RECT* pDst, int nFrames);                // 0x1400cb210
    void EffectRippleDown(const RECT* pDst, int nFrames);              // 0x1400ccdd0
    void EffectRippleLeft(const RECT* pDst, int nFrames);              // 0x1400cd330
    void EffectRippleRight(const RECT* pDst, int nFrames);             // 0x1400cd890
    void EffectRippleUp(const RECT* pDst, int nFrames);                // 0x1400ce110
    void EffectSlideDown(const RECT* pDst, int nFrames);               // 0x1400d7020
    void EffectSlideLeft(const RECT* pDst, int nFrames);               // 0x1400d7540
    void EffectSlideRight(const RECT* pDst, int nFrames);              // 0x1400d7a90
    void EffectSlideUp(const RECT* pDst, int nFrames);                 // 0x1400d8220
    void EffectCrossFade(const RECT* pDst, int nFrames);               // 0x1400d93a0
    void EffectDiagBlocks(const RECT* pDst, int nFrames);              // 0x1400d98f0
    void EffectBlindsH(const RECT* pDst, int nFrames);                 // 0x1400d9d90
    void EffectBlindsV(const RECT* pDst, int nFrames);                 // 0x1400da100
    void EffectSpiralOut(const RECT* pDst, int nFrames);               // 0x1400da470
    void EffectSpiralIn(const RECT* pDst, int nFrames);                // 0x1400db130
    void EffectMosaicOut(const RECT* pDst, int nFrames);               // 0x1400dbd70

    void StripeV(int nCount, int nDir, int nFrames);                   // 0x1400dcde0
    void StripeSlant1(int nCount, int nDir, int nFrames);              // 0x1400dd750
    void StripeSlant2(int nCount, int nDir, int nFrames);              // 0x1400dda40
    void StripeH(int nCount, int nDir, int nFrames);                   // 0x1400ddd30

    CSurfaceSprite* m_pDestSprite;    // +0x08
    CSurface*       m_pSrcSurface;    // +0x10
    RECT            m_rcSrc;          // +0x18..+0x27
    CSurface*       m_pBackupSurface; // +0x28
    DWORD           m_dwStartTime;    // +0x30
    DWORD           m_dwPauseTime;    // +0x34
    CSurface*       m_pFadeSurface;   // +0x38
};
static_assert(sizeof(CEventBackEffect) == 0x40, "CEventBackEffect size");

class CEventAnimation : public CEventBackEffect {
public:
    CEventAnimation();                               // 0x1400c8eb0
    virtual ~CEventAnimation();                      // 0x1400c9400
    virtual BOOL OnStartEffect();                    // 0x1400d8c70
    virtual BOOL OnStepFrame(int nFrame);            // 0x1400d5b60
    virtual void PlayTrackBgm();                     // 0x1400d6ee0
    virtual BOOL OnPlayFinish();                     // 0x1400cef40

    void DoFillEffect(int nId, const RECT* pDst, int nFrames);                                     // 0x1400cacf0
    void Release();                                                                                // 0x1400ce670
    BOOL Play();                                                                                   // 0x1400ced30
    void ExecBgmCmd(int nTime);                                                                    // 0x1400cef50
    BOOL ExecVideoCmd();                                                                           // 0x1400cfe20
    void ExecSeCmd(int nTime);                                                                     // 0x1400d2910
    void ExecTextCmd(int nTime);                                                                   // 0x1400d2f20
    void UpdateTextAnim();                                                                         // 0x1400d3330
    void PrepCgSurface(CSurface* pOut, const RECT* pDst, const RECT* pSrc, int nBaseCmd);          // 0x1400d6400
    BOOL Create(CSurfaceSprite* pSprite, int nAnimId);                                             // 0x1400d65e0
    void DoCgEffect(int nId, const RECT* pDst, const RECT* pSrc, int nFrames, int nBaseCmd);       // 0x1400d9270

    uint8_t*          m_pEvaData;        // +0x40
    SEvaTrackInfo     m_sTracks;         // +0x48..+0x6F
    DWORD             m_dwBgColor;       // +0x70
    int32_t           m_pad74;           // +0x74
    CSurface*         m_pCgSurface0;     // +0x78
    CSurface*         m_pCgSurface1;     // +0x80
    DWORD             m_dwAnimStartTime; // +0x88
    DWORD             m_dwTextStartTime; // +0x8C
    BOOL              m_bTextIn;         // +0x90
    BOOL              m_bTextOut;        // +0x94
    BOOL              m_bTextInDone;     // +0x98
    int32_t           m_pad9C;           // +0x9C
    CTextAnimeSprite* m_pTextSprite;     // +0xA0
};
static_assert(sizeof(CEventAnimation) == 0xA8, "CEventAnimation size");

class CEventAnimOP : public CEventAnimation {
public:
    CEventAnimOP();                        // 0x140113d90 (GameMenu.cpp)
    virtual BOOL OnStartEffect();          // 0x1400d88a0
    virtual BOOL OnStepFrame(int nFrame);  // 0x1400d5770
    virtual BOOL IsContinue();             // 0x1400d6a70
    virtual void PlayTrackBgm();           // 0x1400d6e60
    virtual BOOL OnPlayFinish();           // 0x1400cee80

    void ExecTextCmdOP(int nTime);         // 0x1400d2b10

    BOOL m_bRunning; // +0xA8
    BOOL m_bCanSkip; // +0xAC
};
static_assert(sizeof(CEventAnimOP) == 0xB0, "CEventAnimOP size");

void LoadEventCgSurface(CSurfaceBase* pSurf, int nCgId); // 0x1400d4000

#pragma warning(pop)
