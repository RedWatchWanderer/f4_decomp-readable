// Functions of Havok/common/base/algorithm/pseudorandom/hkMT19937RandomGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4c20
namespace ns_hkMT19937RandomGenerator_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


Object* hkMT19937RandomGenerator_ctor(Object* apArg1)
{
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkMT19937RandomGenerator_ctor

// @f4 0x141fd4c40
namespace ns_hkMT19937RandomGenerator_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMT19937RandomGenerator_dtor(int64_t argument1)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 8) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(0x9c0));
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace ns_hkMT19937RandomGenerator_dtor

// @f4 0x141fd4c90
namespace ns_hkMT19937RandomGenerator_initialize {
// src: PC_PDB_2019 0x141fd4c90 (Havok/Common/Base/Algorithm/PseudoRandom/hkMT19937RandomGenerator.cpp)
// hkMT19937RandomGenerator::initialize: allocates the 624-word state on first use and seeds it with the standard
// Mersenne Twister initialisation (multiplier 1812433253).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

typedef unsigned int hkUint32;
typedef unsigned short hkUint16;

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkMemHeapBlockAlloc)
template <class T>
inline T* hkMemHeapBlockAlloc(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(n * sizeof(T)));
}

// src: PC_PDB_2019 (hkMT19937RandomGenerator)
class hkMT19937RandomGenerator
{
public:
    enum { N = 624 };

    void initialize(hkUint32 seed);

    hkUint16 m_index;    // 00
    hkUint32* m_state;   // 08
};

// src: PC_PDB_2019 0x141fd4c90
void hkMT19937RandomGenerator::initialize(hkUint32 seed)
{
    if (!m_state)
        m_state = hkMemHeapBlockAlloc<hkUint32>(N);

    m_state[0] = seed;
    for (hkUint32 i = 1; i < N; i++)
        m_state[i] = 1812433253 * (m_state[i - 1] ^ (m_state[i - 1] >> 30)) + i;
    m_index = 0;
}
}   // namespace ns_hkMT19937RandomGenerator_initialize

// @f4 0x141fd4d30
namespace ns_hkMT19937RandomGenerator_getRand {
class hkMT19937RandomGenerator
{
public:
    unsigned int getRand();

protected:
    void generateNumbers();

    unsigned short m_index;     // 0x00
    unsigned int* m_state;      // 0x08
};

// src: PC_PDB_2019 0x141fd4d30
unsigned int hkMT19937RandomGenerator::getRand()
{
    if (m_index == 0)
        generateNumbers();

    unsigned int y = m_state[m_index];

    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    m_index = (unsigned int)(m_index + 1u) % 624u;
    return y ^ (y >> 18);
}
}   // namespace ns_hkMT19937RandomGenerator_getRand

// @f4 0x141fd4db0
namespace ns_hkMT19937RandomGenerator_generateNumbers {
class hkMT19937RandomGenerator;
class hkMT19937RandomGenerator {
protected:
    void generateNumbers();
};

// src: PC_PDB_2019 0x141fd4db0
void hkMT19937RandomGenerator::generateNumbers()
{
    uint8_t *self = (uint8_t *)this;
    for (uint32_t i = 0; i < 0x270; i++) {
        uint32_t *mt = *(uint32_t **)(self + 8);
        uint32_t y = (mt[(i + 1) % 0x270] ^ mt[i]) & 0x7fffffff ^ mt[i];
        mt[i] = mt[(i + 0x18d) % 0x270] ^ (y >> 1);
        if ((y & 1) != 0) {
            (*(uint32_t **)(self + 8))[i] ^= 0x9908b0df;
        }
    }
}
}   // namespace ns_hkMT19937RandomGenerator_generateNumbers
