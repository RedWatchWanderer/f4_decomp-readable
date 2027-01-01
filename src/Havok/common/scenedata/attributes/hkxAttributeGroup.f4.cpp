// Functions of Havok/common/scenedata/attributes/hkxAttributeGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"

// @f4 0x141a99930  Havok/common/scenedata/attributes/hkxAttributeGroup.cpp:166
namespace ns_hkxAttributeGroup_getQuaternionValue {
// src: PC_PDB_2019 0x141a99930 (hkxAttributeGroup::getQuaternionValue, Havok/Common/SceneData/Attributes/hkxAttributeGroup.cpp)
// Looks up an animated quaternion attribute by name and copies its first key into quaternionOut;
// warns (when asked to) and fails if the group has no such attribute.

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int e) : m_enum(e) {}

    int m_enum;
};




// src: Havok (hkxAnimatedQuaternion: hkReferencedObject header, then hkArray<hkReal> m_quaternions)
class hkxAnimatedQuaternion
{
public:
    void* m_vtable;              // 00
    int m_memSizeAndRefCount;    // 08
    float* m_quaternions;        // 10 hkArray<hkReal>::m_data
};



// hkError::messageWarning (src: Havok HK_WARN), not bound in the shared symbol map.
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (hkxAttributeGroup)
struct hkxAttributeGroup
{
    hkResult getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const;

    hkStringPtr m_name;         // 00
};

// hkxAttributeGroup::findQuaternionAttributeByName (src: Havok), not bound in the shared symbol map.
const hkxAnimatedQuaternion* hkxAttributeGroup_findQuaternionAttributeByName(const hkxAttributeGroup* group, const char* name);

hkResult hkxAttributeGroup::getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const
{
    const hkxAnimatedQuaternion* q = hkxAttributeGroup_findQuaternionAttributeByName(this, name);
    if (q)
    {
        quaternionOut.m_vec.load4(q->m_quaternions);
        return hkResult(0);
    }

    if (warnIfNotFound)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Quaternion attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\hkxAttributeGroup.cpp", 176);
    }
    return hkResult(1);
}
}   // namespace ns_hkxAttributeGroup_getQuaternionValue

// @f4 0x141a99f30  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkxAttribute {



struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};

struct hkTrait { template <int N> struct TraitBool {}; };

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141a99f30
template <>
void hkArrayUtil::constructWithArray<hkxAttribute>(hkxAttribute* t, int n, const hkxAttribute* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkxAttribute(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkxAttribute

// @f4 0x141a9a0b0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkxAttribute_setSize {
struct hkxAttribute
{
    hkxAttribute();

    hkStringPtr  m_name;
    hkRefVariant m_value;
};
}   // namespace ns_hkArrayBase_hkxAttribute_setSize
template void hkArrayBase<ns_hkArrayBase_hkxAttribute_setSize::hkxAttribute>::_setSize(hkMemoryAllocator&, int);

// @f4 0x141a9a1c0  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkxAttribute_spliceInto {
struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};
}   // namespace ns_hkArrayBase_hkxAttribute_spliceInto
template void hkArrayBase<ns_hkArrayBase_hkxAttribute_spliceInto::hkxAttribute>::_spliceInto(hkMemoryAllocator&, int, int, const ns_hkArrayBase_hkxAttribute_spliceInto::hkxAttribute*, int);

// @f4 0x141a9a3b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize {
struct hkxAttribute
{
    hkStringPtr m_name;
    hkReferencedObject* m_value;

    hkxAttribute();

    ~hkxAttribute()
    {
        hkReferencedObject** value = &m_value;
        if (*value)
        {
            (*value)->removeReference();
        }
        *value = 0;
    }
};
}   // namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize
template void hkArray<ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize::hkxAttribute, hkContainerHeapAllocator>::setSize(int);

// @f4 0x141a99730  Havok/common/scenedata/attributes/hkxAttributeGroup.cpp:132
namespace ns_hkxAttributeGroup_getFloatValue {


int hkError_messageWarning(int id, const char* description, const char* file, int line);     // hkError::messageAssert





struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const;
    hkxAttribute* findFloatAttributeByName(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99730
hkResult hkxAttributeGroup::getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const
{
    const hkxAttribute* attribute = findFloatAttributeByName(name);
    if (attribute)
    {
        floatOut = attribute->m_value->m_vec[0];
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x8e);
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxAttributeGroup_getFloatValue

// @f4 0x141a99830  Havok/common/scenedata/attributes/hkxAttributeGroup.cpp:149
namespace ns_hkxAttributeGroup_getVectorValue {


int hkError_messageWarning(int id, const char* description, const char* file, int line);     // hkError::messageAssert





struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const;
    hkxAttribute* findVectorAttributeByName(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99830
hkResult hkxAttributeGroup::getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const
{
    const hkxAttribute* attribute = findVectorAttributeByName(name);
    if (attribute)
    {
        vectorOut.m_quad = _mm_loadu_ps(attribute->m_value->m_vec);
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x9f);
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxAttributeGroup_getVectorValue
