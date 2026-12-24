// Functions of Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2c10
namespace ns_finishLoadedObjectBSTweenerModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSTweenerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSTweenerModifier(void* apThis)
{
	if (apThis)
		BSTweenerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSTweenerModifier

// @f4 0x141df2c30
namespace ns_cleanupLoadedObjectBSTweenerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSTweenerModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSTweenerModifier

// @f4 0x141df2c40
namespace ns_getVtableBSTweenerModifier {
// src: PC_PDB_2019 0x141df2c40

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSTweenerModifier
{
public:
    BSTweenerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtableBSTweenerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSTweenerModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtableBSTweenerModifier

// @f4 0x142b08f30
namespace ns_init_BSTweenerModifierClass {
extern unsigned char BSTweenerModifierClass_Members[];
extern const char BSTweenerModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char BSTweenerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_BSTweenerModifierClass()
{
    hkClass_ctor(BSTweenerModifierClass, "BSTweenerModifier", hkbModifierClass_2, 208, 0, 0, 0, 0, BSTweenerModifierClass_Members, 9, BSTweenerModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_BSTweenerModifierClass

// @f4 0x142b08fa0
namespace ns_init_BSTweenerModifierTypeInfo {
extern const void* BSTweenerModifierTypeInfo;
extern const void* BSTweenerModifierTypeInfo_m_scopedName;
extern void (*BSTweenerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSTweenerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSTweenerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSTweenerModifierTypeInfo_m_size;
extern char string_2175[];
extern char string_2176[];
void* getVtableBSTweenerModifier_BSTweenerModifierReflection();
void finishLoadedObjectBSTweenerModifier();
void cleanupLoadedObjectBSTweenerModifier();

void init_BSTweenerModifierTypeInfo()
{
	void* pResult = getVtableBSTweenerModifier_BSTweenerModifierReflection();
	BSTweenerModifierTypeInfo = string_2175;
	BSTweenerModifierTypeInfo_m_scopedName = string_2176;
	BSTweenerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSTweenerModifier;
	BSTweenerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSTweenerModifier;
	BSTweenerModifierTypeInfo_m_vtable = pResult;
	BSTweenerModifierTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_BSTweenerModifierTypeInfo
