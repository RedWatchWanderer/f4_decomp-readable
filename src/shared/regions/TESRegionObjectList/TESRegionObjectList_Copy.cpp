#include "f4_common.h"
// addr: 0x140295fc0
// src: PC_PDB_2019 0x140295fc0
// src: public symbol name, PC_PDB_2019 0x140295fc0

// TESRegionObject
class LocalTESRegionObject
{
public:
    virtual ~LocalTESRegionObject();

    // Copy
    LocalTESRegionObject* TESRegionObject_Copy(bool abCopyChildren, LocalTESRegionObject* apParent) const;
};

// BSSimpleList<TESRegionObject*>
struct LocalBSSimpleList
{
    LocalTESRegionObject* m_item;
    LocalBSSimpleList* m_pkNext;

    LocalBSSimpleList()
    {
        m_item = 0;
        m_pkNext = 0;
    }
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

// TESRegionObjectList
class TESRegionObjectList : public LocalBSSimpleList
{
public:
    TESRegionObjectList(bool abOwns)
        : bOwnsTESRegionObjectMemory(abOwns)
        , iCount(0)
    {
    }

    virtual ~TESRegionObjectList();

    // Copy
    TESRegionObjectList* Copy(TESRegionObjectList* apCopyInto);
    // Add
    bool Add(LocalTESRegionObject* apObject);

    bool bOwnsTESRegionObjectMemory;  // 0x18
    unsigned int iCount;              // 0x1C
};

TESRegionObjectList* TESRegionObjectList::Copy(TESRegionObjectList* apCopyInto)
{
    LocalBSSimpleList* pNode = this ? static_cast<LocalBSSimpleList*>(this) : 0;
    TESRegionObjectList* pList = apCopyInto;
    if (!pList)
        pList = new TESRegionObjectList(bOwnsTESRegionObjectMemory);
    for (; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        LocalTESRegionObject* pObject = pNode->m_item;
        if (pList->bOwnsTESRegionObjectMemory)
        {
            LocalTESRegionObject* pCopy = pObject->TESRegionObject_Copy(true, 0);
            if (!pList->Add(pCopy) && pCopy)
                delete pCopy;
        }
        else
        {
            pList->Add(pObject);
        }
    }
    return pList;
}
