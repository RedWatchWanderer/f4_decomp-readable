// Functions of Havok/physics/constraint/classes/reflections/hkpRackAndPinionConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2db0
namespace ns_finishLoadedObjecthkpRackAndPinionConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkpRackAndPinionConstraintDataAtoms() {
}
}   // namespace ns_finishLoadedObjecthkpRackAndPinionConstraintDataAtoms

// @f4 0x141df2dc0
namespace ns_cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms

// @f4 0x141df2dd0
namespace ns_finishLoadedObjecthkpRackAndPinionConstraintData {
extern uint8_t hkpRackAndPinionConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpRackAndPinionConstraintData(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpRackAndPinionConstraintData_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpRackAndPinionConstraintData

// @f4 0x141df2e00
namespace ns_cleanupLoadedObjecthkpRackAndPinionConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpRackAndPinionConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpRackAndPinionConstraintData

// @f4 0x141df2e10
namespace ns_getVtablehkpRackAndPinionConstraintData {
// src: PC_PDB_2019 0x141df2e10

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
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    hkpRackAndPinionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xb0];
};

// src: PC_PDB_2019 0x141df2e10
const void* getVtablehkpRackAndPinionConstraintData()
{
    hkpRackAndPinionConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpRackAndPinionConstraintData

// @f4 0x141df2e60
namespace ns_hkpRackAndPinionConstraintData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpRackAndPinionConstraintData_vftable[];
void hkpConstraintData_ctor(void*);

void* hkpRackAndPinionConstraintData_ctor(Object* apArg1)
{
    hkpConstraintData_ctor(apArg1);
    apArg1->m0 = hkpRackAndPinionConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpRackAndPinionConstraintData_ctor

// @f4 0x141df2ec0
namespace ns_hkpRackAndPinionConstraintData_operator_delete {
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

void hkpRackAndPinionConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpRackAndPinionConstraintData_operator_delete

// @f4 0x141df2f10
namespace ns_hkpRackAndPinionConstraintData_scalar_deleting_dtor {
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
}   // namespace ns_hkpRackAndPinionConstraintData_scalar_deleting_dtor

// @f4 0x142b09130
namespace ns_init_hkpRackAndPinionConstraintDataAtomsClass {
extern unsigned char hkpRackAndPinionConstraintData_AtomsClass_Members[];
extern unsigned char hkpRackAndPinionConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRackAndPinionConstraintDataAtomsClass()
{
    hkClass_ctor(hkpRackAndPinionConstraintDataAtomsClass, "hkpRackAndPinionConstraintDataAtoms", 0, 160, 0, 0, 0, 0, hkpRackAndPinionConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpRackAndPinionConstraintDataAtomsClass

// @f4 0x142b09190
namespace ns_init_hkpRackAndPinionConstraintDataClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkpRackAndPinionConstraintDataClass;
extern const hkClass hkpConstraintDataClass;
extern const hkClassEnum hkpRackAndPinionConstraintDataEnums;
extern const hkClassMember hkpRackAndPinionConstraintDataClass_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClass* const* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkpRackAndPinionConstraintDataClass()
{
    hkClass_ctor(&hkpRackAndPinionConstraintDataClass, "hkpRackAndPinionConstraintData", &hkpConstraintDataClass,
                  0xc0, 0, 0, &hkpRackAndPinionConstraintDataEnums, 1, &hkpRackAndPinionConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpRackAndPinionConstraintDataClass

// @f4 0x142b09200
namespace ns_init_hkpRackAndPinionConstraintDataTypeInfo {
extern const void* hkpRackAndPinionConstraintDataTypeInfo;
extern const void* hkpRackAndPinionConstraintDataTypeInfo_m_scopedName;
extern void (*hkpRackAndPinionConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpRackAndPinionConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpRackAndPinionConstraintDataTypeInfo_m_vtable;
extern unsigned __int64 hkpRackAndPinionConstraintDataTypeInfo_m_size;
extern char str_hkpRackAndPinionConstraintData[];
extern char str_hkpRackAndPinionConstraintData_2[];
void* getVtablehkpRackAndPinionConstraintData();
void finishLoadedObjecthkpRackAndPinionConstraintData();
void cleanupLoadedObjecthkpRackAndPinionConstraintData();

void init_hkpRackAndPinionConstraintDataTypeInfo()
{
	void* pResult = getVtablehkpRackAndPinionConstraintData();
	hkpRackAndPinionConstraintDataTypeInfo = str_hkpRackAndPinionConstraintData;
	hkpRackAndPinionConstraintDataTypeInfo_m_scopedName = str_hkpRackAndPinionConstraintData_2;
	hkpRackAndPinionConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpRackAndPinionConstraintData;
	hkpRackAndPinionConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpRackAndPinionConstraintData;
	hkpRackAndPinionConstraintDataTypeInfo_m_vtable = pResult;
	hkpRackAndPinionConstraintDataTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hkpRackAndPinionConstraintDataTypeInfo
