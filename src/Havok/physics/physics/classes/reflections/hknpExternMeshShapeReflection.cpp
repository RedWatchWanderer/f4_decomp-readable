// Functions of Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e00ac0
namespace ns_finishLoadedObjecthknpExternMeshShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpExternMeshShape(void* apThis)
{
	if (apThis)
		hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpExternMeshShape

// @f4 0x141e00ae0
namespace ns_cleanupLoadedObjecthknpExternMeshShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpExternMeshShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpExternMeshShape

// @f4 0x141e00af0
namespace ns_getVtablehknpExternMeshShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpExternMeshShape()
{
    Result result;
    hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpExternMeshShape

// @f4 0x142b0e0d0
namespace ns_init_hknpExternMeshShapeClass {
extern unsigned char hknpExternMeshShape_Members[];
extern unsigned char hknpExternMeshShapeEnums[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpExternMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpExternMeshShapeClass()
{
    hkClass_ctor(hknpExternMeshShapeClass, "hknpExternMeshShape", hknpCompositeShapeClass, 112, 0, 0, hknpExternMeshShapeEnums, 1, hknpExternMeshShape_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpExternMeshShapeClass

// @f4 0x142b0e140
namespace ns_init_hknpExternMeshShapeGeometryClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpExternMeshShapeGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpExternMeshShapeGeometryClass()
{
    hkClass_ctor(hknpExternMeshShapeGeometryClass, "hknpExternMeshShapeGeometry", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpExternMeshShapeGeometryClass

// @f4 0x142b0e1a0
namespace ns_init_hknpExternMeshShapeTypeInfo {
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

extern hkTypeInfo hknpExternMeshShapeTypeInfo;
const void* getVtablehknpExternMeshShape();
void finishLoadedObjecthknpExternMeshShape(void* object, int finishing);
void cleanupLoadedObjecthknpExternMeshShape(void* object);

// src: string ("hknpExternMeshShape" type info registration)
void InitTypeInfo_hknpExternMeshShape()
{
    const void* vtable = getVtablehknpExternMeshShape();
    hknpExternMeshShapeTypeInfo.typeName = "hknpExternMeshShape";
    hknpExternMeshShapeTypeInfo.scopedName = "!hknpExternMeshShape";
    hknpExternMeshShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpExternMeshShape;
    hknpExternMeshShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpExternMeshShape;
    hknpExternMeshShapeTypeInfo.vtable = vtable;
    hknpExternMeshShapeTypeInfo.size = 0x70;
}
}   // namespace ns_init_hknpExternMeshShapeTypeInfo
