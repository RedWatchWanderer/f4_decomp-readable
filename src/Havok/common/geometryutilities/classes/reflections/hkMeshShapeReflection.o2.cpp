// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aeaf40
namespace ns_init_hkMeshMaterialClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkMeshMaterialClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkMeshMaterialClass()
{
    hkClass_ctor(hkMeshMaterialClass, "hkMeshMaterial", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshMaterialClass

// @f4 0x142aeafa0
namespace ns_init_hkMeshSectionCinfoClass {
extern unsigned char hkMeshSectionCinfoClass_Members[];
extern unsigned char hkMeshSectionCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMeshSectionCinfoClass()
{
    hkClass_ctor(hkMeshSectionCinfoClass, "hkMeshSectionCinfo", 0, 64, 0, 0, 0, 0, hkMeshSectionCinfoClass_Members, 9, 0, 0, 0, 2);
}
}   // namespace ns_init_hkMeshSectionCinfoClass

// @f4 0x142aeb010
namespace ns_init_hkMeshSectionCinfoClass_Members {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t hkMeshSectionCinfoClass_Members_3_m_enum;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t hkMeshSectionCinfoClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkMeshSectionCinfoClass_Members() {
    hkMeshSectionCinfoClass_Members_3_m_enum = hkMeshSectionPrimitiveTypeEnum;
    hkMeshSectionCinfoClass_Members_5_m_enum = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace ns_init_hkMeshSectionCinfoClass_Members

// @f4 0x142aeb030
namespace ns_init_hkMeshSectionClass {
extern unsigned char hkMeshSectionEnums[];
extern unsigned char hkMeshSectionClass_Members[];
extern unsigned char hkMeshSectionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMeshSectionClass()
{
    hkClass_ctor(hkMeshSectionClass, "hkMeshSection", 0, 64, 0, 0, hkMeshSectionEnums, 2, hkMeshSectionClass_Members, 11, 0, 0, 0, 2);
}
}   // namespace ns_init_hkMeshSectionClass

// @f4 0x142aeb0a0
namespace ns_init_hkMeshSectionClass_Members {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t hkMeshSectionClass_Members_0_m_enum;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t hkMeshSectionClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkMeshSectionClass_Members() {
    hkMeshSectionClass_Members_0_m_enum = hkMeshSectionPrimitiveTypeEnum;
    hkMeshSectionClass_Members_5_m_enum = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace ns_init_hkMeshSectionClass_Members

// @f4 0x142aeb0c0
namespace ns_init_hkMeshShapeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshShapeClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassEnum const hkMeshShapeEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshShape"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshShape()
{
    hkClass_ctor(&hkMeshShapeClass, "hkMeshShape", &hkReferencedObjectClass_2, 0x10, 0, 0, hkMeshShapeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshShapeClass
