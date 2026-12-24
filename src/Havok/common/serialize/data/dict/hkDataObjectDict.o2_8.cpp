// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1e10
namespace ns_init_InternedNullRefCounted {
extern uint32_t InternedNullRefCounted_m_memSizeAndRefCount;
extern uint8_t atexit_InternedNullRefCounted;
void atexit_atonexit(uint32_t*);

void init_InternedNullRefCounted()
{
    uint32_t oldValue;
    do {
        oldValue = InternedNullRefCounted_m_memSizeAndRefCount;
    } while (_InterlockedCompareExchange((long*)&InternedNullRefCounted_m_memSizeAndRefCount, (oldValue & 0xFFFF) | 0x180000, oldValue) != oldValue);

    atexit_atonexit((uint32_t*)&atexit_InternedNullRefCounted);
}
}   // namespace ns_init_InternedNullRefCounted
