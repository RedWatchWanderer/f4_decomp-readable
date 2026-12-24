// Functions of Havok/animation/physicsbridge/classes/reflections/hknpRagdollReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418baa30
namespace ns_hknpRagdollData_staticClass {
extern unsigned char hknpRagdollDataClass_2[];

void* hknpRagdollData_staticClass()
{
    return hknpRagdollDataClass_2;
}
}   // namespace ns_hknpRagdollData_staticClass

// @f4 0x1418baa40
namespace ns_finishLoadedObjecthknpRagdollData {
void hknpRagdollData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpRagdollData(void* object)
{
    if (object != 0)
        hknpRagdollData_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthknpRagdollData

// @f4 0x1418baa60
namespace ns_cleanupLoadedObjecthknpRagdollData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpRagdollData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpRagdollData

// @f4 0x1418baa70
namespace ns_getVtablehknpRagdollData {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int f = 0) : m_finishing(f) {}
    int m_finishing;
};

class hknpRagdollData
{
public:
    hknpRagdollData(hkFinishLoadedObjectFlag f);
    virtual void v0();
    char pad[0x80];
};

// src: PC_PDB_2019 0x1418baa70
const void* getVtablehknpRagdollData()
{
    hknpRagdollData u(hkFinishLoadedObjectFlag(0));
    return *(const void**)&u;
}
}   // namespace ns_getVtablehknpRagdollData
