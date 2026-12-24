// Functions of Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5910
namespace ns_init_hkbStateListenerClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbStateListenerClass;
extern const hkClass hkReferencedObjectClass_2;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStateListener"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStateListener()
{
    hkClass_ctor(&hkbStateListenerClass, "hkbStateListener", &hkReferencedObjectClass_2, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbStateListenerClass

// @f4 0x142ae5970
namespace ns_init_hkbStateListenerTypeInfo {
extern const void* hkbStateListenerTypeInfo;
extern const void* hkbStateListenerTypeInfo_m_scopedName;
extern void (*hkbStateListenerTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbStateListenerTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbStateListenerTypeInfo_m_vtable;
extern unsigned __int64 hkbStateListenerTypeInfo_m_size;
extern char string_1592[];
extern char string_1626[];
void* getVtablehkbStateListener();
void finishLoadedObjecthkbStateListener();
void cleanupLoadedObjecthkbStateListener();

void init_hkbStateListenerTypeInfo()
{
	void* pResult = getVtablehkbStateListener();
	hkbStateListenerTypeInfo = string_1592;
	hkbStateListenerTypeInfo_m_scopedName = string_1626;
	hkbStateListenerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStateListener;
	hkbStateListenerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStateListener;
	hkbStateListenerTypeInfo_m_vtable = pResult;
	hkbStateListenerTypeInfo_m_size = 0x10;
}
}   // namespace ns_init_hkbStateListenerTypeInfo
