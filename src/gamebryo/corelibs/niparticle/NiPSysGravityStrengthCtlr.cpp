// Functions of gamebryo/corelibs/niparticle/NiPSysGravityStrengthCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73510
namespace ns_NiPSysGravityStrengthCtlr_CreateClone {
// NiPSysGravityStrengthCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor_void(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysGravityStrengthCtlr_vftable;  // NiPSysGravityStrengthCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysGravityStrengthCtlr_CreateClone
{
	explicit ContextSave_NiPSysGravityStrengthCtlr_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysGravityStrengthCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysGravityStrengthCtlr_CreateClone(NiPSysGravityStrengthCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysGravityStrengthCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysGravityStrengthCtlr), 0, false);
	NiPSysGravityStrengthCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor_void(memory);
		clone = (NiPSysGravityStrengthCtlr*)memory;
		clone->vtbl = &NiPSysGravityStrengthCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_CreateClone

// @f4 0x141c735f0
namespace ns_NiPSysGravityStrengthCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysGravityStrengthCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_LoadBinary

// @f4 0x141c73600
namespace ns_NiPSysGravityStrengthCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysGravityStrengthCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_LinkObject

// @f4 0x141c73610
namespace ns_NiPSysGravityStrengthCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysGravityStrengthCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_RegisterStreamables

// @f4 0x141c73620
namespace ns_NiPSysGravityStrengthCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysGravityStrengthCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_SaveBinary

// @f4 0x141c73630
namespace ns_NiPSysGravityStrengthCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysGravityStrengthCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_IsEqual

// @f4 0x141c736f0
namespace ns_NiPSysGravityStrengthCtlr_ctor_char {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysGravityStrengthCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysGravityStrengthCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysGravityStrengthCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_ctor_char

// @f4 0x141c73720
namespace ns_NiPSysGravityStrengthCtlr_ctor_void {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysGravityStrengthCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysGravityStrengthCtlr_ctor_void();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysGravityStrengthCtlr_ctor_void()
{
    NiPSysModifierFloatCtlr_ctor_void(this);
    vftable = NiPSysGravityStrengthCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_ctor_void

// @f4 0x141c73750
namespace ns_NiPSysGravityStrengthCtlr_InterpTargetIsCorrectType {
extern "C" extern const void* NiPSysGravityModifier_ms_RTTI[];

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

bool NiPSysGravityStrengthCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysGravityModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_InterpTargetIsCorrectType

// @f4 0x141c737f0
namespace ns_NiPSysGravityStrengthCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object
{
    void NiPSysGravityStrengthCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysGravityStrengthCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_GetTargetFloatValue

// @f4 0x141c73800
namespace ns_NiPSysGravityStrengthCtlr_SetTargetFloatValue {
void NiPSysGravityStrengthCtlr_SetTargetFloatValue(void *object, float value) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 0x58);
  *reinterpret_cast<float *>(static_cast<char *>(nested) + 0x48) = value;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_SetTargetFloatValue

// @f4 0x141c73810
namespace ns_CreateNS_NiPSysGravityStrengthCtlr_Create {
void NiPSysGravityStrengthCtlr_CreateObject();

void CreateNS_NiPSysGravityStrengthCtlr_Create(void)
{
    NiPSysGravityStrengthCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysGravityStrengthCtlr_Create

// @f4 0x141c73820
namespace ns_NiPSysGravityStrengthCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysGravityStrengthCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_dtor

// @f4 0x141c73830
namespace ns_NiPSysGravityStrengthCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysGravityStrengthCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysGravityStrengthCtlr_scalar_deleting_dtor

// @f4 0x141c73890
namespace ns_NiPSysGravityStrengthCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysGravityStrengthCtlr_ms_RTTI;

class NiPSysGravityStrengthCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityStrengthCtlr::GetRTTI() const
{
    return &NiPSysGravityStrengthCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysGravityStrengthCtlr_GetRTTI

// @f4 0x141c738a0
namespace ns_NiPSysGravityModifier_GetStrength {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float NiPSysGravityModifier_GetStrength(Self* self)
{
    return self->value;
}
}   // namespace ns_NiPSysGravityModifier_GetStrength

// @f4 0x141c738b0
namespace ns_NiPSysGravityModifier_SetStrength {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
void NiPSysGravityModifier_SetStrength(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_NiPSysGravityModifier_SetStrength

// @f4 0x142af3780
namespace ns_init_NiPSysGravityStrengthCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysGravityStrengthCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysGravityStrengthCtlr type by name.  src: STRING "NiPSysGravityStrengthCtlr"
void init_NiPSysGravityStrengthCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysGravityStrengthCtlr_ms_RTTI, "NiPSysGravityStrengthCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysGravityStrengthCtlr_ms_RTTI
