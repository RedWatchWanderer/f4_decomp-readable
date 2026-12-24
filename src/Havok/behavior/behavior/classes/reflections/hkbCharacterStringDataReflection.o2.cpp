// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5290
namespace ns_init_hkbCharacterStringDataClass {
extern unsigned char hkbCharacterStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterStringDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterStringDataClass()
{
    hkClass_ctor(hkbCharacterStringDataClass, "hkbCharacterStringData", hkReferencedObjectClass_2, 224, 0, 0, 0, 0, hkbCharacterStringDataClass_Members, 16, 0, 0, 0, 9);
}
}   // namespace ns_init_hkbCharacterStringDataClass

// @f4 0x142ae5300
namespace ns_init_hkbCharacterStringDataFileNameMeshNamePairClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbCharacterStringDataFileNameMeshNamePairClass;
extern hkClassMember const hkbCharacterStringData_FileNameMeshNamePairClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbCharacterStringDataFileNameMeshNamePair"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbCharacterStringDataFileNameMeshNamePair()
{
    hkClass_ctor(&hkbCharacterStringDataFileNameMeshNamePairClass, "hkbCharacterStringDataFileNameMeshNamePair", 0, 0x10, 0, 0,
                  0, 0, hkbCharacterStringData_FileNameMeshNamePairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCharacterStringDataFileNameMeshNamePairClass

// @f4 0x142ae5360
namespace ns_init_hkbCharacterStringDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbCharacterStringData();
void finishLoadedObjecthkbCharacterStringData();
void cleanupLoadedObjecthkbCharacterStringData();

extern const char* hkbCharacterStringDataTypeInfo;
extern const char* hkbCharacterStringDataTypeInfo_m_scopedName;
extern void (*hkbCharacterStringDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCharacterStringDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCharacterStringDataTypeInfo_m_vtable;
extern uint64_t hkbCharacterStringDataTypeInfo_m_size;

void init_hkbCharacterStringDataTypeInfo()
{
    void* parent = getVtablehkbCharacterStringData();
    hkbCharacterStringDataTypeInfo_m_size = 0xe0;
    hkbCharacterStringDataTypeInfo = "hkbCharacterStringData";
    hkbCharacterStringDataTypeInfo_m_scopedName = "!hkbCharacterStringData";
    hkbCharacterStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterStringData;
    hkbCharacterStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterStringData;
    hkbCharacterStringDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbCharacterStringDataTypeInfo
