// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1419b9f60
namespace ns_hkbBlenderGenerator_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
    virtual ~hkReferencedObject() {}

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(numBytes)); }
    static void operator delete(void*, size_t) {}

    unsigned int m_memSizeAndRefCount;
};

template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBlenderGeneratorInternalState : public hkReferencedObject {
public:
    virtual ~hkbBlenderGeneratorInternalState();

    hkArray<unsigned char> m_childrenInternalStates;
    hkArray<short> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    short m_beginIntervalIndex;
    short m_endIntervalIndex;
    bool m_initSync;
    bool m_doSubtractiveBlend;
};

class hkbBlenderGenerator {
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x1419b9f60
hkReferencedObject* hkbBlenderGenerator::createInternalState() {
    return new hkbBlenderGeneratorInternalState;
}
}   // namespace ns_hkbBlenderGenerator_createInternalState

// @f4 0x1419b9fd0
namespace ns_hkbBlenderGenerator_getInternalState {
typedef uint64_t code_t(...);


extern uint64_t PTR_PTR;

void hkbBlenderGenerator_getInternalState(int64_t a1,int64_t a2)
{
  int i1;
  uint16_t *pu2;
  int64_t l3;
  uint64_t u4;
  int64_t l5;
  uint16_t *pu6;
  uint32_t u7;
  int h8 [2];

  u7 = *(uint32_t *)(a2 + 0x1c) & 0x3fffffff;
  if ((int)u7 < *(int *)(a1 + 0xb8)) {
    if ((int)*(uint32_t *)(a2 + 0x1c) >= 0) {
      (**(code_t **)(PTR_PTR + 0x20)) (&PTR_PTR,*(uint64_t *)(a2 + 0x10),u7 * 2);
    }
    h8[0] = *(int *)(a1 + 0xb8) * 2;
    u4 = (**(code_t **)(PTR_PTR + 0x18))(&PTR_PTR,h8);
    *(uint64_t *)(a2 + 0x10) = u4;
    *(int *)(a2 + 0x1c) = h8[0] / 2;
  }
  i1 = *(int *)(a1 + 0xb8);
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(a2 + 0x10);
  *(int *)(a2 + 0x18) = i1;
  l3 = *(int64_t *)(a1 + 0xb0);
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  u7 = *(uint32_t *)(a2 + 0x2c) & 0x3fffffff;
  if ((int)u7 < *(int *)(a1 + 200)) {
    if ((int)*(uint32_t *)(a2 + 0x2c) >= 0) {
      (**(code_t **)(PTR_PTR + 0x20)) (&PTR_PTR,*(uint64_t *)(a2 + 0x20),u7 * 2);
    }
    h8[0] = *(int *)(a1 + 200) * 2;
    u4 = (**(code_t **)(PTR_PTR + 0x18))(&PTR_PTR,h8);
    *(uint64_t *)(a2 + 0x20) = u4;
    *(int *)(a2 + 0x2c) = h8[0] / 2;
  }
  i1 = *(int *)(a1 + 200);
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(a2 + 0x20);
  *(int *)(a2 + 0x28) = i1;
  l3 = *(int64_t *)(a1 + 0xc0);
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  *(uint32_t *)(a2 + 0x30) = *(uint32_t *)(a1 + 0xd0);
  *(uint32_t *)(a2 + 0x34) = *(uint32_t *)(a1 + 0xd4);
  *(uint16_t *)(a2 + 0x38) = *(uint16_t *)(a1 + 0xd8);
  *(uint16_t *)(a2 + 0x3a) = *(uint16_t *)(a1 + 0xda);
  *(uint8_t *)(a2 + 0x3c) = *(uint8_t *)(a1 + 0xdc);
  *(uint8_t *)(a2 + 0x3d) = *(uint8_t *)(a1 + 0xdd);
  return;
}
}   // namespace ns_hkbBlenderGenerator_getInternalState
