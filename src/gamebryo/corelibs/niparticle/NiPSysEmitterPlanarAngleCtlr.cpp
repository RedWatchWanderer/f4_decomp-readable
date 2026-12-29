// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterPlanarAngleCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/NiPSysEmitter.h"

// @f4 0x141c71130
namespace ns_NiPSysEmitterPlanarAngleCtlr_CreateClone {
// NiPSysEmitterPlanarAngleCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysEmitterPlanarAngleCtlr_vftable;  // NiPSysEmitterPlanarAngleCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysEmitterPlanarAngleCtlr_CreateClone
{
	explicit ContextSave_NiPSysEmitterPlanarAngleCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysEmitterPlanarAngleCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysEmitterPlanarAngleCtlr_CreateClone(NiPSysEmitterPlanarAngleCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysEmitterPlanarAngleCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysEmitterPlanarAngleCtlr), 0, false);
	NiPSysEmitterPlanarAngleCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysEmitterPlanarAngleCtlr*)memory;
		clone->vtbl = &NiPSysEmitterPlanarAngleCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_CreateClone

// @f4 0x141c71210
namespace ns_NiPSysEmitterPlanarAngleCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysEmitterPlanarAngleCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_LoadBinary

// @f4 0x141c71220
namespace ns_NiPSysEmitterPlanarAngleCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysEmitterPlanarAngleCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_LinkObject

// @f4 0x141c71230
namespace ns_NiPSysEmitterPlanarAngleCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysEmitterPlanarAngleCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_RegisterStreamables

// @f4 0x141c71240
namespace ns_NiPSysEmitterPlanarAngleCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysEmitterPlanarAngleCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_SaveBinary

// @f4 0x141c71250
namespace ns_NiPSysEmitterPlanarAngleCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysEmitterPlanarAngleCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_IsEqual

// @f4 0x141c71310
namespace ns_NiPSysEmitterPlanarAngleCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysEmitterPlanarAngleCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterPlanarAngleCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterPlanarAngleCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysEmitterPlanarAngleCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_ctor_char

// @f4 0x141c71340
namespace ns_NiPSysEmitterPlanarAngleCtlr_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysEmitterPlanarAngleCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysEmitterPlanarAngleCtlr_ctor();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysEmitterPlanarAngleCtlr_ctor()
{
    NiPSysModifierFloatCtlr_ctor(this);
    vftable = NiPSysEmitterPlanarAngleCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_ctor

// @f4 0x141c71370
namespace ns_NiPSysEmitterPlanarAngleCtlr_InterpTargetIsCorrectType {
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

bool NiPSysEmitterPlanarAngleCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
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
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_InterpTargetIsCorrectType

// @f4 0x141c71410
namespace ns_NiPSysEmitterPlanarAngleCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x44];
    uint32_t value; // 0x44
};

struct Object
{
    void NiPSysEmitterPlanarAngleCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysEmitterPlanarAngleCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_GetTargetFloatValue

// @f4 0x141c71420
namespace ns_NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue {
// NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue: sets the float at +0x44 of the object held at +0x58.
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
    uint32_t unk40;  // 40
    float    value;  // 44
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

    void NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_SetTargetFloatValue

// @f4 0x141c71430
namespace ns_CreateNS_NiPSysEmitterPlanarAngleCtlr_Create {
void NiPSysEmitterPlanarAngleCtlr_CreateObject();

void CreateNS_NiPSysEmitterPlanarAngleCtlr_Create(void)
{
    NiPSysEmitterPlanarAngleCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysEmitterPlanarAngleCtlr_Create

// @f4 0x141c71440
namespace ns_NiPSysEmitterPlanarAngleCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysEmitterPlanarAngleCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_dtor

// @f4 0x141c71450
namespace ns_NiPSysEmitterPlanarAngleCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysEmitterPlanarAngleCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_scalar_deleting_dtor

// @f4 0x141c714c0
namespace ns_NiPSysEmitterPlanarAngleCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysEmitterPlanarAngleCtlr_ms_RTTI;

class NiPSysEmitterPlanarAngleCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitterPlanarAngleCtlr::GetRTTI() const
{
    return &NiPSysEmitterPlanarAngleCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysEmitterPlanarAngleCtlr_GetRTTI

// @f4 0x141c714d0
namespace ns_NiPSysEmitter_SetPlanarAngle {
// movss dword ptr [rcx + 0x44], xmm1. // src: reasoned name

void NiPSysEmitter_SetPlanarAngle(void* self, float fPlanarAngle)
{
    ((fields::NiPSysEmitter *)self)->m_fPlanarAngle = fPlanarAngle;
}
}   // namespace ns_NiPSysEmitter_SetPlanarAngle

// @f4 0x142af3470
namespace ns_init_NiPSysEmitterPlanarAngleCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysEmitterPlanarAngleCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysEmitterPlanarAngleCtlr type by name.  src: STRING "NiPSysEmitterPlanarAngleCtlr"
void init_NiPSysEmitterPlanarAngleCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysEmitterPlanarAngleCtlr_ms_RTTI, "NiPSysEmitterPlanarAngleCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysEmitterPlanarAngleCtlr_ms_RTTI
