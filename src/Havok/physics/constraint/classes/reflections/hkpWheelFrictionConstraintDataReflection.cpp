// Functions of Havok/physics/constraint/classes/reflections/hkpWheelFrictionConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df3350
namespace ns_hkpWheelFrictionConstraintData_Runtime_staticClass {
extern unsigned char hkpWheelFrictionConstraintDataRuntimeClass[];

void* hkpWheelFrictionConstraintData_Runtime_staticClass()
{
    return hkpWheelFrictionConstraintDataRuntimeClass;
}
}   // namespace ns_hkpWheelFrictionConstraintData_Runtime_staticClass

// @f4 0x141df3360
namespace ns_hkpWheelFrictionConstraintData_Atoms_staticClass {
extern unsigned char hkpWheelFrictionConstraintDataAtomsClass[];

void* hkpWheelFrictionConstraintData_Atoms_staticClass()
{
    return hkpWheelFrictionConstraintDataAtomsClass;
}
}   // namespace ns_hkpWheelFrictionConstraintData_Atoms_staticClass

// @f4 0x141df3370
namespace ns_hkpWheelFrictionConstraintData_staticClass {
extern unsigned char hkpWheelFrictionConstraintDataClass[];

void* hkpWheelFrictionConstraintData_staticClass()
{
    return hkpWheelFrictionConstraintDataClass;
}
}   // namespace ns_hkpWheelFrictionConstraintData_staticClass

// @f4 0x141df3380
namespace ns_cleanupLoadedObjecthkpWheelFrictionConstraintDataRuntime {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpWheelFrictionConstraintDataRuntime() {
}
}   // namespace ns_cleanupLoadedObjecthkpWheelFrictionConstraintDataRuntime

// @f4 0x141df3390
namespace ns_finishLoadedObjecthkpWheelFrictionConstraintDataAtoms {
void finishLoadedObjecthkpWheelFrictionConstraintDataAtoms(int64_t argument1,int argument2)
{
  if ((argument1 != 0) && (argument2 != 0)) {
    *(uint64_t *)(argument1 + 0xa4) = 0;
    *(uint64_t *)(argument1 + 0xac) = 0;
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpWheelFrictionConstraintDataAtoms

// @f4 0x141df33c0
namespace ns_cleanupLoadedObjecthkpWheelFrictionConstraintDataAtoms {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkpWheelFrictionConstraintDataAtoms() {
}
}   // namespace ns_cleanupLoadedObjecthkpWheelFrictionConstraintDataAtoms

// @f4 0x141df33d0
namespace ns_finishLoadedObjecthkpWheelFrictionConstraintData {
extern uint8_t hkpWheelFrictionConstraintData_vftable[];
extern void hkpConstraintData_ctor(void);

void finishLoadedObjecthkpWheelFrictionConstraintData(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    hkpConstraintData_ctor();
    *argument1 = reinterpret_cast<uint64_t>(hkpWheelFrictionConstraintData_vftable);
    if (argument2 != 0) {
      *(uint64_t *)((int64_t)argument1 + 0xc4) = 0;
      *(uint64_t *)((int64_t)argument1 + 0xcc) = 0;
    }
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkpWheelFrictionConstraintData

// @f4 0x141df3420
namespace ns_cleanupLoadedObjecthkpWheelFrictionConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpWheelFrictionConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpWheelFrictionConstraintData

// @f4 0x141df3430
namespace ns_getVtablehkpWheelFrictionConstraintData {
// src: PC_PDB_2019 0x141df3430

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

// A wheel constraint's data block, 0xd8 bytes.
class hkpWheelFrictionConstraintData : public hkpConstraintData
{
public:
    hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag flag) : hkpConstraintData(flag) {}

    virtual void Slot1();

private:
    uint8_t m_body[0xd0];
};

// src: PC_PDB_2019 0x141df3430
const void* getVtablehkpWheelFrictionConstraintData()
{
    hkpWheelFrictionConstraintData u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkpWheelFrictionConstraintData

// @f4 0x141df34a0
namespace ns_hkpWheelFrictionConstraintData_ctor {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkpConstraintData {
public:
    hkpConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpConstraintData();

    void* m_memSizeAndRefCount;
    void* m_userData;
    void* m_unknown18;
};

class hkpWheelFrictionConstraintData : public hkpConstraintData {
public:
    struct Atoms {
    float m_unknown00;
    float m_unknown04;
    float m_unknown08;
    float m_unknown0C;
    float m_unknown10;
    float m_unknown14;
    float m_unknown18;
    float m_unknown1C;
    float m_unknown20;
    float m_unknown24;
    float m_unknown28;
    float m_unknown2C;
    float m_unknown30;
    float m_unknown34;
    float m_unknown38;
    float m_unknown3C;
    float m_unknown40;
    float m_unknown44;
    float m_unknown48;
    float m_unknown4C;
    float m_unknown50;
    float m_unknown54;
    float m_unknown58;
    float m_unknown5C;
    float m_unknown60;
    float m_unknown64;
    float m_unknown68;
    float m_unknown6C;
    float m_unknown70;
    float m_unknown74;
    float m_unknown78;
    float m_unknown7C;
    float m_unknown80;
    float m_unknown84;
    float m_unknown88;
    float m_unknown8C;
    float m_unknown90;
    float m_unknown94;
    float m_unknown98;
    float m_unknown9C;
    float m_unknownA0;
        float m_frictionImpulse[2];
        float m_slipImpulse[2];
    };

    hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpWheelFrictionConstraintData();

    Atoms m_atoms;
};

// src: PC_PDB_2019 0x141df34a0
hkpWheelFrictionConstraintData::hkpWheelFrictionConstraintData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f) {
    if (f.m_finishing) {
        m_atoms.m_frictionImpulse[0] = 0.0f;
        m_atoms.m_frictionImpulse[1] = 0.0f;
        m_atoms.m_slipImpulse[0] = 0.0f;
        m_atoms.m_slipImpulse[1] = 0.0f;
    }
}
}   // namespace ns_hkpWheelFrictionConstraintData_ctor

// @f4 0x141df3510
namespace ns_hkpWheelFrictionConstraintData_operator_delete {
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

void hkpWheelFrictionConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpWheelFrictionConstraintData_operator_delete

// @f4 0x141df3560
namespace ns_hkpWheelFrictionConstraintData_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpWheelFrictionConstraintData_scalar_deleting_dtor

// @f4 0x142b09640
namespace ns_init_hkpWheelFrictionConstraintDataAtomsClass {
extern unsigned char hkpWheelFrictionConstraintData_AtomsClass_Members[];
extern unsigned char hkpWheelFrictionConstraintDataAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelFrictionConstraintDataAtomsClass()
{
    hkClass_ctor(hkpWheelFrictionConstraintDataAtomsClass, "hkpWheelFrictionConstraintDataAtoms", 0, 192, 0, 0, 0, 0, hkpWheelFrictionConstraintData_AtomsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpWheelFrictionConstraintDataAtomsClass

// @f4 0x142b096a0
namespace ns_init_hkpWheelFrictionConstraintDataClass {
extern unsigned char hkpWheelFrictionConstraintDataClass_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpWheelFrictionConstraintDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelFrictionConstraintDataClass()
{
    hkClass_ctor(hkpWheelFrictionConstraintDataClass, "hkpWheelFrictionConstraintData", hkpConstraintDataClass, 224, 0, 0, 0, 0, hkpWheelFrictionConstraintDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpWheelFrictionConstraintDataClass

// @f4 0x142b09710
namespace ns_init_hkpWheelFrictionConstraintDataRuntimeClass {
extern unsigned char hkpWheelFrictionConstraintDataRuntimeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkpWheelFrictionConstraintDataRuntimeClass()
{
    hkClass_ctor(hkpWheelFrictionConstraintDataRuntimeClass, "hkpWheelFrictionConstraintDataRuntime", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpWheelFrictionConstraintDataRuntimeClass

// @f4 0x142b09770
namespace ns_init_hkpWheelFrictionConstraintDataTypeInfo {
extern "C" {
extern uint64_t hkpWheelFrictionConstraintDataTypeInfo;
extern uint64_t hkpWheelFrictionConstraintDataTypeInfo_m_scopedName;
extern uint64_t hkpWheelFrictionConstraintDataTypeInfo_m_finishLoadedObjectFunction;
extern uint64_t hkpWheelFrictionConstraintDataTypeInfo_m_cleanupLoadedObjectFunction;
extern uint64_t hkpWheelFrictionConstraintDataTypeInfo_m_vtable;
extern uint64_t hkpWheelFrictionConstraintDataTypeInfo_m_size;
extern uint64_t cleanupLoadedObjecthkpWheelFrictionConstraintData;
extern uint64_t getVtablehkpWheelFrictionConstraintData();
extern void finishLoadedObjecthkpWheelFrictionConstraintData();
}

// Registers the hkpWheelFrictionConstraintData class-info record.
extern "C" void init_hkpWheelFrictionConstraintDataTypeInfo()
{
    uint64_t result = getVtablehkpWheelFrictionConstraintData();
    hkpWheelFrictionConstraintDataTypeInfo_m_size = 0xe0;
    hkpWheelFrictionConstraintDataTypeInfo = (uint64_t) "hkpWheelFrictionConstraintData";
    hkpWheelFrictionConstraintDataTypeInfo_m_scopedName = (uint64_t) "!hkpWheelFrictionConstraintData";
    hkpWheelFrictionConstraintDataTypeInfo_m_finishLoadedObjectFunction = (uint64_t) &finishLoadedObjecthkpWheelFrictionConstraintData;
    hkpWheelFrictionConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = (uint64_t) &cleanupLoadedObjecthkpWheelFrictionConstraintData;
    hkpWheelFrictionConstraintDataTypeInfo_m_vtable = result;
}
}   // namespace ns_init_hkpWheelFrictionConstraintDataTypeInfo
