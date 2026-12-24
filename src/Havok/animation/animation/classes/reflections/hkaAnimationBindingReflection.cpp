// Functions of Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418b8c20
namespace ns_finishLoadedObjecthkaAnimationBinding {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkaAnimationBinding_vftable[];

void finishLoadedObjecthkaAnimationBinding(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkaAnimationBinding_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkaAnimationBinding

// @f4 0x1418b8c50
namespace ns_cleanupLoadedObjecthkaAnimationBinding {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationBinding(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaAnimationBinding

// @f4 0x1418b8c60
namespace ns_getVtablehkaAnimationBinding {
// The vtable installed on an hkaAnimationBinding object. src: RTTI (??_7hkaAnimationBinding@@6B@)
extern void* hkaAnimationBinding_vftable;

// The reflection helper's wrapper: a vtable pointer, an unknown qword, then a string subobject at +0x10.
struct hkaAnimationBindingReflection
{
    void* m_vtable;  // 00
    void* m_unknown08;  // 08
    void* m_string;  // 10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* m_unknown50;  // 50
    void* m_unknown58;  // 58
};

// The string constructor, taking the address of the subobject at +0x10.
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int);

// Fills in a local reflection wrapper with the class's vtable and returns its vtable slot.
// src: PC_PDB_2019 0x1418b8c60
void* getVtablehkaAnimationBinding()
{
    hkaAnimationBindingReflection u;
    u.m_vtable = &hkaAnimationBinding_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.m_string, 0);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkaAnimationBinding
