// Functions of Havok/physics/constraint/classes/reflections/hkpCogWheelConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1c30
namespace ns_finishLoadedObjecthkpCogWheelConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpCogWheelConstraintDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpCogWheelConstraintDataAtoms

// @f4 0x141df1c40
namespace ns_cleanupLoadedObjecthkpCogWheelConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpCogWheelConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpCogWheelConstraintDataAtoms

// @f4 0x141df1c50
namespace ns_finishLoadedObjecthkpCogWheelConstraintData {
extern uint8_t hkpCogWheelConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpCogWheelConstraintData(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpCogWheelConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpCogWheelConstraintData

// @f4 0x141df1c80
namespace ns_cleanupLoadedObjecthkpCogWheelConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpCogWheelConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpCogWheelConstraintData

// @f4 0x141df1c90
namespace ns_getVtablehkpCogWheelConstraintData {
// src: PC_PDB_2019 0x141df1c90

// The flag a Havok object is built with when it is created from loaded data.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

// The constraint data base; its constructor is external.
class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Slot0();
};

// A cog-wheel constraint's data block, 0xb8 bytes.
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
    hkpCogWheelConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df1c90
const void* getVtablehkpCogWheelConstraintData()
{
    hkpCogWheelConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpCogWheelConstraintData

// @f4 0x141df1ce0
namespace ns_hkpCogWheelConstraintData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpCogWheelConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpCogWheelConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpCogWheelConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpCogWheelConstraintData_ctor

// @f4 0x141df1d40
namespace ns_hkpCogWheelConstraintData_operator_delete {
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

void hkpCogWheelConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpCogWheelConstraintData_operator_delete

// @f4 0x141df1d90
namespace ns_hkpCogWheelConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpCogWheelConstraintData_scalar_deleting_dtor

// @f4 0x142b07ed0
namespace ns_init_hkpCogWheelConstraintDataAtomsClass {
extern unsigned char hkpCogWheelConstraintData_AtomsClass_Members[];
extern unsigned char hkpCogWheelConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpCogWheelConstraintDataAtomsClass()
{
    hkClass_ctor(hkpCogWheelConstraintDataAtomsClass, "hkpCogWheelConstraintDataAtoms", 0, 160, 0, 0, 0, 0, hkpCogWheelConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpCogWheelConstraintDataAtomsClass

// @f4 0x142b07f30
namespace ns_init_hkpCogWheelConstraintDataClass {
extern unsigned char hkpCogWheelConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpCogWheelConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpCogWheelConstraintDataClass()
{
    hkClass_ctor(hkpCogWheelConstraintDataClass, "hkpCogWheelConstraintData", hkpConstraintDataClass, 192, 0, 0, 0, 0, hkpCogWheelConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpCogWheelConstraintDataClass

// @f4 0x142b07fa0
namespace ns_init_hkpCogWheelConstraintDataTypeInfo {
extern const void* hkpCogWheelConstraintDataTypeInfo;
extern const void* hkpCogWheelConstraintDataTypeInfo_m_scopedName;
extern void (*hkpCogWheelConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpCogWheelConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpCogWheelConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpCogWheelConstraintDataTypeInfo_m_size;
extern char str_hkpCogWheelConstraintData[];
extern char str_hkpCogWheelConstraintData_2[];
void* getVtablehkpCogWheelConstraintData();
void finishLoadedObjecthkpCogWheelConstraintData();
void cleanupLoadedObjecthkpCogWheelConstraintData();

void init_hkpCogWheelConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpCogWheelConstraintData();
	hkpCogWheelConstraintDataTypeInfo = str_hkpCogWheelConstraintData;
	hkpCogWheelConstraintDataTypeInfo_m_scopedName = str_hkpCogWheelConstraintData_2;
	hkpCogWheelConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpCogWheelConstraintData;
	hkpCogWheelConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpCogWheelConstraintData;
	hkpCogWheelConstraintDataTypeInfo_m_vtable = pResult;
	hkpCogWheelConstraintDataTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hkpCogWheelConstraintDataTypeInfo
