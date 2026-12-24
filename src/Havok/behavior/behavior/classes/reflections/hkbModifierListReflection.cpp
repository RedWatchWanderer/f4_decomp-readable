// Functions of Havok/behavior/behavior/classes/reflections/hkbModifierListReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de57b0
namespace ns_finishLoadedObjecthkbModifierList {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbModifierList_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbModifierList(void* apThis)
{
	if (apThis)
		hkbModifierList_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbModifierList

// @f4 0x141de57d0
namespace ns_cleanupLoadedObjecthkbModifierList {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbModifierList(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbModifierList

// @f4 0x141de57e0
namespace ns_getVtablehkbModifierList {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbModifierList
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;

    hkbModifierList(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de57e0
void* getVtablehkbModifierList()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbModifierList u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbModifierList

// @f4 0x142afdee0
namespace ns_init_hkbModifierListClass {
extern unsigned char hkbModifierListClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbModifierListClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbModifierListClass()
{
    hkClass_ctor(hkbModifierListClass, "hkbModifierList", hkbModifierClass, 104, 0, 0, 0, 0, hkbModifierListClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbModifierListClass

// @f4 0x142afdf50
namespace ns_init_hkbModifierListTypeInfo {
extern const void* hkbModifierListTypeInfo;
extern const void* hkbModifierListTypeInfo_m_scopedName;
extern void (*hkbModifierListTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbModifierListTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbModifierListTypeInfo_m_vtable;
extern unsigned __int64 hkbModifierListTypeInfo_m_size;
extern char str_hkbModifierList[];
extern char str_hkbModifierList_2[];
void* getVtablehkbModifierList();
void finishLoadedObjecthkbModifierList();
void cleanupLoadedObjecthkbModifierList();

void init_hkbModifierListTypeInfo()
{
	void* pResult = getVtablehkbModifierList();
	hkbModifierListTypeInfo = str_hkbModifierList;
	hkbModifierListTypeInfo_m_scopedName = str_hkbModifierList_2;
	hkbModifierListTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbModifierList;
	hkbModifierListTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbModifierList;
	hkbModifierListTypeInfo_m_vtable = pResult;
	hkbModifierListTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_hkbModifierListTypeInfo
