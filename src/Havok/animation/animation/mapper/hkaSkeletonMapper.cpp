// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141877010
namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_PartitionMappingRange {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_PartitionMappingRange(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_PartitionMappingRange

// @f4 0x141877050
namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_SimpleMapping {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* unknown008(int);
    virtual void unknown010(void*, int);
    virtual void* unknown018(int&);
    virtual void unknown020(void*, int);
    virtual void* unknown028(void*, int, int&);
    virtual void unknown030(void**, int, int);
    virtual void unknown038(void**, int, int);
    virtual void unknown040(void*);
    virtual int unknown048(const void*, int);
    virtual void unknown050();
    virtual void* unknown058();
};

hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_SimpleMapping(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_SimpleMapping

// @f4 0x141877150
namespace ns_hkAllocateStack_hkaSkeleton_Partition {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkaSkeleton_Partition(int count)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace ns_hkAllocateStack_hkaSkeleton_Partition

// @f4 0x1418771a0
namespace ns_hkDeallocateStack_hkaSkeleton_Partition {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1418771a0 (hkDeallocateStack<hkaSkeleton::Partition>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkaSkeleton_Partition(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkaSkeleton_Partition

// @f4 0x141877210
namespace ns_hkLocalArray_hkaSkeleton_Partition_ctor {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    template <class T> friend struct hkLocalArray;
};

struct hkaSkeleton { struct Partition { char data[16]; }; };

template <class T>
struct hkLocalArray
{
    hkLocalArray(int capacity);

    T* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    T* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x141877210
template <>
hkLocalArray<hkaSkeleton::Partition>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(hkaSkeleton::Partition) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (hkaSkeleton::Partition*)memory;
    m_localMemory = (hkaSkeleton::Partition*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_hkaSkeleton_Partition_ctor

// @f4 0x141877290
namespace ns_hkLocalArray_hkaSkeleton_Partition_dtor {
struct hkStringPtr
{
    void* m_stringAndFlags;
    ~hkStringPtr();
};

struct Partition
{
    hkStringPtr m_name;
    void* m_unused;
};

struct LocalArray
{
    Partition* m_data;             // +0x00
    int m_size;                    // +0x08
    int m_capacity;                // +0x0c
    Partition* m_localMemory;      // +0x10
    int m_initialCapacity;         // +0x18
    char m_pad1c[4];
};

class hkLifoAllocator
{
public:
    void* m_vtable;
    char m_pad08[8];
    int m_blockSize;          // +0x10
    char m_pad14[4];
    void* m_top;              // +0x18
    char m_pad20[8];
    void* m_block;            // +0x28

protected:
    void slowBlockFree(void* p, int size);
    friend void hkLocalArray_hkaSkeleton_Partition_dtor(LocalArray* self, int dummy);
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141877290
void hkLocalArray_hkaSkeleton_Partition_dtor(LocalArray* self, int dummy)
{
    Partition* data = self->m_data;

    if (self->m_localMemory == data)
    {
        for (int i = self->m_size - 1; i >= 0; --i)
            data[i].m_name.~hkStringPtr();
        self->m_size = 0;
    }

    void* local = self->m_localMemory;
    const int blockSize = ((self->m_initialCapacity * 16) + 127) & ~127;
    hkLifoAllocator* tls = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    const int allocSize = (blockSize + 15) & ~15;

    if (blockSize <= tls->m_blockSize &&
        (char*)local + allocSize == tls->m_top &&
        tls->m_block != local)
    {
        tls->m_top = local;
    }
    else
    {
        tls->slowBlockFree(local, allocSize);
    }

    int n = self->m_size - 1;
    Partition* heap = self->m_data;
    if (n >= 0)
    {
        for (; n >= 0; --n)
            heap[n].m_name.~hkStringPtr();
    }

    int cap = self->m_capacity;
    self->m_size = 0;
    if (cap >= 0)
    {
        void** vtable = (void**)hkContainerHeapAllocator_s_alloc;
        void* block = self->m_data;
        int bytes = (cap & 0x3fffffff) * 16;
        ((void (__fastcall *)(void*, void*, int))vtable[4])((void*)&hkContainerHeapAllocator_s_alloc, block, bytes);
    }

    self->m_data = 0;
    self->m_capacity = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkaSkeleton_Partition_dtor

// @f4 0x141877390
namespace ns_hkaSkeletonMapper_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaSkeletonMapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaSkeletonMapper_operator_delete

// @f4 0x141877510
namespace ns_hkArray_operator_assign_hkaSkeletonMapper_2 {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141877510
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkaSkeletonMapper_2

// @f4 0x1418775c0
namespace ns_hkArray_operator_assign_hkaSkeletonMapper_3 {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern char hkContainerHeapAllocator_s_alloc[];

struct hkQsTransformf
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;

    hkQsTransformf& operator=(const hkQsTransformf& other)
    {
        m_translation = other.m_translation;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
        return *this;
    }
};

namespace hkaSkeletonMapperData
{
struct __declspec(align(16)) SimpleMapping
{
    int16_t m_boneA;
    int16_t m_boneB;
    hkQsTransformf m_aFromBTransform;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418775c0
template <>
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, capacity * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }

        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }

    int count = a.m_size;
    m_size = count;
    hkaSkeletonMapperData::SimpleMapping* dest = m_data;
    const hkaSkeletonMapperData::SimpleMapping* source = a.m_data;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_boneA = source[i].m_boneA;
        dest[i].m_boneB = source[i].m_boneB;
        dest[i].m_aFromBTransform = source[i].m_aFromBTransform;
    }
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkaSkeletonMapper_3

// @f4 0x1418776a0
namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418776a0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper(b);
}
}   // namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper

// @f4 0x1418777d0
namespace ns_hkaSkeletonMapperData_operator_assign {
// Mapping data between two skeletons: the two skeletons, the partition map and ranges, the simple and chain
// mappings, the unmapped bones and the extracted motion transform. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };

    struct PartitionMappingRange
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_startMappingIndex;
        int m_numMappings;
    };

    struct SimpleMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };

    hkaSkeletonMapperData& operator=(const hkaSkeletonMapperData& other);

    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
    hkArray<hkInt16, ContainerHeap> m_partitionMap;
    hkArray<PartitionMappingRange, ContainerHeap> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange, ContainerHeap> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping, ContainerHeap> m_simpleMappings;
    hkArray<ChainMapping, ContainerHeap> m_chainMappings;
    hkArray<hkInt16, ContainerHeap> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    hkBool m_keepUnmappedLocal;
    hkEnum<MappingType, hkInt32> m_mappingType;
};

// src: PC_PDB_2019 0x1418777d0
hkaSkeletonMapperData& hkaSkeletonMapperData::operator=(const hkaSkeletonMapperData& other)
{
    m_skeletonA = other.m_skeletonA;
    m_skeletonB = other.m_skeletonB;
    m_partitionMap = other.m_partitionMap;
    m_simpleMappingPartitionRanges = other.m_simpleMappingPartitionRanges;
    m_chainMappingPartitionRanges = other.m_chainMappingPartitionRanges;
    m_simpleMappings = other.m_simpleMappings;
    m_chainMappings = other.m_chainMappings;
    m_unmappedBones = other.m_unmappedBones;
    m_extractedMotionMapping = other.m_extractedMotionMapping;
    m_keepUnmappedLocal = other.m_keepUnmappedLocal;
    m_mappingType = other.m_mappingType;
    return *this;
}
}   // namespace ns_hkaSkeletonMapperData_operator_assign

// @f4 0x141877d70
namespace ns_hkaSkeletonMapper_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeletonMapper_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaSkeletonMapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaSkeletonMapper_scalar_deleting_dtor

// @f4 0x141877dd0
namespace ns_hkArrayBase_hkaSkeleton_Partition_pushBack {
struct Object
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_hkStringPtr(void*,void*);

void hkArrayBase_hkaSkeleton_Partition_pushBack(EntryArray* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    Object* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_hkStringPtr((void*)slot, (void*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0a = entry->unk0a;
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_pushBack

// @f4 0x141877e50
namespace ns_hkArrayBase_short_setSize_hkMemoryAllocator_int_short {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141877e50
template <>
void hkArrayBase<short>::_setSize(hkMemoryAllocator& alloc, int n, short const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(short)));
    }
    hkArrayUtil::destruct<short>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<short>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_short_setSize_hkMemoryAllocator_int_short
