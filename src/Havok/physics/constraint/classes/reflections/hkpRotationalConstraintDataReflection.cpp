// Functions of Havok/physics/constraint/classes/reflections/hkpRotationalConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df3150
namespace ns_finishLoadedObjecthkpRotationalConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRotationalConstraintDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpRotationalConstraintDataAtoms

// @f4 0x141df3160
namespace ns_cleanupLoadedObjecthkpRotationalConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRotationalConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpRotationalConstraintDataAtoms

// @f4 0x141df3170
namespace ns_finishLoadedObjecthkpRotationalConstraintData {
extern uint8_t hkpRotationalConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRotationalConstraintData(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpRotationalConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpRotationalConstraintData

// @f4 0x141df31a0
namespace ns_cleanupLoadedObjecthkpRotationalConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRotationalConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpRotationalConstraintData

// @f4 0x141df31b0
namespace ns_getVtablehkpRotationalConstraintData {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkpRotationalConstraintData : public hkpConstraintData
{
public:
    hkpRotationalConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    uint8_t m_pad[0x98];  // 0x08
};

void* getVtablehkpRotationalConstraintData()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkpRotationalConstraintData temp(flag);
    return *(void**)&temp;
}
}   // namespace ns_getVtablehkpRotationalConstraintData

// @f4 0x141df31f0
namespace ns_hkpRotationalConstraintData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpRotationalConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpRotationalConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpRotationalConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpRotationalConstraintData_ctor

// @f4 0x141df3250
namespace ns_hkpRotationalConstraintData_operator_delete {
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

void hkpRotationalConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpRotationalConstraintData_operator_delete

// @f4 0x141df32a0
namespace ns_hkpRotationalConstraintData_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpRotationalConstraintData_scalar_deleting_dtor

// @f4 0x142b09470
namespace ns_init_hkpRotationalConstraintDataAtomsClass {
extern unsigned char hkpRotationalConstraintData_AtomsClass_Members[];
extern unsigned char hkpRotationalConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRotationalConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRotationalConstraintDataAtomsClass, "hkpRotationalConstraintDataAtoms", 0, 128, 0, 0, 0, 0, hkpRotationalConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpRotationalConstraintDataAtomsClass

// @f4 0x142b094d0
namespace ns_init_hkpRotationalConstraintDataClass {
extern unsigned char hkpRotationalConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpRotationalConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRotationalConstraintDataClass()
{
    hkClass_ctor(hkpRotationalConstraintDataClass, "hkpRotationalConstraintData", hkpConstraintDataClass, 160, 0, 0, 0, 0, hkpRotationalConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpRotationalConstraintDataClass

// @f4 0x142b09540
namespace ns_init_hkpRotationalConstraintDataTypeInfo {
extern const void* hkpRotationalConstraintDataTypeInfo;
extern const void* hkpRotationalConstraintDataTypeInfo_m_scopedName;
extern void (*hkpRotationalConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpRotationalConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpRotationalConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpRotationalConstraintDataTypeInfo_m_size;
extern char str_hkpRotationalConstraintData[];
extern char str_hkpRotationalConstraintData_2[];
void* getVtablehkpRotationalConstraintData();
void finishLoadedObjecthkpRotationalConstraintData();
void cleanupLoadedObjecthkpRotationalConstraintData();

void init_hkpRotationalConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpRotationalConstraintData();
	hkpRotationalConstraintDataTypeInfo = str_hkpRotationalConstraintData;
	hkpRotationalConstraintDataTypeInfo_m_scopedName = str_hkpRotationalConstraintData_2;
	hkpRotationalConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpRotationalConstraintData;
	hkpRotationalConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpRotationalConstraintData;
	hkpRotationalConstraintDataTypeInfo_m_vtable = pResult;
	hkpRotationalConstraintDataTypeInfo_m_size = 0xa0;
}
}   // namespace ns_init_hkpRotationalConstraintDataTypeInfo
