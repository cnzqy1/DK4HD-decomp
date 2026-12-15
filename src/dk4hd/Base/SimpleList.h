#pragma once

#include "BaseTypes.h"

class CSimpleLink {
public:
    CSimpleLink();
    virtual ~CSimpleLink();

    CSimpleLink* m_pPrev; // +0x08
    CSimpleLink* m_pNext; // +0x10
};
static_assert(sizeof(CSimpleLink) == 0x18, "CSimpleLink size");

class CSimpleList {
public:
    CSimpleList();
    virtual ~CSimpleList();

    BOOL AddTail(CSimpleLink* pLink);
    BOOL InsertAfter(CSimpleLink* pLink, CSimpleLink* pTarget);
    BOOL AddHead(CSimpleLink* pLink);
    BOOL Find(CSimpleLink* pLink);
    BOOL Remove(CSimpleLink* pLink);
    void Check();

    BOOL Add(CSimpleLink* pLink) { // 0x140044390
        return AddHead(pLink);
    }
    CSimpleLink* GetHead() const {
        return m_pHead;
    }
    CSimpleLink* GetTail() {
        return m_pTail;
    }
    CSimpleLink* GetNext(CSimpleLink* pLink) {
        return pLink->m_pNext;
    }
    CSimpleLink* GetPrev(CSimpleLink* pLink) {
        return pLink->m_pPrev;
    }

    CSimpleLink* m_pHead; // +0x08
    CSimpleLink* m_pTail; // +0x10
};
static_assert(sizeof(CSimpleList) == 0x18, "CSimpleList size");
