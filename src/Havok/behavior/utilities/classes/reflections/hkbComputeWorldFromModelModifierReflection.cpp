// Functions of Havok/behavior/utilities/classes/reflections/hkbComputeWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dede50
namespace ns_finishLoadedObjecthkbComputeWorldFromModelModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbComputeWorldFromModelModifier_ctor(void* apThis);

void finishLoadedObjecthkbComputeWorldFromModelModifier(void* apThis)
{
	if (apThis)
		hkbComputeWorldFromModelModifier_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbComputeWorldFromModelModifier

// @f4 0x141dede70
namespace ns_cleanupLoadedObjecthkbComputeWorldFromModelModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeWorldFromModelModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeWorldFromModelModifier

// @f4 0x141dede80
namespace ns_getVtablehkbComputeWorldFromModelModifier {
// src: PC_PDB_2019 0x141dede80

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbComputeWorldFromModelModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehkbComputeWorldFromModelModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbComputeWorldFromModelModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbComputeWorldFromModelModifier

// @f4 0x142b03e10
namespace ns_init_hkbComputeWorldFromModelModifierClass {
extern unsigned char hkbComputeWorldFromModelModifierClass_Members[];
extern unsigned char hkbComputeWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeWorldFromModelModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbComputeWorldFromModelModifierClass()
{
    hkClass_ctor(hkbComputeWorldFromModelModifierClass, "hkbComputeWorldFromModelModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbComputeWorldFromModelModifierClass_Members, 3, hkbComputeWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbComputeWorldFromModelModifierClass

// @f4 0x142b03e80
namespace ns_init_hkbComputeWorldFromModelModifierTypeInfo {
extern const char* hkbComputeWorldFromModelModifierTypeInfo;
extern const char* hkbComputeWorldFromModelModifierTypeInfo_m_scopedName;
extern void* hkbComputeWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbComputeWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbComputeWorldFromModelModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeWorldFromModelModifierTypeInfo_m_size;
void* getVtablehkbComputeWorldFromModelModifier();
void finishLoadedObjecthkbComputeWorldFromModelModifier(void* apObject);
void cleanupLoadedObjecthkbComputeWorldFromModelModifier(void* apObject);

void init_hkbComputeWorldFromModelModifierTypeInfo()
{
	void* pType = getVtablehkbComputeWorldFromModelModifier();
	hkbComputeWorldFromModelModifierTypeInfo = "hkbComputeWorldFromModelModifier";
	hkbComputeWorldFromModelModifierTypeInfo_m_scopedName = "!hkbComputeWorldFromModelModifier";
	hkbComputeWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeWorldFromModelModifier;
	hkbComputeWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeWorldFromModelModifier;
	hkbComputeWorldFromModelModifierTypeInfo_m_vtable = pType;
	hkbComputeWorldFromModelModifierTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkbComputeWorldFromModelModifierTypeInfo
