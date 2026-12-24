// Functions of gamebryo/corelibs/niparticle/NiPSysResetOnLoopCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c77d10
namespace ns_NiPSysResetOnLoopCtlr_LoadBinary {
void NiTimeController_LoadBinary();

void NiPSysResetOnLoopCtlr_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_LoadBinary

// @f4 0x141c77d20
namespace ns_NiPSysResetOnLoopCtlr_LinkObject {
void NiTimeController_LinkObject();

void NiPSysResetOnLoopCtlr_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_LinkObject

// @f4 0x141c77d30
namespace ns_NiPSysResetOnLoopCtlr_RegisterStreamables {
void NiTimeController_RegisterStreamables();

void NiPSysResetOnLoopCtlr_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_RegisterStreamables

// @f4 0x141c77d40
namespace ns_NiPSysResetOnLoopCtlr_SaveBinary {
void NiTimeController_SaveBinary();

void NiPSysResetOnLoopCtlr_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_SaveBinary

// @f4 0x141c77d50
namespace ns_NiPSysResetOnLoopCtlr_IsEqual {
void NiTimeController_IsEqual();

void NiPSysResetOnLoopCtlr_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_IsEqual

// @f4 0x141c77d60
namespace ns_NiPSysResetOnLoopCtlr_CreateObject {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS_2;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TimeController
{
    const void* const* vtable;
    uint32_t refCount;
    uint32_t controllerId;
    uint16_t flags;
    float frequency;
    float phase;
    float startTime;
    float stopTime;
    float lastTime;
    float scaledTime;
    float currentTime;
    float previousTime;
    TimeController* next;
    void* target;
};

struct NiPSysResetOnLoopCtlr : TimeController
{
    float lastResetTime;
};

extern const void* NiPSysResetOnLoopCtlr_vftable[];
TimeController* NiTimeController_ctor(TimeController* controller);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

NiPSysResetOnLoopCtlr* NiPSysResetOnLoopCtlr_CreateObject()
{
    AllocationContextScope scope;
    scope.Enter(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiPSysResetOnLoopCtlr* controller = static_cast<NiPSysResetOnLoopCtlr*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysResetOnLoopCtlr), 0, false));
    if (controller)
    {
        NiTimeController_ctor(controller);
        controller->lastResetTime = -FLT_MAX;
        controller->vtable = NiPSysResetOnLoopCtlr_vftable;
    }
    scope.Leave();
    return controller;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_CreateObject

// @f4 0x141c77e10
namespace ns_NiPSysResetOnLoopCtlr_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned int uiValue;
};
extern void* NiPSysResetOnLoopCtlr_vftable[];
void NiTimeController_ctor(Object* apThis);

Object* NiPSysResetOnLoopCtlr_ctor(Object* apThis)
{
	NiTimeController_ctor(apThis);
	apThis->pVtable = NiPSysResetOnLoopCtlr_vftable;
	apThis->uiValue = 0xff7fffff;
	return apThis;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_ctor

// @f4 0x141c77eb0
namespace ns_NiPSysResetOnLoopCtlr_TargetIsRequiredType {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiParticleSystem_ms_RTTI;

bool NiPSysResetOnLoopCtlr_TargetIsRequiredType(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiParticleSystem_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_TargetIsRequiredType

// @f4 0x141c77f00
namespace ns_CreateNS_NiPSysResetOnLoopCtlr_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysResetOnLoopCtlr_CreateObject();

void CreateNS_NiPSysResetOnLoopCtlr_Create(void)
{
    NiPSysResetOnLoopCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysResetOnLoopCtlr_Create

// @f4 0x141c77f20
namespace ns_NiPSysResetOnLoopCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* NiPSysResetOnLoopCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiTimeController_dtor(apArg1, apArg2);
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
}   // namespace ns_NiPSysResetOnLoopCtlr_scalar_deleting_dtor

// @f4 0x141c77f80
namespace ns_NiPSysResetOnLoopCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysResetOnLoopCtlr_ms_RTTI;

class NiPSysResetOnLoopCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysResetOnLoopCtlr::GetRTTI() const
{
    return &NiPSysResetOnLoopCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysResetOnLoopCtlr_GetRTTI

// @f4 0x142af3be0
namespace ns_init_NiPSysResetOnLoopCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysResetOnLoopCtlr_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysResetOnLoopCtlr type by name.  src: STRING "NiPSysResetOnLoopCtlr"
void init_NiPSysResetOnLoopCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysResetOnLoopCtlr_ms_RTTI, "NiPSysResetOnLoopCtlr", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_NiPSysResetOnLoopCtlr_ms_RTTI
