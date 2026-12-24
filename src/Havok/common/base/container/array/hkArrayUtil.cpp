// Functions of Havok/common/base/container/array/hkArrayUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x1414d7140
namespace ns_hkArrayUtil_reserve {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem);
};

// src: PC_PDB_2019 0x1414d7140
hkResult hkArrayUtil::_reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem) {
    hkArray<char>* self = static_cast<hkArray<char>*>(array);
    int reqNumBytes = numElem * sizeElem;
    void* p;
    if ((self->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG) == 0) {
        p = mem.bufRealloc(self->m_data, (self->m_capacityAndFlags & hkArray<char>::CAPACITY_MASK) * sizeElem, reqNumBytes);
    } else {
        p = mem.bufAlloc(reqNumBytes);
        if (p)
            memcpy(p, self->m_data, self->m_size * sizeElem);
    }
    self->m_data = static_cast<char*>(p);
    self->m_capacityAndFlags = p ? reqNumBytes / sizeElem : 0;
    return p ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkArrayUtil_reserve

// @f4 0x1414d7200
namespace ns_hkArrayUtil_reserveMore {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pOld, int oldNumBytes, int& reqNumBytesInOut);
};

template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkString
{
public:
    static void memCpy(void* dst, const void* src, int nbytes) { memcpy(dst, src, nbytes); }
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);
};

// src: PC_PDB_2019 0x1414d7200
void hkArrayUtil::_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem)
{
    hkArray<char>* arr = static_cast<hkArray<char>*>(array);
    int reqNumBytes = (arr->getSize() ? arr->getSize() * 2 : 1) * sizeElem;
    if ((arr->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG) == 0)
    {
        arr->m_data = static_cast<char*>(mem.bufRealloc(arr->m_data, arr->getCapacity() * sizeElem, reqNumBytes));
    }
    else
    {
        char* p = static_cast<char*>(mem.bufAlloc(reqNumBytes));
        hkString::memCpy(p, arr->m_data, arr->getSize() * sizeElem);
        arr->m_data = p;
    }
    arr->m_capacityAndFlags = reqNumBytes / sizeElem;
}
}   // namespace ns_hkArrayUtil_reserveMore

// @f4 0x1414d72a0
namespace ns_hkArrayUtil_reduce {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateMemoryBlock(int numBytes);
    virtual void ReleaseBlock(void* p, int numBytes);
    virtual void* AllocateBufferWithSize(int& reqNumBytesInOut);
    virtual void ReturnMemory(void* p, int numBytes);
    virtual void* BufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
};

struct hkArrayVoid
{
    void* m_data;
    int m_iElementCount;
    int m_iCapacityState;
};

extern "C" void* __cdecl memcpy(void*, const void*, size_t);

// Reallocates an hkArrayVoid buffer to requestedCapacity, reusing inplaceMem when provided, otherwise calling BufRealloc on the allocator.
// src: New Vegas hkArrayUtil reallocation reference.
void __cdecl hkArrayUtil_reduce(hkMemoryAllocator& alloc, void* array, int aiElementSize, void* apInPlaceMemory,
                          int requestedCapacity)
{
    hkArrayVoid& arr = *static_cast<hkArrayVoid*>(array);
    if (apInPlaceMemory && arr.m_iElementCount < requestedCapacity)
    {
        memcpy(apInPlaceMemory, arr.m_data, arr.m_iElementCount * aiElementSize);
        alloc.ReturnMemory(arr.m_data, (arr.m_iCapacityState & 0x3fffffff) * aiElementSize);
        arr.m_iCapacityState = requestedCapacity | 0x80000000;
        arr.m_data = apInPlaceMemory;
    }
    else
    {
        int iRequestedBytes = requestedCapacity * aiElementSize;
        arr.m_data = alloc.BufRealloc(arr.m_data, arr.m_iCapacityState * aiElementSize, iRequestedBytes);
        arr.m_iCapacityState = iRequestedBytes / aiElementSize;
    }
}
}   // namespace ns_hkArrayUtil_reduce
