// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <windows.h>

// @f4 0x1404e4420
namespace ns_Script_AddPendingDisabledReference {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class TESObjectREFR;

void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* apList, void (*apDeleter)(TESObjectREFR*, void*), void* apData);

template <class T>
__forceinline void DeleteListNode(BSSimpleList<T>* apNode)
{
    BSSimpleList_TESObjectREFR_RemoveAll(apNode, 0, 0);
    MemoryManager::GetSingleton().Deallocate(apNode, false);
}

template <class T>
__forceinline void ListRemove(BSSimpleList<T>& arList, const T& arItem)
{
    BSSimpleList<T>* pnext = arList.m_pkNext;
    if (!pnext && !arList.m_item)
        return;

    BSSimpleList<T>* pcurrent = &arList;
    BSSimpleList<T>* pprev = &arList;
    while (pcurrent && pcurrent->m_item != arItem) {
        pprev = pcurrent;
        pcurrent = pcurrent->m_pkNext;
    }
    if (!pcurrent)
        return;

    if (pcurrent == &arList) {
        if (pnext) {
            arList.m_pkNext = pnext->m_pkNext;
            arList.m_item = pnext->m_item;
            pnext->m_pkNext = 0;
            DeleteListNode(pnext);
        } else {
            arList.m_item = 0;
        }
    } else {
        pprev->m_pkNext = pcurrent->m_pkNext;
        pcurrent->m_pkNext = 0;
        DeleteListNode(pcurrent);
    }
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pnode = (BSSimpleList<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false);
        if (pnode) {
            pnode->m_item = arList.m_item;
            pnode->m_pkNext = 0;
        } else {
            pnode = 0;
        }
        pnode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pnode;
    }
    arList.m_item = arItem;
}

class BSCriticalSectionLock {
public:
    BSCriticalSectionLock(CRITICAL_SECTION* apSection) : pSection(apSection) { EnterCriticalSection(pSection); }
    ~BSCriticalSectionLock() { LeaveCriticalSection(pSection); }

    CRITICAL_SECTION* pSection;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToDisable;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToEnable;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToFadeDisable;

class Script {
public:
    static void AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade);
    static bool IsPendingDisabledReference(TESObjectREFR* apRef);
    static bool IsPendingFadeDisabledReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404e4420
void Script::AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade)
{
    BSCriticalSectionLock lock(&Script_ScriptRefListCrit);
    if (apRef) {
        ListRemove(Script_ReferencesToEnable, apRef);
        if (!abFade) {
            if (!IsPendingDisabledReference(apRef))
                ListAddHead(Script_ReferencesToDisable, apRef);
        } else {
            if (!IsPendingFadeDisabledReference(apRef))
                ListAddHead(Script_ReferencesToFadeDisable, apRef);
        }
    }
}
}   // namespace ns_Script_AddPendingDisabledReference
