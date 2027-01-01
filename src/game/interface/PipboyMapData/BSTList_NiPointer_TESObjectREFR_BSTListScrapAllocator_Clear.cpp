// src: PC_PDB_2019 0x140c2df80
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/ScrapHeap.h"

class BSTListScrapAllocator
{
public:
    static void Deallocate(void* apMemory)
    {
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apMemory);
    }
};

template <class T, class A>
class BSTList
{
public:
    struct Node
    {
        Node* pNext;
        Node* pPrev;
        T Data;
    };

    void Clear();

    Node* pList;
};

template <class T, class A>
void BSTList<T, A>::Clear()
{
    if (pList) {
        Node* pcurrent = pList->pNext;
        while (pcurrent != pList) {
            Node* pNext = pcurrent->pNext;
            pcurrent->Data.~T();
            A::Deallocate(pcurrent);
            pcurrent = pNext;
        }
        pList->pPrev = pList;
        pList->pNext = pList;
    }
}

template void BSTList<NiPointer<TESObjectREFR>, BSTListScrapAllocator>::Clear();
