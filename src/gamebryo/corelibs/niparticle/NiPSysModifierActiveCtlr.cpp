// Functions of gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141c74e00
namespace ns_NiPSysModifierActiveCtlr_CreateClone {
// NiPSysModifierActiveCtlr::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierBoolCtlr_ctor_void(void* self);
void NiPSysModifierBoolCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysModifierActiveCtlr_vftable;  // NiPSysModifierActiveCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysModifierActiveCtlr_CreateClone
{
	explicit ContextSave_NiPSysModifierActiveCtlr_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysModifierActiveCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysModifierActiveCtlr_CreateClone(NiPSysModifierActiveCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysModifierActiveCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysModifierActiveCtlr), 0, false);
	NiPSysModifierActiveCtlr* clone;
	if (memory) {
		NiPSysModifierBoolCtlr_ctor_void(memory);
		clone = (NiPSysModifierActiveCtlr*)memory;
		clone->vtbl = &NiPSysModifierActiveCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierBoolCtlr_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysModifierActiveCtlr_CreateClone

// @f4 0x141c74ee0
namespace ns_NiPSysModifierActiveCtlr_LoadBinary {
void NiPSysModifierBoolCtlr_LoadBinary();

void NiPSysModifierActiveCtlr_LoadBinary(void)
{
    NiPSysModifierBoolCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysModifierActiveCtlr_LoadBinary

// @f4 0x141c74ef0
namespace ns_NiPSysModifierActiveCtlr_LinkObject {
void NiPSysModifierBoolCtlr_LinkObject();

void NiPSysModifierActiveCtlr_LinkObject(void)
{
    NiPSysModifierBoolCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysModifierActiveCtlr_LinkObject

// @f4 0x141c74f00
namespace ns_NiPSysModifierActiveCtlr_RegisterStreamables {
void NiPSysModifierBoolCtlr_RegisterStreamables();

void NiPSysModifierActiveCtlr_RegisterStreamables(void)
{
    NiPSysModifierBoolCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysModifierActiveCtlr_RegisterStreamables

// @f4 0x141c74f10
namespace ns_NiPSysModifierActiveCtlr_SaveBinary {
// src: PC_PDB_2019 0x141c74f10
class NiStream;

class NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream);
};

class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr
{
public:
    virtual void SaveBinary(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c74f10
void NiPSysModifierActiveCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}
}   // namespace ns_NiPSysModifierActiveCtlr_SaveBinary

// @f4 0x141c74f20
namespace ns_NiPSysModifierActiveCtlr_IsEqual {
void NiPSysModifierBoolCtlr_IsEqual();

void NiPSysModifierActiveCtlr_IsEqual(void)
{
    NiPSysModifierBoolCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysModifierActiveCtlr_IsEqual

// @f4 0x141c74fe0
namespace ns_NiPSysModifierActiveCtlr_ctor_char {
// Particle-system controller that switches a modifier on and off.  src: RTTI
class NiPSysModifierActiveCtlr {
public:
    NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr_ctor_char();

    const void* const* vtable;
};

extern const void* NiPSysModifierActiveCtlr_vftable[];

// NiPSysModifierBoolCtlr constructor.
void NiPSysModifierBoolCtlr_ctor_char(NiPSysModifierActiveCtlr* controller);

// Constructor: builds the bool-controller base, then installs this class's vtable.
NiPSysModifierActiveCtlr* NiPSysModifierActiveCtlr::NiPSysModifierActiveCtlr_ctor_char()
{
    NiPSysModifierBoolCtlr_ctor_char(this);
    vtable = NiPSysModifierActiveCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysModifierActiveCtlr_ctor_char

// @f4 0x141c75010
namespace ns_NiPSysModifierActiveCtlr_ctor_void {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysModifierActiveCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysModifierActiveCtlr_ctor_void();
};
// Base class constructor.
void NiPSysModifierBoolCtlr_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysModifierActiveCtlr_ctor_void()
{
    NiPSysModifierBoolCtlr_ctor_void(this);
    vftable = NiPSysModifierActiveCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysModifierActiveCtlr_ctor_void

// @f4 0x141c75040
namespace ns_NiPSysModifierActiveCtlr_InterpTargetIsCorrectType {
class BSFixedString;

// src: reasoned layout. A particle-system modifier: its name.
struct NiPSysModifier {
    void* unk00;
    void* unk08;
    const char* name;  // 10
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct ModifierListNode {
    ModifierListNode* next;     // 00
    ModifierListNode* previous; // 08
    NiPSysModifier* element;    // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline NiPSysModifier* const& GetNext(ModifierListNode*& position)
{
    NiPSysModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: modding community (NiParticleSystem: its modifier list at +0x170)
struct NiParticleSystem {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    ModifierListNode* modifiers;  // 170
};

// src: RTTI (.?AVNiPSysModifierActiveCtlr@@); fields from this function
class NiPSysModifierActiveCtlr {
public:
    virtual ~NiPSysModifierActiveCtlr();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    const char* modifierName;  // 50
};

bool NiPSysModifierCtlr_InterpTargetIsCorrectType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target);  // the base type check

// src: modding community (NiTimeController::TargetIsRequiredType, slot 63, here NiPSysModifierCtlr's) and RTTI. The
// target must pass the base check and hold a modifier with the controller's modifier name.
bool TargetIsRequiredType(NiPSysModifierActiveCtlr* controller, NiParticleSystem* target)
{
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(controller, target)) {
        return false;
    }
    ModifierListNode* node = target->modifiers;
    while (node) {
        NiPSysModifier* modifier = GetNext(node);
        if (modifier && modifier->name == controller->modifierName) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NiPSysModifierActiveCtlr_InterpTargetIsCorrectType

// @f4 0x141c750b0
namespace ns_NiPSysModifierActiveCtlr_GetTargetBoolValue {
// Whether the controlled modifier is active.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiPSysModifier); the field as the NIF format names it (src: nif.xml (NifTools), Active).
class NiPSysModifier : public NiObject
{
public:
    unsigned char unknown010[0x18];
    bool active;   // 028
};

// src: RTTI (NiPSysModifierCtlr; bases NiSingleInterpController, NiInterpController, NiTimeController); the modifier
// it controls (found by the modifier name the NIF format stores) is named in our own words.
class NiPSysModifierCtlr : public NiObject
{
public:
    unsigned char unknown010[0x48];
    NiPSysModifier* modifier;   // 058
};

// src: RTTI (NiPSysModifierActiveCtlr; base NiPSysModifierBoolCtlr)
class NiPSysModifierActiveCtlr : public NiPSysModifierCtlr
{
public:
    void GetTargetBoolValue(bool& value) const;
};

void NiPSysModifierActiveCtlr::GetTargetBoolValue(bool& value) const
{
    value = static_cast<NiPSysModifier*>(modifier)->active;
}
}   // namespace ns_NiPSysModifierActiveCtlr_GetTargetBoolValue

// @f4 0x141c750d0
namespace ns_NiPSysModifierActiveCtlr_SetTargetBoolValue {
// SetTargetBoolValue: NiPSysModifierActiveCtlr, virtual function slot 66.
class Modifier {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void SetActive(uint8_t active);

    char pad08[0x20];
    uint8_t active;     // 0x28
};

class NiPSysModifierActiveCtlr {
public:
    void SetTargetBoolValue(uint8_t value);

    char pad[0x58];
    Modifier* target;     // 0x58
};

void NiPSysModifierActiveCtlr::SetTargetBoolValue(uint8_t value)
{
    Modifier* t = target;
    if (t->active != value) {
        t->SetActive(value);
    }
}
}   // namespace ns_NiPSysModifierActiveCtlr_SetTargetBoolValue

// @f4 0x141c750f0
namespace ns_CreateNS_NiPSysModifierActiveCtlr_Create {
void NiPSysModifierActiveCtlr_CreateObject();

void CreateNS_NiPSysModifierActiveCtlr_Create(void)
{
    NiPSysModifierActiveCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysModifierActiveCtlr_Create

// @f4 0x141c75100
namespace ns_NiPSysModifierActiveCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysModifierActiveCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysModifierActiveCtlr_dtor

// @f4 0x141c75110
namespace ns_NiPSysModifierBoolCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysModifierBoolCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysModifierBoolCtlr_dtor

// @f4 0x141c75120
namespace ns_NiPSysModifierActiveCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysModifierActiveCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysModifierActiveCtlr_scalar_deleting_dtor

// @f4 0x141c75190
namespace ns_NiPSysModifierActiveCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysModifierActiveCtlr_ms_RTTI;

class NiPSysModifierActiveCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierActiveCtlr::GetRTTI() const
{
    return &NiPSysModifierActiveCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysModifierActiveCtlr_GetRTTI

// @f4 0x142af3a20
namespace ns_init_NiPSysModifierActiveCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierActiveCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierBoolCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierActiveCtlr type by name.  src: STRING "NiPSysModifierActiveCtlr"
void init_NiPSysModifierActiveCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierActiveCtlr_ms_RTTI, "NiPSysModifierActiveCtlr", &NiPSysModifierBoolCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysModifierActiveCtlr_ms_RTTI
