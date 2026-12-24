// Functions of Havok/physics/physics/classes/reflections/hknpPhysicsSceneDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <windows.h>
#include <cstdint>

// @f4 0x141e06e70
namespace ns_finishLoadedObjecthknpPhysicsSceneData {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpPhysicsSceneData_ctor(void* apThis);

void finishLoadedObjecthknpPhysicsSceneData(void* apThis)
{
	if (apThis)
		hknpPhysicsSceneData_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthknpPhysicsSceneData

// @f4 0x141e06e90
namespace ns_cleanupLoadedObjecthknpPhysicsSceneData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpPhysicsSceneData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpPhysicsSceneData

// @f4 0x141e06ea0
namespace ns_getVtablehknpPhysicsSceneData {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct Geometry
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hknpPhysicsSceneData_ctor(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehknpPhysicsSceneData()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry obj;
    hknpPhysicsSceneData_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehknpPhysicsSceneData

// @f4 0x141e06ec0
namespace ns_finishLoadedObjecthknpRefWorldCinfo {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hknpRefWorldCinfo_vftable[];

void finishLoadedObjecthknpRefWorldCinfo(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hknpRefWorldCinfo_vftable);
        hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthknpRefWorldCinfo

// @f4 0x141e06ef0
namespace ns_cleanupLoadedObjecthknpRefWorldCinfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpRefWorldCinfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpRefWorldCinfo

// @f4 0x141e06f00
namespace ns_getVtablehknpRefWorldCinfo {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    unsigned __int64 m_base[31];
};

extern "C" char hknpRefWorldCinfo_vftable;
extern "C" void hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x141e06f00
void* getVtablehknpRefWorldCinfo()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &hknpRefWorldCinfo_vftable;
    hknpWorldCinfo_ctor_hkFinishLoadedObjectFlag(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpRefWorldCinfo

// @f4 0x141e06f60
namespace ns_hknpRefWorldCinfo_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hknpWorldCinfo_dtor(void*);

void* hknpRefWorldCinfo_dtor(Object* apArg1)
{
    hknpWorldCinfo_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpRefWorldCinfo_dtor

// @f4 0x141e06fb0
namespace ns_hknpRefWorldCinfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpRefWorldCinfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpRefWorldCinfo_operator_delete

// @f4 0x141e07000
namespace ns_hknpRefWorldCinfo_scalar_deleting_dtor {
void hknpWorldCinfo_dtor(void* self);

extern char hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    void* vtable;
    char unk08[0x2];
    uint16_t unk0a;
};

struct TlsHolder
{
    char pad00[0x58];
    void* unk58;
};

struct TlsVtable
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

Object* hknpRefWorldCinfo_scalar_deleting_dtor(Object* self, int flags)
{
    hknpWorldCinfo_dtor((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = self->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsHolder* holder = (TlsHolder*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsVtable* vtbl = (TlsVtable*)holder->unk58;
        vtbl->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hknpRefWorldCinfo_scalar_deleting_dtor

// @f4 0x142b117f0
namespace ns_init_hknpPhysicsSceneDataClass {
extern unsigned char hknpPhysicsSceneData_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpPhysicsSceneDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpPhysicsSceneDataClass()
{
    hkClass_ctor(hknpPhysicsSceneDataClass, "hknpPhysicsSceneData", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hknpPhysicsSceneData_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpPhysicsSceneDataClass

// @f4 0x142b11860
namespace ns_init_hknpPhysicsSceneDataTypeInfo {
extern uint64_t hknpPhysicsSceneDataTypeInfo_m_size;
extern const char* hknpPhysicsSceneDataTypeInfo;
extern void* hknpPhysicsSceneDataTypeInfo_m_vtable;
extern const char* hknpPhysicsSceneDataTypeInfo_m_scopedName;
extern void (*hknpPhysicsSceneDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpPhysicsSceneDataTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpPhysicsSceneData();
void finishLoadedObjecthknpPhysicsSceneData();
void cleanupLoadedObjecthknpPhysicsSceneData();

// Fills a global class descriptor record.
void init_hknpPhysicsSceneDataTypeInfo()
{
    void* parent = getVtablehknpPhysicsSceneData();
    hknpPhysicsSceneDataTypeInfo_m_size = 0x28;
    hknpPhysicsSceneDataTypeInfo = "hknpPhysicsSceneData";
    hknpPhysicsSceneDataTypeInfo_m_scopedName = "!hknpPhysicsSceneData";
    hknpPhysicsSceneDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpPhysicsSceneData;
    hknpPhysicsSceneDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpPhysicsSceneData;
    hknpPhysicsSceneDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpPhysicsSceneDataTypeInfo

// @f4 0x142b118c0
namespace ns_init_hknpRefWorldCinfoClass {
extern unsigned char hknpRefWorldCinfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpRefWorldCinfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpRefWorldCinfoClass()
{
    hkClass_ctor(hknpRefWorldCinfoClass, "hknpRefWorldCinfo", hkReferencedObjectClass_2, 272, 0, 0, 0, 0, hknpRefWorldCinfoClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpRefWorldCinfoClass

// @f4 0x142b11930
namespace ns_init_hknpRefWorldCinfoTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hknpRefWorldCinfoTypeInfo;

void finishLoadedObjecthknpRefWorldCinfo(void* object, int finishing);
void cleanupLoadedObjecthknpRefWorldCinfo(void* object);
const void* getVtablehknpRefWorldCinfo();

void init_hknpRefWorldCinfoTypeInfo()
{
    const void* vtable = getVtablehknpRefWorldCinfo();
    hknpRefWorldCinfoTypeInfo.name = "hknpRefWorldCinfo";
    hknpRefWorldCinfoTypeInfo.scopedName = "!hknpRefWorldCinfo";
    hknpRefWorldCinfoTypeInfo.finishLoadedObject = finishLoadedObjecthknpRefWorldCinfo;
    hknpRefWorldCinfoTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpRefWorldCinfo;
    hknpRefWorldCinfoTypeInfo.vtable = vtable;
    hknpRefWorldCinfoTypeInfo.objectSize = 0x110;
}
}   // namespace ns_init_hknpRefWorldCinfoTypeInfo
