// Functions of Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1d40
namespace ns_init_hknpCompositeShapeClass {
extern unsigned char hknpCompositeShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpCompositeShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompositeShapeClass()
{
    hkClass_ctor(hknpCompositeShapeClass, "hknpCompositeShape", hknpShapeClass, 96, 0, 0, 0, 0, hknpCompositeShape_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCompositeShapeClass

// @f4 0x142ae1db0
namespace ns_init_hknpCompositeShapeTypeInfo {
typedef void (*Callback)();

extern const char* hknpCompositeShapeTypeInfo;
extern const char* hknpCompositeShapeTypeInfo_m_scopedName;
extern Callback hknpCompositeShapeTypeInfo_m_finishLoadedObjectFunction;
extern char* hknpCompositeShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCompositeShapeTypeInfo_m_vtable;
extern uint64_t hknpCompositeShapeTypeInfo_m_size;

extern char cleanupLoadedObjecthknpCompositeShape;
void* getVtablehknpCompositeShape_hknpCompositeShapeReflection();
void finishLoadedObjecthknpCompositeShape();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void init_hknpCompositeShapeTypeInfo() {
    void* parent = getVtablehknpCompositeShape_hknpCompositeShapeReflection();
    hknpCompositeShapeTypeInfo = "hknpCompositeShape";
    hknpCompositeShapeTypeInfo_m_scopedName = "!hknpCompositeShape";
    hknpCompositeShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompositeShape;
    hknpCompositeShapeTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthknpCompositeShape;
    hknpCompositeShapeTypeInfo_m_vtable = parent;
    hknpCompositeShapeTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hknpCompositeShapeTypeInfo
