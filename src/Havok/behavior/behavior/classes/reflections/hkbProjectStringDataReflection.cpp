// Functions of Havok/behavior/behavior/classes/reflections/hkbProjectStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x1418e2390
namespace ns_finishLoadedObjecthkbProjectStringData {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbProjectStringData_ctor(void* apThis);

void finishLoadedObjecthkbProjectStringData(void* apThis)
{
	if (apThis)
		hkbProjectStringData_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbProjectStringData

// @f4 0x1418e23b0
namespace ns_cleanupLoadedObjecthkbProjectStringData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbProjectStringData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbProjectStringData

// @f4 0x1418e23c0
namespace ns_getVtablehkbProjectStringData {
// src: REASONED 0x1418e23c0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaultProjectStringDataName()
{
    hkbProjectStringData data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace ns_getVtablehkbProjectStringData

// @f4 0x1418e2400
namespace ns_hkbProjectStringData_ctor {
// src: PC_PDB_2019 0x1418e2400 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

extern char hkbProjectStringData_vftable[];

void* hkStringPtr_ctor(void* self);
void* hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag);

class hkbProjectStringData
{
public:
    hkbProjectStringData(hkFinishLoadedObjectFlag);

    void* vtable00;
    uint8_t pad08[0x8];
    uint8_t m_animationFilenames[0x10];   // 10 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_behaviorFilenames[0x10];   // 20 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_characterFilenames[0x10];   // 30 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_eventNames[0x10];   // 40 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_animationPath[0x8];   // 50 hkStringPtr
    uint8_t m_behaviorPath[0x8];   // 58 hkStringPtr
    uint8_t m_characterPath[0x8];   // 60 hkStringPtr
    uint8_t m_scriptsPath[0x8];   // 68 hkStringPtr
    uint8_t m_fullPathToSource[0x8];   // 70 hkStringPtr
    uint8_t m_rootPath[0x8];   // 78 hkStringPtr
};

hkbProjectStringData::hkbProjectStringData(hkFinishLoadedObjectFlag flag)
{
    ((void**)this)[0] = (void*)hkbProjectStringData_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_animationPath, flag);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_behaviorPath, flag);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_characterPath, flag);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_scriptsPath, flag);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&m_fullPathToSource, flag);
    hkStringPtr_ctor(&m_rootPath);
}
}   // namespace ns_hkbProjectStringData_ctor

// @f4 0x1418e2670
namespace ns_hkbProjectStringData_operator_delete {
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

void hkbProjectStringData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbProjectStringData_operator_delete

// @f4 0x1418e26c0
namespace ns_hkbProjectStringData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void f0();
    virtual void f1();
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkbProjectStringData {
public:
    virtual ~hkbProjectStringData();
    uint16_t m_propertyBag;
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

// src: PC_PDB_2019 0x1418e26c0
void* hkbProjectStringData_scalar_deleting_dtor(hkbProjectStringData* self, unsigned int flags) {
    self->hkbProjectStringData::~hkbProjectStringData();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x80 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkbProjectStringData_scalar_deleting_dtor

// @f4 0x142ae2ea0
namespace ns_init_hkbProjectStringDataClass {
extern unsigned char hkbProjectStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbProjectStringDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbProjectStringDataClass()
{
    hkClass_ctor(hkbProjectStringDataClass, "hkbProjectStringData", hkReferencedObjectClass_2, 128, 0, 0, 0, 0, hkbProjectStringDataClass_Members, 10, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbProjectStringDataClass

// @f4 0x142ae2f10
namespace ns_init_hkbProjectStringDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbProjectStringData();
void finishLoadedObjecthkbProjectStringData();
void cleanupLoadedObjecthkbProjectStringData();

extern const char* hkbProjectStringDataTypeInfo;
extern const char* hkbProjectStringDataTypeInfo_m_scopedName;
extern void (*hkbProjectStringDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbProjectStringDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbProjectStringDataTypeInfo_m_vtable;
extern uint64_t hkbProjectStringDataTypeInfo_m_size;

void init_hkbProjectStringDataTypeInfo()
{
    void* parent = getVtablehkbProjectStringData();
    hkbProjectStringDataTypeInfo_m_size = 0x80;
    hkbProjectStringDataTypeInfo = "hkbProjectStringData";
    hkbProjectStringDataTypeInfo_m_scopedName = "!hkbProjectStringData";
    hkbProjectStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbProjectStringData;
    hkbProjectStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbProjectStringData;
    hkbProjectStringDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbProjectStringDataTypeInfo
