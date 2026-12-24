// Functions of Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a894c0
namespace ns_finishLoadedObjecthkxAttributeHolder {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxAttributeHolder_vftable;

void finishLoadedObjecthkxAttributeHolder_hkxAttributeHolderReflection(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAttributeHolder_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAttributeHolder

// @f4 0x141a894e0
namespace ns_cleanupLoadedObjecthkxAttributeHolder {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAttributeHolder_hkxAttributeHolderReflection(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAttributeHolder

// @f4 0x141a894f0
namespace ns_getVtablehkxAttributeHolder {
extern unsigned char hkxAttributeHolder_vftable[];

void* getVtablehkxAttributeHolder_hkxAttributeHolderReflection()
{
    return hkxAttributeHolder_vftable;
}
}   // namespace ns_getVtablehkxAttributeHolder

// @f4 0x141a89500
namespace ns_hkxAttributeHolder_operator_new {
// src: PC_PDB_2019 0x141a89500  static void* hkxAttributeHolder::operator new(unsigned __int64, void* p)
void* hkxAttributeHolder_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkxAttributeHolder_operator_new
