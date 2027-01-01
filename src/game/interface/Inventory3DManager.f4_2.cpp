// Functions of game/interface/Inventory3DManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412906b0  bscore/BSTArray.inl:689
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// A counted pointer.  src: modding community (NiPointer)
struct RefPtr {
    RefPtr(const RefPtr& other) {
        NiRefObject* held = other.m_pObject;
        if (held) {
            _InterlockedIncrement(&held->m_uiRefCount);
        }
        m_pObject = held;
    }
    ~RefPtr() {
        NiRefObject* held = m_pObject;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* m_pObject;
};

struct EffectArray;
void BSTArray_ConstructItems_LoadedInventoryModel(EffectArray* array, uint32_t index, uint32_t count, void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

struct EffectArray {
    uint32_t BSTArray_Add_LoadedInventoryModel(void* first, void* second, RefPtr pointer, float strength, void* third, void* fourth);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a 0xa0-byte effect entry and initialises it; returns its index or -1.
uint32_t EffectArray::BSTArray_Add_LoadedInventoryModel(void* aP0, void* aP1, RefPtr aP2, float aP3, void* aP4, void* aP5) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t iindex = base.AddUninitialized(functor, allocator.capacity, 0xa0);
    if (iindex != 0xffffffff) {
        BSTArray_ConstructItems_LoadedInventoryModel(this, iindex, 1, aP0, aP1, aP2, aP3, aP4, aP5);
    }
    return iindex;
}
