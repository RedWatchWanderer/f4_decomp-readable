// Functions of Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae20c0
namespace ns_init_hknpDynamicCompoundShapeClass {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hknpDynamicCompoundShapeClass;
extern HkClass hknpCompoundShapeClass;
extern const HkClassMember hknpDynamicCompoundShape_Members;
extern const HkCustomAttributes hknpDynamicCompoundShape_Attributes;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent, int32_t objectSize,
                      const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hknpDynamicCompoundShapeClass()
{
    hkClass_ctor(&hknpDynamicCompoundShapeClass, "hknpDynamicCompoundShape", &hknpCompoundShapeClass, 0xd0,
                  0, 0, 0, 0, &hknpDynamicCompoundShape_Members, 1, 0, &hknpDynamicCompoundShape_Attributes, 0, 1);
}
}   // namespace ns_init_hknpDynamicCompoundShapeClass

// @f4 0x142ae2130
namespace ns_init_hknpDynamicCompoundShapeTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpDynamicCompoundShape_hknpDynamicCompoundShapeReflection();
void finishLoadedObjecthknpDynamicCompoundShape();
void cleanupLoadedObjecthknpDynamicCompoundShape();

extern const char* hknpDynamicCompoundShapeTypeInfo;
extern const char* hknpDynamicCompoundShapeTypeInfo_m_scopedName;
extern void (*hknpDynamicCompoundShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpDynamicCompoundShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpDynamicCompoundShapeTypeInfo_m_vtable;
extern uint64_t hknpDynamicCompoundShapeTypeInfo_m_size;

void init_hknpDynamicCompoundShapeTypeInfo()
{
    void* parent = getVtablehknpDynamicCompoundShape_hknpDynamicCompoundShapeReflection();
    hknpDynamicCompoundShapeTypeInfo_m_size = 0xd0;
    hknpDynamicCompoundShapeTypeInfo = "hknpDynamicCompoundShape";
    hknpDynamicCompoundShapeTypeInfo_m_scopedName = "!hknpDynamicCompoundShape";
    hknpDynamicCompoundShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDynamicCompoundShape;
    hknpDynamicCompoundShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDynamicCompoundShape;
    hknpDynamicCompoundShapeTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpDynamicCompoundShapeTypeInfo
