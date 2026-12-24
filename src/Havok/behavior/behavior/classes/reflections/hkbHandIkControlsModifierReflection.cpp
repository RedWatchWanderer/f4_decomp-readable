// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4570
namespace ns_finishLoadedObjecthkbHandIkControlsModifierHand {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbHandIkControlsModifierHand() {
}
}   // namespace ns_finishLoadedObjecthkbHandIkControlsModifierHand

// @f4 0x141de4580
namespace ns_cleanupLoadedObjecthkbHandIkControlsModifierHand {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbHandIkControlsModifierHand() {
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkControlsModifierHand

// @f4 0x141de4590
namespace ns_finishLoadedObjecthkbHandIkControlsModifier {
void hkbHandIkControlsModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbHandIkControlsModifier(void* object)
{
    if (object != 0)
        hkbHandIkControlsModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbHandIkControlsModifier

// @f4 0x141de45b0
namespace ns_cleanupLoadedObjecthkbHandIkControlsModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkControlsModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkControlsModifier

// @f4 0x141de45c0
namespace ns_getVtablehkbHandIkControlsModifier {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbHandIkControlsModifier
{
public:
    hkbHandIkControlsModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de45c0
void* getVtablehkbHandIkControlsModifier()
{
    hkbHandIkControlsModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace ns_getVtablehkbHandIkControlsModifier
