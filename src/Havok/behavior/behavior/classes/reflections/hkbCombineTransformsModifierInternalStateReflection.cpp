// Functions of Havok/behavior/behavior/classes/reflections/hkbCombineTransformsModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0d50
namespace ns_finishLoadedObjecthkbCombineTransformsModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbCombineTransformsModifierInternalState_vftable;

void finishLoadedObjecthkbCombineTransformsModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCombineTransformsModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCombineTransformsModifierInternalState

// @f4 0x141de0d70
namespace ns_cleanupLoadedObjecthkbCombineTransformsModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCombineTransformsModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCombineTransformsModifierInternalState

// @f4 0x141de0d80
namespace ns_getVtablehkbCombineTransformsModifierInternalState {
extern unsigned char hkbCombineTransformsModifierInternalState_vftable[];

void* getVtablehkbCombineTransformsModifierInternalState()
{
    return hkbCombineTransformsModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbCombineTransformsModifierInternalState

// @f4 0x141de0d90
namespace ns_hkbCombineTransformsModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCombineTransformsModifierInternalState_vftable[];

Object* hkbCombineTransformsModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbCombineTransformsModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbCombineTransformsModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de0da0
namespace ns_hkbCombineTransformsModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbCombineTransformsModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCombineTransformsModifierInternalState_dtor

// @f4 0x141de0db0
namespace ns_hkbCombineTransformsModifierInternalState_operator_new_u_int64_void {
// src: PC_PDB_2019 0x141de0db0  static void* hkbCombineTransformsModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbCombineTransformsModifierInternalState_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbCombineTransformsModifierInternalState_operator_new_u_int64_void

// @f4 0x141de0dc0
namespace ns_hkbCombineTransformsModifierInternalState_operator_delete {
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

void hkbCombineTransformsModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCombineTransformsModifierInternalState_operator_delete

// @f4 0x141de0e10
namespace ns_hkbCombineTransformsModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCombineTransformsModifierInternalState_scalar_deleting_dtor

// @f4 0x142afa6b0
namespace ns_init_hkbCombineTransformsModifierInternalStateClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbCombineTransformsModifierInternalStateClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbCombineTransformsModifierInternalStateClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkbCombineTransformsModifierInternalStateClass() {
    hkClass_ctor(&hkbCombineTransformsModifierInternalStateClass, "hkbCombineTransformsModifierInternalState",
        &hkReferencedObjectClass_2, 0x30, 0, 0, 0, 0, &hkbCombineTransformsModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCombineTransformsModifierInternalStateClass

// @f4 0x142afa720
namespace ns_init_hkbCombineTransformsModifierInternalStateTypeInfo {
extern const char* hkbCombineTransformsModifierInternalStateTypeInfo;
extern const char* hkbCombineTransformsModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbCombineTransformsModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCombineTransformsModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCombineTransformsModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbCombineTransformsModifierInternalStateTypeInfo_m_size;
void* getVtablehkbCombineTransformsModifierInternalState();
void finishLoadedObjecthkbCombineTransformsModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbCombineTransformsModifierInternalState(void* apObject);

void init_hkbCombineTransformsModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbCombineTransformsModifierInternalState();
	hkbCombineTransformsModifierInternalStateTypeInfo = "hkbCombineTransformsModifierInternalState";
	hkbCombineTransformsModifierInternalStateTypeInfo_m_scopedName = "!hkbCombineTransformsModifierInternalState";
	hkbCombineTransformsModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCombineTransformsModifierInternalState;
	hkbCombineTransformsModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCombineTransformsModifierInternalState;
	hkbCombineTransformsModifierInternalStateTypeInfo_m_vtable = pType;
	hkbCombineTransformsModifierInternalStateTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbCombineTransformsModifierInternalStateTypeInfo
