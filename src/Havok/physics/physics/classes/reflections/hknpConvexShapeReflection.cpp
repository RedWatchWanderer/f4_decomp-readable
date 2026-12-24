// Functions of Havok/physics/physics/classes/reflections/hknpConvexShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df15e0
namespace ns_finishLoadedObjecthknpConvexShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpConvexShape_ctor(void* apThis);

void finishLoadedObjecthknpConvexShape(void* apThis)
{
	if (apThis)
		hknpConvexShape_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthknpConvexShape

// @f4 0x141df1600
namespace ns_cleanupLoadedObjecthknpConvexShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpConvexShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpConvexShape

// @f4 0x141df1610
namespace ns_getVtablehknpConvexShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpConvexShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpConvexShape()
{
    Result result;
    hknpConvexShape_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpConvexShape

// @f4 0x142b074b0
namespace ns_init_hknpConvexShapeClass {
extern unsigned char hknpConvexShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConvexShapeClass()
{
    hkClass_ctor(hknpConvexShapeClass, "hknpConvexShape", hknpShapeClass, 64, 0, 0, 0, 0, hknpConvexShape_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpConvexShapeClass

// @f4 0x142b07520
namespace ns_init_hknpConvexShapeTypeInfo {
extern const char* hknpConvexShapeTypeInfo;
extern const char* hknpConvexShapeTypeInfo_m_scopedName;
extern void* hknpConvexShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpConvexShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpConvexShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpConvexShapeTypeInfo_m_size;
void* getVtablehknpConvexShape();
void finishLoadedObjecthknpConvexShape(void* apObject);
void cleanupLoadedObjecthknpConvexShape(void* apObject);

void init_hknpConvexShapeTypeInfo()
{
	void* pType = getVtablehknpConvexShape();
	hknpConvexShapeTypeInfo = "hknpConvexShape";
	hknpConvexShapeTypeInfo_m_scopedName = "!hknpConvexShape";
	hknpConvexShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpConvexShape;
	hknpConvexShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpConvexShape;
	hknpConvexShapeTypeInfo_m_vtable = pType;
	hknpConvexShapeTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpConvexShapeTypeInfo
