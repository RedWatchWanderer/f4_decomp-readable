// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterPlanarAngleVarCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c714e0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_CreateClone {
// NiPSysEmitterPlanarAngleVarCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor_void(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterPlanarAngleVarCtlr_vftable;  // NiPSysEmitterPlanarAngleVarCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysEmitterPlanarAngleVarCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterPlanarAngleVarCtlr_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysEmitterPlanarAngleVarCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterPlanarAngleVarCtlr_CreateClone(NiPSysEmitterPlanarAngleVarCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysEmitterPlanarAngleVarCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterPlanarAngleVarCtlr), 0, false);
	NiPSysEmitterPlanarAngleVarCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor_void(memory);
		clone = (NiPSysEmitterPlanarAngleVarCtlr*)memory;
		clone->vtbl = &NiPSysEmitterPlanarAngleVarCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_CreateClone

// @f4 0x141c715c0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterPlanarAngleVarCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_LoadBinary

// @f4 0x141c715d0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterPlanarAngleVarCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_LinkObject

// @f4 0x141c715e0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterPlanarAngleVarCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_RegisterStreamables

// @f4 0x141c715f0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterPlanarAngleVarCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_SaveBinary

// @f4 0x141c71600
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterPlanarAngleVarCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_IsEqual

// @f4 0x141c716c0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_ctor_char {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysEmitterPlanarAngleVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysEmitterPlanarAngleVarCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysEmitterPlanarAngleVarCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_ctor_char

// @f4 0x141c716f0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_ctor_void {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysEmitterPlanarAngleVarCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_void(DispatchObject* self);

DispatchObject* NiPSysEmitterPlanarAngleVarCtlr_ctor_void(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_void(self);
    self->dispatch = NiPSysEmitterPlanarAngleVarCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_ctor_void

// @f4 0x141c71720
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_InterpTargetIsCorrectType {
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

bool NiPSysEmitterPlanarAngleVarCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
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
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_InterpTargetIsCorrectType

// @f4 0x141c717c0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object
{
    void NiPSysEmitterPlanarAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysEmitterPlanarAngleVarCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_GetTargetFloatValue

// @f4 0x141c717d0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue {
// NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue: sets the float at +0x48 of the object held at +0x58.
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
    float    value;  // 48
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

    void NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_SetTargetFloatValue

// @f4 0x141c717e0
namespace ns_CreateNS_NiPSysEmitterPlanarAngleVarCtlr_Create {
// src: PC_PDB_2019 0x141c717e0
class NiPSysModifierFloatCtlr;
extern void NiPSysEmitterPlanarAngleVarCtlr_CreateObject(NiPSysModifierFloatCtlr* controller);

class __declspec(novtable) NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysModifierFloatCtlr() { NiPSysEmitterPlanarAngleVarCtlr_CreateObject(this); }
};

class __declspec(novtable) NiPSysEmitterPlanarAngleVarCtlr : public NiPSysModifierFloatCtlr
{
public:
    virtual ~NiPSysEmitterPlanarAngleVarCtlr();
};

// src: PC_PDB_2019 0x141c717e0
NiPSysEmitterPlanarAngleVarCtlr::~NiPSysEmitterPlanarAngleVarCtlr()
{
}
}   // namespace ns_CreateNS_NiPSysEmitterPlanarAngleVarCtlr_Create

// @f4 0x141c717f0
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterPlanarAngleVarCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_dtor

// @f4 0x141c71800
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterPlanarAngleVarCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_scalar_deleting_dtor

// @f4 0x141c71870
namespace ns_NiPSysEmitterPlanarAngleVarCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI;

class NiPSysEmitterPlanarAngleVarCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterPlanarAngleVarCtlr::GetRTTI() const
{
    return &NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterPlanarAngleVarCtlr_GetRTTI

// @f4 0x141c71880
namespace ns_NiPSysEmitter_SetPlanarAngleVar {
// movss dword ptr [rcx + 0x48], xmm1. // src: reasoned name

void NiPSysEmitter_SetPlanarAngleVar(void* self, float a1)
{
    *(float*)((char*)self + 0x48) = a1;
}
}   // namespace ns_NiPSysEmitter_SetPlanarAngleVar

// @f4 0x142af34e0
namespace ns_init_NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI {
// A type information block: the class name and the block of its base class.
struct NiRTTI
{
    const char* name;
    const NiRTTI* base;
};

extern NiRTTI NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI;   // this controller's block
extern NiRTTI NiPSysModifierFloatCtlr_ms_RTTI;   // the float controller block it derives from

NiRTTI* NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* base);

// Initialises the emitter controller's type information block.
NiRTTI* init_NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI()
{
    return NiRTTI_ctor(&NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI, "NiPSysEmitterPlanarAngleVarCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysEmitterPlanarAngleVarCtlr_ms_RTTI
