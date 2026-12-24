// Functions of Havok/physics/physics/classes/reflections/hknpMotionPropertiesLibraryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e06d50
namespace ns_finishLoadedObjecthknpMotionPropertiesLibrary {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMotionPropertiesLibrary_ctor(void* apThis);

void finishLoadedObjecthknpMotionPropertiesLibrary(void* apThis)
{
	if (apThis)
		hknpMotionPropertiesLibrary_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthknpMotionPropertiesLibrary

// @f4 0x141e06d70
namespace ns_cleanupLoadedObjecthknpMotionPropertiesLibrary {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMotionPropertiesLibrary(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMotionPropertiesLibrary

// @f4 0x141e06d80
namespace ns_getVtablehknpMotionPropertiesLibrary {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpMotionPropertiesLibrary_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehknpMotionPropertiesLibrary()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hknpMotionPropertiesLibrary_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehknpMotionPropertiesLibrary

// @f4 0x142b11570
namespace ns_init_hknpMotionPropertiesLibraryClass {
extern unsigned char hknpMotionPropertiesLibrary_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpMotionPropertiesLibraryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMotionPropertiesLibraryClass()
{
    hkClass_ctor(hknpMotionPropertiesLibraryClass, "hknpMotionPropertiesLibrary", hkReferencedObjectClass_2, 64, 0, 0, 0, 0, hknpMotionPropertiesLibrary_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMotionPropertiesLibraryClass

// @f4 0x142b115e0
namespace ns_init_hknpMotionPropertiesLibraryTypeInfo {
extern const char* hknpMotionPropertiesLibraryTypeInfo;
extern const char* hknpMotionPropertiesLibraryTypeInfo_m_scopedName;
extern void* hknpMotionPropertiesLibraryTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpMotionPropertiesLibraryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpMotionPropertiesLibraryTypeInfo_m_vtable;
extern unsigned __int64 hknpMotionPropertiesLibraryTypeInfo_m_size;
void* getVtablehknpMotionPropertiesLibrary();
void finishLoadedObjecthknpMotionPropertiesLibrary(void* apObject);
void cleanupLoadedObjecthknpMotionPropertiesLibrary(void* apObject);

void init_hknpMotionPropertiesLibraryTypeInfo()
{
	void* pType = getVtablehknpMotionPropertiesLibrary();
	hknpMotionPropertiesLibraryTypeInfo = "hknpMotionPropertiesLibrary";
	hknpMotionPropertiesLibraryTypeInfo_m_scopedName = "!hknpMotionPropertiesLibrary";
	hknpMotionPropertiesLibraryTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMotionPropertiesLibrary;
	hknpMotionPropertiesLibraryTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMotionPropertiesLibrary;
	hknpMotionPropertiesLibraryTypeInfo_m_vtable = pType;
	hknpMotionPropertiesLibraryTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpMotionPropertiesLibraryTypeInfo
