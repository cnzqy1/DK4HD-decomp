#include "SimpleList.h"

// FUNCTION: DK4HD 0x14005da10
CSimpleLink::CSimpleLink() {
    m_pPrev = NULL;
    m_pNext = NULL;
}

// FUNCTION: DK4HD 0x14005da60
CSimpleList::CSimpleList() {
    m_pHead = NULL;
    m_pTail = NULL;
}

// FUNCTION: DK4HD 0x14005dab0
CSimpleLink::~CSimpleLink() {
}

// FUNCTION: DK4HD 0x14005dad0
CSimpleList::~CSimpleList() {
}

// FUNCTION: DK4HD 0x14005dbd0
BOOL CSimpleList::AddTail(CSimpleLink* pLink) {
    if (pLink) {
        if (!m_pHead) {
            m_pHead = pLink;
            m_pTail = pLink;
        } else {
            CSimpleLink* pOld = m_pTail;
            m_pTail = pLink;
            m_pTail->m_pPrev = pOld;
            pOld->m_pNext = m_pTail;
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005dca0
BOOL CSimpleList::InsertAfter(CSimpleLink* pLink, CSimpleLink* pTarget) {
    if (pLink && pTarget) {
        CSimpleLink* pNext = pTarget->m_pNext;
        pLink->m_pPrev = pTarget;
        pTarget->m_pNext = pLink;
        pLink->m_pNext = pNext;
        if (pNext) {
            pNext->m_pPrev = pLink;
        } else {
            m_pTail = pLink;
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005dd70
BOOL CSimpleList::AddHead(CSimpleLink* pLink) {
    if (pLink) {
        if (!m_pHead) {
            m_pHead = pLink;
            m_pTail = pLink;
        } else {
            CSimpleLink* pOld = m_pHead;
            m_pHead = pLink;
            m_pHead->m_pNext = pOld;
            pOld->m_pPrev = m_pHead;
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005de40
BOOL CSimpleList::Find(CSimpleLink* pLink) {
    CSimpleLink* p = m_pHead;
    while (p) {
        if (p == pLink) {
            return TRUE;
        }
        p = p->m_pNext;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005dec0
BOOL CSimpleList::Remove(CSimpleLink* pLink) {
    if (pLink) {
        CSimpleLink* pPrev = pLink->m_pPrev;
        CSimpleLink* pNext = pLink->m_pNext;
        if (pPrev) {
            pPrev->m_pNext = pNext;
        } else {
            m_pHead = pLink->m_pNext;
        }
        if (pNext) {
            pNext->m_pPrev = pPrev;
        } else {
            m_pTail = pLink->m_pPrev;
        }
        pLink->m_pPrev = NULL;
        pLink->m_pNext = NULL;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005dfc0
void CSimpleList::Check() {
    CSimpleLink* p = m_pHead;
    if (p) {
        while (p->m_pNext) {
            p = p->m_pNext;
        }
    }
    p = m_pTail;
    if (p) {
        while (p->m_pPrev) {
            p = p->m_pPrev;
        }
    }
}
