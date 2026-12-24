// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141f56de0
namespace ns_hkSkinnedMeshShape_BoneSection_ctor_void {
// src: PC_PDB_2019 0x141f56de0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkRefPtr_hkMeshShape
{
    hkRefPtr_hkMeshShape() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0
{
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0() : unk00((uint16_t)0xffff) {}

    uint16_t unk00;   // 00
};

namespace hkSkinnedMeshShape {
class BoneSection
{
public:
    BoneSection();

    hkRefPtr_hkMeshShape m_meshBuffer;   // 00 hkRefPtr<hkMeshShape>
    hkHandle_unsigned_short_65535_hkSkinnedMeshShape_d4e0 m_startBoneSetId;   // 08 hkHandle<unsigned short,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>
    short m_numBoneSets;   // 0A
};
}


hkSkinnedMeshShape::BoneSection::BoneSection()
    : m_meshBuffer(), m_startBoneSetId(), m_numBoneSets(0)
{
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_ctor_void

// @f4 0x141f56e00
namespace ns_hkSkinnedMeshShape_BoneSection_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f56e00
class hkFinishLoadedObjectFlag { public: int m_finishing; };
namespace hkSkinnedMeshShape {
class BoneSection {
public:
    BoneSection(class hkFinishLoadedObjectFlag);
};
}

hkSkinnedMeshShape::BoneSection::BoneSection(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkSkinnedMeshShape_BoneSection_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f56e10
namespace ns_hkSkinnedMeshShape_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkSkinnedMeshShape_vftable[];

Object* hkSkinnedMeshShape_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkSkinnedMeshShape_vftable;
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_ctor_void

// @f4 0x141f56e30
namespace ns_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkSkinnedMeshShape_vftable[];

Object* hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkSkinnedMeshShape_vftable;
    return apArg1;
}
}   // namespace ns_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f56e50
namespace ns_hkSkinnedMeshShape_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkSkinnedMeshShape_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkSkinnedMeshShape_dtor
