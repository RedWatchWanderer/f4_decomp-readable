// Functions of Havok/behavior/custom/classes/reflections/BSRetargetBodyBlendReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df22b0
namespace ns_finishLoadedObjectBSRetargetBodyBlend {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRetargetBodyBlend_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSRetargetBodyBlend(void* apThis)
{
	if (apThis)
		BSRetargetBodyBlend_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSRetargetBodyBlend

// @f4 0x141df22d0
namespace ns_cleanupLoadedObjectBSRetargetBodyBlend {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRetargetBodyBlend(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSRetargetBodyBlend

// @f4 0x141df22e0
namespace ns_getVtableBSRetargetBodyBlend {
// src: PC_PDB_2019 0x141df22e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSRetargetBodyBlend
{
public:
    BSRetargetBodyBlend(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSRetargetBodyBlend()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRetargetBodyBlend shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtableBSRetargetBodyBlend

// @f4 0x142b08610
namespace ns_init_BSRetargetBodyBlendClass {
extern unsigned char BSRetargetBodyBlendClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BSRetargetBodyBlendClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSRetargetBodyBlendClass()
{
    hkClass_ctor(BSRetargetBodyBlendClass, "BSRetargetBodyBlend", hkbGeneratorClass, 176, 0, 0, 0, 0, BSRetargetBodyBlendClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_BSRetargetBodyBlendClass

// @f4 0x142b08680
namespace ns_init_BSRetargetBodyBlendTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo BSRetargetBodyBlendTypeInfo;
const void* getVtableBSRetargetBodyBlend_BSRetargetBodyBlendReflection();
void finishLoadedObjectBSRetargetBodyBlend(void* object, int finishing);
void cleanupLoadedObjectBSRetargetBodyBlend(void* object);

// src: string ("BSRetargetBodyBlend" type info registration)
void InitTypeInfo_BSRetargetBodyBlend()
{
    const void* vtable = getVtableBSRetargetBodyBlend_BSRetargetBodyBlendReflection();
    BSRetargetBodyBlendTypeInfo.typeName = "BSRetargetBodyBlend";
    BSRetargetBodyBlendTypeInfo.scopedName = "!BSRetargetBodyBlend";
    BSRetargetBodyBlendTypeInfo.finishLoadedObject = finishLoadedObjectBSRetargetBodyBlend;
    BSRetargetBodyBlendTypeInfo.cleanupLoadedObject = cleanupLoadedObjectBSRetargetBodyBlend;
    BSRetargetBodyBlendTypeInfo.vtable = vtable;
    BSRetargetBodyBlendTypeInfo.size = 0xb0;
}
}   // namespace ns_init_BSRetargetBodyBlendTypeInfo
