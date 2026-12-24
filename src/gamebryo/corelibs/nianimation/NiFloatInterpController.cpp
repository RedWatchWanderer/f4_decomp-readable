// Functions of gamebryo/corelibs/nianimation/NiFloatInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56410
namespace ns_NiFloatInterpController_CopyMembers {
void NiSingleInterpController_CopyMembers();

void NiFloatInterpController_CopyMembers(void)
{
    NiSingleInterpController_CopyMembers();
    return;
}
}   // namespace ns_NiFloatInterpController_CopyMembers

// @f4 0x141c56420
namespace ns_NiFloatInterpController_LoadBinary {
void NiSingleInterpController_LoadBinary();

void NiFloatInterpController_LoadBinary(void)
{
    NiSingleInterpController_LoadBinary();
    return;
}
}   // namespace ns_NiFloatInterpController_LoadBinary

// @f4 0x141c56430
namespace ns_NiFloatInterpController_LinkObject {
void NiSingleInterpController_LinkObject();

void NiFloatInterpController_LinkObject(void)
{
    NiSingleInterpController_LinkObject();
    return;
}
}   // namespace ns_NiFloatInterpController_LinkObject

// @f4 0x141c56440
namespace ns_NiFloatInterpController_RegisterStreamables {
void NiSingleInterpController_RegisterStreamables();

void NiFloatInterpController_RegisterStreamables(void)
{
    NiSingleInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_NiFloatInterpController_RegisterStreamables

// @f4 0x141c56450
namespace ns_NiFloatInterpController_SaveBinary {
void NiSingleInterpController_SaveBinary();

void NiFloatInterpController_SaveBinary(void)
{
    NiSingleInterpController_SaveBinary();
    return;
}
}   // namespace ns_NiFloatInterpController_SaveBinary

// @f4 0x141c56460
namespace ns_NiFloatInterpController_IsEqual {
void NiSingleInterpController_IsEqual();

void NiFloatInterpController_IsEqual(void)
{
    NiSingleInterpController_IsEqual();
    return;
}
}   // namespace ns_NiFloatInterpController_IsEqual

// @f4 0x141c56470
namespace ns_NiFloatInterpController_CreatePoseInterpolator {
class LightDimmerController {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void ReadIntensity(float* value);
};

class FloatInterpolator_NiFloatInterpolator_ctor_float {
public:
    explicit FloatInterpolator_NiFloatInterpolator_ctor_float(float value) throw();
    char data[0x30];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

FloatInterpolator_NiFloatInterpolator_ctor_float* NiFloatInterpController_CreatePoseInterpolator(LightDimmerController* controller)
{
    float intensity;
    controller->ReadIntensity(&intensity);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(FloatInterpolator_NiFloatInterpolator_ctor_float), 0, false);
    if (memory)
        return new (memory) FloatInterpolator_NiFloatInterpolator_ctor_float(intensity);

    return NULL;
}
}   // namespace ns_NiFloatInterpController_CreatePoseInterpolator

// @f4 0x141c56570
namespace ns_NiFloatInterpController_CreateBlendInterpolator {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendFloatInterpolator_ctor_bool_float_u_char(void* slot, uint8_t flag, float value, uint8_t extra);

void NiFloatInterpController_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendFloatInterpolator_ctor_bool_float_u_char(slot, flag, value, extra);
}
}   // namespace ns_NiFloatInterpController_CreateBlendInterpolator

// @f4 0x141c565e0
namespace ns_NiFloatInterpController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiFloatInterpController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiFloatInterpController_ctor();
};
// Base class constructor.
void NiSingleInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiFloatInterpController_ctor()
{
    NiSingleInterpController_ctor(this);
    vftable = NiFloatInterpController_vftable;
    return this;
}
}   // namespace ns_NiFloatInterpController_ctor

// @f4 0x141c56610
namespace ns_NiFloatInterpController_InterpolatorIsCorrectType {
// NiFloatInterpController_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object {
    uint64_t unk00;  // 00

    void NiFloatInterpController_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiFloatInterpController_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk2F();
}
}   // namespace ns_NiFloatInterpController_InterpolatorIsCorrectType

// @f4 0x141c56620
namespace ns_NiFloatInterpController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiFloatInterpControllerMemberRef {
public:
    virtual ~NiFloatInterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiFloatInterpController@@); the reference it holds at +0x48
struct NiFloatInterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiFloatInterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiFloatInterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpControllerDtorView* object, unsigned int flags)
{
    NiFloatInterpControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiFloatInterpController_scalar_deleting_dtor

// @f4 0x141c56690
namespace ns_NiFloatInterpController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiFloatInterpController_ms_RTTI;

class NiFloatInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpController::GetRTTI() const
{
    return &NiFloatInterpController_ms_RTTI;
}
}   // namespace ns_NiFloatInterpController_GetRTTI

// @f4 0x142af2350
namespace ns_init_NiFloatInterpController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatInterpController_ms_RTTI;
extern TypeInfo NiSingleInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpController type by name.  src: STRING "NiFloatInterpController"
void init_NiFloatInterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatInterpController_ms_RTTI, "NiFloatInterpController", &NiSingleInterpController_ms_RTTI);
}
}   // namespace ns_init_NiFloatInterpController_ms_RTTI
