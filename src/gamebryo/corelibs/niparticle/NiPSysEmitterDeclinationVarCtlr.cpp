// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterDeclinationVarCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c70640
namespace ns_NiPSysEmitterDeclinationVarCtlr_CreateClone {
// NiPSysEmitterDeclinationVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor_void(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterDeclinationVarCtlr_vftable;  // NiPSysEmitterDeclinationVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysEmitterDeclinationVarCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterDeclinationVarCtlr_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysEmitterDeclinationVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterDeclinationVarCtlr_CreateClone(NiPSysEmitterDeclinationVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysEmitterDeclinationVarCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterDeclinationVarCtlr), 0, false);
	NiPSysEmitterDeclinationVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor_void(memory);
		clone = (NiPSysEmitterDeclinationVarCtlr*)memory;
		clone->vtbl = &NiPSysEmitterDeclinationVarCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_CreateClone

// @f4 0x141c70720
namespace ns_NiPSysEmitterDeclinationVarCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterDeclinationVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_LoadBinary

// @f4 0x141c70730
namespace ns_NiPSysEmitterDeclinationVarCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterDeclinationVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_LinkObject

// @f4 0x141c70740
namespace ns_NiPSysEmitterDeclinationVarCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterDeclinationVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_RegisterStreamables

// @f4 0x141c70750
namespace ns_NiPSysEmitterDeclinationVarCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterDeclinationVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_SaveBinary

// @f4 0x141c70760
namespace ns_NiPSysEmitterDeclinationVarCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterDeclinationVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_IsEqual

// @f4 0x141c70820
namespace ns_NiPSysEmitterDeclinationVarCtlr_ctor_char {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysEmitterDeclinationVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysEmitterDeclinationVarCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysEmitterDeclinationVarCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_ctor_char

// @f4 0x141c70850
namespace ns_NiPSysEmitterDeclinationVarCtlr_ctor_void {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysEmitterDeclinationVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_void(DispatchObject* self);

DispatchObject* NiPSysEmitterDeclinationVarCtlr_ctor_void(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_void(self);
    self->dispatch = NiPSysEmitterDeclinationVarCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_ctor_void

// @f4 0x141c70880
namespace ns_NiPSysEmitterDeclinationVarCtlr_InterpTargetIsCorrectType {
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

bool NiPSysEmitterDeclinationVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_InterpTargetIsCorrectType

// @f4 0x141c70920
namespace ns_NiPSysEmitterDeclinationVarCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

struct Object
{
    void NiPSysEmitterDeclinationVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysEmitterDeclinationVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_GetTargetFloatValue

// @f4 0x141c70930
namespace ns_NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue {
// NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue: sets the float at +0x40 of the object held at +0x58.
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
    float    value;  // 40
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

    void NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_SetTargetFloatValue

// @f4 0x141c70940
namespace ns_CreateNS_NiPSysEmitterDeclinationVarCtlr_Create {
void NiPSysEmitterDeclinationVarCtlr_CreateObject();

void CreateNS_NiPSysEmitterDeclinationVarCtlr_Create(void)
{
    NiPSysEmitterDeclinationVarCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysEmitterDeclinationVarCtlr_Create

// @f4 0x141c70950
namespace ns_NiPSysEmitterDeclinationVarCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterDeclinationVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_dtor

// @f4 0x141c70960
namespace ns_NiPSysEmitterDeclinationVarCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterDeclinationVarCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_scalar_deleting_dtor

// @f4 0x141c709c0
namespace ns_NiPSysEmitterDeclinationVarCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterDeclinationVarCtlr_ms_RTTI;

class NiPSysEmitterDeclinationVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterDeclinationVarCtlr::GetRTTI() const
{
    return &NiPSysEmitterDeclinationVarCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterDeclinationVarCtlr_GetRTTI

// @f4 0x141c709d0
namespace ns_NiPSysEmitter_SetDeclinationVar {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - float accessor at offset 0x40
void NiPSysEmitter_SetDeclinationVar(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_NiPSysEmitter_SetDeclinationVar

// @f4 0x142af3320
namespace ns_init_NiPSysEmitterDeclinationVarCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterDeclinationVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterDeclinationVarCtlr type by name.  src: STRING "NiPSysEmitterDeclinationVarCtlr"
void init_NiPSysEmitterDeclinationVarCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterDeclinationVarCtlr_ms_RTTI, "NiPSysEmitterDeclinationVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysEmitterDeclinationVarCtlr_ms_RTTI
