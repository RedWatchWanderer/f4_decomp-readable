#include "f4_common.h"
#include "MemoryManager.h"
// addr: 0x140295fc0
// src: PC_PDB_2019 0x140295fc0
// src: public symbol name, PC_PDB_2019 0x140295fc0

// TESRegionObject
class TESRegionObject
{
public:
    virtual ~TESRegionObject();

    // Copy
    TESRegionObject* TESRegionObject_Copy(bool abCopyChildren, TESRegionObject* apParent) const;
};

// BSSimpleList<TESRegionObject*>
struct LocalBSSimpleList
{
    TESRegionObject* m_item;
    LocalBSSimpleList* m_pkNext;

    LocalBSSimpleList()
    {
        m_item = 0;
        m_pkNext = 0;
    }
};

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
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
    bool Add(TESRegionObject* apObject);

    bool bOwnsTESRegionObjectMemory;  // 0x18
    unsigned int iCount;              // 0x1C
};

TESRegionObjectList* TESRegionObjectList::Copy(TESRegionObjectList* apCopyInto)
{
    LocalBSSimpleList* pcurrent = this ? this : 0;
    TESRegionObjectList* pList = apCopyInto;
    if (!pList)
        pList = new TESRegionObjectList(bOwnsTESRegionObjectMemory);
    for (; pcurrent && pcurrent->m_item; pcurrent = pcurrent->m_pkNext)
    {
        TESRegionObject* pObject = pcurrent->m_item;
        if (pList->bOwnsTESRegionObjectMemory)
        {
            TESRegionObject* pCopy = pObject->TESRegionObject_Copy(true, 0);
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
