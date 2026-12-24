// Functions of Havok/physics/physics/classes/reflections/hknpShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adfca0
namespace ns_init_hknpShape_Members {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint64_t hknpShapeFlagsEnumEnum;
extern uint64_t hknpShape_Members_0_m_enum;
extern uint64_t hknpCollisionDispatchTypeEnumEnum;
extern uint64_t hknpShape_Members_2_m_enum;

void init_hknpShape_Members()
{
    hknpShape_Members_0_m_enum = hknpShapeFlagsEnumEnum;
    hknpShape_Members_2_m_enum = hknpCollisionDispatchTypeEnumEnum;
}
}   // namespace ns_init_hknpShape_Members

// @f4 0x142adfcc0
namespace ns_init_hknpShapeClass {
extern unsigned char hknpShapeEnums[];
extern unsigned char hknpShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeClass()
{
    hkClass_ctor(hknpShapeClass, "hknpShape", hkReferencedObjectClass_2, 48, 0, 0, hknpShapeEnums, 3, hknpShape_Members, 6, 0, 0, 0, 2);
}
}   // namespace ns_init_hknpShapeClass

// @f4 0x142adfd30
namespace ns_init_hknpShapeMassPropertiesClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpShapeMassPropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpShapeMassPropertiesClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpShapeMassPropertiesClass()
{
    hkClass_ctor(hknpShapeMassPropertiesClass, "hknpShapeMassProperties", hkReferencedObjectClass_2, 48,
                  0, 0, 0, 0, hknpShapeMassPropertiesClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpShapeMassPropertiesClass

// @f4 0x142adfda0
namespace ns_init_hknpShapeMassPropertiesTypeInfo {
struct TypeRecord
{
    const char* name;
    const char* otherName;
    const void* first;
    const void* second;
    void* parent;
    size_t size;
};

extern TypeRecord hknpShapeMassPropertiesTypeInfo;
extern char string_1380;
extern char string_1381;
extern char finishLoadedObjecthknpShapeMassProperties;
extern char cleanupLoadedObjecthknpShapeMassProperties;
extern void* getVtablehknpShapeMassProperties();

// Fills in a static type record at startup.
void init_hknpShapeMassPropertiesTypeInfo()
{
    void* parent = getVtablehknpShapeMassProperties();
    hknpShapeMassPropertiesTypeInfo.size = 0x30;
    hknpShapeMassPropertiesTypeInfo.name = &string_1380;
    hknpShapeMassPropertiesTypeInfo.otherName = &string_1381;
    hknpShapeMassPropertiesTypeInfo.first = &finishLoadedObjecthknpShapeMassProperties;
    hknpShapeMassPropertiesTypeInfo.second = &cleanupLoadedObjecthknpShapeMassProperties;
    hknpShapeMassPropertiesTypeInfo.parent = parent;
}
}   // namespace ns_init_hknpShapeMassPropertiesTypeInfo

// @f4 0x142adfe00
namespace ns_init_hknpShapeTypeInfo {
extern const char* hknpShapeTypeInfo;
extern const char* hknpShapeTypeInfo_m_scopedName;
extern void* hknpShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpShapeTypeInfo_m_size;
void* getVtablehknpShape();
void finishLoadedObjecthknpShape(void* apObject);
void cleanupLoadedObjecthknpShape(void* apObject);

void init_hknpShapeTypeInfo()
{
	void* pType = getVtablehknpShape();
	hknpShapeTypeInfo = "hknpShape";
	hknpShapeTypeInfo_m_scopedName = "!hknpShape";
	hknpShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpShape;
	hknpShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpShape;
	hknpShapeTypeInfo_m_vtable = pType;
	hknpShapeTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hknpShapeTypeInfo
