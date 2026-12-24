// Functions of gamebryo/corelibs/niparticle/NiPSysFieldMagnitudeCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c71ff0
namespace ns_NiPSysFieldMagnitudeCtlr_CreateClone {
// NiPSysFieldMagnitudeCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor_void(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysFieldMagnitudeCtlr_vftable;  // NiPSysFieldMagnitudeCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysFieldMagnitudeCtlr_CreateClone
{
	explicit ContextSave_NiPSysFieldMagnitudeCtlr_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysFieldMagnitudeCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysFieldMagnitudeCtlr_CreateClone(NiPSysFieldMagnitudeCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysFieldMagnitudeCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysFieldMagnitudeCtlr), 0, false);
	NiPSysFieldMagnitudeCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor_void(memory);
		clone = (NiPSysFieldMagnitudeCtlr*)memory;
		clone->vtbl = &NiPSysFieldMagnitudeCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_CreateClone

// @f4 0x141c720d0
namespace ns_NiPSysFieldMagnitudeCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysFieldMagnitudeCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_LoadBinary

// @f4 0x141c720e0
namespace ns_NiPSysFieldMagnitudeCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysFieldMagnitudeCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_LinkObject

// @f4 0x141c720f0
namespace ns_NiPSysFieldMagnitudeCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysFieldMagnitudeCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_RegisterStreamables

// @f4 0x141c72100
namespace ns_NiPSysFieldMagnitudeCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysFieldMagnitudeCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_SaveBinary

// @f4 0x141c72110
namespace ns_NiPSysFieldMagnitudeCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysFieldMagnitudeCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_IsEqual

// @f4 0x141c721d0
namespace ns_NiPSysFieldMagnitudeCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysFieldMagnitudeCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysFieldMagnitudeCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysFieldMagnitudeCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysFieldMagnitudeCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_ctor_char

// @f4 0x141c72200
namespace ns_NiPSysFieldMagnitudeCtlr_ctor_void {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysFieldMagnitudeCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_void(DispatchObject* self);

DispatchObject* NiPSysFieldMagnitudeCtlr_ctor_void(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_void(self);
    self->dispatch = NiPSysFieldMagnitudeCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_ctor_void

// @f4 0x141c72230
namespace ns_NiPSysFieldMagnitudeCtlr_InterpTargetIsCorrectType {
extern "C" extern const void* NiPSysFieldModifier_ms_RTTI[];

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

bool NiPSysFieldMagnitudeCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysFieldModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_InterpTargetIsCorrectType

// @f4 0x141c722d0
namespace ns_NiPSysFieldMagnitudeCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct Object
{
    void NiPSysFieldMagnitudeCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysFieldMagnitudeCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_GetTargetFloatValue

// @f4 0x141c722e0
namespace ns_NiPSysFieldMagnitudeCtlr_SetTargetFloatValue {
// NiPSysFieldMagnitudeCtlr_SetTargetFloatValue: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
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

    void NiPSysFieldMagnitudeCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysFieldMagnitudeCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_SetTargetFloatValue

// @f4 0x141c722f0
namespace ns_CreateNS_NiPSysFieldMagnitudeCtlr_Create {
void NiPSysFieldMagnitudeCtlr_CreateObject();

void CreateNS_NiPSysFieldMagnitudeCtlr_Create(void)
{
    NiPSysFieldMagnitudeCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysFieldMagnitudeCtlr_Create

// @f4 0x141c72300
namespace ns_NiPSysFieldMagnitudeCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysFieldMagnitudeCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_dtor

// @f4 0x141c72310
namespace ns_NiPSysFieldMagnitudeCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysFieldMagnitudeCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysFieldMagnitudeCtlr_scalar_deleting_dtor

// @f4 0x141c72380
namespace ns_NiPSysFieldMagnitudeCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysFieldMagnitudeCtlr_ms_RTTI;

class NiPSysFieldMagnitudeCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysFieldMagnitudeCtlr::GetRTTI() const
{
    return &NiPSysFieldMagnitudeCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysFieldMagnitudeCtlr_GetRTTI

// @f4 0x141c72390
namespace ns_NiPSysFieldModifier_SetMagnitude {
struct ObjectWithFloat38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  float value38;
};

void NiPSysFieldModifier_SetMagnitude(ObjectWithFloat38 *object, float value) {
  object->value38 = value;
}
}   // namespace ns_NiPSysFieldModifier_SetMagnitude

// @f4 0x142af3630
namespace ns_init_NiPSysFieldMagnitudeCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysFieldMagnitudeCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysFieldMagnitudeCtlr type by name.  src: STRING "NiPSysFieldMagnitudeCtlr"
void init_NiPSysFieldMagnitudeCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysFieldMagnitudeCtlr_ms_RTTI, "NiPSysFieldMagnitudeCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysFieldMagnitudeCtlr_ms_RTTI
