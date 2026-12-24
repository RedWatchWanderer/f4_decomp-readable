// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c709e0
namespace ns_NiPSysEmitterInitialRadiusCtlr_CreateClone {
// NiPSysEmitterInitialRadiusCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor_void(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterInitialRadiusCtlr_vftable;  // NiPSysEmitterInitialRadiusCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysEmitterInitialRadiusCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterInitialRadiusCtlr_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysEmitterInitialRadiusCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterInitialRadiusCtlr_CreateClone(NiPSysEmitterInitialRadiusCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysEmitterInitialRadiusCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterInitialRadiusCtlr), 0, false);
	NiPSysEmitterInitialRadiusCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor_void(memory);
		clone = (NiPSysEmitterInitialRadiusCtlr*)memory;
		clone->vtbl = &NiPSysEmitterInitialRadiusCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_CreateClone

// @f4 0x141c70ac0
namespace ns_NiPSysEmitterInitialRadiusCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterInitialRadiusCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_LoadBinary

// @f4 0x141c70ad0
namespace ns_NiPSysEmitterInitialRadiusCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterInitialRadiusCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_LinkObject

// @f4 0x141c70ae0
namespace ns_NiPSysEmitterInitialRadiusCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterInitialRadiusCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_RegisterStreamables

// @f4 0x141c70af0
namespace ns_NiPSysEmitterInitialRadiusCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterInitialRadiusCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_SaveBinary

// @f4 0x141c70b00
namespace ns_NiPSysEmitterInitialRadiusCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterInitialRadiusCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_IsEqual

// @f4 0x141c70bc0
namespace ns_NiPSysEmitterInitialRadiusCtlr_ctor_char {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysEmitterInitialRadiusCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysEmitterInitialRadiusCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysEmitterInitialRadiusCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_ctor_char

// @f4 0x141c70bf0
namespace ns_NiPSysEmitterInitialRadiusCtlr_ctor_void {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysEmitterInitialRadiusCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_void(DispatchObject* self);

DispatchObject* NiPSysEmitterInitialRadiusCtlr_ctor_void(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_void(self);
    self->dispatch = NiPSysEmitterInitialRadiusCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_ctor_void

// @f4 0x141c70c20
namespace ns_NiPSysEmitterInitialRadiusCtlr_InterpTargetIsCorrectType {
extern "C" extern const void* NiPSysEmitter_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysEmitterInitialRadiusCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysEmitter_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_InterpTargetIsCorrectType

// @f4 0x141c70cc0
namespace ns_NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x5C];
    uint32_t value; // 0x5C
};

struct Object
{
    void NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_GetTargetFloatValue

// @f4 0x141c70cd0
namespace ns_NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue {
// NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue: sets the float at +0x5C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint32_t unk58;  // 58
    float    value;  // 5C
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_SetTargetFloatValue

// @f4 0x141c70ce0
namespace ns_CreateNS_NiPSysEmitterInitialRadiusCtlr_Create {
void NiPSysEmitterInitialRadiusCtlr_CreateObject();

void CreateNS_NiPSysEmitterInitialRadiusCtlr_Create(void)
{
    NiPSysEmitterInitialRadiusCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysEmitterInitialRadiusCtlr_Create

// @f4 0x141c70cf0
namespace ns_NiPSysEmitterInitialRadiusCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterInitialRadiusCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_dtor

// @f4 0x141c70d00
namespace ns_NiPSysEmitterInitialRadiusCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterInitialRadiusCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifierCtlr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_scalar_deleting_dtor

// @f4 0x141c70d70
namespace ns_NiPSysEmitterInitialRadiusCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterInitialRadiusCtlr_ms_RTTI;

class NiPSysEmitterInitialRadiusCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterInitialRadiusCtlr::GetRTTI() const
{
    return &NiPSysEmitterInitialRadiusCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterInitialRadiusCtlr_GetRTTI

// @f4 0x141c70d80
namespace ns_NiPSysEmitter_SetInitialRadius {
// movss dword ptr [rcx + 0x5c], xmm1. // src: reasoned name

void NiPSysEmitter_SetInitialRadius(void* self, float a1)
{
    *(float*)((char*)self + 0x5c) = a1;
}
}   // namespace ns_NiPSysEmitter_SetInitialRadius

// @f4 0x142af3390
namespace ns_init_NiPSysEmitterInitialRadiusCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterInitialRadiusCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterInitialRadiusCtlr type by name.  src: STRING "NiPSysEmitterInitialRadiusCtlr"
void init_NiPSysEmitterInitialRadiusCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterInitialRadiusCtlr_ms_RTTI, "NiPSysEmitterInitialRadiusCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysEmitterInitialRadiusCtlr_ms_RTTI
