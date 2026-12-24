// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de40d0
namespace ns_finishLoadedObjecthkbGeneratorTransitionEffect {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGeneratorTransitionEffect(void* apThis)
{
	if (apThis)
		hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbGeneratorTransitionEffect

// @f4 0x141de40f0
namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffect(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffect

// @f4 0x141de4100
namespace ns_getVtablehkbGeneratorTransitionEffect {
// src: REASONED - constructs an hkbGeneratorTransitionEffect on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbGeneratorTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbGeneratorTransitionEffect()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbGeneratorTransitionEffect tmp(flag);
    return tmp.m_first;
}
}   // namespace ns_getVtablehkbGeneratorTransitionEffect

// @f4 0x142afc820
namespace ns_init_hkbGeneratorTransitionEffectClass {
extern unsigned char hkbGeneratorTransitionEffect_Members[];
extern unsigned char hkbGeneratorTransitionEffectEnums[];
extern unsigned char hkbGeneratorTransitionEffect_Default[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbGeneratorTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbGeneratorTransitionEffectClass()
{
    hkClass_ctor(hkbGeneratorTransitionEffectClass, "hkbGeneratorTransitionEffect", hkbTransitionEffectClass, 216, 0, 0, hkbGeneratorTransitionEffectEnums, 3, hkbGeneratorTransitionEffect_Members, 15, hkbGeneratorTransitionEffect_Default, 0, 0, 3);
}
}   // namespace ns_init_hkbGeneratorTransitionEffectClass

// @f4 0x142afc8a0
namespace ns_init_hkbGeneratorTransitionEffectTypeInfo {
extern const char* hkbGeneratorTransitionEffectTypeInfo;
extern const char* hkbGeneratorTransitionEffectTypeInfo_m_scopedName;
extern void* hkbGeneratorTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbGeneratorTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbGeneratorTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbGeneratorTransitionEffectTypeInfo_m_size;
void* getVtablehkbGeneratorTransitionEffect();
void finishLoadedObjecthkbGeneratorTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbGeneratorTransitionEffect(void* apObject);

void init_hkbGeneratorTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbGeneratorTransitionEffect();
	hkbGeneratorTransitionEffectTypeInfo = "hkbGeneratorTransitionEffect";
	hkbGeneratorTransitionEffectTypeInfo_m_scopedName = "!hkbGeneratorTransitionEffect";
	hkbGeneratorTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGeneratorTransitionEffect;
	hkbGeneratorTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGeneratorTransitionEffect;
	hkbGeneratorTransitionEffectTypeInfo_m_vtable = pType;
	hkbGeneratorTransitionEffectTypeInfo_m_size = 0xd8;
}
}   // namespace ns_init_hkbGeneratorTransitionEffectTypeInfo
