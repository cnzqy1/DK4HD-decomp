#pragma once

#include "SelectShip.h"
#include "SaveDataFile.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CSelectFleetDrawLine : public COLBDrawLine {
public:
    CSelectFleetDrawLine();                                                    // 0x140215ed0
    virtual void Draw(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                      const RECT& rcLine, BOOL bFocus, BOOL bSelect);          // 0x140219920
    // compiler-generated dtor: 0x140216fc0
};
static_assert(sizeof(CSelectFleetDrawLine) == 0x08, "CSelectFleetDrawLine size");

class CSelectObjectFuncView : public CSelectObjectView {
public:
    CSelectObjectFuncView();                                                   // 0x140216330
    virtual ~CSelectObjectFuncView();                                          // 0x1402172a0

    BOOL Create(COLBDrawLine* pDrawer, int nPriority);                         // 0x140218040
    BOOL Create(const int* panObjectKey, int nCount, COLBDrawLine* pDrawer,
                const POINT* pPos, int nPriority, BOOL bCancel);               // 0x1402180d0

    int m_anObjectKey[0xCF];                                                   // +0x138..+0x473
    int m_nObjectCount;                                                        // +0x474
};
static_assert(sizeof(CSelectObjectFuncView) == 0x570, "CSelectObjectFuncView size");
static_assert(offsetof(CSelectObjectFuncView, m_anObjectKey) == 0x138, "m_anObjectKey");
static_assert(offsetof(CSelectObjectFuncView, m_nObjectCount) == 0x474, "m_nObjectCount");

class CSelectFleetView : public CSelectObjectFuncView {
public:
    CSelectFleetView();                                                        // 0x140215f30
    virtual ~CSelectFleetView();                                               // 0x140217000

    BOOL Create(const int* paeFleet, int nCount, int nPriority,
                COLBDrawLine* pDrawer);                                        // 0x140217e50
};
static_assert(sizeof(CSelectFleetView) == 0x570, "CSelectFleetView size");

class CSelectForceView : public CSelectObjectFuncView {
public:
    CSelectForceView();                                                        // 0x140216130
    virtual ~CSelectForceView();                                               // 0x140217150

    BOOL Create(const int* paeForce, int nCount, int nPriority);               // 0x140217f50
};
static_assert(sizeof(CSelectForceView) == 0x570, "CSelectForceView size");

class CSelectTownView : public CSelectObjectFuncView {
public:
    CSelectTownView();                                                         // 0x140216d60
    virtual ~CSelectTownView();                                                // 0x140217540

    BOOL Create(const int* paeTown, int nCount, int nPriority);                // 0x140219320
};
static_assert(sizeof(CSelectTownView) == 0x570, "CSelectTownView size");

class CSaveDataScrollView : public CScrollBarView {
public:
    // compiler-generated ctor: 0x140215bb0
    // compiler-generated dtor: 0x140216f80

    virtual void LoadSurfaces(const RECT& rc);                                 // 0x14021b7d0

    POINT m_aPos[5] = {                                                        // +0xD8..+0xFF
        { 0x632, 0x92 },
        { 0x632, 0x91 },
        { 0x632, 0xA7 },
        { 0x632, 0x1C7 },
        { 0x61B, 0x68 },
    };
    POINT m_aSize[5] = {                                                       // +0x100..+0x127
        { 0x2E, 0x35A },
        { 0x2E, 0x16 },
        { 0x2E, 0x0A },
        { 0x2E, 0x16 },
        { 0x5E, 0x38C },
    };
};
static_assert(sizeof(CSaveDataScrollView) == 0x1E8, "CSaveDataScrollView size");
static_assert(offsetof(CSaveDataScrollView, m_aPos) == 0xD8, "CSaveDataScrollView::m_aPos");
static_assert(offsetof(CSaveDataScrollView, m_aSize) == 0x100, "CSaveDataScrollView::m_aSize");

class CSelectSaveDataView : public CSurfaceSpriteView {
public:
    CSelectSaveDataView();                                                     // 0x140216540
    virtual ~CSelectSaveDataView();                                            // 0x1402173f0

    virtual void Release();                                                    // 0x140219460
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14021b230
    virtual CView* GetCancelView();                                            // 0x14021b470
    virtual CView* GetFirstFocusView();                                        // 0x14021b540
    virtual CView* GetDefaultFocusView();                                      // 0x14021b720
    virtual BOOL OnKey(const DWORD* pKey);                                     // 0x14021beb0

    BOOL Create(const SSaveDataHeader* pSaveData, const BOOL* pbValid,
                int nCount, BOOL bLoadMode, int nPriority, int nInitIndex);    // 0x140218160
    void DrawSaveSlot(const RECT& rcSlot, int nIndex);                         // 0x140219fb0
    void DrawAllSlots();                                                       // 0x14021afc0

    POINT m_aPos[21];                                                          // +0xB0..+0x157
    POINT m_aSize[21];                                                         // +0x158..+0x1FF
    int m_nSaveCount;                                                          // +0x200
    int m_nPad204;                                                             // +0x204
    const SSaveDataHeader* m_pSaveData;                                        // +0x208
    const BOOL* m_pbValid;                                                     // +0x210
    BOOL m_bLoadMode;                                                          // +0x218
    int m_nNewestIndex;                                                        // +0x21C
    int m_nFocusIndex;                                                         // +0x220
    int m_nPad224;                                                             // +0x224
    CSaveDataScrollView* m_pScrollBar;                                         // +0x228
    CPushButton* m_apBtn[5];                                                   // +0x230..+0x257
    CStandardGraphicalButton* m_pCancelBtn;                                    // +0x258
    CSurface* m_pNumSurf;                                                      // +0x260
};
static_assert(sizeof(CSelectSaveDataView) == 0x360, "CSelectSaveDataView size");
static_assert(offsetof(CSelectSaveDataView, m_aPos) == 0xB0, "m_aPos");
static_assert(offsetof(CSelectSaveDataView, m_aSize) == 0x158, "m_aSize");
static_assert(offsetof(CSelectSaveDataView, m_nSaveCount) == 0x200, "m_nSaveCount");
static_assert(offsetof(CSelectSaveDataView, m_pSaveData) == 0x208, "m_pSaveData");
static_assert(offsetof(CSelectSaveDataView, m_pScrollBar) == 0x228, "m_pScrollBar");
static_assert(offsetof(CSelectSaveDataView, m_apBtn) == 0x230, "m_apBtn");
static_assert(offsetof(CSelectSaveDataView, m_pCancelBtn) == 0x258, "m_pCancelBtn");
static_assert(offsetof(CSelectSaveDataView, m_pNumSurf) == 0x260, "m_pNumSurf");

int SelectFleet(const int* paeFleet, int nCount, int nPriority);               // 0x14021c090
int SelectForce(const int* paeForce, int nCount, int nPriority);               // 0x14021c1e0
int SelectSaveData(const SSaveDataHeader* pSaveData, const BOOL* pbValid,
                   int nCount, BOOL bLoadMode, int nPriority, int nInitIndex); // 0x14021c310
int SelectTown(const int* paeTown, int nCount, int nPriority);                 // 0x14021c500

#pragma warning(pop)
