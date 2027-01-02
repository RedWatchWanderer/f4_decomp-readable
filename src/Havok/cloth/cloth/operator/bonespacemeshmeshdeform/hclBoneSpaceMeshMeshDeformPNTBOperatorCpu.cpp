// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/ContainerAllocator.h"
#include "shared/HeapAllocator.h"

// @f4 0x141eb6d90  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141eb6f20  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes

// @f4 0x141eb70b0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_2(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_2

// @f4 0x141eb7240  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_2(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_3(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_3

// @f4 0x141eb73d0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_3(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceSkinPNTBOpera_4(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclBoneSpaceMeshMes_4

// @f4 0x141eb7560  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent

// @f4 0x141eb76f0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp

// @f4 0x141eb7880  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_2(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_2

// @f4 0x141eb7a10  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_2(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_3(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_3

// @f4 0x141eb7ba0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu.cxx:13
namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

struct hclBuffer {
    uint8_t pad[0x30];
    uint32_t m_triangles_m_numElements;
};

struct Target {
    uint8_t pad[0xc0];
    uint8_t m_meshFromWorld;
};

struct hclBoneSpaceMeshMeshDeformOperator {
    uint8_t pad_00[0x38];
    uint32_t m_inputTrianglesSubset_m_size;
    uint8_t pad_3c[0x4];
    uint8_t m_boneSpaceDeformer;
};

struct hkLifoAllocator;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct hkLifoAllocator {
    void* field_00;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = m_cur + bytes;
        if (bytes <= m_slabSize && next <= m_end) {
            void* result = m_cur;
            m_cur = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(block) + rounded == m_cur && m_firstNonLifoEnd != block) {
            m_cur = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 64 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * 64 + 127) & ~127;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct hkLocalArray_hkMatrix4f {
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
    Element* m_localMemory;
    int m_initialCapacity;

    __forceinline hkLocalArray_hkMatrix4f(int capacity)
        : m_data(0), m_size(0), m_capacityAndFlags(0x80000000), m_initialCapacity(capacity)
    {
        m_data = capacity != 0 ? allocateStack(capacity) : 0;
        m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = m_data;
    }

    __forceinline ~hkLocalArray_hkMatrix4f()
    {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        deallocateStack(m_localMemory, m_initialCapacity);
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            containerAllocator().Free(m_data, (m_capacityAndFlags & 0x3fffffff) * 64);
        }
    }
};
void hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(hclBoneSpaceMeshMeshDeformOperator* owner, hclBuffer* source, void* target, hkLocalArray_hkMatrix4f* array);
void hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(void* owner, void* first, Element* data, Target* target);

void hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_3(hclBoneSpaceMeshMeshDeformOperator* owner, void* currentBlendValues, hclBuffer* inputMesh, Target* outputMesh)
{
    uint32_t count = owner->m_inputTrianglesSubset_m_size;
    if (count == 0) {
        count = inputMesh->m_triangles_m_numElements;
    }
    if (inputMesh->m_triangles_m_numElements != 0) {
        hkLocalArray_hkMatrix4f triangleTransforms(count);
        triangleTransforms.m_size = count;
        hclBoneSpaceMeshMeshDeformOperator_buildTriangleTransforms(owner, inputMesh, &outputMesh->m_meshFromWorld, &triangleTransforms);
        hclBoneSpaceDeformer_boneSpaceDeformCpu_hclBoneSpaceSkinPNTBOperatorCpu_4(&owner->m_boneSpaceDeformer, currentBlendValues, triangleTransforms.m_data, outputMesh);
    }
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_executeCpu_hclBoneSpaceMeshMeshDeformPNTBOperatorCp_4
