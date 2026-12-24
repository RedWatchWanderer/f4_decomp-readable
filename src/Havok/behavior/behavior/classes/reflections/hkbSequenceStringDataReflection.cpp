// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1419cceb0
namespace ns_finishLoadedObjecthkbSequenceStringData {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbSequenceStringData_vftable;

void finishLoadedObjecthkbSequenceStringData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSequenceStringData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSequenceStringData

// @f4 0x1419cced0
namespace ns_cleanupLoadedObjecthkbSequenceStringData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSequenceStringData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSequenceStringData

// @f4 0x1419ccee0
namespace ns_getVtablehkbSequenceStringData {
extern unsigned char hkbSequenceStringData_vftable[];

void* getVtablehkbSequenceStringData()
{
    return hkbSequenceStringData_vftable;
}
}   // namespace ns_getVtablehkbSequenceStringData

// @f4 0x1419ccef0
namespace ns_hkbSequenceStringData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbSequenceStringData_vftable[];

Object* hkbSequenceStringData_ctor(Object* apArg1)
{
    apArg1->m0 = hkbSequenceStringData_vftable;
    return apArg1;
}
}   // namespace ns_hkbSequenceStringData_ctor

// @f4 0x1419ccf00
namespace ns_hkbSequenceStringData_dtor {
// src: PC_PDB_2019 0x1419ccf00

class __declspec(novtable) hkbSequenceStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;      // +0x10
    hkArray<hkStringPtr> m_variableNames;   // +0x20
    virtual ~hkbSequenceStringData() throw();
};

hkbSequenceStringData::~hkbSequenceStringData() throw()
{
}
}   // namespace ns_hkbSequenceStringData_dtor

// @f4 0x1419cd010
namespace ns_hkbSequenceStringData_operator_delete {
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

void hkbSequenceStringData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbSequenceStringData_operator_delete

// @f4 0x1419cd060
namespace ns_hkbSequenceStringData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSequenceStringData_dtor(void* self);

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
    hkbSequenceStringData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSequenceStringData_scalar_deleting_dtor

// @f4 0x142ae6710
namespace ns_init_hkbSequenceStringDataClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbSequenceStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSequenceStringDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbSequenceStringDataClass()
{
    hkClass_ctor(hkbSequenceStringDataClass, "hkbSequenceStringData", hkReferencedObjectClass_2, 48,
                  0, 0, 0, 0, hkbSequenceStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbSequenceStringDataClass

// @f4 0x142ae6780
namespace ns_init_hkbSequenceStringDataTypeInfo {
extern const char* hkbSequenceStringDataTypeInfo;
extern const char* hkbSequenceStringDataTypeInfo_m_scopedName;
extern void* hkbSequenceStringDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSequenceStringDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSequenceStringDataTypeInfo_m_vtable;
extern unsigned __int64 hkbSequenceStringDataTypeInfo_m_size;
void* getVtablehkbSequenceStringData();
void finishLoadedObjecthkbSequenceStringData(void* apObject);
void cleanupLoadedObjecthkbSequenceStringData(void* apObject);

void init_hkbSequenceStringDataTypeInfo()
{
	void* pType = getVtablehkbSequenceStringData();
	hkbSequenceStringDataTypeInfo = "hkbSequenceStringData";
	hkbSequenceStringDataTypeInfo_m_scopedName = "!hkbSequenceStringData";
	hkbSequenceStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSequenceStringData;
	hkbSequenceStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSequenceStringData;
	hkbSequenceStringDataTypeInfo_m_vtable = pType;
	hkbSequenceStringDataTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbSequenceStringDataTypeInfo
