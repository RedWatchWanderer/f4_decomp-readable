// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142005010
namespace ns_hkArray_dtor_hkMeshVertexBufferUtil {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142005010)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkMeshVertexBufferUtil

// @f4 0x142005150
namespace ns_hkVertexFormat_operator_ne {
unsigned char hkVertexFormat_operator_eq();

bool hkVertexFormat_operator_ne()
{
    return (hkVertexFormat_operator_eq() == 0);
}
}   // namespace ns_hkVertexFormat_operator_ne

// @f4 0x142005180
namespace ns_hkArrayBase_hkMeshVertexBuffer_LockedVertices_Buffer_clearAndDeallocate {
// src: PC_PDB_2019 0x142005180

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_LockedVertices_Buffer_clearAndDeallocate

// @f4 0x142005240
namespace ns_hkArray_clearAndDeallocate_hkMeshVertexBufferUtil {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142005240)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkMeshVertexBufferUtil

// @f4 0x1420052b0
namespace ns_hkMeshVertexBufferUtil_orderBuffers {
bool hkMeshVertexBufferUtil_orderBuffers(const uint64_t* left, const uint64_t* right)
{
    return *left < *right;
}
}   // namespace ns_hkMeshVertexBufferUtil_orderBuffers
