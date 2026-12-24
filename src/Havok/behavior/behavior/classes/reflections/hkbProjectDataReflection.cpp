// Functions of Havok/behavior/behavior/classes/reflections/hkbProjectDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174c5d0
namespace ns_hkbProjectData_staticClass {
extern unsigned char hkbProjectDataClass[];

void* hkbProjectData_staticClass()
{
    return hkbProjectDataClass;
}
}   // namespace ns_hkbProjectData_staticClass

// @f4 0x14174c5e0
namespace ns_finishLoadedObjecthkbProjectData {
void hkbProjectData_ctor(void* flag);

void finishLoadedObjecthkbProjectData(void* thisPtr)
{
    if (thisPtr != nullptr)
    {
        hkbProjectData_ctor(thisPtr);
    }
}
}   // namespace ns_finishLoadedObjecthkbProjectData

// @f4 0x14174c600
namespace ns_cleanupLoadedObjecthkbProjectData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbProjectData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbProjectData

// @f4 0x14174c610
namespace ns_getVtablehkbProjectData {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct Geometry
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkbProjectData_ctor(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkbProjectData()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry obj;
    hkbProjectData_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkbProjectData

// @f4 0x142ae1810
namespace ns_init_hkbProjectDataClass {
extern unsigned char hkbProjectDataClass_Members[];
extern unsigned char hkbProjectDataClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbProjectDataClass()
{
    hkClass_ctor(hkbProjectDataClass, "hkbProjectData", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbProjectDataClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbProjectDataClass

// @f4 0x142ae1880
namespace ns_init_hkbProjectDataClass_Members {
extern uint64_t hkbTransitionEffectEventModeEnum;
extern uint64_t hkbProjectDataClass_Members_2_m_enum;

void init_hkbProjectDataClass_Members()
{
    hkbProjectDataClass_Members_2_m_enum = hkbTransitionEffectEventModeEnum;
}
}   // namespace ns_init_hkbProjectDataClass_Members

// @f4 0x142ae1890
namespace ns_init_hkbProjectDataTypeInfo {
extern const char* hkbProjectDataTypeInfo;
extern const char* hkbProjectDataTypeInfo_m_scopedName;
extern void* hkbProjectDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbProjectDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbProjectDataTypeInfo_m_vtable;
extern unsigned __int64 hkbProjectDataTypeInfo_m_size;
void* getVtablehkbProjectData();
void finishLoadedObjecthkbProjectData(void* apObject);
void cleanupLoadedObjecthkbProjectData(void* apObject);

void init_hkbProjectDataTypeInfo()
{
	void* pType = getVtablehkbProjectData();
	hkbProjectDataTypeInfo = "hkbProjectData";
	hkbProjectDataTypeInfo_m_scopedName = "!hkbProjectData";
	hkbProjectDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbProjectData;
	hkbProjectDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbProjectData;
	hkbProjectDataTypeInfo_m_vtable = pType;
	hkbProjectDataTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbProjectDataTypeInfo
