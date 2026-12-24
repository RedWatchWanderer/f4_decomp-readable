// Functions of Havok/behavior/utilities/classes/reflections/hkbNullPhysicsInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04c20
namespace ns_init_hkbNullPhysicsInterfaceClass {
extern unsigned char hkbPhysicsInterfaceClass[];
extern unsigned char hkbNullPhysicsInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, uint32_t, int);

void init_hkbNullPhysicsInterfaceClass()
{
    hkClass_ctor(hkbNullPhysicsInterfaceClass, "hkbNullPhysicsInterface", hkbPhysicsInterfaceClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0);
}
}   // namespace ns_init_hkbNullPhysicsInterfaceClass

// @f4 0x142b04c80
namespace ns_init_hkbNullPhysicsInterfaceTypeInfo {
extern const char* hkbNullPhysicsInterfaceTypeInfo;
extern const char* hkbNullPhysicsInterfaceTypeInfo_m_scopedName;
extern void* hkbNullPhysicsInterfaceTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNullPhysicsInterfaceTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNullPhysicsInterfaceTypeInfo_m_vtable;
extern unsigned __int64 hkbNullPhysicsInterfaceTypeInfo_m_size;
void* getVtablehkbNullPhysicsInterface();
void finishLoadedObjecthkbNullPhysicsInterface(void* apObject);
void cleanupLoadedObjecthkbNullPhysicsInterface(void* apObject);

void init_hkbNullPhysicsInterfaceTypeInfo()
{
	void* pType = getVtablehkbNullPhysicsInterface();
	hkbNullPhysicsInterfaceTypeInfo = "hkbNullPhysicsInterface";
	hkbNullPhysicsInterfaceTypeInfo_m_scopedName = "!hkbNullPhysicsInterface";
	hkbNullPhysicsInterfaceTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNullPhysicsInterface;
	hkbNullPhysicsInterfaceTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNullPhysicsInterface;
	hkbNullPhysicsInterfaceTypeInfo_m_vtable = pType;
	hkbNullPhysicsInterfaceTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbNullPhysicsInterfaceTypeInfo
