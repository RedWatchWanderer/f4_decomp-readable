// Functions of Havok/physics/constraint/classes/reflections/hkpLinearClearanceConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2470
namespace ns_finishLoadedObjecthkpLinearClearanceConstraintDataAtoms {
void hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkpLinearClearanceConstraintDataAtoms(void* object)
{
    if (object != 0)
        hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkpLinearClearanceConstraintDataAtoms

// @f4 0x141df2490
namespace ns_cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms

// @f4 0x141df24a0
namespace ns_finishLoadedObjecthkpLinearClearanceConstraintData {
extern uint8_t hkpLinearClearanceConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);
extern void hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(uint64_t, uint64_t);

void finishLoadedObjecthkpLinearClearanceConstraintData(uint64_t *argument1,uint32_t argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpLinearClearanceConstraintData_vftable);
    hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag((uint64_t)(argument1 + 4), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpLinearClearanceConstraintData

// @f4 0x141df24e0
namespace ns_cleanupLoadedObjecthkpLinearClearanceConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpLinearClearanceConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpLinearClearanceConstraintData

// @f4 0x141df2530
namespace ns_hkpLinearClearanceConstraintData_ctor_hkFinishLoadedObjectFlag {
// addr: 0x141de8820
// src: reasoned from disassembly of prismatic constraint data construction

struct Flag { int v; };

extern "C" {
void hkpConstraintData_ctor(void* self, Flag flag);
void hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(void* self, Flag flag);
extern char hkpLinearClearanceConstraintData_vftable[];
}

struct Obj {
    char base[0x20];
    char atoms[1];
};

Obj* hkpLinearClearanceConstraintData_ctor_hkFinishLoadedObjectFlag(Obj* self, Flag flag)
{
    hkpConstraintData_ctor(self, flag);
    *(void**)self = hkpLinearClearanceConstraintData_vftable;
    hkpLinearClearanceConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(self->atoms, flag);
    return self;
}
}   // namespace ns_hkpLinearClearanceConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df2590
namespace ns_hkpLinearClearanceConstraintData_operator_delete {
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

void hkpLinearClearanceConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpLinearClearanceConstraintData_operator_delete

// @f4 0x141df25e0
namespace ns_hkpLinearClearanceConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLinearClearanceConstraintData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkpLinearClearanceConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpLinearClearanceConstraintData_scalar_deleting_dtor

// @f4 0x142b08820
namespace ns_init_hkpLinearClearanceConstraintDataAtomsClass {
extern unsigned char hkpLinearClearanceConstraintDataAtomsEnums[];
extern unsigned char hkpLinearClearanceConstraintData_AtomsClass_Members[];
extern unsigned char hkpLinearClearanceConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinearClearanceConstraintDataAtomsClass()
{
    hkClass_ctor(hkpLinearClearanceConstraintDataAtomsClass, "hkpLinearClearanceConstraintDataAtoms", 0, 288, 0, 0, hkpLinearClearanceConstraintDataAtomsEnums, 1, hkpLinearClearanceConstraintData_AtomsClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLinearClearanceConstraintDataAtomsClass

// @f4 0x142b08890
namespace ns_init_hkpLinearClearanceConstraintDataClass {
struct HavokClass;
// The class, its parent class, enum and member tables.
extern HavokClass hkpLinearClearanceConstraintDataClass;
extern HavokClass hkpConstraintDataClass;
extern char hkpLinearClearanceConstraintDataEnums[];
extern char hkpLinearClearanceConstraintDataClass_Members[];
// hkClass constructor.
void hkClass_ctor(HavokClass* klass, const char* name, const HavokClass* parent, int32_t objectSize,
                   const void* interfaces, int32_t interfaceCount, const void* enums, int32_t enumCount,
                   const void* members, int32_t memberCount, const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

// src: string "hkpLinearClearanceConstraintData" - static initializer of its hkClass.
void init_hkpLinearClearanceConstraintDataClass()
{
    hkClass_ctor(&hkpLinearClearanceConstraintDataClass, "hkpLinearClearanceConstraintData", &hkpConstraintDataClass, 0x140, NULL, 0,
                  hkpLinearClearanceConstraintDataEnums, 1, hkpLinearClearanceConstraintDataClass_Members, 1, NULL, NULL, 0, 0);
}
}   // namespace ns_init_hkpLinearClearanceConstraintDataClass

// @f4 0x142b08900
namespace ns_init_hkpLinearClearanceConstraintDataTypeInfo {
extern const void* hkpLinearClearanceConstraintDataTypeInfo;
extern const void* hkpLinearClearanceConstraintDataTypeInfo_m_scopedName;
extern void (*hkpLinearClearanceConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpLinearClearanceConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpLinearClearanceConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpLinearClearanceConstraintDataTypeInfo_m_size;
extern char str_hkpLinearClearanceConstraintData[];
extern char str_hkpLinearClearanceConstraintData_2[];
void* getVtablehkpLinearClearanceConstraintData();
void finishLoadedObjecthkpLinearClearanceConstraintData();
void cleanupLoadedObjecthkpLinearClearanceConstraintData();

void init_hkpLinearClearanceConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpLinearClearanceConstraintData();
	hkpLinearClearanceConstraintDataTypeInfo = str_hkpLinearClearanceConstraintData;
	hkpLinearClearanceConstraintDataTypeInfo_m_scopedName = str_hkpLinearClearanceConstraintData_2;
	hkpLinearClearanceConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpLinearClearanceConstraintData;
	hkpLinearClearanceConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpLinearClearanceConstraintData;
	hkpLinearClearanceConstraintDataTypeInfo_m_vtable = pResult;
	hkpLinearClearanceConstraintDataTypeInfo_m_size = 0x140;
}
}   // namespace ns_init_hkpLinearClearanceConstraintDataTypeInfo
