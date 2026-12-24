// Functions of Havok/animation/animation/rig/hkaSkeletonUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418872c0
namespace ns_hkaSkeletonUtils_getModelSpaceScale {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 g_vectorfConstants_3_m128_f32_0;

struct hkaSkeleton
{
    uint8_t unknown000[0x18];
    int16_t* parentIndices;
};

struct hkQsTransformf
{
    uint8_t unknown000[0x20];
    __m128 scale;
};

struct hkVector4f
{
    __m128 value;
};

void hkaSkeletonUtils_getModelSpaceScale(hkaSkeleton const& skeleton, hkQsTransformf const* transforms, int boneIndex, hkVector4f& result)
{
    __m128 scale = g_vectorfConstants_3_m128_f32_0;
    if (boneIndex != -1)
    {
        int16_t const* parents = skeleton.parentIndices;
        int current = boneIndex;
        do
        {
            int parent = parents[current];
            scale = _mm_mul_ps(scale, transforms[current].scale);
            current = parent;
        } while (current != -1);
    }
    result.value = scale;
}
}   // namespace ns_hkaSkeletonUtils_getModelSpaceScale

// @f4 0x141887d40
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkaSkeletonUtils {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141887d40 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void hkBitFieldImpl_inplaceBitwiseOp_hkaSkeletonUtils(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkaSkeletonUtils

// @f4 0x141887e30
namespace ns_hkAllocateStack_hkBool {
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

void* hkAllocateStack_hkBool(int count)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count);
}
}   // namespace ns_hkAllocateStack_hkBool

// @f4 0x141887e80
namespace ns_hkDeallocateStack_hkBool {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkBool {
    char m_bool;
};

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141887e80
void hkDeallocateStack_hkBool(hkBool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<char*>(ptr) + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_hkBool
