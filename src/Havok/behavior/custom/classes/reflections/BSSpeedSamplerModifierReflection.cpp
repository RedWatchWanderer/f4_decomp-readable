// Functions of Havok/behavior/custom/classes/reflections/BSSpeedSamplerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2a20
namespace ns_finishLoadedObjectBSSpeedSamplerModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSSpeedSamplerModifier(void* apThis)
{
	if (apThis)
		BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSSpeedSamplerModifier

// @f4 0x141df2a40
namespace ns_cleanupLoadedObjectBSSpeedSamplerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSSpeedSamplerModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSSpeedSamplerModifier

// @f4 0x141df2a50
namespace ns_getVtableBSSpeedSamplerModifier {
// src: REASONED 0x141df2a50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSSpeedSamplerModifier
{
public:
	BSSpeedSamplerModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtableBSSpeedSamplerModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSSpeedSamplerModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtableBSSpeedSamplerModifier

// @f4 0x142b08c60
namespace ns_init_BSSpeedSamplerModifierClass {
extern unsigned char BSSpeedSamplerModifierClass_Members[];
extern unsigned char BSSpeedSamplerModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSSpeedSamplerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSSpeedSamplerModifierClass()
{
    hkClass_ctor(BSSpeedSamplerModifierClass, "BSSpeedSamplerModifier", hkbModifierClass_2, 104, 0, 0, 0, 0, BSSpeedSamplerModifierClass_Members, 4, BSSpeedSamplerModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_BSSpeedSamplerModifierClass

// @f4 0x142b08cd0
namespace ns_init_BSSpeedSamplerModifierTypeInfo {
extern const void* BSSpeedSamplerModifierTypeInfo;
extern const void* BSSpeedSamplerModifierTypeInfo_m_scopedName;
extern void (*BSSpeedSamplerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSSpeedSamplerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSSpeedSamplerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSSpeedSamplerModifierTypeInfo_m_size;
extern char string_2169[];
extern char string_2170[];
void* getVtableBSSpeedSamplerModifier_BSSpeedSamplerModifierReflection();
void finishLoadedObjectBSSpeedSamplerModifier();
void cleanupLoadedObjectBSSpeedSamplerModifier();

void init_BSSpeedSamplerModifierTypeInfo()
{
	void* pResult = getVtableBSSpeedSamplerModifier_BSSpeedSamplerModifierReflection();
	BSSpeedSamplerModifierTypeInfo = string_2169;
	BSSpeedSamplerModifierTypeInfo_m_scopedName = string_2170;
	BSSpeedSamplerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSSpeedSamplerModifier;
	BSSpeedSamplerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSSpeedSamplerModifier;
	BSSpeedSamplerModifierTypeInfo_m_vtable = pResult;
	BSSpeedSamplerModifierTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_BSSpeedSamplerModifierTypeInfo
