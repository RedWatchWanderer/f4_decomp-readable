// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9720
namespace ns_hkcdPlanarGeometry_staticClass {
extern unsigned char hkcdPlanarGeometryClass[];

void* hkcdPlanarGeometry_staticClass()
{
    return hkcdPlanarGeometryClass;
}
}   // namespace ns_hkcdPlanarGeometry_staticClass

// @f4 0x141de9730
namespace ns_finishLoadedObjecthkcdPlanarGeometry {
void hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(void* p);

// Null-checked forward to the release/destroy helper at 0x141f06780
void finishLoadedObjecthkcdPlanarGeometry(void* p) {
    if (p)
        hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkcdPlanarGeometry

// @f4 0x141de9750
namespace ns_cleanupLoadedObjecthkcdPlanarGeometry {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarGeometry(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarGeometry

// @f4 0x141de9760
namespace ns_getVtablehkcdPlanarGeometry {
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
void hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkcdPlanarGeometry()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry obj;
    hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkcdPlanarGeometry

// @f4 0x142b01690
namespace ns_init_hkcdPlanarGeometryClass {
extern unsigned char hkcdPlanarGeometry_Members[];
extern unsigned char hkcdPlanarEntityClass[];
extern unsigned char hkcdPlanarGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryClass()
{
    hkClass_ctor(hkcdPlanarGeometryClass, "hkcdPlanarGeometry", hkcdPlanarEntityClass, 48, 0, 0, 0, 0, hkcdPlanarGeometry_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarGeometryClass

// @f4 0x142b01700
namespace ns_init_hkcdPlanarGeometryTypeInfo {
extern const char* hkcdPlanarGeometryTypeInfo;
extern const char* hkcdPlanarGeometryTypeInfo_m_scopedName;
extern void* hkcdPlanarGeometryTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarGeometryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarGeometryTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryTypeInfo_m_size;
void* getVtablehkcdPlanarGeometry();
void finishLoadedObjecthkcdPlanarGeometry(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometry(void* apObject);

void init_hkcdPlanarGeometryTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometry();
	hkcdPlanarGeometryTypeInfo = "hkcdPlanarGeometry";
	hkcdPlanarGeometryTypeInfo_m_scopedName = "!hkcdPlanarGeometry";
	hkcdPlanarGeometryTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometry;
	hkcdPlanarGeometryTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometry;
	hkcdPlanarGeometryTypeInfo_m_vtable = pType;
	hkcdPlanarGeometryTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkcdPlanarGeometryTypeInfo
