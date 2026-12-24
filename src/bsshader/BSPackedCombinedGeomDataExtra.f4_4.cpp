// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x142846380
namespace ns_BSPackedCombinedSharedGeomDataExtra_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class BSPackedCombinedGeomDataExtra : public NiObject {
public:
    // BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra  // src: PC_PDB_2019 0x14283ff40
    BSPackedCombinedGeomDataExtra();
    uint8_t pad010[0xA0];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra {
public:
    BSPackedCombinedSharedGeomDataExtra() : field0b0(0) {}
    static NiObject* CreateObject();

    void* field0b0;  // src: reasoned (+0xb0)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x142846380
NiObject* BSPackedCombinedSharedGeomDataExtra::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(BSPackedCombinedSharedGeomDataExtra), 0, false);
    if (memory) {
        return new (memory) BSPackedCombinedSharedGeomDataExtra;
    }
    return 0;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_CreateObject
