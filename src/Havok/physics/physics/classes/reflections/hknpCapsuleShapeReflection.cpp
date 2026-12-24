// Functions of Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea060
namespace ns_hknpCapsuleShape_staticClass {
extern unsigned char hknpCapsuleShapeClass[];

void* hknpCapsuleShape_staticClass()
{
    return hknpCapsuleShapeClass;
}
}   // namespace ns_hknpCapsuleShape_staticClass

// @f4 0x141dea070
namespace ns_finishLoadedObjecthknpCapsuleShape {
void hknpCapsuleShape_ctor(void* object);

void finishLoadedObjecthknpCapsuleShape(void* object)
{
    if (object != 0)
        hknpCapsuleShape_ctor(object);
}
}   // namespace ns_finishLoadedObjecthknpCapsuleShape

// @f4 0x141dea090
namespace ns_cleanupLoadedObjecthknpCapsuleShape {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpCapsuleShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCapsuleShape

// @f4 0x141dea0a0
namespace ns_getVtablehknpCapsuleShape {
// src: PC_PDB_2019 0x141dea0a0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpCapsuleShape
{
public:
    hknpCapsuleShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehknpCapsuleShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpCapsuleShape shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehknpCapsuleShape

// @f4 0x142b01f00
namespace ns_init_hknpCapsuleShapeClass {
extern unsigned char hknpCapsuleShapeClass_Members[];
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpCapsuleShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCapsuleShapeClass()
{
    hkClass_ctor(hknpCapsuleShapeClass, "hknpCapsuleShape", hknpConvexPolytopeShapeClass, 112, 0, 0, 0, 0, hknpCapsuleShapeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCapsuleShapeClass

// @f4 0x142b01f70
namespace ns_init_hknpCapsuleShapeTypeInfo {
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

extern hkTypeInfo hknpCapsuleShapeTypeInfo;
const void* getVtablehknpCapsuleShape_hknpCapsuleShapeReflection();
void finishLoadedObjecthknpCapsuleShape(void* object, int finishing);
void cleanupLoadedObjecthknpCapsuleShape(void* object);

// src: string ("hknpCapsuleShape" type info registration)
void InitTypeInfo_hknpCapsuleShape()
{
    const void* vtable = getVtablehknpCapsuleShape_hknpCapsuleShapeReflection();
    hknpCapsuleShapeTypeInfo.typeName = "hknpCapsuleShape";
    hknpCapsuleShapeTypeInfo.scopedName = "!hknpCapsuleShape";
    hknpCapsuleShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpCapsuleShape;
    hknpCapsuleShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpCapsuleShape;
    hknpCapsuleShapeTypeInfo.vtable = vtable;
    hknpCapsuleShapeTypeInfo.size = 0x70;
}
}   // namespace ns_init_hknpCapsuleShapeTypeInfo
