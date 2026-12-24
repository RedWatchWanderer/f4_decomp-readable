// Functions of bsshader/ImageSpaceEffectRainSplash in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14287d040
namespace ns_BSTArray_ConstructDefaultItems_ImageSpaceEffectRainSplash {
struct ArraySlot24 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray { ArraySlot24* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace ns_BSTArray_ConstructDefaultItems_ImageSpaceEffectRainSplash

// @f4 0x14287d0a0
namespace ns_BSTArray_DestructItems_ImageSpaceEffectRainSplash {
class ImageSpaceEffectRainSplash {
public:
    struct SplashSize;
};

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> SplashSizes;

template <>
// src: PC_PDB_2019 0x14287d0a0
void BSTArray<SplashSizes, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    SplashSizes* next = static_cast<SplashSizes*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~SplashSizes();
}
}   // namespace ns_BSTArray_DestructItems_ImageSpaceEffectRainSplash

// @f4 0x14287d110
namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_ImageSpaceEffectRainSplash(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash

// @f4 0x14287d1a0
namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash_2 {
namespace ImageSpaceEffectRainSplash { struct SplashSize { float v[2]; }; }

void BSTArrayBase_dtor(BSTArrayBase* a);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> SplashArray;

// src: PC_PDB_2019 0x14287d1a0
template <>
bool BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator> Inner;
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            Inner* it = (Inner*)data;
            uint32_t n = size;
            if (n) {
                for (size_t i = n; i; --i, ++it)
                    it->~Inner();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Inner));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(Inner));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_ImageSpaceEffectRainSplash_2

// @f4 0x142b4df20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void atexit_atonexit(void (*callback)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash();

void init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash

// @f4 0x142c0ac20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ImageSpaceEffectRainSplash
