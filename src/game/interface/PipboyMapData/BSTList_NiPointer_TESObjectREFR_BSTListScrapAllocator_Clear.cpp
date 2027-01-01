// src: PC_PDB_2019 0x140c2df80
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/ScrapHeap.h"

extern "C" char MemoryManager_Instance_cbuffer[];            // the memory manager singleton
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // its initialisation state
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);   // MemoryManager::UpdateInitState



class BSTListScrapAllocator
{
public:
    static void Deallocate(void* apMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->GetThreadScrapHeap()->Deallocate(apMemory);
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
        Node* pNode = pList->pNext;
        while (pNode != pList) {
            Node* pNext = pNode->pNext;
            pNode->Data.~T();
            A::Deallocate(pNode);
            pNode = pNext;
        }
        pList->pPrev = pList;
        pList->pNext = pList;
    }
}

template void BSTList<NiPointer<TESObjectREFR>, BSTListScrapAllocator>::Clear();
