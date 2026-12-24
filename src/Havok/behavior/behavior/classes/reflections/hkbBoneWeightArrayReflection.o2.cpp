// Functions of Havok/behavior/behavior/classes/reflections/hkbBoneWeightArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae92a0
namespace ns_init_hkbBoneWeightArrayClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBoneWeightArrayClass;
extern const hkClass hkbBindableClass;
extern hkClassMember const hkbBoneWeightArrayClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoneWeightArray"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoneWeightArray()
{
    hkClass_ctor(&hkbBoneWeightArrayClass, "hkbBoneWeightArray", &hkbBindableClass, 0x40, 0, 0,
                  0, 0, hkbBoneWeightArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBoneWeightArrayClass

// @f4 0x142ae9310
namespace ns_init_hkbBoneWeightArrayTypeInfo {
extern const char* hkbBoneWeightArrayTypeInfo;
extern const char* hkbBoneWeightArrayTypeInfo_m_scopedName;
extern void* hkbBoneWeightArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBoneWeightArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBoneWeightArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbBoneWeightArrayTypeInfo_m_size;
void* getVtablehkbBoneWeightArray();
void finishLoadedObjecthkbBoneWeightArray(void* apObject);
void cleanupLoadedObjecthkbBoneWeightArray(void* apObject);

void init_hkbBoneWeightArrayTypeInfo()
{
	void* pType = getVtablehkbBoneWeightArray();
	hkbBoneWeightArrayTypeInfo = "hkbBoneWeightArray";
	hkbBoneWeightArrayTypeInfo_m_scopedName = "!hkbBoneWeightArray";
	hkbBoneWeightArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBoneWeightArray;
	hkbBoneWeightArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBoneWeightArray;
	hkbBoneWeightArrayTypeInfo_m_vtable = pType;
	hkbBoneWeightArrayTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbBoneWeightArrayTypeInfo
