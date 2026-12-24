// Functions of Havok/physics/physics/classes/reflections/hknpStaticCompoundShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df12c0
namespace ns_finishLoadedObjecthknpStaticCompoundShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpStaticCompoundShape(void* apThis)
{
	if (apThis)
		hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpStaticCompoundShape

// @f4 0x141df12e0
namespace ns_cleanupLoadedObjecthknpStaticCompoundShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpStaticCompoundShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpStaticCompoundShape

// @f4 0x141df12f0
namespace ns_getVtablehknpStaticCompoundShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0xc8];
};

void hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpStaticCompoundShape()
{
    Result result;
    hknpStaticCompoundShape_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpStaticCompoundShape

// @f4 0x142b07030
namespace ns_init_hknpStaticCompoundShapeClass {
extern char hknpStaticCompoundShapeClass[];
extern char str_hknpStaticCompoundShape[];
extern char hknpCompoundShapeClass[];
extern char hknpStaticCompoundShape_Members[];
extern char hknpStaticCompoundShape_Attributes[];
void hkClass_ctor(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, unsigned __int64, void*, unsigned int, unsigned int);

void init_hknpStaticCompoundShapeClass()
{
	hkClass_ctor(hknpStaticCompoundShapeClass, str_hknpStaticCompoundShape, hknpCompoundShapeClass, 0xd0, 0, 0, 0, 0, hknpStaticCompoundShape_Members, 1, 0, hknpStaticCompoundShape_Attributes, 0, 1);
}
}   // namespace ns_init_hknpStaticCompoundShapeClass

// @f4 0x142b070a0
namespace ns_init_hknpStaticCompoundShapeTypeInfo {
extern const void* hknpStaticCompoundShapeTypeInfo;
extern const void* hknpStaticCompoundShapeTypeInfo_m_scopedName;
extern void (*hknpStaticCompoundShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpStaticCompoundShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpStaticCompoundShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpStaticCompoundShapeTypeInfo_m_size;
extern char str_hknpStaticCompoundShape[];
extern char str_hknpStaticCompoundShape_2[];
void* getVtablehknpStaticCompoundShape();
void finishLoadedObjecthknpStaticCompoundShape();
void cleanupLoadedObjecthknpStaticCompoundShape();

void init_hknpStaticCompoundShapeTypeInfo()
{
	void* pResult = getVtablehknpStaticCompoundShape();
	hknpStaticCompoundShapeTypeInfo = str_hknpStaticCompoundShape;
	hknpStaticCompoundShapeTypeInfo_m_scopedName = str_hknpStaticCompoundShape_2;
	hknpStaticCompoundShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpStaticCompoundShape;
	hknpStaticCompoundShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpStaticCompoundShape;
	hknpStaticCompoundShapeTypeInfo_m_vtable = pResult;
	hknpStaticCompoundShapeTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hknpStaticCompoundShapeTypeInfo
