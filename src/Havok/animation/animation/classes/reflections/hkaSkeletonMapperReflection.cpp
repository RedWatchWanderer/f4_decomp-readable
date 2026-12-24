// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba8a0
namespace ns_finishLoadedObjecthkaSkeletonMapper {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkaSkeletonMapper_vftable[];

void finishLoadedObjecthkaSkeletonMapper(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkaSkeletonMapper_vftable);
        hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkaSkeletonMapper

// @f4 0x1418ba8d0
namespace ns_cleanupLoadedObjecthkaSkeletonMapper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaSkeletonMapper(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaSkeletonMapper

// @f4 0x1418ba8e0
namespace ns_getVtablehkaSkeletonMapper {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkaSkeletonMapper
{
    void* m_vtable;
    __int64 m_pad;
    unsigned __int64 m_base[21];
};

extern "C" char hkaSkeletonMapper_vftable;
extern "C" void hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1418ba8e0
void* getVtablehkaSkeletonMapper()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkaSkeletonMapper u;
    u.m_vtable = &hkaSkeletonMapper_vftable;
    hkaSkeletonMapperData_ctor_hkFinishLoadedObjectFlag(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkaSkeletonMapper
