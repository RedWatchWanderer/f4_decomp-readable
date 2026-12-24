// Functions of Havok/common/scenedata/classes/reflections/hkxMeshReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141a68e60
namespace ns_finishLoadedObjecthkxMeshUserChannelInfo {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int finishing) : m_finishing(finishing) {}
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag f) throw();
    const char* m_stringAndFlag;
};

namespace hkxMesh {

class UserChannelInfo
{
public:
    UserChannelInfo(hkFinishLoadedObjectFlag f) throw() : m_name(f), m_className(f) {}
    virtual ~UserChannelInfo();

    uint64_t pad08[3];
    hkStringPtr m_name;         // 0x20
    hkStringPtr m_className;    // 0x28
};

}

// src: PC_PDB_2019 0x141a68e60
extern "C" void finishLoadedObjecthkxMeshUserChannelInfo(void* p, int finishing)
{
    if (p)
        new (p) hkxMesh::UserChannelInfo(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkxMeshUserChannelInfo

// @f4 0x141a68eb0
namespace ns_cleanupLoadedObjecthkxMeshUserChannelInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxMeshUserChannelInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxMeshUserChannelInfo

// @f4 0x141a68ec0
namespace ns_getVtablehkxMeshUserChannelInfo {
// addr: 0x141a68ec0
// src: reasoned

extern void* hkxMesh_UserChannelInfo_vftable;
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flags);

struct UserChannelInfo
{
    void* vtable;
    uint8_t pad[0x18];
    uint8_t s1[8];
    uint8_t s2[8];
};

void* getVtablehkxMeshUserChannelInfo()
{
    UserChannelInfo info;
    info.vtable = &hkxMesh_UserChannelInfo_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&info.s1, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&info.s2, 0);
    return info.vtable;
}
}   // namespace ns_getVtablehkxMeshUserChannelInfo

// @f4 0x141a68f00
namespace ns_finishLoadedObjecthkxMesh {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkxMesh_ctor(void* apThis);

void finishLoadedObjecthkxMesh(void* apThis)
{
	if (apThis)
		hkxMesh_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkxMesh

// @f4 0x141a68f20
namespace ns_cleanupLoadedObjecthkxMesh {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxMesh(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxMesh

// @f4 0x141a68f30
namespace ns_getVtablehkxMesh {
class hkFinishLoadedObjectFlag { public: int m_finishing; };

struct hkxMesh
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    hkxMesh(hkFinishLoadedObjectFlag);
};

void* getVtablehkxMesh()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkxMesh obj(flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkxMesh

// @f4 0x141a68ff0
namespace ns_hkArrayUtil_destruct_hkxAttributeGroup {
void hkxAttributeGroup_dtor(void* entry);

struct Entry {
    char unk00[0x18];
};

struct Table {
    Entry entries[1];
};

void hkArrayUtil_destruct_hkxAttributeGroup(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkxAttributeGroup_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkxAttributeGroup
