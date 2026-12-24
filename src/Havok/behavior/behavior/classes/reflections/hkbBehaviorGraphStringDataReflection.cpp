// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a500
namespace ns_hkbBehaviorGraphStringData_staticClass {
extern unsigned char hkbBehaviorGraphStringDataClass[];

void* hkbBehaviorGraphStringData_staticClass()
{
    return hkbBehaviorGraphStringDataClass;
}
}   // namespace ns_hkbBehaviorGraphStringData_staticClass

// @f4 0x141a6a510
namespace ns_finishLoadedObjecthkbBehaviorGraphStringData {
extern uint8_t hkbBehaviorGraphStringData_vftable;

void finishLoadedObjecthkbBehaviorGraphStringData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorGraphStringData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorGraphStringData

// @f4 0x141a6a530
namespace ns_cleanupLoadedObjecthkbBehaviorGraphStringData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBehaviorGraphStringData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraphStringData

// @f4 0x141a6a540
namespace ns_getVtablehkbBehaviorGraphStringData {
extern unsigned char hkbBehaviorGraphStringData_vftable[];

void* getVtablehkbBehaviorGraphStringData()
{
    return hkbBehaviorGraphStringData_vftable;
}
}   // namespace ns_getVtablehkbBehaviorGraphStringData

// @f4 0x141a6a550
namespace ns_hkbBehaviorGraphStringData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbBehaviorGraphStringData_vftable[];

Object* hkbBehaviorGraphStringData_ctor(Object* apArg1)
{
    apArg1->m0 = hkbBehaviorGraphStringData_vftable;
    return apArg1;
}
}   // namespace ns_hkbBehaviorGraphStringData_ctor

// @f4 0x141a6a560
namespace ns_hkbBehaviorGraphStringData_operator_new_hkbBehaviorGraphStringDataReflection {
// src: PC_PDB_2019 0x141a6a560  static void* hkbBehaviorGraphStringData::operator new(unsigned __int64, void* p)
void* hkbBehaviorGraphStringData_operator_new_hkbBehaviorGraphStringDataReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbBehaviorGraphStringData_operator_new_hkbBehaviorGraphStringDataReflection

// @f4 0x142ae8240
namespace ns_init_hkbBehaviorGraphStringDataClass {
extern unsigned char hkbBehaviorGraphStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorGraphStringDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorGraphStringDataClass()
{
    hkClass_ctor(hkbBehaviorGraphStringDataClass, "hkbBehaviorGraphStringData", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbBehaviorGraphStringDataClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbBehaviorGraphStringDataClass

// @f4 0x142ae82b0
namespace ns_init_hkbBehaviorGraphStringDataTypeInfo {
extern const void* hkbBehaviorGraphStringDataTypeInfo;
extern const void* hkbBehaviorGraphStringDataTypeInfo_m_scopedName;
extern void (*hkbBehaviorGraphStringDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbBehaviorGraphStringDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbBehaviorGraphStringDataTypeInfo_m_vtable;
extern unsigned __int64 hkbBehaviorGraphStringDataTypeInfo_m_size;
extern char str_hkbBehaviorGraphStringData[];
extern char str_hkbBehaviorGraphStringData_2[];
void* getVtablehkbBehaviorGraphStringData();
void finishLoadedObjecthkbBehaviorGraphStringData();
void cleanupLoadedObjecthkbBehaviorGraphStringData();

void init_hkbBehaviorGraphStringDataTypeInfo()
{
	void* pResult = getVtablehkbBehaviorGraphStringData();
	hkbBehaviorGraphStringDataTypeInfo = str_hkbBehaviorGraphStringData;
	hkbBehaviorGraphStringDataTypeInfo_m_scopedName = str_hkbBehaviorGraphStringData_2;
	hkbBehaviorGraphStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBehaviorGraphStringData;
	hkbBehaviorGraphStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBehaviorGraphStringData;
	hkbBehaviorGraphStringDataTypeInfo_m_vtable = pResult;
	hkbBehaviorGraphStringDataTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbBehaviorGraphStringDataTypeInfo
