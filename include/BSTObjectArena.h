// BSTObjectArena.h: the engine's queue of objects BSTObjectArena<T, Alloc, N> (in the original: bscore/BSTObjectArena.h), one
// definition for all its types. The objects lie in pages of N; new ones are added behind the last one and the oldest one is
// taken away first. Pages that became empty are kept for reuse (pAvail) or given back to the allocator.
// Names and parameters are those of the original type records (1.10.155).
#pragma once
#include <new>
#include "f4_common.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"

template<int Alignment> struct BSTObjectArenaScrapAlignAlloc : private BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAlignAlloc() {}
    ~BSTObjectArenaScrapAlignAlloc() {}
    void* Allocate(unsigned int auiSize) const { return pScrapHeap->Allocate(auiSize, Alignment); }
    void Deallocate(void* apBlock) const { pScrapHeap->Deallocate(apBlock); }
};

template<int Alignment> struct BSTObjectArenaHeapAlignAlloc
{
    BSTObjectArenaHeapAlignAlloc() {}
    ~BSTObjectArenaHeapAlignAlloc() {}
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apBlock) const;
};

template<class T, class Alloc, unsigned int N> class BSTObjectArena : protected Alloc
{
public:
    static const unsigned __int64 BufferSizeC = sizeof(T) * N;

    struct Page
    {
        Page(Page**& arpTail) : pNext(0)
        {
            *arpTail = this;
            arpTail = &pNext;
        }

        char cBuffer[BufferSizeC];   // room for N objects
        Page* pNext;
    };

    // Goes over the objects from the oldest to the newest. The iterator behind the last object has no page.
    struct Iterator
    {
        Iterator() : pCurrPos(0), pCurrPage(0) {}
        Iterator(const Iterator& arCopy) : pCurrPos(arCopy.pCurrPos), pCurrPage(arCopy.pCurrPage) {}
        const Iterator& operator=(const Iterator& arCopy)
        {
            pCurrPos = arCopy.pCurrPos;
            pCurrPage = arCopy.pCurrPage;
            return *this;
        }
        bool operator==(const Iterator& arRhs) const { return pCurrPos == arRhs.pCurrPos; }
        bool operator!=(const Iterator& arRhs) const { return !(*this == arRhs); }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }
        T* operator->() { return pCurrPos; }
        const T* operator->() const { return pCurrPos; }
        T& operator*() { return *pCurrPos; }
        const T& operator*() const { return *pCurrPos; }

        T* pCurrPos;
        Page* pCurrPage;

    private:
        friend class BSTObjectArena;
        Iterator(T* apPos, Page* apPage) : pCurrPos(apPos), pCurrPage(apPage) {}
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { Clear(true); }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }

    // Adds an object at the end and returns its index, or its place.
    unsigned int Add(const T& arElem)
    {
        new (Reserve()) T(arElem);
        return Size - 1;
    }
    unsigned int Add(T&& arElem)
    {
        new (Reserve()) T(static_cast<T&&>(arElem));
        return Size - 1;
    }
    template<class A1> unsigned int Add(A1 aArg1)   // the object is made from the argument
    {
        new (Reserve()) T(aArg1);
        return Size - 1;
    }
    template<class A1, class A2> unsigned int Add(A1 aArg1, A2 aArg2)
    {
        new (Reserve()) T(aArg1, aArg2);
        return Size - 1;
    }
    T* Allocate() { return new (Reserve()) T; }
    T* Allocate(const T& arElem) { return new (Reserve()) T(arElem); }
    template<class A1> T* Allocate(const A1& arArg1) { return new (Reserve()) T(arArg1); }

    // Takes the oldest object away.
    void ClearFront(bool abFreeMemory)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFreeMemory);
        --Size;
    }

    // Takes all objects away; the pages are given back to the allocator (abFreeMemory) or kept for reuse.
    void Clear(bool abFreeMemory)
    {
        while (!QEmpty())
            ClearFront(abFreeMemory);
        while (pHead)
            RemoveHeadPage(abFreeMemory);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory)
        {
            while (pAvail)
            {
                Page* pnext = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = pnext;
            }
        }
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }
    Iterator End() const
    {
        char* pcurrPos = pCurrAddPos;
        if (pCurr && pcurrPos >= PageEnd(pCurr) && pCurr->pNext)
            pcurrPos = pCurr->pNext->cBuffer;
        return Iterator(reinterpret_cast<T*>(pcurrPos), 0);
    }
    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }
    const T& QFront() const { return *reinterpret_cast<const T*>(pCurrHeadPos); }

private:
    static const char* PageEnd(const Page* apPage) { return apPage->cBuffer + BufferSizeC; }
    static const T* PageEndT(const Page* apPage) { return reinterpret_cast<const T*>(PageEnd(apPage)); }

    // Room for one more object at the end; begins a new page when the last one is full.
    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pnewPage = pAvail;
            if (pnewPage)
                pAvail = pnewPage->pNext;
            else
                pnewPage = static_cast<Page*>(Alloc::Allocate(sizeof(Page)));
            pCurr = new (pnewPage) Page(ppTail);
            pCurrAddPos = pCurr->cBuffer;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }
        void* presult = pCurrAddPos;
        ++Size;
        pCurrAddPos += sizeof(T);
        return presult;
    }

    // Takes the first page away; the front moves to the next one.
    void RemoveHeadPage(bool abFreeMemory)
    {
        Page* pnext = pHead->pNext;
        if (pHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pnext->cBuffer;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pHead);
        }
        else
        {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pnext;
    }

    Page* pHead;          // the page of the oldest object
    Page** ppTail;        // where the next page is linked
    Page* pCurr;          // the page that is being filled
    Page* pAvail;         // empty pages for reuse
    char* pCurrAddPos;    // the place of the next new object
    char* pCurrHeadPos;   // the oldest object
    unsigned int Size;    // number of objects
};
