// Functions of bsshader/ImageSpaceEffectWaterDisplacement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x14288ff60
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_u_int {
// A 2D point of the image-space effect.  src: PDB 1.10.155
struct NiPoint2 {
    float x;  // 0x00
    float y;  // 0x04
};

// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<NiPoint2, BSTArrayHeapAllocator>: the allocator's block first, the element count at 0x10.
// src: PDB 1.10.155
struct BSTArrayNiPoint2 {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
// src: PDB 1.10.155
BSTArrayNiPoint2* BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_u_int(BSTArrayNiPoint2* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &array->allocator;
    BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x14288ffc0
namespace ns_ImageSpaceEffectWaterDisplacement_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectWaterDisplacement_dtor(void*, int);

void* ImageSpaceEffectWaterDisplacement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectWaterDisplacement_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_scalar_deleting_dtor

// @f4 0x142890030
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_InitialReserve

// @f4 0x142890070
namespace ns_ImageSpaceEffectWaterDisplacement_IsActive {
class ImageSpaceEffectWaterDisplacement;

bool ImageSpaceEffectWaterDisplacement_IsActive(const ImageSpaceEffectWaterDisplacement*)
{
    return true;
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_IsActive

// @f4 0x142890080
namespace ns_ImageSpaceEffectWaterDisplacement_Shutdown {
class ImageSpaceEffectWaterDisplacement {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectWaterDisplacement::Shutdown()
{
}
}   // namespace ns_ImageSpaceEffectWaterDisplacement_Shutdown

// @f4 0x142b4e400
namespace ns_init_ImageSpaceEffectWaterDisplacement_TransMatrixRowOne {
extern int NiColorA_BLACK;
extern int NiColorA_BLACK_g;
extern int NiColorA_BLACK_b;
extern int NiColorA_BLACK_a;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_g;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_b;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_a;

int init_ImageSpaceEffectWaterDisplacement_TransMatrixRowOne()
{
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne = NiColorA_BLACK;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_g = NiColorA_BLACK_g;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_b = NiColorA_BLACK_b;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowOne_a = NiColorA_BLACK_a;
    return NiColorA_BLACK_a;
}
}   // namespace ns_init_ImageSpaceEffectWaterDisplacement_TransMatrixRowOne

// @f4 0x142b4e440
namespace ns_init_ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo {
extern int NiColorA_BLACK;
extern int NiColorA_BLACK_g;
extern int NiColorA_BLACK_b;
extern int NiColorA_BLACK_a;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_g;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_b;
extern int ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_a;

int init_ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo()
{
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo = NiColorA_BLACK;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_g = NiColorA_BLACK_g;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_b = NiColorA_BLACK_b;
    ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo_a = NiColorA_BLACK_a;
    return NiColorA_BLACK_a;
}
}   // namespace ns_init_ImageSpaceEffectWaterDisplacement_TransMatrixRowTwo

// @f4 0x142b4e480
namespace ns_init_ImageSpaceEffectWaterDisplacement_fDisplaceOffset {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fDisplaceOffset[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset();

void init_ImageSpaceEffectWaterDisplacement_fDisplaceOffset()
{
    BSTArrayHeapAllocator_ctor(ImageSpaceEffectWaterDisplacement_fDisplaceOffset);
    BSTArrayBase_ctor(ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ImageSpaceEffectWaterDisplacement_fDisplaceOffset;
        BSTArrayBase_InitialReserve(ImageSpaceEffectWaterDisplacement_fDisplaceOffset_iSize, &tmp, 8 + 0x18, 8);
    }
    atexit_atonexit(atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset);
}
}   // namespace ns_init_ImageSpaceEffectWaterDisplacement_fDisplaceOffset

// @f4 0x142b4e4e0
namespace ns_init_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset[];
extern unsigned char ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset();

void init_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset()
{
    BSTArrayHeapAllocator_ctor(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset);
    BSTArrayBase_ctor(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;
        BSTArrayBase_InitialReserve(ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset_iSize, &tmp, 8 + 0x18, 8);
    }
    atexit_atonexit(atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset);
}
}   // namespace ns_init_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset

// @f4 0x142c0af00
namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ManagedArray
{
    ArrayStorage storage;
    uint32_t count;
};

extern ManagedArray ImageSpaceEffectWaterDisplacement_fDisplaceOffset;

void BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(ManagedArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset()
{
    if (ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage.entries)
    {
        BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset, 0, ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count);
        BSTArrayHeapAllocator_Deallocate(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage);
        ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count = 0;
    }
    BSTArrayBase_dtor(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.count);
    return BSTArrayHeapAllocator_dtor(&ImageSpaceEffectWaterDisplacement_fDisplaceOffset.storage);
}
}   // namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fDisplaceOffset

// @f4 0x142c0af60
namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class BSTArray_142c0af60 : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count) throw();

    ~BSTArray_142c0af60() throw()
    {
        if (data)
        {
            BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

extern BSTArray_142c0af60<void*> ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset;

void atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset()
{
    ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset.~BSTArray_142c0af60();
}
}   // namespace ns_atexit_ImageSpaceEffectWaterDisplacement_fLastDisplaceOffset
