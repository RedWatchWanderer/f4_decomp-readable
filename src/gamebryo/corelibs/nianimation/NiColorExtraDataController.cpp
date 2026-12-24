// Functions of gamebryo/corelibs/nianimation/NiColorExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141c39d70
namespace ns_NiColorExtraDataController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiColorExtraDataController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiExtraDataController_ctor_void(void* mem);
void NiExtraDataController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c39d70_Tls {
    uint32_t prev;
    _141c39d70_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_141c39d70_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _141c39d70_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _141c39d70_Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _141c39d70_Obj* obj = (_141c39d70_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor_void(obj);
        obj->vtbl = NiColorExtraDataController_vftable;
    } else {
        obj = 0;
    }
    NiExtraDataController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_NiColorExtraDataController_CreateClone

// @f4 0x141c39e50
namespace ns_NiColorExtraDataController_LoadBinary {
void NiExtraDataController_LoadBinary();

void NiColorExtraDataController_LoadBinary(void)
{
    NiExtraDataController_LoadBinary();
    return;
}
}   // namespace ns_NiColorExtraDataController_LoadBinary

// @f4 0x141c39e60
namespace ns_NiColorExtraDataController_LinkObject {
void NiExtraDataController_LinkObject();

void NiColorExtraDataController_LinkObject(void)
{
    NiExtraDataController_LinkObject();
    return;
}
}   // namespace ns_NiColorExtraDataController_LinkObject

// @f4 0x141c39e70
namespace ns_NiColorExtraDataController_RegisterStreamables {
void NiExtraDataController_RegisterStreamables();

void NiColorExtraDataController_RegisterStreamables(void)
{
    NiExtraDataController_RegisterStreamables();
    return;
}
}   // namespace ns_NiColorExtraDataController_RegisterStreamables

// @f4 0x141c39e80
namespace ns_NiColorExtraDataController_SaveBinary {
void NiExtraDataController_SaveBinary();

void NiColorExtraDataController_SaveBinary(void)
{
    NiExtraDataController_SaveBinary();
    return;
}
}   // namespace ns_NiColorExtraDataController_SaveBinary

// @f4 0x141c39e90
namespace ns_NiColorExtraDataController_IsEqual {
void NiExtraDataController_IsEqual();

void NiColorExtraDataController_IsEqual(void)
{
    NiExtraDataController_IsEqual();
    return;
}
}   // namespace ns_NiColorExtraDataController_IsEqual

// @f4 0x141c39ea0
namespace ns_NiColorExtraDataController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiColorExtraDataController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiExtraDataController_ctor_void(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a NiColorExtraDataController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiColorExtraDataController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x60, 0, false);
    if (obj) {
        NiExtraDataController_ctor_void(obj);
        obj->vtbl = NiColorExtraDataController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiColorExtraDataController_CreateObject

// @f4 0x141c39f50
namespace ns_NiColorExtraDataController_ctor_BSFixedString {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiExtraDataController_ctor_BSFixedString(ConstructedObject* object);

extern const char NiColorExtraDataController_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiColorExtraDataController_ctor_BSFixedString(ConstructedObject* object)
{
    NiExtraDataController_ctor_BSFixedString(object);
    object->vtable = &NiColorExtraDataController_vftable;
    return object;
}
}   // namespace ns_NiColorExtraDataController_ctor_BSFixedString

// @f4 0x141c39f80
namespace ns_NiColorExtraDataController_Update {
struct Color4
{
    float r,g,b,a;
    Color4(float red=0,float green=0,float blue=0,float alpha=0){r=red;g=green;b=blue;a=alpha;}
};

struct ColorInterpolator {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual bool Query(float,void*,Color4*);
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual bool IsReady();
};

struct ColorController
{
    char pad00[0x10];
    uint16_t flags;
    char pad12[0x1e];
    float time;
    char pad34[4];
    void* shape;
    char pad40[8];
    ColorInterpolator* query;
    char pad50[8];
    void* listener;

    void NiColorExtraDataController_Update(const float* delta);
    bool IsForced() const { return ((flags >> 5) & 1) != 0; }
};

extern float NiInterpController_INVALID_TIME;
bool NiTimeController_DontDoUpdate(ColorController* updater, float delta);
void NiColorExtraData_SetValue_NiColorA(void* listener, Color4 result);

void ColorController::NiColorExtraDataController_Update(const float* delta)
{
    if (IsForced()) {
        time = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(this, *delta)) {

        if (!query || !query->IsReady())
            return;
    }

    if (query) {
        Color4 result;
        if (query->Query( time, shape, &result) && listener)
            NiColorExtraData_SetValue_NiColorA(listener, result);
    }
}
}   // namespace ns_NiColorExtraDataController_Update

// @f4 0x142af17b0
namespace ns_init_NiColorExtraDataController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorExtraDataController type by name.  src: STRING "NiColorExtraDataController"
void init_NiColorExtraDataController_ms_RTTI()
{
    NiRTTI_ctor(&NiColorExtraDataController_ms_RTTI, "NiColorExtraDataController", &NiExtraDataController_ms_RTTI);
}
}   // namespace ns_init_NiColorExtraDataController_ms_RTTI
