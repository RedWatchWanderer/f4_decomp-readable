// Functions of Havok/common/geometryutilities/classes/reflections/hkMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x141ac18e0
namespace ns_cleanupLoadedObjecthkMeshSection {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkMeshSection() {
}
}   // namespace ns_cleanupLoadedObjecthkMeshSection

// @f4 0x141ac18f0
namespace ns_finishLoadedObjecthkMeshSectionCinfo {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMeshSectionCinfo() {
}
}   // namespace ns_finishLoadedObjecthkMeshSectionCinfo

// @f4 0x141ac1900
namespace ns_cleanupLoadedObjecthkMeshSectionCinfo {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct HalfBuffer {
    uint32_t field00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* data;
    uint32_t field18;
    int32_t count;
};

void cleanupLoadedObjecthkMeshSectionCinfo(HalfBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkMeshSectionCinfo

// @f4 0x141ac19a0
namespace ns_hkMeshSectionCinfo_dtor {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkMeshBoneIndexMapping {
    short* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkMeshSectionCinfo {
    void* m_vertexBuffer;
    void* m_material;
    hkMeshBoneIndexMapping m_boneMatrixMap;
    ~hkMeshSectionCinfo();
};

// src: PC_PDB_2019 0x141ac19a0
hkMeshSectionCinfo::~hkMeshSectionCinfo()
{
    m_boneMatrixMap.m_size = 0;
    if ((m_boneMatrixMap.m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_boneMatrixMap.m_data, (m_boneMatrixMap.m_capacityAndFlags & 0x3FFFFFFF) * sizeof(short));
    }
    m_boneMatrixMap.m_data = 0;
    m_boneMatrixMap.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkMeshSectionCinfo_dtor

// @f4 0x141ac1a20
namespace ns_hkMeshSectionCinfo_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMeshSectionCinfo_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace ns_hkMeshSectionCinfo_operator_delete

// @f4 0x141ac1a60
namespace ns_hkMeshSectionCinfo_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsHolder {
    uint8_t unk00[0x58];
    void* unk58;
};

class TlsObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    uint32_t field18;
    int32_t count;
};

Object* hkMeshSectionCinfo_scalar_deleting_dtor(Object* buffer, int flags)
{
    int32_t count = buffer->count;
    buffer->field18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        TlsHolder* holder = static_cast<TlsHolder*>(TlsGetValue((*reinterpret_cast<DWORD*>(&hkMemoryRouter_s_memoryRouter))));
        TlsObject* object = static_cast<TlsObject*>(holder->unk58);
        object->unk10(buffer, 0x40);
    }

    return buffer;
}
}   // namespace ns_hkMeshSectionCinfo_scalar_deleting_dtor

// @f4 0x142aeaf40
namespace ns_init_hkMeshMaterialClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkMeshMaterialClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkMeshMaterialClass()
{
    hkClass_ctor(hkMeshMaterialClass, "hkMeshMaterial", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshMaterialClass

// @f4 0x142aeafa0
namespace ns_init_hkMeshSectionCinfoClass {
extern unsigned char hkMeshSectionCinfoClass_Members[];
extern unsigned char hkMeshSectionCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMeshSectionCinfoClass()
{
    hkClass_ctor(hkMeshSectionCinfoClass, "hkMeshSectionCinfo", 0, 64, 0, 0, 0, 0, hkMeshSectionCinfoClass_Members, 9, 0, 0, 0, 2);
}
}   // namespace ns_init_hkMeshSectionCinfoClass

// @f4 0x142aeb010
namespace ns_init_hkMeshSectionCinfoClass_Members {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t hkMeshSectionCinfoClass_Members_3_m_enum;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t hkMeshSectionCinfoClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkMeshSectionCinfoClass_Members() {
    hkMeshSectionCinfoClass_Members_3_m_enum = hkMeshSectionPrimitiveTypeEnum;
    hkMeshSectionCinfoClass_Members_5_m_enum = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace ns_init_hkMeshSectionCinfoClass_Members

// @f4 0x142aeb030
namespace ns_init_hkMeshSectionClass {
extern unsigned char hkMeshSectionEnums[];
extern unsigned char hkMeshSectionClass_Members[];
extern unsigned char hkMeshSectionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMeshSectionClass()
{
    hkClass_ctor(hkMeshSectionClass, "hkMeshSection", 0, 64, 0, 0, hkMeshSectionEnums, 2, hkMeshSectionClass_Members, 11, 0, 0, 0, 2);
}
}   // namespace ns_init_hkMeshSectionClass

// @f4 0x142aeb0a0
namespace ns_init_hkMeshSectionClass_Members {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t hkMeshSectionClass_Members_0_m_enum;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t hkMeshSectionClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkMeshSectionClass_Members() {
    hkMeshSectionClass_Members_0_m_enum = hkMeshSectionPrimitiveTypeEnum;
    hkMeshSectionClass_Members_5_m_enum = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace ns_init_hkMeshSectionClass_Members

// @f4 0x142aeb0c0
namespace ns_init_hkMeshShapeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkMeshShapeClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassEnum const hkMeshShapeEnums[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshShape"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshShape()
{
    hkClass_ctor(&hkMeshShapeClass, "hkMeshShape", &hkReferencedObjectClass_2, 0x10, 0, 0, hkMeshShapeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMeshShapeClass
