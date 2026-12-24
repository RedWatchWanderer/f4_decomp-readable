// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x1407c27c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTerrainManager_KillSDM {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) int32_t etMemContextS_2;

struct AutoMemContext {
    int32_t previous;
    AutoMemContext(int32_t aiContext)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }
    ~AutoMemContext()
    {
        etMemContextS_2 = previous;
    }
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    static MultiCellVisibilityData* GetSingleton();
    void UnregisterDynamicObject(NiAVObject* apObject);
};
}

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abFull);
};

class BSDistantObjectInstanceRenderer {
public:
    ~BSDistantObjectInstanceRenderer();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

extern NiPointer<NiAVObject> BGSTerrainManager_spTreeNode;
extern NiPointer<NiAVObject> BGSTerrainManager_spLODLandRoot;
extern NiPointer<NiAVObject> BGSTerrainManager_spLODObjectRoot;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_31;
inline BSPrecomputedVisibility::MultiCellVisibilityData* BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_31;
}
extern BSDistantObjectInstanceRenderer* BSDistantObjectInstanceRenderer_pInstance;
extern BSTArray<uint32_t>* BGSTerrainManager_pUpdateManager;

class BGSTerrainManager {
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x1407c27c0
void BGSTerrainManager::KillSDM()
{
    AutoMemContext memContext(0x51);

    BGSTerrainManager_spTreeNode = 0;

    if (BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()) {
        if (BGSTerrainManager_spLODLandRoot)
            BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()->UnregisterDynamicObject(BGSTerrainManager_spLODLandRoot);
        if (BGSTerrainManager_spLODObjectRoot)
            BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()->UnregisterDynamicObject(BGSTerrainManager_spLODObjectRoot);
    }

    BGSTerrainManager_spLODObjectRoot = 0;
    BGSTerrainManager_spLODLandRoot = 0;

    BGSDistantTreeBlock::DeallocateStaticData();
    BGSTerrainChunk::DeallocateStaticData(true);

    delete BSDistantObjectInstanceRenderer_pInstance;
    delete BGSTerrainManager_pUpdateManager;
}
}   // namespace ns_BGSTerrainManager_KillSDM
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
