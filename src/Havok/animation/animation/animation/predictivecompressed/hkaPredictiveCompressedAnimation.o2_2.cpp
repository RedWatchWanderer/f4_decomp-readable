// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14201a2c0
namespace ns_hkLocalBuffer_unsigned_char_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x14201a2c0
template <>
hkLocalBuffer<unsigned char>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(unsigned char)) + 127) & ~127;
    m_data = reinterpret_cast<unsigned char*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_unsigned_char_ctor

// @f4 0x14201a320
namespace ns_hkLocalBuffer_unsigned_char_dtor {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x14201a320

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_unsigned_char_dtor(hkLocalBuffer<unsigned char>* pBuffer) {
    unsigned char* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace ns_hkLocalBuffer_unsigned_char_dtor

// @f4 0x14201a3a0
namespace ns_hkArrayBase_pushBack_hkaPredictiveCompressedAnimation {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack_hkaPredictiveCompressedAnimation(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20));
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_pushBack_hkaPredictiveCompressedAnimation

// @f4 0x14201a490
namespace ns_hkArray_pushBack_hkaPredictiveCompressedAnimation_TrackCompressionParams {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack_hkaPredictiveCompressedAnimation_TrackCompressionParams(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32);
        sub->m0 = apArg2->m0;
        sub->m4 = apArg2->m4;
        sub->m8 = apArg2->m8;
        sub->mc = apArg2->mc;
        sub->m10 = apArg2->m10;
        sub->m14 = apArg2->m14;
        sub->m18 = apArg2->m18;
        sub->m1c = apArg2->m1c;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_pushBack_hkaPredictiveCompressedAnimation_TrackCompressionParams
