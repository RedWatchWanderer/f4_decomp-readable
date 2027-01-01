// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "types/hclTransformSetUsage.h"

// @f4 0x141f89690  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cpp:22
namespace ns_hclObjectSpaceSkinOperator_ctor_hclOperatorType {
// src: PC_PDB_2019 0x141f89690
// Constructor of the cloth object-space skin operator: it names the operator
// and leaves every buffer of the object-space deformer empty.

typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef int hkInt32;


class hkStringPtr
{
public:
    hkStringPtr(const char* text);
    hkStringPtr& operator=(const char* text);
private:
    const char* m_stringAndFlag;
};

template <typename T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
private:
    T* m_data;
    hkInt32 m_size;
    hkUint32 m_capacityAndFlags;
};

enum hclOperatorType
{
    HCL_OPERATOR_TYPE_INVALID = -1
};

class hclObjectSpaceDeformer
{
public:
    hclObjectSpaceDeformer() {}
private:
    hkArray<hkUint16> m_transformIndices;
    hkArray<hkUint16> m_boneIndices;
    hkArray<float> m_boneWeights;
    hkArray<hkUint32> m_matrixIndices;
    hkArray<hkUint32> m_controlBytes;
};

class hclOperator
{
public:
    hclOperator(hclOperatorType type) : m_memSizeAndRefCount(0xffff0001), m_name(0), m_type(type) {}
    virtual void execute(void);
protected:
    hkUint32 m_memSizeAndRefCount;
    hkStringPtr m_name;
    hclOperatorType m_type;
};

class hclObjectSpaceSkinOperator : public hclOperator
{
public:
    hclObjectSpaceSkinOperator(hclOperatorType type);
    virtual void execute(void);
private:
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<hkUint16> m_transformSubset;
    hkUint32 m_outputBufferIndex;
    hkUint32 m_transformSetIndex;
    hclObjectSpaceDeformer m_objectSpaceDeformer;
};

hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator(hclOperatorType type)
    : hclOperator(type), m_outputBufferIndex(0), m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace ns_hclObjectSpaceSkinOperator_ctor_hclOperatorType

// @f4 0x141f89830  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cpp:32
namespace ns_hclObjectSpaceSkinOperator_getTransformSetUsage {
// src: RTTI (hclObjectSpaceSkinOperator, virtual slot 8) and Havok's operator shape: registers the operator's buffer
// usage with the dependency collector, one entry per listed index, or the whole usage block (+0x48) when the list is
// empty. Real name unknown.

struct hclTransformSetUsageTracker;
void hclTransformSetUsageTracker_flagTransformRead(hclTransformSetUsageTracker* deps, uint32_t buffer, uint16_t index, uint32_t flags);
void hclObjectSpaceDeformer_flagTransformsRead(void* usage, hclTransformSetUsageTracker* deps, uint32_t buffer);

// src: Havok (hkArray<T>)
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: RTTI (hclObjectSpaceSkinOperator)
class hclObjectSpaceSkinOperator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void notifyPreExecution();
    virtual void getBufferUsage();
    virtual void RegisterUsage(hclTransformSetUsageTracker* deps) const;

    char unk08[0x30 - 0x08];
    hkArray<uint16_t> m_transformSubset;     // 30
    char unk40[0x44 - 0x40];
    uint32_t m_transformSetIndex;          // 44
    char m_objectSpaceDeformer_m_fourBlendEntries[0x10];              // 48
};

void hclObjectSpaceSkinOperator::RegisterUsage(hclTransformSetUsageTracker* tracker) const
{
    int count = m_transformSubset.m_size;
    if (count > 0) {
        for (int i = 0; i < count; i++)
            hclTransformSetUsageTracker_flagTransformRead(tracker, m_transformSetIndex, m_transformSubset.m_data[i], hclTransformSetUsage::COMPONENT_TRANSFORM);
    } else {
        hclObjectSpaceDeformer_flagTransformsRead((void*)m_objectSpaceDeformer_m_fourBlendEntries, tracker, m_transformSetIndex);
    }
}
}   // namespace ns_hclObjectSpaceSkinOperator_getTransformSetUsage
