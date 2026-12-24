// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aeb120
namespace ns_init_hkMeshVertexBufferClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshVertexBufferClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassEnum const hkMeshVertexBufferEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshVertexBuffer"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshVertexBuffer()
{
    hkClass_ctor(&hkMeshVertexBufferClass, "hkMeshVertexBuffer", &hkReferencedObjectClass_2, 0x10, 0, 0,
                  hkMeshVertexBufferEnums, 2, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshVertexBufferClass

// @f4 0x142aeb180
namespace ns_init_hkVertexFormatClass {
extern unsigned char hkVertexFormatEnums[];
extern unsigned char hkVertexFormatClass_Members[];
extern unsigned char hkVertexFormatClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatClass()
{
    hkClass_ctor(hkVertexFormatClass, "hkVertexFormat", 0, 260, 0, 0, hkVertexFormatEnums, 4, hkVertexFormatClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVertexFormatClass

// @f4 0x142aeb1f0
namespace ns_init_hkVertexFormatElementClass {
extern unsigned char hkVertexFormat_ElementClass_Members[];
extern unsigned char hkVertexFormatElementClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatElementClass()
{
    hkClass_ctor(hkVertexFormatElementClass, "hkVertexFormatElement", 0, 8, 0, 0, 0, 0, hkVertexFormat_ElementClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkVertexFormatElementClass

// @f4 0x142aeb250
namespace ns_init_hkVertexFormat_ElementClass_Members {
extern void* hkVertexFormatComponentTypeEnum;
extern void* hkVertexFormatComponentUsageEnum;
extern void* hkVertexFormatHintFlagsEnum;
extern void* hkVertexFormat_ElementClass_Members_0_m_enum;
extern void* hkVertexFormat_ElementClass_Members_2_m_enum;
extern void* hkVertexFormat_ElementClass_Members_4_m_enum;

void init_hkVertexFormat_ElementClass_Members()
{
    hkVertexFormat_ElementClass_Members_0_m_enum = hkVertexFormatComponentTypeEnum;
    hkVertexFormat_ElementClass_Members_2_m_enum = hkVertexFormatComponentUsageEnum;
    hkVertexFormat_ElementClass_Members_4_m_enum = hkVertexFormatHintFlagsEnum;
}
}   // namespace ns_init_hkVertexFormat_ElementClass_Members
