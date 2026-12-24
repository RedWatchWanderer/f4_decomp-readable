// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1418733a0
namespace ns_hkaSkeletonMapper_dtor {
// src: PC_PDB_2019 0x1418733a0

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

private:
    unsigned int m_referenceCount;
};

class hkaSkeletonMapperData
{
public:
    ~hkaSkeletonMapperData();
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    virtual ~hkaSkeletonMapper();

    hkaSkeletonMapperData m_mapping;
};

hkaSkeletonMapper::~hkaSkeletonMapper()
{
}
}   // namespace ns_hkaSkeletonMapper_dtor

// @f4 0x1418770c0
namespace ns_hkArrayUtil_constructWithCopy_hkaSkeleton_Partition {
class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& value);

private:
    const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418770c0
template <>
void hkArrayUtil::constructWithCopy<hkaSkeleton::Partition>(
    hkaSkeleton::Partition* elements, int count, const hkaSkeleton::Partition& value,
    hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkaSkeleton::Partition(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkaSkeleton_Partition
