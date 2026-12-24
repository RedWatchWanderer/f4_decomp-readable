// Functions of Havok/cloth/cloth/classes/reflections/hclConvexHeightFieldShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b0c3c0
namespace ns_init_hclConvexHeightFieldShapeClass {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hclConvexHeightFieldShapeClass;
extern hkClass hclShapeClass;
extern const hkClassMember hclConvexHeightFieldShape_Members[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hclConvexHeightFieldShape.
void init_hclConvexHeightFieldShapeClass()
{
    hkClass_ctor(&hclConvexHeightFieldShapeClass, "hclConvexHeightFieldShape", &hclShapeClass, 0xb0, 0, 0, 0, 0,
        hclConvexHeightFieldShape_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hclConvexHeightFieldShapeClass

// @f4 0x142b0c430
namespace ns_init_hclConvexHeightFieldShapeTypeInfo {
const void* getVtablehclConvexHeightFieldShape();
void finishLoadedObjecthclConvexHeightFieldShape(void* object, int32_t finishing);
void cleanupLoadedObjecthclConvexHeightFieldShape(void* object);

extern const char* hclConvexHeightFieldShapeTypeInfo;
extern const char* hclConvexHeightFieldShapeTypeInfo_m_scopedName;
extern void (*hclConvexHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction)(void*, int32_t);
extern void (*hclConvexHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction)(void*);
extern const void* hclConvexHeightFieldShapeTypeInfo_m_vtable;
extern size_t hclConvexHeightFieldShapeTypeInfo_m_size;

void init_hclConvexHeightFieldShapeTypeInfo()
{
    const void* vtable = getVtablehclConvexHeightFieldShape();
    hclConvexHeightFieldShapeTypeInfo = "hclConvexHeightFieldShape";
    hclConvexHeightFieldShapeTypeInfo_m_scopedName = "!hclConvexHeightFieldShape";
    hclConvexHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclConvexHeightFieldShape;
    hclConvexHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclConvexHeightFieldShape;
    hclConvexHeightFieldShapeTypeInfo_m_vtable = vtable;
    hclConvexHeightFieldShapeTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hclConvexHeightFieldShapeTypeInfo
