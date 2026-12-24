// Functions of Havok/physics/physics/classes/reflections/hknpShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1414d8420
namespace ns_hknpShape_staticClass {
extern char hknpShapeClass;

class BGSProcedureRangeExecState
{
public:
    const void* hknpShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpShape_staticClass() const
{
    return &hknpShapeClass;
}
}   // namespace ns_hknpShape_staticClass

// @f4 0x1414d8430
namespace ns_hknpShapeMassProperties_staticClass {
extern char hknpShapeMassPropertiesClass;

char *hknpShapeMassProperties_staticClass() { return &hknpShapeMassPropertiesClass; }
}   // namespace ns_hknpShapeMassProperties_staticClass

// @f4 0x1414d8440
namespace ns_finishLoadedObjecthknpShape {
void hknpShape_ctor(void* apThis);

void finishLoadedObjecthknpShape(void* apThis)
{
	if (apThis)
		hknpShape_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthknpShape

// @f4 0x1414d8460
namespace ns_cleanupLoadedObjecthknpShape {
// cleanupLoadedObjecthknpShape: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void cleanupLoadedObjecthknpShape();
};

void Object::cleanupLoadedObjecthknpShape()
{
    Unk00(0);
}
}   // namespace ns_cleanupLoadedObjecthknpShape

// @f4 0x1414d8470
namespace ns_getVtablehknpShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpShape()
{
    Result result;
    hknpShape_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpShape

// @f4 0x1414d8490
namespace ns_finishLoadedObjecthknpShapeMassProperties {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpShapeMassProperties_ctor(void* apThis);

void finishLoadedObjecthknpShapeMassProperties(void* apThis)
{
	if (apThis)
		hknpShapeMassProperties_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthknpShapeMassProperties

// @f4 0x1414d84b0
namespace ns_cleanupLoadedObjecthknpShapeMassProperties {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpShapeMassProperties(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpShapeMassProperties

// @f4 0x1414d84c0
namespace ns_getVtablehknpShapeMassProperties {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpShapeMassProperties_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpShapeMassProperties()
{
    Result result;
    hknpShapeMassProperties_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpShapeMassProperties
