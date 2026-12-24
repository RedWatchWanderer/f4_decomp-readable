// Functions of Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5a60
namespace ns_init_hkbBlenderGeneratorChildInternalStateClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBlenderGeneratorChildInternalStateClass;
extern hkClassMember const hkbBlenderGenerator_ChildInternalStateClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBlenderGeneratorChildInternalState"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBlenderGeneratorChildInternalState()
{
    hkClass_ctor(&hkbBlenderGeneratorChildInternalStateClass, "hkbBlenderGeneratorChildInternalState", 0, 2, 0, 0,
                  0, 0, hkbBlenderGenerator_ChildInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBlenderGeneratorChildInternalStateClass

// @f4 0x142ae5ac0
namespace ns_init_hkbBlenderGeneratorClass {
extern unsigned char hkbBlenderGenerator_Members[];
extern unsigned char hkbBlenderGeneratorEnums[];
extern unsigned char hkbBlenderGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbBlenderGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlenderGeneratorClass()
{
    hkClass_ctor(hkbBlenderGeneratorClass, "hkbBlenderGenerator", hkbGeneratorClass, 224, 0, 0, hkbBlenderGeneratorEnums, 1, hkbBlenderGenerator_Members, 16, hkbBlenderGenerator_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbBlenderGeneratorClass

// @f4 0x142ae5b40
namespace ns_init_hkbBlenderGeneratorTypeInfo {
extern const char* hkbBlenderGeneratorTypeInfo;
extern const char* hkbBlenderGeneratorTypeInfo_m_scopedName;
extern void* hkbBlenderGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlenderGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlenderGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbBlenderGeneratorTypeInfo_m_size;
void* getVtablehkbBlenderGenerator_hkbBlenderGeneratorReflection();
void finishLoadedObjecthkbBlenderGenerator(void* apObject);
void cleanupLoadedObjecthkbBlenderGenerator(void* apObject);

void init_hkbBlenderGeneratorTypeInfo()
{
	void* pType = getVtablehkbBlenderGenerator_hkbBlenderGeneratorReflection();
	hkbBlenderGeneratorTypeInfo = "hkbBlenderGenerator";
	hkbBlenderGeneratorTypeInfo_m_scopedName = "!hkbBlenderGenerator";
	hkbBlenderGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlenderGenerator;
	hkbBlenderGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlenderGenerator;
	hkbBlenderGeneratorTypeInfo_m_vtable = pType;
	hkbBlenderGeneratorTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkbBlenderGeneratorTypeInfo
