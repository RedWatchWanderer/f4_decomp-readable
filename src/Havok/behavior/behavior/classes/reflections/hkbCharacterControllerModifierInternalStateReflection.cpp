// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0aa0
namespace ns_hkbCharacterControllerModifierInternalState_staticClass {
extern unsigned char hkbCharacterControllerModifierInternalStateClass[];

void* hkbCharacterControllerModifierInternalState_staticClass()
{
    return hkbCharacterControllerModifierInternalStateClass;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_staticClass

// @f4 0x141de0ab0
namespace ns_finishLoadedObjecthkbCharacterControllerModifierInternalState {
extern uint8_t hkbCharacterControllerModifierInternalState_vftable;

void finishLoadedObjecthkbCharacterControllerModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterControllerModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCharacterControllerModifierInternalState

// @f4 0x141de0ad0
namespace ns_cleanupLoadedObjecthkbCharacterControllerModifierInternalState {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterControllerModifierInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterControllerModifierInternalState

// @f4 0x141de0ae0
namespace ns_getVtablehkbCharacterControllerModifierInternalState {
extern unsigned char hkbCharacterControllerModifierInternalState_vftable[];

void* getVtablehkbCharacterControllerModifierInternalState()
{
    return hkbCharacterControllerModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbCharacterControllerModifierInternalState

// @f4 0x141de0af0
namespace ns_hkbCharacterControllerModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCharacterControllerModifierInternalState_vftable[];

Object* hkbCharacterControllerModifierInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbCharacterControllerModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de0b00
namespace ns_hkbCharacterControllerModifierInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbCharacterControllerModifierInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_dtor

// @f4 0x141de0b10
namespace ns_hkbCharacterControllerModifierInternalState_operator_new_u_int64_void {
// src: PC_PDB_2019 0x141de0b10  static void* hkbCharacterControllerModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifierInternalState_operator_new_u_int64_void(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_operator_new_u_int64_void

// @f4 0x141de0b20
namespace ns_hkbCharacterControllerModifierInternalState_operator_delete {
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

void hkbCharacterControllerModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_operator_delete

// @f4 0x141de0b70
namespace ns_hkbCharacterControllerModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbCharacterControllerModifierInternalState_scalar_deleting_dtor

// @f4 0x142afa370
namespace ns_init_hkbCharacterControllerModifierInternalStateClass {
struct hkClassMember;

// src: modding community (Havok hkClass)
struct hkClass_142afa370
{
    void hkClass_ctor(const char* className, const hkClass_142afa370* parent, int32_t objectSize, const void* interfaces,
                       int32_t numInterfaces, const void* enums, int32_t numEnums, const hkClassMember* members,
                       int32_t numMembers, const void* defaults, const void* attributes, uint32_t flags, int32_t version); // constructor

    uint8_t unk00[0x50];
};

extern hkClass_142afa370             hkbCharacterControllerModifierInternalStateClass;
extern const hkClass_142afa370       hkReferencedObjectClass_2; // the parent class
extern const hkClassMember hkbCharacterControllerModifierInternalStateClass_Members[3];

// Static initialiser: the class description of hkbCharacterControllerModifierInternalState.
void init_hkbCharacterControllerModifierInternalStateClass()
{
    hkbCharacterControllerModifierInternalStateClass.hkClass_ctor("hkbCharacterControllerModifierInternalState", &hkReferencedObjectClass_2, 0x30, NULL, 0, NULL, 0, hkbCharacterControllerModifierInternalStateClass_Members, 3, NULL, NULL, 0, 0);
}
}   // namespace ns_init_hkbCharacterControllerModifierInternalStateClass

// @f4 0x142afa3e0
namespace ns_init_hkbCharacterControllerModifierInternalStateTypeInfo {
extern const char* hkbCharacterControllerModifierInternalStateTypeInfo;
extern const char* hkbCharacterControllerModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbCharacterControllerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterControllerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterControllerModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterControllerModifierInternalStateTypeInfo_m_size;
void* getVtablehkbCharacterControllerModifierInternalState();
void finishLoadedObjecthkbCharacterControllerModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbCharacterControllerModifierInternalState(void* apObject);

void init_hkbCharacterControllerModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbCharacterControllerModifierInternalState();
	hkbCharacterControllerModifierInternalStateTypeInfo = "hkbCharacterControllerModifierInternalState";
	hkbCharacterControllerModifierInternalStateTypeInfo_m_scopedName = "!hkbCharacterControllerModifierInternalState";
	hkbCharacterControllerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterControllerModifierInternalState;
	hkbCharacterControllerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterControllerModifierInternalState;
	hkbCharacterControllerModifierInternalStateTypeInfo_m_vtable = pType;
	hkbCharacterControllerModifierInternalStateTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbCharacterControllerModifierInternalStateTypeInfo
