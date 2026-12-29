// Functions of gamebryo/corelibs/niparticle/NiPSysInitialRotAngleVarCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "fields/NiPSysRotationModifier.h"

// @f4 0x141c742f0
namespace ns_NiPSysInitialRotAngleVarCtlr_CreateClone {
// NiPSysInitialRotAngleVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysInitialRotAngleVarCtlr_vftable;  // NiPSysInitialRotAngleVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysInitialRotAngleVarCtlr_CreateClone
{
	explicit ContextSave_NiPSysInitialRotAngleVarCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysInitialRotAngleVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysInitialRotAngleVarCtlr_CreateClone(NiPSysInitialRotAngleVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysInitialRotAngleVarCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysInitialRotAngleVarCtlr), 0, false);
	NiPSysInitialRotAngleVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysInitialRotAngleVarCtlr*)memory;
		clone->vtbl = &NiPSysInitialRotAngleVarCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_CreateClone

// @f4 0x141c743d0
namespace ns_NiPSysInitialRotAngleVarCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotAngleVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_LoadBinary

// @f4 0x141c743e0
namespace ns_NiPSysInitialRotAngleVarCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotAngleVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_LinkObject

// @f4 0x141c743f0
namespace ns_NiPSysInitialRotAngleVarCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotAngleVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_RegisterStreamables

// @f4 0x141c74400
namespace ns_NiPSysInitialRotAngleVarCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotAngleVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_SaveBinary

// @f4 0x141c74410
namespace ns_NiPSysInitialRotAngleVarCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysInitialRotAngleVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_IsEqual

// @f4 0x141c744d0
namespace ns_NiPSysInitialRotAngleVarCtlr_ctor_char {
extern const char NiPSysInitialRotAngleVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysInitialRotAngleVarCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysInitialRotAngleVarCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_ctor_char

// @f4 0x141c74500
namespace ns_NiPSysInitialRotAngleVarCtlr_ctor {
extern const char NiPSysInitialRotAngleVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysInitialRotAngleVarCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysInitialRotAngleVarCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_ctor

// @f4 0x141c74530
namespace ns_NiPSysInitialRotAngleVarCtlr_InterpTargetIsCorrectType {
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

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

bool NiPSysInitialRotAngleVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_InterpTargetIsCorrectType

// @f4 0x141c745d0
namespace ns_NiPSysInitialRotAngleVarCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x3C];
    uint32_t value; // 0x3C
};

struct Object
{
    void NiPSysInitialRotAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysInitialRotAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_GetTargetFloatValue

// @f4 0x141c745e0
namespace ns_NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue {
// NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue: sets the float at +0x3C of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint32_t unk38;  // 38
    float    value;  // 3C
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

    void NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_SetTargetFloatValue

// @f4 0x141c745f0
namespace ns_CreateNS_NiPSysInitialRotAngleVarCtlr_Create {
void NiPSysInitialRotAngleVarCtlr_CreateObject();

void CreateNS_NiPSysInitialRotAngleVarCtlr_Create(void)
{
    NiPSysInitialRotAngleVarCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysInitialRotAngleVarCtlr_Create

// @f4 0x141c74600
namespace ns_NiPSysInitialRotAngleVarCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotAngleVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_dtor

// @f4 0x141c74610
namespace ns_NiPSysInitialRotAngleVarCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotAngleVarCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_scalar_deleting_dtor

// @f4 0x141c74680
namespace ns_NiPSysInitialRotAngleVarCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysInitialRotAngleVarCtlr_ms_RTTI;

class NiPSysInitialRotAngleVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotAngleVarCtlr::GetRTTI() const
{
    return &NiPSysInitialRotAngleVarCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysInitialRotAngleVarCtlr_GetRTTI

// @f4 0x141c74690
namespace ns_NiPSysRotationModifier_SetInitialRotAngleVar {
// movss dword ptr [rcx + 0x3c], xmm1. // src: reasoned name

void NiPSysRotationModifier_SetInitialRotAngleVar(void* self, float fInitialRotAngleVar)
{
    ((fields::NiPSysRotationModifier *)self)->m_fInitialRotAngleVar = fInitialRotAngleVar;
}
}   // namespace ns_NiPSysRotationModifier_SetInitialRotAngleVar

// @f4 0x142af38d0
namespace ns_init_NiPSysInitialRotAngleVarCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotAngleVarCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotAngleVarCtlr type by name.  src: STRING "NiPSysInitialRotAngleVarCtlr"
void init_NiPSysInitialRotAngleVarCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotAngleVarCtlr_ms_RTTI, "NiPSysInitialRotAngleVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysInitialRotAngleVarCtlr_ms_RTTI
