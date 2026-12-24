// Functions of gamebryo/corelibs/niparticle/NiPSysUpdateCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x141c67620
namespace ns_NiPSysUpdateCtlr_LoadBinary {
void NiTimeController_LoadBinary();

void NiPSysUpdateCtlr_LoadBinary(void)
{
    NiTimeController_LoadBinary();
    return;
}
}   // namespace ns_NiPSysUpdateCtlr_LoadBinary

// @f4 0x141c67630
namespace ns_NiPSysUpdateCtlr_LinkObject {
void NiTimeController_LinkObject();

void NiPSysUpdateCtlr_LinkObject(void)
{
    NiTimeController_LinkObject();
    return;
}
}   // namespace ns_NiPSysUpdateCtlr_LinkObject

// @f4 0x141c67640
namespace ns_NiPSysUpdateCtlr_RegisterStreamables {
void NiTimeController_RegisterStreamables();

void NiPSysUpdateCtlr_RegisterStreamables(void)
{
    NiTimeController_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysUpdateCtlr_RegisterStreamables

// @f4 0x141c67650
namespace ns_NiPSysUpdateCtlr_SaveBinary {
void NiTimeController_SaveBinary();

void NiPSysUpdateCtlr_SaveBinary(void)
{
    NiTimeController_SaveBinary();
    return;
}
}   // namespace ns_NiPSysUpdateCtlr_SaveBinary

// @f4 0x141c67660
namespace ns_NiPSysUpdateCtlr_IsEqual {
void NiTimeController_IsEqual();

void NiPSysUpdateCtlr_IsEqual(void)
{
    NiTimeController_IsEqual();
    return;
}
}   // namespace ns_NiPSysUpdateCtlr_IsEqual

// @f4 0x141c67720
namespace ns_NiPSysUpdateCtlr_ctor {
#pragma pack(push, 4)
class __declspec(novtable) NiTimeController {
public:
    __forceinline NiTimeController() {
        NiTimeController_ctor();
    }
    virtual ~NiTimeController();

    void NiTimeController_ctor();

    uint8_t unk08[0x14];
};

class NiPSysUpdateCtlr : public NiTimeController {
public:
    NiPSysUpdateCtlr();
    virtual ~NiPSysUpdateCtlr();

    uint32_t count;
    uint32_t flags;
};
#pragma pack(pop)

NiPSysUpdateCtlr::NiPSysUpdateCtlr() : count(0), flags(0) {
}
}   // namespace ns_NiPSysUpdateCtlr_ctor

// @f4 0x141c678c0
namespace ns_NiPSysUpdateCtlr_SetTarget {
// The first two virtuals of a graph node's vtable.  src: reasoned name
struct NodeVtbl {
    void (__fastcall* destroy)(void* self, uint32_t flag);  // 0x00
    void (__fastcall* release)(void* self);                 // 0x08
};

// A reference-counted graph node, linked into a parent/child chain.
// src: reasoned name
struct Node {
    NodeVtbl* vtbl;            // 0x00
    volatile long refCount;    // 0x08
    unsigned char unknown00c[0x0c];
    Node* parent;              // 0x18
    unsigned char unknown020[0x18];
    Node* owner;               // 0x38
    Node* child;               // 0x40
};

// Sets the node's parent, keeping the reference counts straight.
// src: traced callee
extern "C" void NiTimeController_SetTarget(Node* self, Node* parent);
// Replaces a node's owned reference.  src: traced callee
extern "C" void NiObjectNET_SetControllers(Node* self, Node* child);

// Re-parents the node and re-links it as the last child of the new root.
// src: reasoned name
void NiPSysUpdateCtlr_SetTarget(Node* self, Node* parent)
{
    NiTimeController_SetTarget(self, parent);

    Node* node = self->owner;
    if (node == NULL)
        return;
    node = node->parent;
    Node* next = node->child;
    while (next != NULL) {
        node = next;
        next = next->child;
    }
    if (node == self)
        return;

    Node* previous = node->child;
    if (previous != self) {
        _InterlockedIncrement(&self->refCount);
        node->child = self;
        if (previous != NULL) {
            long count = _InterlockedDecrement(&previous->refCount);
            if (count == 0)
                previous->vtbl->release(previous);
        }
    }

    NiObjectNET_SetControllers(self->owner, self->child);
    Node* oldChild = self->child;
    if (oldChild != NULL) {
        self->child = NULL;
        if (_InterlockedDecrement(&oldChild->refCount) == 0)
            oldChild->vtbl->release(oldChild);
    }
}
}   // namespace ns_NiPSysUpdateCtlr_SetTarget

// @f4 0x141c67960
namespace ns_NiPSysUpdateCtlr_TargetIsRequiredType {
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

bool NiPSysUpdateCtlr_TargetIsRequiredType(Object* object)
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
}   // namespace ns_NiPSysUpdateCtlr_TargetIsRequiredType

// @f4 0x141c679b0
namespace ns_CreateNS_NiPSysUpdateCtlr_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysUpdateCtlr_CreateObject();

void CreateNS_NiPSysUpdateCtlr_Create(void)
{
    NiPSysUpdateCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysUpdateCtlr_Create

// @f4 0x141c679d0
namespace ns_NiPSysUpdateCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*, int);

void* NiPSysUpdateCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysUpdateCtlr_scalar_deleting_dtor

// @f4 0x141c67a30
namespace ns_NiPSysUpdateCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysUpdateCtlr_ms_RTTI;

class NiPSysUpdateCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysUpdateCtlr::GetRTTI() const
{
    return &NiPSysUpdateCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysUpdateCtlr_GetRTTI

// @f4 0x142af2ce0
namespace ns_init_NiPSysUpdateCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysUpdateCtlr_ms_RTTI;
extern TypeInfo NiTimeController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysUpdateCtlr type by name.  src: STRING "NiPSysUpdateCtlr"
void init_NiPSysUpdateCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysUpdateCtlr_ms_RTTI, "NiPSysUpdateCtlr", &NiTimeController_ms_RTTI);
}
}   // namespace ns_init_NiPSysUpdateCtlr_ms_RTTI
