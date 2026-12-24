// Functions of Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea140
namespace ns_finishLoadedObjecthkcdStaticAabbTree {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdStaticAabbTree_ctor(void* apThis);

void finishLoadedObjecthkcdStaticAabbTree(void* apThis)
{
	if (apThis)
		hkcdStaticAabbTree_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkcdStaticAabbTree

// @f4 0x141dea160
namespace ns_cleanupLoadedObjecthkcdStaticAabbTree {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdStaticAabbTree(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticAabbTree

// @f4 0x141dea170
namespace ns_getVtablehkcdStaticAabbTree {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdStaticAabbTree {
public:
    hkcdStaticAabbTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea170
void* getVtablehkcdStaticAabbTree()
{
    hkcdStaticAabbTree obj(hkFinishLoadedObjectFlag(0));
    return obj.m_vtable;
}
}   // namespace ns_getVtablehkcdStaticAabbTree

// @f4 0x142b020a0
namespace ns_init_hkcdStaticAabbTreeClass {
extern const char hkcdStaticAabbTree_Members[];
extern unsigned char hkcdStaticAabbTreeClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdStaticAabbTreeClass()
{
    hkClass_ctor(hkcdStaticAabbTreeClass, "hkcdStaticAabbTree", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkcdStaticAabbTree_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkcdStaticAabbTreeClass

// @f4 0x142b02110
namespace ns_init_hkcdStaticAabbTreeTypeInfo {
typedef void (*hkFinishLoadedObjectFunction)(void* object, int finishing);
typedef void (*hkCleanupLoadedObjectFunction)(void* object);

// Havok serialization type info.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;                           // 0x08
    hkFinishLoadedObjectFunction finishLoadedObject;  // 0x10
    hkCleanupLoadedObjectFunction cleanupLoadedObject; // 0x18
    const void* vtable;                               // 0x20
    size_t size;                                      // 0x28
};

extern hkTypeInfo hkcdStaticAabbTreeTypeInfo;

const void* getVtablehkcdStaticAabbTree_hkcdStaticAabbTreeReflection();
void finishLoadedObjecthkcdStaticAabbTree(void* object, int finishing);
void cleanupLoadedObjecthkcdStaticAabbTree(void* object);

// Dynamic initializer: fills in the type info for hkcdStaticAabbTree.
void init_hkcdStaticAabbTreeTypeInfo()
{
    const void* vtable = getVtablehkcdStaticAabbTree_hkcdStaticAabbTreeReflection();
    hkcdStaticAabbTreeTypeInfo.typeName = "hkcdStaticAabbTree";
    hkcdStaticAabbTreeTypeInfo.scopedName = "!hkcdStaticAabbTree";
    hkcdStaticAabbTreeTypeInfo.finishLoadedObject = finishLoadedObjecthkcdStaticAabbTree;
    hkcdStaticAabbTreeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkcdStaticAabbTree;
    hkcdStaticAabbTreeTypeInfo.vtable = vtable;
    hkcdStaticAabbTreeTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkcdStaticAabbTreeTypeInfo
