// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3fa0
namespace ns_finishLoadedObjecthkbBehaviorGraphData {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBehaviorGraphData_vftable;

void finishLoadedObjecthkbBehaviorGraphData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBehaviorGraphData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBehaviorGraphData

// @f4 0x1419b3fc0
namespace ns_cleanupLoadedObjecthkbBehaviorGraphData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraphData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraphData

// @f4 0x1419b3fd0
namespace ns_getVtablehkbBehaviorGraphData {
extern unsigned char hkbBehaviorGraphData_vftable[];

void* getVtablehkbBehaviorGraphData()
{
    return hkbBehaviorGraphData_vftable;
}
}   // namespace ns_getVtablehkbBehaviorGraphData

// @f4 0x1419b3fe0
namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419b3fe0  hkArrayBase<hkbVariableBounds>::hkArrayBase<hkbVariableBounds>(hkFinishLoadedObjectFlag f)
struct hkArray_hkbVariableBounds_hkContainerHeapAllocator_ctor
{
    hkArray_hkbVariableBounds_hkContainerHeapAllocator_ctor();
};

hkArray_hkbVariableBounds_hkContainerHeapAllocator_ctor::hkArray_hkbVariableBounds_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkbVariableBounds_hkContainerHeapAllocator_ctor

// @f4 0x1419b3ff0
namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419b3ff0  hkArray<hkbEventInfo,hkContainerHeapAllocator>::hkArray<hkbEventInfo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArray_hkbEventInfo_hkContainerHeapAllocator_ctor
{
    hkArray_hkbEventInfo_hkContainerHeapAllocator_ctor();
};

hkArray_hkbEventInfo_hkContainerHeapAllocator_ctor::hkArray_hkbEventInfo_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkbEventInfo_hkContainerHeapAllocator_ctor

// @f4 0x142ae4f30
namespace ns_init_hkbBehaviorGraphDataClass {
extern unsigned char hkbBehaviorGraphData_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorGraphDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorGraphDataClass()
{
    hkClass_ctor(hkbBehaviorGraphDataClass, "hkbBehaviorGraphData", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkbBehaviorGraphData_Members, 7, 0, 0, 0, 3);
}
}   // namespace ns_init_hkbBehaviorGraphDataClass

// @f4 0x142ae4fa0
namespace ns_init_hkbBehaviorGraphDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbBehaviorGraphData();
extern unsigned char finishLoadedObjecthkbBehaviorGraphData[];
extern unsigned char cleanupLoadedObjecthkbBehaviorGraphData[];
extern const char* hkbBehaviorGraphDataTypeInfo;
extern const char* hkbBehaviorGraphDataTypeInfo_m_scopedName;
extern void* hkbBehaviorGraphDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBehaviorGraphDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBehaviorGraphDataTypeInfo_m_vtable;
extern uint64_t hkbBehaviorGraphDataTypeInfo_m_size;

void init_hkbBehaviorGraphDataTypeInfo()
{
    void* parent = getVtablehkbBehaviorGraphData();
    hkbBehaviorGraphDataTypeInfo_m_size = 0x70;
    hkbBehaviorGraphDataTypeInfo = "hkbBehaviorGraphData";
    hkbBehaviorGraphDataTypeInfo_m_scopedName = "!hkbBehaviorGraphData";
    hkbBehaviorGraphDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBehaviorGraphData;
    hkbBehaviorGraphDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBehaviorGraphData;
    hkbBehaviorGraphDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbBehaviorGraphDataTypeInfo
