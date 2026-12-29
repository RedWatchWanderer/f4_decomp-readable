// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdAdfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141dea2b0
namespace ns_hkcdAdf_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* m_heap;   // 58
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkcdAdf {
    ~hkcdAdf();
    float m_accuracy;                                       // 00
    hkAabb m_domain;                                        // 10
    hkVector4f m_origin;                                    // 30
    hkVector4f m_scale;                                     // 40
    uint64_t m_resolution;                                  // 50
    hkArray<uint32_t, hkContainerHeapAllocator> m_nodes;    // 58
    hkArray<uint16_t, hkContainerHeapAllocator> m_voxels;   // 68
};

// src: PC_PDB_2019 0x141dea2b0
hkcdAdf::~hkcdAdf() {
}
}   // namespace ns_hkcdAdf_dtor
