// Functions of Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e0a0e0
namespace ns_finishLoadedObjecthknpWorldSnapshot {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpWorldSnapshot_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpWorldSnapshot(void* apThis)
{
	if (apThis)
		hknpWorldSnapshot_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpWorldSnapshot

// @f4 0x141e0a100
namespace ns_cleanupLoadedObjecthknpWorldSnapshot {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpWorldSnapshot(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpWorldSnapshot

// @f4 0x141e0a110
namespace ns_getVtablehknpWorldSnapshot {
// src: PC_PDB_2019 0x141e0a110

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hknpWorldSnapshot
{
public:
    hknpWorldSnapshot(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
    void* m_unknown140;
    void* m_unknown148;
};

void* getVtablehknpWorldSnapshot()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hknpWorldSnapshot local(flag);
    return local.m_unknown00;
}
}   // namespace ns_getVtablehknpWorldSnapshot

// @f4 0x142b12eb0
namespace ns_init_hknpWorldSnapshotClass {
extern unsigned char hknpWorldSnapshot_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpWorldSnapshotClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpWorldSnapshotClass()
{
    hkClass_ctor(hknpWorldSnapshotClass, "hknpWorldSnapshot", hkReferencedObjectClass_2, 336, 0, 0, 0, 0, hknpWorldSnapshot_Members, 5, 0, 0, 0, 0);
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
