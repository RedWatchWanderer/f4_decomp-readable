// Functions of Havok/physics/physics/classes/reflections/hknpBodyQualityLibraryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03800
namespace ns_finishLoadedObjecthknpBodyQualityLibrary {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBodyQualityLibrary_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpBodyQualityLibrary(void* apThis)
{
	if (apThis)
		hknpBodyQualityLibrary_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpBodyQualityLibrary

// @f4 0x141e03820
namespace ns_cleanupLoadedObjecthknpBodyQualityLibrary {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBodyQualityLibrary(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBodyQualityLibrary

// @f4 0x141e03830
namespace ns_getVtablehknpBodyQualityLibrary {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x218];
};

void hknpBodyQualityLibrary_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBodyQualityLibrary()
{
    Result result;
    hknpBodyQualityLibrary_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpBodyQualityLibrary

// @f4 0x142b0f5c0
namespace ns_init_hknpBodyQualityLibraryClass {
extern unsigned char hknpBodyQualityLibrary_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpBodyQualityLibraryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBodyQualityLibraryClass()
{
    hkClass_ctor(hknpBodyQualityLibraryClass, "hknpBodyQualityLibrary", hkReferencedObjectClass_2, 544, 0, 0, 0, 0, hknpBodyQualityLibrary_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBodyQualityLibraryClass

// @f4 0x142b0f630
namespace ns_init_hknpBodyQualityLibraryTypeInfo {
extern "C" {
void* getVtablehknpBodyQualityLibrary();
extern const char* hknpBodyQualityLibraryTypeInfo;
extern const char* hknpBodyQualityLibraryTypeInfo_m_scopedName;
extern void* hknpBodyQualityLibraryTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpBodyQualityLibraryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpBodyQualityLibraryTypeInfo_m_vtable;
extern unsigned __int64 hknpBodyQualityLibraryTypeInfo_m_size;
extern char finishLoadedObjecthknpBodyQualityLibrary;
extern char cleanupLoadedObjecthknpBodyQualityLibrary;
}

// Registers the hknpBodyQualityLibrary singleton descriptor.
// src: STRING "hknpBodyQualityLibrary"
void RegisterHknpBodyQualityLibrary()
{
    void* quality = getVtablehknpBodyQualityLibrary();
    hknpBodyQualityLibraryTypeInfo = "hknpBodyQualityLibrary";
    hknpBodyQualityLibraryTypeInfo_m_size = 0x220;
    hknpBodyQualityLibraryTypeInfo_m_scopedName = "!hknpBodyQualityLibrary";
    hknpBodyQualityLibraryTypeInfo_m_finishLoadedObjectFunction = &finishLoadedObjecthknpBodyQualityLibrary;
    hknpBodyQualityLibraryTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthknpBodyQualityLibrary;
    hknpBodyQualityLibraryTypeInfo_m_vtable = quality;
}
}   // namespace ns_init_hknpBodyQualityLibraryTypeInfo
