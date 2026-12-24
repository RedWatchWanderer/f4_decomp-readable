// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de10b0
namespace ns_hkbComputeDirectionModifier_staticClass {
extern unsigned char hkbComputeDirectionModifierClass[];

void* hkbComputeDirectionModifier_staticClass()
{
    return hkbComputeDirectionModifierClass;
}
}   // namespace ns_hkbComputeDirectionModifier_staticClass

// @f4 0x141de10c0
namespace ns_finishLoadedObjecthkbComputeDirectionModifier {
void hkbComputeDirectionModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbComputeDirectionModifier(void* object)
{
    if (object != 0)
        hkbComputeDirectionModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbComputeDirectionModifier

// @f4 0x141de10e0
namespace ns_cleanupLoadedObjecthkbComputeDirectionModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbComputeDirectionModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeDirectionModifier

// @f4 0x141de10f0
namespace ns_getVtablehkbComputeDirectionModifier {
// src: REASONED 0x141de10f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbComputeDirectionModifier
{
public:
    hkbComputeDirectionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[152];
};

void* getDefaulthkbComputeDirectionModifierName()
{
    hkbComputeDirectionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace ns_getVtablehkbComputeDirectionModifier

// @f4 0x142afa9c0
namespace ns_init_hkbComputeDirectionModifierClass {
extern unsigned char hkbComputeDirectionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeDirectionModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeDirectionModifierClass()
{
    hkClass_ctor(hkbComputeDirectionModifierClass, "hkbComputeDirectionModifier", hkbModifierClass, 160, 0, 0, 0, 0, hkbComputeDirectionModifier_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbComputeDirectionModifierClass

// @f4 0x142afaa30
namespace ns_init_hkbComputeDirectionModifierTypeInfo {
extern const void* hkbComputeDirectionModifierTypeInfo;
extern const void* hkbComputeDirectionModifierTypeInfo_m_scopedName;
extern void (*hkbComputeDirectionModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbComputeDirectionModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbComputeDirectionModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeDirectionModifierTypeInfo_m_size;
extern char str_hkbComputeDirectionModifier[];
extern char str_hkbComputeDirectionModifier_2[];
void* getVtablehkbComputeDirectionModifier();
void finishLoadedObjecthkbComputeDirectionModifier();
void cleanupLoadedObjecthkbComputeDirectionModifier();

void init_hkbComputeDirectionModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeDirectionModifier();
	hkbComputeDirectionModifierTypeInfo = str_hkbComputeDirectionModifier;
	hkbComputeDirectionModifierTypeInfo_m_scopedName = str_hkbComputeDirectionModifier_2;
	hkbComputeDirectionModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeDirectionModifier;
	hkbComputeDirectionModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeDirectionModifier;
	hkbComputeDirectionModifierTypeInfo_m_vtable = pResult;
	hkbComputeDirectionModifierTypeInfo_m_size = 0xa0;
}
}   // namespace ns_init_hkbComputeDirectionModifierTypeInfo
