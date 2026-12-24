// Functions of Havok/cloth/internal/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7eec0
namespace ns_hclBoneSpaceMeshMeshDeformOperator_ctor_hclOperatorType {
extern "C" void* hclOperator_vftable;
extern "C" void* hclBoneSpaceMeshMeshDeformOperator_vftable;
void hkStringPtr_ctor_char(void*, const char*);
void* hkStringPtr_operator_assign_char(void*, const char*);

struct hkStringPtr {
    const char* m_stringAndFlag;

    hkStringPtr(const char* s)
    {
        hkStringPtr_ctor_char(this, s);
    }

    hkStringPtr& operator=(const char* s)
    {
        return *(hkStringPtr*)hkStringPtr_operator_assign_char(this, s);
    }
};

struct hkReferencedObject {
    void* vftable;
    uint32_t m_memSizeAndFlags;

    hkReferencedObject()
        : m_memSizeAndFlags(0xffff0001)
    {
    }
};

struct hclOperator : hkReferencedObject {
    hkStringPtr m_name;
    uint32_t m_type;
    uint32_t pad1c;

    hclOperator(uint32_t type)
        : m_name((vftable = &hclOperator_vftable, (const char*)0))
        , m_type(type)
    {
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }

    hkArray(int)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct hclBoneSpaceDeformer {
    hkArray m_fourBlendEntries;
    hkArray m_threeBlendEntries;
    hkArray m_twoBlendEntries;
    hkArray m_oneBlendEntries;
    hkArray m_controlBytes;
};

struct hclBoneSpaceMeshMeshDeformOperator : hclOperator {
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    uint32_t m_scaleNormalBehaviour;
    uint32_t pad2c;
    hkArray m_inputTrianglesSubset;
    hclBoneSpaceDeformer m_boneSpaceDeformer;
    uint64_t pad90;

    hclBoneSpaceMeshMeshDeformOperator(uint32_t type);
};

hclBoneSpaceMeshMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator(uint32_t type)
    : hclOperator(type)
    , m_inputTrianglesSubset((vftable = &hclBoneSpaceMeshMeshDeformOperator_vftable, 0))
{
    m_name = "Mesh Mesh Deform Operator";
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_ctor_hclOperatorType

// @f4 0x141f7ef90
namespace ns_hclBoneSpaceMeshMeshDeformOperator_dtor {
extern const void* hclBoneSpaceMeshMeshDeformOperator_vftable[];
extern const void* hclOperator_vftable[];
extern const void* hkBaseObject_vftable[];

struct HavokAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t size);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct OperatorName
{
    const char* text;
};

struct DeformMapping
{
    void* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkStringPtr_dtor(OperatorName* name);
void hclBoneSpaceDeformer_dtor(DeformMapping* mapping);

struct VertexIndexArray
{
    uint16_t* indices;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->Free(indices, (capacity & 0x3fffffff) * sizeof(uint16_t));
        }
        indices = 0;
        capacityAndFlags = INT32_MIN;
    }
};

struct BoneSpaceMeshDeformOperator
{
    const void** dispatch;
    uint32_t referenceState;
    uint32_t operatorFlags;
    OperatorName name;
    void* inputs;
    void* outputs;
    uint32_t meshIndex;
    uint32_t bufferIndex;
    VertexIndexArray vertices;
    DeformMapping mapping;

    void hclBoneSpaceMeshMeshDeformOperator_dtor();
};

void BoneSpaceMeshDeformOperator::hclBoneSpaceMeshMeshDeformOperator_dtor()
{
    dispatch = hclBoneSpaceMeshMeshDeformOperator_vftable;
    hclBoneSpaceDeformer_dtor(&mapping);
    vertices.ClearAndFree();
    dispatch = hclOperator_vftable;
    hkStringPtr_dtor(&name);
    dispatch = hkBaseObject_vftable;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformOperator_dtor
