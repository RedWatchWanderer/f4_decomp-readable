#include "f4_common.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x140319620
// Shared/TESForms/Objects/TESFurniture.cpp

class ContainerObject;


class TESContainer : public BaseFormComponent
{
public:
    void AllocateNewContainerArray(unsigned int auiCount);

    ContainerObject** pContainerObjectsA;  // 0x08
    unsigned int uiNumContainerObjects;    // 0x10
};

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

void TESContainer::AllocateNewContainerArray(unsigned int auiCount)
{
    if (pContainerObjectsA || auiCount == 0)
        return;

    pContainerObjectsA = new ContainerObject*[auiCount];
    memset(pContainerObjectsA, 0, auiCount * sizeof(ContainerObject*));
    uiNumContainerObjects = auiCount;
}
