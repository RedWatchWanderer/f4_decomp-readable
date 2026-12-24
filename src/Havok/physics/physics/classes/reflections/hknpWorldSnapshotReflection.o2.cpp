// Functions of Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b12eb0
namespace ns_init_hknpWorldSnapshotClass {
extern unsigned char hknpWorldSnapshot_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpWorldSnapshotClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpWorldSnapshotClass()
{
    hkClass_ctor(hknpWorldSnapshotClass_2, "hknpWorldSnapshot", hkReferencedObjectClass_2, 336, 0, 0, 0, 0, hknpWorldSnapshot_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpWorldSnapshotClass

// @f4 0x142b12f20
namespace ns_init_hknpWorldSnapshotTypeInfo {
// Run-time type record of a serialisable class: names, load hooks, vtable and size.
struct TypeRecord {
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int flag);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t size;
};

extern TypeRecord hknpWorldSnapshotTypeInfo;
const void* getVtablehknpWorldSnapshot();
void finishLoadedObjecthknpWorldSnapshot(void* object, int flag);
void cleanupLoadedObjecthknpWorldSnapshot(void* object);

// Registers the type record of hknpWorldSnapshot.
void init_hknpWorldSnapshotTypeInfo()
{
    const void* vtable = getVtablehknpWorldSnapshot();
    hknpWorldSnapshotTypeInfo.name = "hknpWorldSnapshot";
    hknpWorldSnapshotTypeInfo.scopedName = "!hknpWorldSnapshot";
    hknpWorldSnapshotTypeInfo.finishLoadedObject = finishLoadedObjecthknpWorldSnapshot;
    hknpWorldSnapshotTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpWorldSnapshot;
    hknpWorldSnapshotTypeInfo.vtable = vtable;
    hknpWorldSnapshotTypeInfo.size = 0x150;
}
}   // namespace ns_init_hknpWorldSnapshotTypeInfo
