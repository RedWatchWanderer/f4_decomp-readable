#include "f4_common.h"
#include "MemoryManager.h"
#include "types/ContainerItemExtra.h"

extern __declspec(thread) unsigned etMemContextS;

enum HeapAllocation { kGameHeap };
inline void *operator new[](size_t size, HeapAllocation)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}
struct MemoryContext
{
    unsigned previous;
    MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};
class TESBoundObject;
struct CONTAINER_OBJECT_FILE
{
    unsigned iObjectID;
    int iCount;
};
class ContainerObject
{
public:
    int i_count;
    TESBoundObject *pObj;
    ContainerItemExtra *pItemExtra;
    ContainerObject() : i_count(1), pObj(0), pItemExtra(0) {}
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
class TESContainer
{
public:
    virtual ~TESContainer();
    ContainerObject **pContainerObjectsA;
    unsigned uiNumContainerObjects;
    ContainerObject *AddObject(CONTAINER_OBJECT_FILE *apCOFile);
};

// src: PC_PDB_2019 0x14014eba0
ContainerObject *TESContainer::AddObject(CONTAINER_OBJECT_FILE *apCOFile)
{
    MemoryContext context(0x62);
    if (!apCOFile)
        return 0;

    ContainerObject *pCO = new ContainerObject;
    pCO->pObj = reinterpret_cast<TESBoundObject *>(static_cast<uintptr_t>(apCOFile->iObjectID));
    pCO->i_count = apCOFile->iCount;

    bool inserted = false;
    for (unsigned i = 0; i < uiNumContainerObjects; ++i) {
        if (!pContainerObjectsA[i]) {
            pContainerObjectsA[i] = pCO;
            i = uiNumContainerObjects;
            inserted = true;
        }
    }
    if (!inserted) {
        ContainerObject **objects = new (kGameHeap) ContainerObject *[uiNumContainerObjects + 1];
        objects[0] = pCO;
        for (unsigned i = 0; i < uiNumContainerObjects; ++i)
            objects[i + 1] = pContainerObjectsA[i];
        ContainerObject **old = pContainerObjectsA;
        MemoryManager::Instance().Deallocate(old, false);
        ++uiNumContainerObjects;
        pContainerObjectsA = objects;
    }
    return pCO;
}
