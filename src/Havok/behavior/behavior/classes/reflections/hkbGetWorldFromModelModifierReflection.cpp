// Functions of Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de43c0
namespace ns_finishLoadedObjecthkbGetWorldFromModelModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGetWorldFromModelModifier(void* apThis)
{
	if (apThis)
		hkbGetWorldFromModelModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbGetWorldFromModelModifier

// @f4 0x141de43e0
namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifier

// @f4 0x141de43f0
namespace ns_getVtablehkbGetWorldFromModelModifier {
// src: PC_PDB_2019 0x141de43f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag;
};

struct hkbGetWorldFromModelModifier
{
    hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    void* vfptr;
    int   unk08[0x1c];
};

void* getVtablehkbGetWorldFromModelModifier()
{
    hkbGetWorldFromModelModifier u(hkFinishLoadedObjectFlag(0));
    return u.vfptr;
}
}   // namespace ns_getVtablehkbGetWorldFromModelModifier
