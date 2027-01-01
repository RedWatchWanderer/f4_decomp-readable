// Functions of Havok/behavior/behavior/utils/hkbSyncUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419bba80  Havok/common/base/container/array/hkArrayUtil.inl:43
namespace ns_hkArrayUtil_constructWithArray_float {
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<1>);
};

// src: PC_PDB_2019 0x1419bba80
template <>
void hkArrayUtil::constructWithArray<float>(
    float* t, int n, const float* tcopy, hkTrait::TraitBool<1>)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy[i];
}
}   // namespace ns_hkArrayUtil_constructWithArray_float

// @f4 0x1419bbbc0  Havok/common/base/container/pointermap/hklocalpointermap.h:21
namespace ns_hkLocalPointerMap_int_int_hkContainerHeapAllocator_ctor {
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

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_numData;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_int_int_hkContainerHeapAllocator_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_uint64(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_int_int_hkContainerHeapAllocator_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_numData = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_uint64(this, m_storage, m_numData);
    return this;
}
}   // namespace ns_hkLocalPointerMap_int_int_hkContainerHeapAllocator_ctor

// @f4 0x1419bbce0  Havok/common/base/container/array/hkarray.inl:406
// src: PDB 1.10.155
template void hkArrayBase<float>::_append(hkMemoryAllocator&, const float*, int);

// @f4 0x1419bbdd0  Havok/common/base/container/array/hkarray.inl:406
class hkbGenerator;
template void hkArrayBase<hkbGenerator*>::_append(hkMemoryAllocator&, hkbGenerator* const*, int);

// @f4 0x1419bbe70  Havok/common/base/container/array/hkarray.inl:406
class hkbGeneratorSyncInfo;
template void hkArrayBase<hkbGeneratorSyncInfo*>::_append(hkMemoryAllocator&, hkbGeneratorSyncInfo* const*, int);

// @f4 0x1419bbf10  Havok/common/base/container/array/hkarray.inl:76
class hkbGenerator;
template hkResult hkArrayBase<hkbGenerator*>::_reserve(hkMemoryAllocator&, int);

// @f4 0x1419bbf60  Havok/common/base/container/array/hkarray.inl:76
class hkbGeneratorSyncInfo;
template hkResult hkArrayBase<hkbGeneratorSyncInfo*>::_reserve(hkMemoryAllocator&, int);
