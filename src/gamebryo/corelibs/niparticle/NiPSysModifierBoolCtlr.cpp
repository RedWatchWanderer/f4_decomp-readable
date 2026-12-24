// Functions of gamebryo/corelibs/niparticle/NiPSysModifierBoolCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c80810
namespace ns_NiPSysModifierBoolCtlr_CopyMembers {
void NiPSysModifierCtlr_CopyMembers();

void NiPSysModifierBoolCtlr_CopyMembers(void)
{
    NiPSysModifierCtlr_CopyMembers();
    return;
}
}   // namespace ns_NiPSysModifierBoolCtlr_CopyMembers

// @f4 0x141c80820
namespace ns_NiPSysModifierBoolCtlr_LoadBinary {
struct Stream
{
    uint8_t streamState[0x200];
    uint32_t version;
};

void NiPSysModifierCtlr_LoadBinary(void* record, Stream* stream);
void NiStream_ReadLinkID(Stream* stream);

void NiPSysModifierBoolCtlr_LoadBinary(void* record, Stream* stream)
{
    NiPSysModifierCtlr_LoadBinary(record, stream);
    if (stream->version < 0x0a010068)
        return NiStream_ReadLinkID(stream);
}
}   // namespace ns_NiPSysModifierBoolCtlr_LoadBinary

// @f4 0x141c80860
namespace ns_NiPSysModifierBoolCtlr_LinkObject {
// Reference: saved FNV nipsysmodifieractivectlr.cpp; sibling worker-1 task-0865 retained separately read-only as sibling-0865-reference.cpp. Target allocation/constructor independently checked.
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct Ref{virtual void v0();virtual void DeleteThis();long count;Ref* NiBoolTimelineInterpolator_ctor_NiBoolData(void*);};struct Stream{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;void* field1d0;void* field1d8;void* field1e0;void* field1e8;void* field1f0;void* field1f8;unsigned version;void* NiStream_GetObjectFromLinkID();};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;Ref* reference;void NiPSysModifierCtlr_LinkObject(Stream*);void NiPSysModifierBoolCtlr_LinkObject(Stream*);};void Object::NiPSysModifierBoolCtlr_LinkObject(Stream* stream){NiPSysModifierCtlr_LinkObject(stream);if(stream->version>=0xa010068)return;void* source=stream->NiStream_GetObjectFromLinkID();if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);Ref* result=(Ref*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x38,0,false);if(result)result=result->NiBoolTimelineInterpolator_ctor_NiBoolData(source);Ref* old=reference;if(old!=result){if(result)_InterlockedIncrement(&result->count);reference=result;if(old && !_InterlockedDecrement(&old->count))old->DeleteThis();}}
}   // namespace ns_NiPSysModifierBoolCtlr_LinkObject

// @f4 0x141c80910
namespace ns_NiPSysModifierBoolCtlr_RegisterStreamables {
void NiPSysModifierCtlr_RegisterStreamables();

void NiPSysModifierBoolCtlr_RegisterStreamables(void)
{
    NiPSysModifierCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysModifierBoolCtlr_RegisterStreamables

// @f4 0x141c80920
namespace ns_NiPSysModifierBoolCtlr_SaveBinary {
void NiPSysModifierCtlr_SaveBinary();

void NiPSysModifierBoolCtlr_SaveBinary(void)
{
    NiPSysModifierCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysModifierBoolCtlr_SaveBinary

// @f4 0x141c80930
namespace ns_NiPSysModifierBoolCtlr_IsEqual {
void NiPSysModifierCtlr_IsEqual();

void NiPSysModifierBoolCtlr_IsEqual(void)
{
    NiPSysModifierCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysModifierBoolCtlr_IsEqual

// @f4 0x141c80940
namespace ns_NiPSysModifierBoolCtlr_Update {
// src: RTTI (NiPSysModifierActiveCtlr, virtual function slot 42)
extern float NiInterpController_INVALID_TIME;

struct NiPSysModifierActiveCtlr {
    void* vtable;          // 0x00
    uint32_t unk08;        // 0x08
    uint32_t unk0C;        // 0x0c
    uint16_t flags;        // 0x10
    uint8_t pad12[0x1e];   // 0x12..0x2f
    float value30;         // 0x30
    void* ptr38;           // 0x38
    uint8_t pad40[0x8];    // 0x40..0x47
    void* ptr48;           // 0x48
};

bool NiTimeController_DontDoUpdate(void* self, float value);

void NiPSysModifierBoolCtlr_Update(NiPSysModifierActiveCtlr* self, void* arg)
{
    unsigned char active = (self->flags >> 5) & 1;
    if (active) {
        self->value30 = NiInterpController_INVALID_TIME;
    } else {
        if (NiTimeController_DontDoUpdate(self, *reinterpret_cast<float*>(arg))) {
            void* obj = self->ptr48;
            if (!obj) return;
            void** vt = *reinterpret_cast<void***>(obj);
            if (!reinterpret_cast<unsigned char(*)(void*)>(vt[0x1c8 / 8])(obj)) return;
        }
    }

    void* obj = self->ptr48;
    if (!obj) return;
    void** vt = *reinterpret_cast<void***>(obj);
    unsigned char local;
    if (reinterpret_cast<unsigned char(*)(void*, float, void*, void*)>(vt[0x168 / 8])(obj, self->value30, self->ptr38, &local)) {
        void** vt2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, unsigned int)>(vt2[0x210 / 8])(self, local);
    }
}
}   // namespace ns_NiPSysModifierBoolCtlr_Update

// @f4 0x141c809d0
namespace ns_NiPSysModifierBoolCtlr_CreatePoseInterpolator {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* NiBoolInterpolator_ctor_bool(void* self, uint8_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void** vtable;
};

extern "C" void* NiPSysModifierBoolCtlr_CreatePoseInterpolator(Cls* self)
{
    uint8_t local;
    reinterpret_cast<void(*)(Cls*, uint8_t*)>(self->vtable[0x41])(self, &local);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (mem != nullptr) {
        return NiBoolInterpolator_ctor_bool(mem, local);
    }
    return nullptr;
}
}   // namespace ns_NiPSysModifierBoolCtlr_CreatePoseInterpolator

// @f4 0x141c80a40
namespace ns_NiPSysModifierBoolCtlr_SynchronizePoseInterpolator {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t NiBoolInterpolator_ms_RTTI[];
void NiBoolInterpolator_SetPoseValue(uint64_t, uint64_t);

void NiPSysModifierBoolCtlr_SynchronizePoseInterpolator(int64_t *argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  uint8_t auStackX_8 [8];

  if (argument2 == (int64_t *)0x0) {
    value3 = (int64_t *)0x0;
  }
  else {
    for (value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value2 != 0;
        value2 = *(int64_t *)(value2 + 8)) {
      if (value2 == reinterpret_cast<uintptr_t>(NiBoolInterpolator_ms_RTTI)) {
        value1 = true;
        goto finish;
      }
    }
    value1 = false;
finish:
    value3 = (int64_t *)0x0;
    if (value1) {
      value3 = argument2;
    }
  }
  (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x208)))((uint64_t)(argument1), (uint64_t)(auStackX_8));
  NiBoolInterpolator_SetPoseValue((uint64_t)(value3),(uint64_t)(auStackX_8[0]));
  return;
}
}   // namespace ns_NiPSysModifierBoolCtlr_SynchronizePoseInterpolator

// @f4 0x141c80ad0
namespace ns_NiPSysModifierBoolCtlr_CreateBlendInterpolator {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* MemoryManager_Allocate(MemoryManager* pool, int size, int flags, int reserved);
void NiBlendBoolInterpolator_ctor_bool_float_u_char(void* slot, uint8_t flag, float value, uint8_t extra);

void NiPSysModifierBoolCtlr_CreateBlendInterpolator(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    if (slot != NULL)
        NiBlendBoolInterpolator_ctor_bool_float_u_char(slot, flag, value, extra);
}
}   // namespace ns_NiPSysModifierBoolCtlr_CreateBlendInterpolator

// @f4 0x141c80b40
namespace ns_NiPSysModifierBoolCtlr_ctor_char {
struct FixedString
{
    const char* text;
};

struct ParticleModifierController
{
    const void* dispatch;
};

extern const void* NiPSysModifierBoolCtlr_vftable[];

FixedString* BSFixedString_ctor_char(FixedString* copy, const FixedString& name);
void BSFixedString_dtor(FixedString* name);
void NiPSysModifierCtlr_ctor_BSFixedString(ParticleModifierController* controller, FixedString* name);

ParticleModifierController* NiPSysModifierBoolCtlr_ctor_char(ParticleModifierController* controller, const FixedString& modifierName)
{
    FixedString name;
    NiPSysModifierCtlr_ctor_BSFixedString(controller, BSFixedString_ctor_char(&name, modifierName));
    BSFixedString_dtor(&name);
    controller->dispatch = NiPSysModifierBoolCtlr_vftable;
    return controller;
}
}   // namespace ns_NiPSysModifierBoolCtlr_ctor_char

// @f4 0x141c80b90
namespace ns_NiPSysModifierBoolCtlr_ctor_void {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysModifierBoolCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysModifierBoolCtlr_ctor_void();
};
// Base class constructor.
void NiPSysModifierCtlr_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysModifierBoolCtlr_ctor_void()
{
    NiPSysModifierCtlr_ctor_void(this);
    vftable = NiPSysModifierBoolCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysModifierBoolCtlr_ctor_void

// @f4 0x141c80bc0
namespace ns_NiPSysModifierBoolCtlr_InterpolatorIsCorrectType {
// NiPSysModifierBoolCtlr_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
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
    virtual void Unk2E();  // 170
};

struct Object {
    uint64_t unk00;  // 00

    void NiPSysModifierBoolCtlr_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiPSysModifierBoolCtlr_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk2E();
}
}   // namespace ns_NiPSysModifierBoolCtlr_InterpolatorIsCorrectType

// @f4 0x141c80bd0
namespace ns_NiPSysModifierBoolCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysModifierBoolCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysModifierBoolCtlr_scalar_deleting_dtor

// @f4 0x141c80c30
namespace ns_NiPSysModifierBoolCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysModifierBoolCtlr_ms_RTTI;

class NiPSysModifierBoolCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysModifierBoolCtlr::GetRTTI() const
{
    return &NiPSysModifierBoolCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysModifierBoolCtlr_GetRTTI

// @f4 0x142af4150
namespace ns_init_NiPSysModifierBoolCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysModifierBoolCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysModifierBoolCtlr type by name.  src: STRING "NiPSysModifierBoolCtlr"
void init_NiPSysModifierBoolCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysModifierBoolCtlr_ms_RTTI, "NiPSysModifierBoolCtlr", &NiPSysModifierCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysModifierBoolCtlr_ms_RTTI
