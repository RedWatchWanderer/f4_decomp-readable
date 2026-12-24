// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412906b0
namespace ns_BSTArray_Add_LoadedInventoryModel {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
struct RefPtr {
    RefPtr(const RefPtr& other) {
        NiRefObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;
};

struct EffectArray;
void BSTArray_ConstructItems_LoadedInventoryModel(EffectArray* array, uint32_t index, uint32_t count, void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

struct EffectArray {
    uint32_t BSTArray_Add_LoadedInventoryModel(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a 0xa0-byte effect entry and initialises it; returns its index or -1.
uint32_t EffectArray::BSTArray_Add_LoadedInventoryModel(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, 0xa0);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_LoadedInventoryModel(this, index, 1, first, second, pointer, strength, third, fourth);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_LoadedInventoryModel
