// Functions of Havok/behavior/custom/classes/reflections/BSRandomAlarmModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2130
namespace ns_finishLoadedObjectBSRandomAlarmModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSRandomAlarmModifier(void* apThis)
{
	if (apThis)
		BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSRandomAlarmModifier

// @f4 0x141df2150
namespace ns_cleanupLoadedObjectBSRandomAlarmModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRandomAlarmModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSRandomAlarmModifier

// @f4 0x141df2160
namespace ns_getVtableBSRandomAlarmModifier {
// src: REASONED 0x141df2160
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class BSRandomAlarmModifier
{
public:
	BSRandomAlarmModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtableBSRandomAlarmModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	BSRandomAlarmModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtableBSRandomAlarmModifier

// @f4 0x142b08400
namespace ns_init_BSRandomAlarmModifierClass {
extern unsigned char BSRandomAlarmModifier_Members[];
extern unsigned char BSRandomAlarmModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSRandomAlarmModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSRandomAlarmModifierClass()
{
    hkClass_ctor(BSRandomAlarmModifierClass, "BSRandomAlarmModifier", hkbModifierClass_2, 120, 0, 0, 0, 0, BSRandomAlarmModifier_Members, 5, BSRandomAlarmModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_BSRandomAlarmModifierClass

// @f4 0x142b08470
namespace ns_init_BSRandomAlarmModifierTypeInfo {
extern const void* BSRandomAlarmModifierTypeInfo;
extern const void* BSRandomAlarmModifierTypeInfo_m_scopedName;
extern void (*BSRandomAlarmModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSRandomAlarmModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSRandomAlarmModifierTypeInfo_m_vtable;
extern unsigned __int64 BSRandomAlarmModifierTypeInfo_m_size;
extern char string_2155[];
extern char string_2156[];
void* getVtableBSRandomAlarmModifier_BSRandomAlarmModifierReflection();
void finishLoadedObjectBSRandomAlarmModifier();
void cleanupLoadedObjectBSRandomAlarmModifier();

void init_BSRandomAlarmModifierTypeInfo()
{
	void* pResult = getVtableBSRandomAlarmModifier_BSRandomAlarmModifierReflection();
	BSRandomAlarmModifierTypeInfo = string_2155;
	BSRandomAlarmModifierTypeInfo_m_scopedName = string_2156;
	BSRandomAlarmModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSRandomAlarmModifier;
	BSRandomAlarmModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSRandomAlarmModifier;
	BSRandomAlarmModifierTypeInfo_m_vtable = pResult;
	BSRandomAlarmModifierTypeInfo_m_size = 0x78;
}
}   // namespace ns_init_BSRandomAlarmModifierTypeInfo
