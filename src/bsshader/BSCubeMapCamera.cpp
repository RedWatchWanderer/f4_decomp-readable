// Functions of bsshader/BSCubeMapCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14288b7c0
namespace ns_BSScrapArray_BSCullingGroup_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_BSCullingGroup_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup(object, count, flags);
    return object;
}
}   // namespace ns_BSScrapArray_BSCullingGroup_ctor

// @f4 0x14288b810
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_BSCullingGroup_BSScrapArrayAllocator_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup(object, count, flags);
    return object;
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_ctor

// @f4 0x14288b860
namespace ns_BSScrapArray_BSCullingGroup_dtor {
void BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_BSCullingGroup_dtor(void* apArg1)
{
    BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_BSCullingGroup_dtor

// @f4 0x14288b880
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_dtor {
void BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_BSCullingGroup_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_dtor

// @f4 0x14288b8b0
namespace ns_BSCubeMapCamera_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSCubeMapCamera_dtor(void*, int);

void* BSCubeMapCamera_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCubeMapCamera_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSCubeMapCamera_scalar_deleting_dtor

// @f4 0x14288b910
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear {
// src: PDB 1.10.155  --  BSTArray<BSCullingGroup,BSScrapArrayAllocator>::Clear

class BSCuller {};
struct CullingJob { struct SubGroup {}; };

struct BSCullingGroup {
    struct CullerArenaAlloc {};
    void Cleanup(bool first, bool second);
};

template <class T, class Alloc, int Index>
struct BSTObjectArena {
    ~BSTObjectArena();
};

struct BSScrapArrayAllocator {
    void Deallocate();
    void* heap;
};

struct CullingArray : BSScrapArrayAllocator {
    BSCullingGroup* data;
    unsigned int capacity;
    unsigned int reserved;
    unsigned int size;
};

void BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear(CullingArray* self, bool release)
{
    if (self->data) {
        BSCullingGroup* elem = self->data;
        unsigned int n = self->size;
        if (n) {
            unsigned __int64 count = n;
            do {
                elem->Cleanup(true, true);
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0x118))->~BSTObjectArena();
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0xd8))->~BSTObjectArena();
                ((BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>*)((char*)elem + 0x98))->~BSTObjectArena();
                ((BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>*)((char*)elem + 0x60))->~BSTObjectArena();
                elem = (BSCullingGroup*)((char*)elem + 0x170);
            } while (--count);
        }
        if (release)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_Clear

// @f4 0x14288b9c0
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_ConstructDefaultItems {
struct Sub {
    uint64_t f00;
    uint64_t* f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    uint32_t unk34;

    Sub() : f00(0), f08(&f00), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};

struct Elem {
    uint64_t unk00[12];
    Sub s0;
    Sub s1;
    uint64_t fd0;
    Sub s2;
    uint64_t f110;
    Sub s3;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint16_t f168;
    uint8_t f16a;
    uint8_t unk16b[5];

    Elem() : fd0(0), f110(0), f150(0), f158(0), f160(0), f168(0), f16a(0) {}
};

struct Arr {
    uint64_t unk0;
    Elem* data;
};

void BSTArray_BSCullingGroup_BSScrapArrayAllocator_ConstructDefaultItems(Arr* arr, uint32_t start, uint32_t count) {
    Elem* p = arr->data + start;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x14288bad0
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_DestructItems {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

struct CullingQueueState {
    void* firstBlock;
    void** nextBlockLink;
    void* lastBlock;
    void* writeCursor;
    void* writeEnd;
    void* readCursor;
    unsigned count;
};

struct SmallRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor_Precipitation() throw();
    ~SmallRecordQueue() { BSTObjectArena_dtor_Precipitation(); }
};

struct LargeRecordQueue : CullingQueueState {
    void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor() throw();
    ~LargeRecordQueue() { BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(); }
};

struct CullingBatch {
    LargeRecordQueue queue;
    void* current;
};

class BSCullingGroup {
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    void* firstPending;
    void* lastPending;
    unsigned short state;
    bool active;
    void Cleanup(bool clearPrimary, bool clearSecondary) throw();
public:
    ~BSCullingGroup() { Cleanup(true, true); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14288bad0
void BSTArray<BSCullingGroup, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSCullingGroup* next = static_cast<BSCullingGroup*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BSCullingGroup();
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_DestructItems

// @f4 0x14288bb50
namespace ns_BSCubeMapCamera_GetRTTI {
class NiRTTI;
class BSCubeMapCamera;
extern const NiRTTI BSCubeMapCamera_ms_RTTI;

// src: RTTI identifies the receiver of BSCubeMapCamera_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSCubeMapCamera_GetRTTI(const BSCubeMapCamera*)
{
    return &BSCubeMapCamera_ms_RTTI;
}
}   // namespace ns_BSCubeMapCamera_GetRTTI

// @f4 0x14288bb60
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 368);
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialReserve

// @f4 0x14288bba0
namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    bool BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArray_BSCullingGroup_BSScrapArrayAllocator_ConstructDefaultItems(ScrapArray* self, uint32_t first, uint32_t count);

bool ScrapArray::BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&base, functor, minCount > count ? minCount : count, 0x170);
    if (ok && count) {
        BSTArray_BSCullingGroup_BSScrapArrayAllocator_ConstructDefaultItems(this, 0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSCullingGroup_BSScrapArrayAllocator_InitialSetup

// @f4 0x142b4e360
namespace ns_init_BSCubeMapCamera_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSCubeMapCamera_ms_RTTI;
extern TypeInfo NiCamera_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSCubeMapCamera type by name.  src: STRING "BSCubeMapCamera"
void init_BSCubeMapCamera_ms_RTTI()
{
    NiRTTI_ctor(&BSCubeMapCamera_ms_RTTI, "BSCubeMapCamera", &NiCamera_ms_RTTI);
}
}   // namespace ns_init_BSCubeMapCamera_ms_RTTI
