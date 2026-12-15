#include "Base/UiLayout.h"

#include "ForceInformationView.h"

char* LongToString(int32_t nValue);

class CObject {
public:
    virtual ~CObject() {}
    virtual void vfunc_08() {}
    virtual const char* GetName() = 0; // slot 2 (+0x10)
};

enum EForce;
enum ETown;
enum EPerson;
enum ESeaArea;
enum EInfoLevel;
enum EForceRelation;

class CPerson : public CObject {
public:
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual BOOL IsPlayer(); // slot 12 (+0x60)

    EInfoLevel GetInfoLevel() const;       // 0x1401c9a10
    CSurface* CreateFaceSurface() const;   // 0x1401cb210
};

class CForce : public CObject {
public:
    ETown GetHomeTownID() const;                    // 0x140109f00
    int GetAttitude(EForce eForce) const;           // 0x14010a120
    EForceRelation GetRelation(EForce eForce) const;// 0x14010a440
    const char* GetRelationName(EForce eForce) const;// 0x14010a500
    uint32_t GetMoney() const;                      // 0x14010a5a0
    int GetSeaPower(ESeaArea eSeaArea) const;       // 0x14010a6b0
    int GetTotalSeaPower() const;                   // 0x14010a700
    CPerson* GetLeader() const;                     // 0x14010a840
    EPerson GetLeaderID() const;                    // 0x14010a8b0
    EForce GetOverlord() const;                     // 0x14010acf0
    BOOL IsPlayerOverlord() const;                  // 0x14010c190
};

class CTown : public CObject {
public:
};

struct SSeaAreaData {
    const char* GetName() const; // 0x1401114f0

    const char* m_pszName;
};

// External helpers
POINT operator-(const POINT& a, const POINT& b);                       // 0x14002c590
POINT ScalePoint(POINT pt, BOOL bScale);                               // 0x14002efa0
RECT MakeRectSize(const POINT& pos, const POINT& size);                // 0x1400308a0
CBalloon* GetBalloon();                                                // 0x14002f9a0
CPerson* GetPerson(int ePerson);                                       // 0x14002fdc0
CForce* GetForce(int eForce);                                          // 0x14008c7a0
CTown* GetTownByID(int eTown);                                         // 0x1400a8330
int GetPlayerForceIdHelper();                                          // 0x1400c6090
void DoPersonInformation(EPerson ePerson, int nMode, int nPriority);   // 0x1401d4db0
const SSeaAreaData* GetSeaAreaData(int eSeaArea);                      // 0x14020c3f0

#define GetTown GetTownByID
#define GetPlayerForce() (static_cast<EForce>(GetPlayerForceIdHelper()))
#define GetSeaArea(e) (GetSeaAreaData(e))
#define ShowPersonInformation(p, m, pr) DoPersonInformation(static_cast<EPerson>(p), static_cast<int>(reinterpret_cast<intptr_t>(static_cast<void*>(m))), (pr))

#define AS_CSIZE_PTR(expr) ((const CSize*)&(const POINT&)(expr))

// FUNCTION: DK4HD 0x14010e630
CFaceView::CFaceView(EPerson ePerson) {
    m_ePerson = ePerson;
}

// FUNCTION: DK4HD 0x14010e7e0
CForceInformationView::CForceInformationView()
    : m_aPos{
          { 0x41D, 0x047 }, { 0x442, 0x06D }, { 0x383, 0x207 }, { 0x2E3, 0x207 },
          { 0x41A, 0x207 }, { 0x26C, 0x207 }, { 0x26B, 0x1A0 }, { 0x26B, 0x164 },
          { 0x26B, 0x128 }, { 0x343, 0x1A0 }, { 0x3A6, 0x164 }, { 0x3A6, 0x128 },
          { 0x26B, 0x0D3 }, { 0x2FE, 0x0D2 }, { 0x29B, 0x07A }, { 0x48E, 0x203 },
          { 0x476, 0x1B6 }, { 0x210, 0x019 },
      }
    , m_aSize{
          { 0x12B, 0x170 }, { 0x0E5, 0x125 }, { 0x066, 0x020 }, { 0x023, 0x020 },
          { 0x053, 0x020 }, { 0x04B, 0x020 }, { 0x04B, 0x020 }, { 0x119, 0x020 },
          { 0x119, 0x020 }, { 0x0BB, 0x020 }, { 0x059, 0x020 }, { 0x059, 0x020 },
          { 0x077, 0x020 }, { 0x06F, 0x020 }, { 0x145, 0x023 }, { 0x0A8, 0x040 },
          { 0x0C0, 0x040 }, { 0x369, 0x269 },
      }
    , m_eForce(INVALID_FORCE) {
}

// FUNCTION: DK4HD 0x14010ef40
CFaceView::~CFaceView() {
}

// FUNCTION: DK4HD 0x14010f040
CForceInformationView::~CForceInformationView() {
}

// FUNCTION: DK4HD 0x14010f3d0
BOOL CForceInformationView::Create(EForce eForce, ESeaArea eSeaArea, int nPriority,
                                   const POINT* pPos, intptr_t nId, CView* pParent) {
    m_eForce = eForce;
    POINT size = ScalePoint(m_aSize[17], TRUE);
    BOOL bResult = CSurfaceSpriteView::Create(nPriority, MakeRectSize(*pPos, size), nId, pParent);
    if (bResult) {
        CForce* pForce = GetForce(eForce);
        if (pForce != NULL) {
            LoadG1TEx("InfoBox2.dk4", 0x26, NULL, NULL, 0, 0);
            CSurfaceTextArea cWriter(this);
            cWriter.SetTextColor(0xFFEAEAEA);

            CPerson* pLeader = pForce->GetLeader();
            if (pLeader != NULL) {
                int nInfoLevel = static_cast<int>(pLeader->GetInfoLevel());
                if (pLeader->IsPlayer()) {
                    nInfoLevel = 2;
                }

                cWriter.SetFontSize(AS_CSIZE_PTR(ScalePoint(POINT{ 0x10, 0x20 }, TRUE)));
                cWriter.SetTextColor(0xFFB0E2F5);

                POINT pos1 = ScalePoint(m_aPos[14] - m_aPos[17], TRUE);
                POINT size1 = ScalePoint(m_aSize[14], TRUE);
                cWriter.SetRect(MakeRectSize(pos1, size1));
                cWriter.SetPos(pos1);
                cWriter.DrawTextCenter(
                    (nInfoLevel > 0) ? pForce->GetName() : "\x81\x48",
                    FALSE,
                    static_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })),
                    NULL);

                ETown eHomeTown = static_cast<ETown>(pForce->GetHomeTownID());
                if (eHomeTown != INVALID_TOWN) {
                    pos1 = ScalePoint(m_aPos[12] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFEAEAEA);
                    cWriter.DrawText("\x96\x7b\x8b\x92\x92\x6e", FALSE, NULL);

                    pos1 = ScalePoint(m_aPos[13] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFB0E2F5);
                    cWriter.DrawText(GetTown(eHomeTown)->GetName(), FALSE, NULL);
                }

                if (nInfoLevel > 0) {
                    if (eSeaArea != INVALID_SEAAREA) {
                        pos1 = ScalePoint(m_aPos[8] - m_aPos[17], TRUE);
                        cWriter.SetPos(pos1);
                        cWriter.SetTextColor(0xFFEAEAEA);
                        cWriter.Printf("\x90\xa8\x97\xcd\x92\x6c(%s)", GetSeaArea(eSeaArea)->GetName());

                        pos1 = ScalePoint(m_aPos[11] - m_aPos[17], TRUE);
                        cWriter.SetPos(pos1);
                        cWriter.SetTextColor(0xFFB0E2F5);
                        cWriter.Printf("%s", LongToString(pForce->GetSeaPower(static_cast<ESeaArea>(eSeaArea))));
                    }

                    pos1 = ScalePoint(m_aPos[7] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFEAEAEA);
                    cWriter.DrawText("\x91\x8d\x8d\x87\x90\xa8\x97\xcd\x92\x6c", FALSE, NULL);

                    pos1 = ScalePoint(m_aPos[10] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFB0E2F5);
                    cWriter.Printf("%s", LongToString(pForce->GetTotalSeaPower()));

                    pos1 = ScalePoint(m_aPos[6] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFEAEAEA);
                    cWriter.DrawText("\x8b\xe0\x89\xdd", FALSE, NULL);

                    pos1 = ScalePoint(m_aPos[9] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFB0E2F5);
                    cWriter.Printf("%s\x96\x87", (nInfoLevel <= 1) ? "\x81\x48" : LongToString(pForce->GetMoney()));

                    pos1 = ScalePoint(m_aPos[5] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFEAEAEA);
                    cWriter.DrawText("\x8a\xd6\x8c\x57", FALSE, NULL);

                    DWORD dwRelColor = 0xFFB0E2F5;
                    if (pForce->GetOverlord() == GetPlayerForce()) {
                        dwRelColor = 0xFF00FFFF;
                    } else if (pForce->IsPlayerOverlord()) {
                        dwRelColor = 0xFF00C0FF;
                    } else {
                        switch (static_cast<int>(pForce->GetRelation(GetPlayerForce()))) {
                        case 2:
                            dwRelColor = 0xFF0000FF;
                            break;
                        case 1:
                            dwRelColor = 0xFFFFFF00;
                            break;
                        }
                    }
                    cWriter.SetTextColor(dwRelColor);

                    const char* pszRel = "\x81\x7c";
                    if (static_cast<EForce>(eForce) != GetPlayerForce()) {
                        pszRel = (pForce->GetOverlord() == GetPlayerForce())
                            ? "\x8e\x50\x89\xba"
                            : pForce->GetRelationName(GetPlayerForce());
                    }

                    pos1 = ScalePoint(m_aPos[3] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.DrawText(pszRel, FALSE, NULL);

                    pos1 = ScalePoint(m_aPos[2] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFEAEAEA);
                    cWriter.DrawText("\x97\x46\x8d\x44\x93\x78", FALSE, NULL);

                    pos1 = ScalePoint(m_aPos[4] - m_aPos[17], TRUE);
                    cWriter.SetPos(pos1);
                    cWriter.SetTextColor(0xFFB0E2F5);
                    if (static_cast<EForce>(eForce) == GetPlayerForce()) {
                        cWriter.DrawText("\x81\x7c", FALSE, NULL);
                    } else {
                        cWriter.Printf("%s", LongToString(pForce->GetAttitude(GetPlayerForce())));
                    }

                    pos1 = ScalePoint(m_aPos[1] - m_aPos[17], TRUE);
                    size1 = ScalePoint(m_aSize[1], TRUE);
                    CSurface* pFaceSurf = pLeader->CreateFaceSurface();
                    RECT rcFace;
                    rcFace = MakeRectSize(pos1, size1);
                    CopyFrom(pFaceSurf, &rcFace, NULL);
                    delete pFaceSurf;

                    pos1 = ScalePoint(m_aPos[0] - m_aPos[17], TRUE);
                    size1 = ScalePoint(m_aSize[0], TRUE);
                    RECT rcFrame;
                    rcFrame = MakeRectSize(pos1, size1);
                    CSurface* pFrameSurf = new CSurface();
                    pFrameSurf->LoadFromFile("FirstGrp.dk4", 0x17, 0, 0);
                    CopyFrom(pFrameSurf, &rcFrame, NULL);
                    delete pFrameSurf;

                    if (nInfoLevel >= 2) {
                        CFaceView* pFaceView = new CFaceView(static_cast<EPerson>(pForce->GetLeaderID()));
                        pFaceView->Create(rcFace, 0, this);
                        pFaceView->Open();

                        CStandardGraphicalButton* pLeaderBtn = new CStandardGraphicalButton();
                        pos1 = ScalePoint(m_aPos[16] - m_aPos[17], TRUE);
                        size1 = ScalePoint(m_aSize[16], TRUE);
                        RECT rcLeaderButton;
                        rcLeaderButton = MakeRectSize(pos1, size1);
                        pLeaderBtn->Create(nPriority, rcLeaderButton, 1, this,
                                           "InfoBox.dk4", 0x20,
                                           "\x91\x8d\x90\x83\x8f\xee\x95\xf1",
                                           TRUE, NULL, 0);
                        pLeaderBtn->Open();
                    }
                }
            }

            CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
            POINT posClose = ScalePoint(m_aPos[15] - m_aPos[17], TRUE);
            POINT sizeClose = ScalePoint(m_aSize[15], TRUE);
            RECT rcCloseButton;
            rcCloseButton = MakeRectSize(posClose, sizeClose);
            pCloseBtn->Create(nPriority, rcCloseButton, 2, this,
                              "InfoBox.dk4", 0x3B,
                              "\x95\xc2\x82\xb6\x82\xe9",
                              TRUE, NULL, 0);
            pCloseBtn->Open();
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140111110
void CForceInformationView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140111180
void ShowForceInformation(EForce eForce, const POINT* pPos, int nPriority, ESeaArea eSeaArea) {
    CForceInformationView* pView = new CForceInformationView();
    if (pView->Create(eForce, eSeaArea, nPriority, pPos, -1, NULL)) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
    }
    pView->Release();
    delete pView;
}

// FUNCTION: DK4HD 0x1401113e0
void CForceInformationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
    case 1: {
        EPerson eLeader = static_cast<EPerson>(GetForce(m_eForce)->GetLeaderID());
        if (eLeader != INVALID_PERSON) {
            ShowPersonInformation(eLeader, NULL, GetPriority());
        }
        break;
    }
    default:
        EndModal(nId, TRUE);
        break;
    }
}

// FUNCTION: DK4HD 0x1401114f0
const char* SSeaAreaData::GetName() const {
    return m_pszName;
}

// FUNCTION: DK4HD 0x140111530
BOOL CForceInformationView::IsDraggable() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140111570
BOOL CForceInformationView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140111590
void CForceInformationView::OnClose() {
    CSurfaceSpriteView::OnClose();
    GetBalloon()->Resume();
}

// FUNCTION: DK4HD 0x140111610
void CFaceView::OnMouseOver(BOOL bOver) {
    if (bOver) {
        if (m_ePerson != INVALID_PERSON) {
            CPoint pos = GetScreenPos();
            pos.y += GetSize().y;
            GetBalloon()->Show(GetPerson(m_ePerson), pos, 2, 0, -4, NULL);
        }
    } else {
        GetBalloon()->Hide();
    }
}

// FUNCTION: DK4HD 0x140111790
void CForceInformationView::OnOpen() {
    CSurfaceSpriteView::OnOpen();
    GetBalloon()->Suspend();
}
