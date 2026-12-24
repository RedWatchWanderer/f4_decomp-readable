// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include <cstdint>

// @f4 0x14112aff0
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_3 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_3(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_3

// @f4 0x14112b050
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_4 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_4(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_4

// @f4 0x14112b0b0
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_5 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_5(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_5

// @f4 0x14112b110
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_6 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_6(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatBehaviorFlankingMovement_6

// @f4 0x14112b8d0
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement

// @f4 0x14112b8e0
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_2 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_2(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_2

// @f4 0x14112b8f0
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_3 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_3(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_3

// @f4 0x14112b900
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_4 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_4(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_4

// @f4 0x14112b910
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_5 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_5(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_5

// @f4 0x14112b920
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_6 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_6(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_6

// @f4 0x14112b930
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_7 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_7(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_7

// @f4 0x14112b940
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_8 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_8(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_8

// @f4 0x14112b950
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_9 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_9(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_9

// @f4 0x14112b960
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_10 {
void CombatPathRequest_Build_CombatBehaviorFlankingMovement(void* apA, void* apB);

void CombatPathT_BuildPath_CombatBehaviorFlankingMovement_10(char* apThis)
{
	CombatPathRequest_Build_CombatBehaviorFlankingMovement(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_10

// @f4 0x14112b970
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_11 {
void CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(void* apA, void* apB);

void CombatPathT_BuildPath_CombatBehaviorFlankingMovement_11(char* apThis)
{
	CombatPathRequest_Build_CombatBehaviorFlankingMovement_2(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_11

// @f4 0x14112b980
namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_12 {
// src: reasoned name

void* CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_BuildPath_CombatBehaviorFlankingMovement_12(char* rcx)
{
    return CombatPathRequest_Build_CombatBehaviorFlankingMovement_3(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatBehaviorFlankingMovement_12

// @f4 0x14112b990
namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatBehaviorFlankingMovement {
struct HandleValueOwner {
    uint8_t unk00[0x58];
    float value;   // 58
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct HandleValueKey {
    uint8_t unk00[8];
    uint16_t index;   // 08
};

float CombatPathingSearchPolicyFlank_CalculateCost(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x58 value for the 0xFFFF index, else CombatPathingSearchPolicyFlank_CalculateCost.
float CombatPathingSearchPolicyTunnel_CalculateCost_CombatBehaviorFlankingMovement(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key)
{
    if (key->index == 0xFFFF) {
        return owner->value;
    }
    return CombatPathingSearchPolicyFlank_CalculateCost(owner, a, b, key);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatBehaviorFlankingMovement

// @f4 0x14112b9b0
namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatBehaviorFlankingMovement_2 {
struct HandleValueOwner {
    uint8_t unk00[0x58];
    float value;   // 58
};

// src: reasoned layout from this function: the fourth argument (a 16-bit index at +8, 0xFFFF for none)
struct HandleValueKey {
    uint8_t unk00[8];
    uint16_t index;   // 08
};

float CombatPathingSearchPolicyFlank_CalculateCost(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x58 value for the 0xFFFF index, else CombatPathingSearchPolicyFlank_CalculateCost.
float CombatPathingSearchPolicyTunnel_CalculateCost_CombatBehaviorFlankingMovement_2(HandleValueOwner* owner, void* a, void* b, HandleValueKey* key)
{
    if (key->index == 0xFFFF) {
        return owner->value;
    }
    return CombatPathingSearchPolicyFlank_CalculateCost(owner, a, b, key);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatBehaviorFlankingMovement_2

// @f4 0x14112b9d0
namespace ns_CombatUtilities_CheckMeleeDistance {
float CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(uint64_t, uint64_t);

uint64_t CombatUtilities_CheckMeleeDistance(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const float callResult1 = CombatUtilities_CalculateMeleeDistanceSquared_Actor_Actor(arg2, arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    *reinterpret_cast<float*>(arg1) = callResult1;
    return arg1;
}
}   // namespace ns_CombatUtilities_CheckMeleeDistance

// @f4 0x14112ba00
namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>>::CloneRequest  // src: PDB 1.10.155

// Pathing request object: refcounted, CopyTo at vtable slot 2, deleter at slot 0. // src: PDB 1.10.155
struct CombatPathingRequestGeneric
{
    void** __vftable;           // +0x00
    volatile long m_uiRefCount; // +0x08
};

// Holder whose first member is the BSTSmartPointer to the request. // src: PDB 1.10.155
struct CombatPathRequestHolder
{
    CombatPathingRequestGeneric* pPtr; // +0x00 spRequest.pPtr
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" {
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate // src: PDB 1.10.155
CombatPathingRequestGeneric* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_2(CombatPathingRequestGeneric* mem); // CombatPathingRequestGeneric<> ctor // src: PDB 1.10.155
}

// BSTSmartPointer assign: attach the new pointer, release the old one. // src: CommonLibF4
static void AssignSlot(CombatPathingRequestGeneric** slot, CombatPathingRequestGeneric* copy)
{
    CombatPathingRequestGeneric* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                ((void(__fastcall*)(CombatPathingRequestGeneric*, int))oldPtr->__vftable[0])(oldPtr, 1);
        }
    }
}

CombatPathingRequestGeneric* CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(CombatPathRequestHolder* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1F0u, nullptr, false);
    CombatPathingRequestGeneric* copy;
    if (mem != nullptr)
        copy = CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_2((CombatPathingRequestGeneric*)mem);
    else
        copy = nullptr;

    ((void(__fastcall*)(CombatPathingRequestGeneric*, CombatPathingRequestGeneric*))self->pPtr->__vftable[2])(self->pPtr, copy);
    AssignSlot(&self->pPtr, copy);
    return self->pPtr;
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement

// @f4 0x14112bac0
namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* mem);
}

struct _14112bac0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14112bac0_Ref* other);
    long refCount;
};

struct _14112bac0_Ptr {
    _14112bac0_Ref* ptr;
    _14112bac0_Ref* Assign(_14112bac0_Ref* rhs) {
        _14112bac0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1f8, attaches it, and updates the pointer.
// src: reasoned name
_14112bac0_Ref* AttachNewChild(_14112bac0_Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
    _14112bac0_Ref* obj = mem ? (_14112bac0_Ref*)CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2

// @f4 0x14112bb80
namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* CombatPathingRequestGeneric_vftable_8[];

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual void Slot01();
    virtual void CopyTo(BSPathingRequest* target);

    long refCount;
};

struct FlankDistantRequest
{
    const void* const* vtable;
    uint8_t unk008[0x160];
    void* unk168;
    uint8_t unk170[0x20];
    void* unk190;
    void* unk198;
    uint32_t unk1A0;
    bool unk1A4;
};

void CombatPathingRequest_ctor(void* request);

template <class T>
struct NiPointer
{
    T* object;

    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

BSPathingRequest* CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(NiPointer<BSPathingRequest>& request)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x1a8, 0, false);
    BSPathingRequest* created;
    if (memory)
    {
        CombatPathingRequest_ctor(memory);
        FlankDistantRequest* copy = static_cast<FlankDistantRequest*>(memory);
        copy->vtable = CombatPathingRequestGeneric_vftable_8;
        copy->unk168 = 0;
        copy->unk190 = 0;
        copy->unk198 = 0;
        uint32_t* slot = &copy->unk1A0;
        *slot = 0x10000;
        copy->unk1A4 = false;
        created = static_cast<BSPathingRequest*>(memory);
    }
    else
    {
        created = 0;
    }
    request.object->CopyTo(created);
    request = created;
    return request.object;
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3

// @f4 0x14112bca0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement

// @f4 0x14112bcb0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_2(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_2

// @f4 0x14112bcc0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_3 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_3(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_3

// @f4 0x14112bcd0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_4 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_4(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_4

// @f4 0x14112bce0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_5 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_5(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_5

// @f4 0x14112bcf0
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_6(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_6

// @f4 0x14112bd00
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_7 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_7(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_7

// @f4 0x14112bd10
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_8 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_8(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_8

// @f4 0x14112bd20
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_9(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_9

// @f4 0x14112bd30
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_10(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_10

// @f4 0x14112bd40
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_11 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_11(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_2(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_11

// @f4 0x14112bd50
namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_12(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatBehaviorFlankingMovement_3(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatBehaviorFlankingMovement_12

// @f4 0x14112bd60
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement {
// src: PC_PDB_2019 0x14112bd60 (declaration types; members are read and written at byte offsets)

void CombatPathingSearchPolicyFlank_operator_assign(uint8_t*, uint8_t*);
void CombatPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    CombatPathingRequest_CopyTo(self, a1);
    *(uint64_t*)(a1 + 0x168) = *(uint64_t*)(self + 0x168);
    *(uint64_t*)(a1 + 0x170) = *(uint64_t*)(self + 0x170);
    *(uint16_t*)(a1 + 0x178) = (uint16_t)*(uint16_t*)(self + 0x178);
    *(uint32_t*)(a1 + 0x180) = *(uint32_t*)(self + 0x180);
    *(uint32_t*)(a1 + 0x184) = *(uint32_t*)(self + 0x184);
    *(uint32_t*)(a1 + 0x188) = *(uint32_t*)(self + 0x188);
    t0 = ((uint64_t*)(a1 + 0x190))[0];
    t1 = *(uint64_t*)(self + 0x190);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(a1 + 0x190) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    CombatPathingSearchPolicyFlank_operator_assign((a1 + 0x198), (self + 0x198));
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement

// @f4 0x14112be20
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement_2 {
extern "C" void CombatPathingRequest_CopyTo(const void* source, void* dest);
extern "C" void CombatPathingGoalPolicyFlank_operator_assign(void* dest, const void* source);
extern "C" void CombatPathingSearchPolicyFlank_operator_assign(void* dest, const void* source);

// The subobject at 0x168 (0x168..0x1a0).  src: reasoned name
struct Child168
{
    uint8_t m_auBytes[0x38];
};

// The subobject at 0x1a0.  src: reasoned name
struct Child1a0
{
    uint8_t m_auBytes[1];
};

// The copied object: engine state up to 0x168 and two child subobjects.
// src: reasoned name
struct CopiedObject
{
    uint8_t m_auBase[0x168];
    Child168 m_kField168;  // 0x168
    Child1a0 m_kField1a0;  // 0x1a0
};

// src: reasoned name — copies the base and both child subobjects into dest.
void CopiedObject_CopyTo(const CopiedObject* source, CopiedObject* dest)
{
    CombatPathingRequest_CopyTo(source, dest);
    CombatPathingGoalPolicyFlank_operator_assign(&dest->m_kField168, &source->m_kField168);
    CombatPathingSearchPolicyFlank_operator_assign(&dest->m_kField1a0, &source->m_kField1a0);
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement_2

// @f4 0x14112be70
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement_3 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
};

struct Arg1
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
};

void CombatPathingRequest_CopyTo();

void CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement_2(Object* apThis, Arg1* apArg1)
{
	CombatPathingRequest_CopyTo();
	apArg1->u168 = apThis->u168;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = apThis->u17c;
	apArg1->u180 = apThis->u180;
	apArg1->u184 = apThis->u184;
	apArg1->u188 = apThis->u188;
	apArg1->u190 = apThis->u190;
	apArg1->u198 = apThis->u198;
	unsigned __int64 v0 = apThis->u1a0;
	apArg1->u1a0 = v0;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatBehaviorFlankingMovement_3

// @f4 0x14112bf20
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement

// @f4 0x14112bf70
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_2 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_4(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_2

// @f4 0x14112bfc0
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_3 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_6(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_3

// @f4 0x14112c010
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_4 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_8(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x168, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_8(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_4

// @f4 0x14112c060
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_5 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_10(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x170, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_10(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_5

// @f4 0x14112c0b0
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_6 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_12(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x100, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_12(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_6

// @f4 0x14112c100
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_7 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_14(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x148, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_14(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_7

// @f4 0x14112c150
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_8 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_16(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_16(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_8

// @f4 0x14112c1a0
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_9 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_18(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_18(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_9

// @f4 0x14112c1f0
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_10 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_20(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_20(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_10

// @f4 0x14112c240
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_11 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_22(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_22(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_11

// @f4 0x14112c290
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_12 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_24(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_24(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_12

// @f4 0x14112c2e0
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_13 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f0, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_13

// @f4 0x14112c330
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_14 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_3(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_14

// @f4 0x14112c380
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_15 {
extern uint8_t CombatPathingRequestGeneric_vftable_8[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatPathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatBehaviorFlankingMovement(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0x1a8),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatPathingRequest_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)CombatPathingRequestGeneric_vftable_8;
    destination1[0x2d] = 0;
    destination1[0x32] = 0;
    destination1[0x33] = 0;
    *(uint8_t *)((int64_t)destination1 + 0x1a4) = 0;
    *(uint32_t *)(destination1 + 0x34) = 0x10000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlankingMovement_15

// @f4 0x14112c410
namespace ns_BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

class CombatFlankingSearchData : public NiRefObject {
public:
    virtual ~CombatFlankingSearchData();

    uint8_t unk10[0x50];
};

// Allocates a new flanking search record.
CombatFlankingSearchData* BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Create() {
    return new CombatFlankingSearchData();
}
}   // namespace ns_BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Create

// @f4 0x14112c480
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement(this, arg1);
    return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement(this, arg1);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement

// @f4 0x14112c490
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement_2 {
struct Object {
    uint8_t pad0[0x144];
    uint32_t field;
};

extern "C" uint8_t CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement_2(Object* obj);

extern "C" uint8_t CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement_2(Object* obj)
{
    uint8_t flag = (uint8_t)((obj->field >> 1) & 1);
    if (flag == 2)
    {
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement_2(obj);
    }
    return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement_2(obj);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement_2

// @f4 0x14112c4a0
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement_3 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement_3(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement_3(this, arg1);
    return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorFlankingMovement_3(this, arg1);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatBehaviorFlankingMovement_3

// @f4 0x14112c4b0
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>
extern char CombatNavmeshSearchTunnel_vftable_12;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement
{
    void* vtbl;
    Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* owner;
};

struct Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement** owner);
Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_2(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement** owner);

Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x258, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_2(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement* search = (Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x260, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_12;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement

// @f4 0x14112c5c0
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_2 {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern void* CombatNavmeshSearchTunnel_vftable_11;

struct SearchSettings
{
    uint8_t pad[0x144];
    int32_t flags;
};

struct PathBuilder
{
    void* vtable;
    SearchSettings* settings;
};

struct SearchTunnel
{
    void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_5(void* memory, PathBuilder* builder, void* tail);
SearchTunnel* CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_6(void* memory, PathBuilder* builder, void* tail);

SearchTunnel* CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_2(PathBuilder* builder)
{
    switch ((builder->settings->flags >> 30) & 3)
    {
    case 0:
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x210, 0, false);
        if (memory)
        {
            return CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_6(memory, builder, &builder->settings);
        }
        return 0;
    }
    case 1:
    case 2:
    case 3:
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        SearchTunnel* tunnel = static_cast<SearchTunnel*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false));
        if (tunnel)
        {
            CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_5(tunnel, builder, &builder->settings);
            tunnel->vtable = &CombatNavmeshSearchTunnel_vftable_11;
            return tunnel;
        }
        return 0;
    }
    default:
        return 0;
    }
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_2

// @f4 0x14112c6d0
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>
extern char CombatNavmeshSearchTunnel_vftable_10;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3
{
    void* vtbl;
    Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* owner;
};

struct Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_3(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3** owner);
Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_4(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* builder, Owner_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3** owner);

Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x260, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_4(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3* search = (Search_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x268, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatBehaviorFlankingMovement_3(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_10;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatBehaviorFlankingMovement_3

// @f4 0x14112ddb0
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct _14112ddb0_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14112ddb0_Ref* __fastcall CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement(void* mem, void* a, void* b);

struct _14112ddb0_Ptr {
    _14112ddb0_Ref* p;
    void operator=(_14112ddb0_Ref* rhs) {
        _14112ddb0_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14112ddb0_Obj {
    _14112ddb0_Ptr ptr;
    uint8_t pad8[0x30];
    uint8_t end40[8];

    // src: reasoned name
    _14112ddb0_Ref* __fastcall InitPtr();
};

_14112ddb0_Ref* __fastcall _14112ddb0_Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1f0, 0, false);
    _14112ddb0_Ref* res = mem ? CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement

// @f4 0x14112de40
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2 {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct _14112de40_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14112de40_Ref* __fastcall CombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(void* mem, void* a, void* b);

struct _14112de40_Ptr {
    _14112de40_Ref* p;
    void operator=(_14112de40_Ref* rhs) {
        _14112de40_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14112de40_Obj {
    _14112de40_Ptr ptr;
    uint8_t pad8[0x38];
    uint8_t end40[8];

    // src: reasoned name
    _14112de40_Ref* __fastcall InitPtr();
};

_14112de40_Ref* __fastcall _14112de40_Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
    _14112de40_Ref* res = mem ? CombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2

// @f4 0x14112ded0
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: reasoned (a reference-counted job object, deleting destructor in slot 0)
struct Job
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

Job* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_4(void* memory, void* settings, void* target); // constructs the job in place

// src: reasoned
struct Owner
{
    Job* CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3();

    Job* job;          // 0x00
    uint8_t        settings[0x28]; // 0x08
    uint8_t        target[0x10];   // 0x30
};

// Creates a new job from the owner's settings, makes it the current job and returns it.
Job* Owner::CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3()
{
    void* memory = MemoryManager_Allocate(&MemoryManager::GetSingleton(), 0x1A8, 0, false);
    Job* created = memory ? CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_4(memory, settings, target) : NULL;
    Job* old = job;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        job = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    return job;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3

// @f4 0x14112df60
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement

// @f4 0x14112df70
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_2(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_2

// @f4 0x14112df80
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_3 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_3(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_3

// @f4 0x14112df90
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_4 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_4(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_4

// @f4 0x14112dfa0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_5 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_5(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_5

// @f4 0x14112dfb0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_6(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_6

// @f4 0x14112dfc0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_7 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_7(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_7

// @f4 0x14112dfd0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_8 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_8(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_8

// @f4 0x14112dfe0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_9(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_9

// @f4 0x14112dff0
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_10(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_10

// @f4 0x14112e000
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_11 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_11(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_2(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_11

// @f4 0x14112e010
namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(void*);

void CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_12(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatBehaviorFlankingMovement_3(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorFlankingMovement_12

// @f4 0x14112e020
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorFlankingMovement {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorFlankingMovement()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorFlankingMovement

// @f4 0x14112e030
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e050
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_2 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_2
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e070
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_3 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_3
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e090
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_4 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_4
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_5 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_5(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_5
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_6 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_6(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_6
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_7 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_7(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_7
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e110
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_8 {
struct FactoryContext;

struct FactoryProduct
{
    virtual ~FactoryProduct();
};

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_8(FactoryContext* context, FactoryProduct* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_8

// @f4 0x14112e130
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_9 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_9(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_9
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e150
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e170
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_11 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_11(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_11
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e190
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_12 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_12(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_12
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e1b0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_13 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_13(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_13
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e1d0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_14 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_14(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_14
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e1f0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_15 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_15(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorFlankingMovement_15
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e210
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e230
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Enter {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Enter()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Enter

// @f4 0x14112e240
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFlankingMovement {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend_void(int64_t a1);
void CombatBehaviorThread_Descend_u_int(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFlankingMovement(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_u_int(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend_void(a2);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFlankingMovement

// @f4 0x14112e3a0
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float_Enter {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
    uint8_t pad10[0x110];
    int m120; // +0x120
};

struct Object2
{
    uint8_t pad0[0x28];
    float m28; // +0x28
};

void* CombatBehaviorStack_CheckBuffer(Object*, int);
void CombatBehaviorMovementIdle_Enter(void*);
void* CombatBehaviorWatchTarget_ctor(void*, float, float, int);

void CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float_Enter(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->mc + 0x10;
    CombatBehaviorStack_CheckBuffer(apArg2, apArg2->mc + 0x10);
    int value3 = apArg2->mc;
    apArg2->mc = value;
    if (((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3)) != 0)
    {
        CombatBehaviorWatchTarget_ctor((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3), apArg1->m28, 3.402823466e+38f, 0);
    }
    CombatBehaviorMovementIdle_Enter((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)apArg2->m120));
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float_Enter

// @f4 0x14112e410
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChase_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorChase {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
    };

    // CombatBehaviorChase::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChase>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorChase::Context>();
    thread->GetObject<CombatBehaviorChase>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChase_Enter

// @f4 0x14112e470
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter {
// The behavior object stored in the frame (CombatBehaviorDistract): state, then two timers.
struct Behavior {
    Behavior()
    {
        startTime = -3.402823466e+38f;
        endTime = -3.402823466e+38f;
        target = NULL;
        state = 0;
        data = 0;
    }

    void* target;      // 00
    uint64_t state;    // 08
    uint64_t data;     // 10
    float startTime;   // 18
    float endTime;     // 1C
};

// A combat behavior thread: its object stack, top and current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[4];
    uint32_t top;          // 00C
    char pad010[0x110];
    uint32_t frameOffset;  // 120
};
// Make sure the stack holds `size` bytes.
void CombatBehaviorStack_CheckBuffer(BehaviorThread* thread, uint32_t size);
// Run the behavior in the current frame.
void CombatBehaviorDistract_Enter(void* behavior);

// Stand-in for CombatBehaviorTreeNodeObject<CombatBehaviorDistract>.
struct BehaviorNode {
    void CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObject<CombatBehaviorDistract>, virtual function slot 2: push a new
// CombatBehaviorDistract frame and run the current frame's behavior.
void BehaviorNode::CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter(BehaviorThread* thread)
{
    uint32_t newTop = thread->top + sizeof(Behavior);
    CombatBehaviorStack_CheckBuffer(thread, newTop);
    uint32_t oldTop = thread->top;
    thread->top = newTop;
    new (thread->stack + oldTop) Behavior;
    CombatBehaviorDistract_Enter(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter

// @f4 0x14112e4d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlank_Enter {
// Grows the array's byte size.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(void* aArray, unsigned int aNewSize);

// Handles the element stored at the fixed offset.  src: reasoned name
extern "C" void CombatBehaviorFlank_Enter(void* aElement);

// The growable array: data pointer, byte size and a second offset.
// src: reasoned name
struct GrowableArray
{
    void* m_pData;              // +0x000
    char pad8[0x04];
    unsigned int m_uiSize;      // +0x00C
    char pad10[0x110];
    unsigned int m_uiField120;  // +0x120
};

// Appends a zeroed 0x20-byte element and hands the fixed one to the handler.
// src: reasoned name
void CombatBehaviorTreeNodeObject_CombatBehaviorFlank_Enter(void* aUnused, GrowableArray* array)
{
    unsigned int oldSize = array->m_uiSize;
    unsigned int newSize = oldSize + 0x20;
    CombatBehaviorStack_CheckBuffer(array, newSize);

    unsigned int offset = array->m_uiSize;
    array->m_uiSize = newSize;

    void* slot = (char*)array->m_pData + offset;
    if (slot)
    {
        ((void**)slot)[0] = NULL;
        ((void**)slot)[1] = NULL;
        ((void**)slot)[2] = NULL;
        ((void**)slot)[3] = NULL;
    }

    return CombatBehaviorFlank_Enter((char*)array->m_pData + array->m_uiField120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlank_Enter

// @f4 0x14112e530
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlankDistant_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFlankDistant_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorFlankDistant_Enter(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorFlankDistant_Enter(object->base + object->unknown120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlankDistant_Enter

// @f4 0x14112e580
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStalk_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorStalk {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
            value00 = 0;
            value10 = 0;
        }

        uint64_t value00;
        float value08;
        float value0C;
        uint64_t value10;
    };

    // CombatBehaviorStalk::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorStalk>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorStalk::Context>();
    thread->GetObject<CombatBehaviorStalk>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStalk_Enter

// @f4 0x14112e5e0
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorFlankingMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextFlankingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextFlankingMovement {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextFlankingMovement* context = object.Get<CombatBehaviorContextFlankingMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_u_int(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorFlankingMovement

// @f4 0x14112e670
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorFlankingMovement {
struct CombatBehaviorThread
{
    char* pStack;
    uint32_t unk08;
    uint32_t uiStackSize;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t first128;
    uint64_t second130;
};

struct StackEntry
{
    uint64_t first;
    uint64_t second;
};

struct SingletonArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned int uiCount;
};

extern "C" SingletonArray* BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement() throw();
extern "C" void CombatBehaviorContextFlankingMovement_dtor(void*) throw();

class CombatBehaviorContextFlankingMovement;
template <class T>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14112e670
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Exit(CombatBehaviorThread* apThread) const
{
    uint32_t old = apThread->uiStackSize;
    const StackEntry* pOld = (const StackEntry*)(apThread->pStack + (old - 16));
    uint64_t first = pOld->first;
    uint64_t second = pOld->second;
    apThread->uiStackSize = old - 16;

    SingletonArray* pSingleton = BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement();
    uint32_t size = 8 + ((pSingleton->uiCount + 3) & 0xfffffffcu);
    CombatBehaviorContextFlankingMovement_dtor(apThread->pStack + (apThread->uiStackSize - size));
    apThread->uiStackSize -= (size + 3) & 0xfffffffcu;
    uint64_t& rFirst = apThread->first128;
    uint64_t& rSecond = apThread->second130;
    rFirst = first;
    rSecond = second;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorFlankingMovement

// @f4 0x14112e6f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Exit {
// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct DestroyStack32 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

void CombatBehaviorChase_dtor(void* element);   // destroys a 32-byte element

// src: RTTI (vtable slot 3); the function's name is not known. Pops the stack's last 32-byte element: destroys it
// and shrinks the size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Exit(void* owner, DestroyStack32* stack)
{
    CombatBehaviorChase_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x20));
    stack->size -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Exit

// @f4 0x14112e720
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Exit {
extern void CombatBehaviorStack_Deallocate_CombatBehaviorDistract(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Exit(void*, void* value)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorDistract(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Exit

// @f4 0x14112e730
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Exit {
// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct DestroyStack32 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

void CombatBehaviorFlank_dtor(void* element);   // destroys a 32-byte element

// src: RTTI (vtable slot 3); the function's name is not known. Pops the stack's last 32-byte element: destroys it
// and shrinks the size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Exit(void* owner, DestroyStack32* stack)
{
    CombatBehaviorFlank_dtor(stack->data + static_cast<uint32_t>(stack->size - 0x20));
    stack->size -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Exit

// @f4 0x14112e760
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Exit {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Exit(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Exit

// @f4 0x14112e7c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RefObj
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Entry
{
    RefObj* first;        // 0x00
    void* pad08;
    RefObj* second;       // 0x10
};

struct Stack
{
    Entry* data;      // 0x00
    char pad08[4];
    uint32_t count;             // 0x0c
};

static inline void Release(RefObj* p)
{
    if (p && AtomicDecrement(&p->refCount) == 0)
        p->DeleteThis();
}

struct Node
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit(Stack* stack);
};

void Node::CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit(Stack* stack)
{
    Entry* entry = (Entry*)((char*)stack->data + (stack->count - 0x18));
    Release(entry->second);
    Release(entry->first);
    stack->count -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit

// @f4 0x14112e820
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Exit {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    // Drops one reference; the last one deletes the object.  src: modding community (Buffout 4 PDB)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
};

// A combat behavior object: plain data, then one counted reference.  src: RTTI (name); layout src: reasoned (0x10
// bytes, the reference at +8)
class CombatBehaviorWatchTarget {
public:
    uint64_t data;
    NiPointer<NiRefObject> target;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the node: destroys its behavior object on top of the thread's stack.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>::Exit(CombatBehaviorThread* thread)
{
    CombatBehaviorStack& stack = thread->stack;
    reinterpret_cast<CombatBehaviorWatchTarget*>(stack.buffer + (stack.size - static_cast<uint32_t>(sizeof(CombatBehaviorWatchTarget))))->~CombatBehaviorWatchTarget();
    stack.size -= sizeof(CombatBehaviorWatchTarget);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Exit

// @f4 0x14112e860
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Fail {
struct ReadRecord
{
    uint32_t type;
    uint32_t size;
    uint32_t offset;
    uint32_t flags;
};

struct ReadRecordStack
{
    uint32_t capacityAndMode;
    union
    {
        ReadRecord* heap;
        ReadRecord local[16];
    };
    uint32_t size;

    const ReadRecord& Back() const
    {
        const uint32_t index = size - 1;
        const ReadRecord* records = (capacityAndMode & 0x80000000) ? local : heap;
        return records[index];
    }
};

struct LoadContext
{
    const uint8_t* data;
    size_t dataSize;
    ReadRecordStack records;
};

extern __declspec(thread) LoadContext* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend_void(LoadContext* context);
void CombatBehaviorThread_Abort(LoadContext* context);
void CombatBehaviorThread_SetFailed(LoadContext* context, bool closing);

void CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Fail(const uint8_t* record)
{
    LoadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->data + context->records.Back().offset == record)
    {
        CombatBehaviorThread_SetFailed(context, true);
        return CombatBehaviorThread_Ascend_void(context);
    }
    return CombatBehaviorThread_Abort(context);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Fail

// @f4 0x14112e8d0
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorFlankingMovement {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorFlankingMovement(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorFlankingMovement

// @f4 0x14112e950
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement {
struct MainObject;

struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement();
};

void MainObject::CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement

// @f4 0x14112e9a0
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_2 {
struct MainObject;

struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_2();
};

void MainObject::CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_2()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_2

// @f4 0x14112e9f0
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_3 {
class OuterObject;

class PolymorphicObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_3();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_3()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_3

// @f4 0x14112ea40
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_4 {
class OuterObject;

class PolymorphicObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_4();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_4()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_4

// @f4 0x14112ea90
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_5 {
struct CombatPathObject;

// Abstract goal policy consulted by a combat path object.  src: reasoned name
struct PathGoalPolicy {
    virtual bool check0() = 0;
    virtual bool check1() = 0;
    virtual bool check2() = 0;
    virtual bool check3() = 0;
    virtual bool check4() = 0;
    virtual bool check5() = 0;
    virtual bool check6() = 0;
    virtual bool check7() = 0;
    virtual bool check8() = 0;
    virtual bool check9() = 0;
    virtual bool acceptPath(CombatPathObject* path) = 0;
};

// Stand-in layout for the combat path object.  src: reasoned name
struct CombatPathObject {
    int field00, field04, field08, field0c;
    int field10, field14, field18, field1c;
    int field20, field24, field28, field2c;
    int field30, field34, field38, field3c;
    int field40, field44, field48, field4c;
    int field50, field54, field58, field5c;
    int field60, field64, field68, field6c;
    int field70, field74, field78, field7c;
    int field80, field84, field88, field8c;
    int field90, field94, field98, field9c;
    int fielda0, fielda4, fielda8, fieldac;
    int fieldb0, fieldb4, fieldb8, fieldbc;
    int fieldc0, fieldc4, fieldc8, fieldcc;
    int fieldd0, fieldd4, fieldd8, fielddc;
    int fielde0, fielde4, fielde8, fieldec;
    int fieldf0, fieldf4, fieldf8, fieldfc;
    int field100, field104, field108, field10c;
    int field110, field114, field118, field11c;
    int field120, field124, field128, field12c;
    int field130, field134, field138, field13c;
    int field140, field144, field148, field14c;
    int field150, field154, field158, field15c;
    int field160, field164, field168, field16c;
    PathGoalPolicy* goalPolicy;
    int field178, field17c, field180, field184;
    int field188, field18c, field190, field194;
    int field198, field19c, field1a0, field1a4;
    int field1a8, field1ac, field1b0, field1b4;
    int field1b8, field1bc, field1c0, field1c4;
    int pathState;
};

// Ask the goal policy to advance the path; mark the path failed if it declines.  src: reasoned name
void advanceCombatPath(CombatPathObject* self) {
    if (!self->goalPolicy->acceptPath(self)) {
        self->pathState = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_5

// @f4 0x14112eac0
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_6 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_5(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorFlankingMovement_6

// @f4 0x14112eb10
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement

// @f4 0x14112eb20
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement_2 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement_2(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement_2

// @f4 0x14112eb30
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement_3 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement_3(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorFlankingMovement_3

// @f4 0x14112eb40
namespace ns_CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorFlankingMovement {
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorFlankingMovement(void* value)
{
    return value;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorFlankingMovement

// @f4 0x14112eb50
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement

// @f4 0x14112ec30
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement_2 {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x14112ec30

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char string_515[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiFirstClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiLastClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiNoneClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement_2

// @f4 0x14112ed10
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement_3 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement_2(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement_2(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorFlankingMovement_3

// @f4 0x14112ee20
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFlankingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_17;
extern unsigned char CombatBehaviorTreeConditionalNode_type_17[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFlankingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_17 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_17 = CombatBehaviorTreeConditionalNode_local_static_guard_17 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_17, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_17;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFlankingMovement

// @f4 0x14112ee80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_76;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_76 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_76 = CombatBehaviorTreeNodeObjectBase_local_static_guard_76 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType

// @f4 0x14112eee0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_74;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_61[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_74 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_74 = CombatBehaviorTreeNodeObjectBase_local_static_guard_74 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_61, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_61;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetClassType

// @f4 0x14112ef40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_75;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_75 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_75 = CombatBehaviorTreeNodeObjectBase_local_static_guard_75 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType

// @f4 0x14112efa0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_77;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_62[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_77 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_77 = CombatBehaviorTreeNodeObjectBase_local_static_guard_77 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_62, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_62;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetClassType

// @f4 0x14112f000
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_73;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_73 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_73 = CombatBehaviorTreeNodeObjectBase_local_static_guard_73 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType

// @f4 0x14112f060
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_78;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_63[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_78 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_78 = CombatBehaviorTreeNodeObjectBase_local_static_guard_78 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_63, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6);
    }
    return CombatBehaviorTreeNodeObjectBase_type_63;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetClassType

// @f4 0x14112f0c0
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_10;
extern uint32_t CombatPathRequestGeneric_uiclassType_10;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_10 & 1)) {
        CombatPathRequestGeneric_local_static_guard_10 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&goalHash, "CombatPathingGoalPolicyDistract", 0, 0);
            CombatPathingGoalPolicyDistract_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&searchHash, "CombatPathingSearchPolicyDistract", 0, 0);
            CombatPathingSearchPolicyDistract_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_10 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_10;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement

// @f4 0x14112f1a0
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_8;
extern uint32_t CombatPathRequestGeneric_uiclassType_8;
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_8 & 1)) {
        CombatPathRequestGeneric_local_static_guard_8 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&goalHash, "CombatPathingGoalPolicyFlank", 0, 0);
            CombatPathingGoalPolicyFlank_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&searchHash, "CombatPathingSearchPolicyFlank", 0, 0);
            CombatPathingSearchPolicyFlank_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_8 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_8;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2

// @f4 0x14112f280
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_9;
extern uint32_t CombatPathRequestGeneric_uiclassType_9;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_9 & 1)) {
        CombatPathRequestGeneric_local_static_guard_9 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&goalHash, "CombatPathingGoalPolicyFlankDistant", 0, 0);
            CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_9 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_9;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3

// @f4 0x14112f360
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement {
extern uint32_t CombatPathT_local_static_guard_44;
extern uint32_t CombatPathT_uiclassType_44;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement()
{
    if ((CombatPathT_local_static_guard_44 & 1) == 0) {
        CombatPathT_local_static_guard_44 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_44 = id;
        return id;
    }
    return CombatPathT_uiclassType_44;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement

// @f4 0x14112f3f0
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_2 {
extern uint32_t CombatPathT_local_static_guard_36;
extern uint32_t CombatPathT_uiclassType_36;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_2()
{
    if ((CombatPathT_local_static_guard_36 & 1) == 0) {
        CombatPathT_local_static_guard_36 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_36 = id;
        return id;
    }
    return CombatPathT_uiclassType_36;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_2

// @f4 0x14112f480
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_3 {
extern uint32_t CombatPathT_local_static_guard_40;
extern uint32_t CombatPathT_uiclassType_40;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_3()
{
    if ((CombatPathT_local_static_guard_40 & 1) == 0) {
        CombatPathT_local_static_guard_40 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_40 = id;
        return id;
    }
    return CombatPathT_uiclassType_40;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_3

// @f4 0x14112f510
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_4 {
extern uint32_t CombatPathT_local_static_guard_43;
extern uint32_t CombatPathT_uiclassType_43;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_4()
{
    if ((CombatPathT_local_static_guard_43 & 1) == 0) {
        CombatPathT_local_static_guard_43 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_43 = id;
        return id;
    }
    return CombatPathT_uiclassType_43;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_4

// @f4 0x14112f5a0
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_5 {
extern uint32_t CombatPathT_local_static_guard_35;
extern uint32_t CombatPathT_uiclassType_35;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_5()
{
    if ((CombatPathT_local_static_guard_35 & 1) == 0) {
        CombatPathT_local_static_guard_35 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_35 = id;
        return id;
    }
    return CombatPathT_uiclassType_35;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_5

// @f4 0x14112f630
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_6 {
extern uint32_t CombatPathT_local_static_guard_39;
extern uint32_t CombatPathT_uiclassType_39;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_6()
{
    if ((CombatPathT_local_static_guard_39 & 1) == 0) {
        CombatPathT_local_static_guard_39 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_39 = id;
        return id;
    }
    return CombatPathT_uiclassType_39;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_6

// @f4 0x14112f6c0
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_7 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_42;
extern uint32_t CombatPathT_local_static_guard_42;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_7()
{
    if ((CombatPathT_local_static_guard_42 & 1) == 0) {
        CombatPathT_local_static_guard_42 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_42 = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_42;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_7

// @f4 0x14112f770
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_8 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_34;
extern uint32_t CombatPathT_local_static_guard_34;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_8()
{
    if ((CombatPathT_local_static_guard_34 & 1) == 0) {
        CombatPathT_local_static_guard_34 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_34 = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_34;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_8

// @f4 0x14112f820
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_9 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_38;
extern uint32_t CombatPathT_local_static_guard_38;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_9()
{
    if ((CombatPathT_local_static_guard_38 & 1) == 0) {
        CombatPathT_local_static_guard_38 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_38 = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_38;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_9

// @f4 0x14112f8d0
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_10 {
// Lazy, one-time computation of a cached value: the guard words keep bit 0 set once
// their companion value has been initialised. CombatPathT_GetClassType_CombatBehaviorFlankingMovement_10 has no proven name.
extern "C" {
extern uint32_t CombatPathT_local_static_guard_41;  // guard for the combined value
extern uint32_t CombatPathT_uiclassType_41;  // cached combined value
extern uint32_t CombatPath_GetClassType_local_static_guard;  // guard for the CombatPath id
extern uint32_t CombatPath_GetClassType_uiclassType;  // cached CombatPath id
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;  // guard for the CombatPathDestinationActor id
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;  // cached CombatPathDestinationActor id
extern int CombatObjectBase_GenerateClassType(const char* name);
extern int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
}

int CombatPathT_GetClassType_CombatBehaviorFlankingMovement_10() {
    const uint32_t guard = CombatPathT_local_static_guard_41;
    if ((guard & 1u) == 0) {
        CombatPathT_local_static_guard_41 = guard | 1u;

        int pathId;
        const uint32_t pathGuard = CombatPath_GetClassType_local_static_guard;
        if ((pathGuard & 1u) == 0) {
            CombatPath_GetClassType_local_static_guard = pathGuard | 1u;
            pathId = CombatObjectBase_GenerateClassType("CombatPath");
            CombatPath_GetClassType_uiclassType = pathId;
        } else {
            pathId = CombatPath_GetClassType_uiclassType;
        }

        int destId;
        const uint32_t destGuard = CombatPathDestinationActor_GetClassType_local_static_guard;
        if ((destGuard & 1u) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard = destGuard | 1u;
            destId = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
            CombatPathDestinationActor_GetClassType_uiclassType = destId;
        } else {
            destId = CombatPathDestinationActor_GetClassType_uiclassType;
        }

        const int combined = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement() ^ pathId ^ destId;
        CombatPathT_uiclassType_41 = combined;
        return combined;
    }
    return CombatPathT_uiclassType_41;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_10

// @f4 0x14112f980
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_11 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_33;
extern uint32_t CombatPathT_local_static_guard_33;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_11()
{
    if ((CombatPathT_local_static_guard_33 & 1) == 0) {
        CombatPathT_local_static_guard_33 |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_33 = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_33;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_11

// @f4 0x14112fa30
namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_12 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_37;
extern uint32_t CombatPathT_local_static_guard_37;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorFlankingMovement_12()
{
    if ((CombatPathT_local_static_guard_37 & 1) == 0) {
        CombatPathT_local_static_guard_37 |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_37 = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_37;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorFlankingMovement_12

// @f4 0x14112fae0
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement {
extern "C" {
    extern uint32_t CombatPathingRequestGeneric_local_static_guard_10;
    extern uint32_t CombatPathingRequestGeneric_uiclassType_10;
    extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
    extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
    extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;
    extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
    void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1() {
    if (!(CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&v, "CombatPathingGoalPolicyDistract", 0, 0);
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = v;
    }
    return CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
}

static __forceinline uint32_t GetPolicy2() {
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&v, "CombatPathingSearchPolicyDistract", 0, 0);
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = v;
    }
    return CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
}

static __forceinline uint32_t CalcStrCrc(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyDistract + CombatPathingSearchPolicyDistract.
// src: reasoned name
uint32_t GetPolicyHash() {
    if (!(CombatPathingRequestGeneric_local_static_guard_10 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_10 |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1() << 32) | GetPolicy2();
        CombatPathingRequestGeneric_uiclassType_10 = CalcStrCrc("CombatPathingRequestGeneric") ^ CalcPairHash(comb);
    }
    return CombatPathingRequestGeneric_uiclassType_10;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement

// @f4 0x14112fbf0
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2 {
extern "C" {
    extern uint32_t CombatPathingRequestGeneric_local_static_guard_8;
    extern uint32_t CombatPathingRequestGeneric_uiclassType_8;
    extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
    extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
    extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
    extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
    void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1() {
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&v, "CombatPathingGoalPolicyFlank", 0, 0);
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = v;
    }
    return CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}

static __forceinline uint32_t GetPolicy2() {
    if (!(CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&v, "CombatPathingSearchPolicyFlank", 0, 0);
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = v;
    }
    return CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
}

static __forceinline uint32_t CalcStrCrc(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyFlank + CombatPathingSearchPolicyFlank.
// src: reasoned name
uint32_t GetPolicyHash() {
    if (!(CombatPathingRequestGeneric_local_static_guard_8 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_8 |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1() << 32) | GetPolicy2();
        CombatPathingRequestGeneric_uiclassType_8 = CalcStrCrc("CombatPathingRequestGeneric") ^ CalcPairHash(comb);
    }
    return CombatPathingRequestGeneric_uiclassType_8;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2

// @f4 0x14112fd00
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3 {
extern "C" {
    extern uint32_t CombatPathingRequestGeneric_local_static_guard_9;
    extern uint32_t CombatPathingRequestGeneric_uiclassType_9;
    extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
    extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
    extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1() {
    if (!(CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&v, "CombatPathingGoalPolicyFlankDistant", 0, 0);
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = v;
    }
    return CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}

static __forceinline uint32_t GetPolicy2() {
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = v;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

static __forceinline uint32_t CalcStrCrc(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyFlankDistant + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash() {
    if (!(CombatPathingRequestGeneric_local_static_guard_9 & 1)) {
        CombatPathingRequestGeneric_local_static_guard_9 |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1() << 32) | GetPolicy2();
        CombatPathingRequestGeneric_uiclassType_9 = CalcStrCrc("CombatPathingRequestGeneric") ^ CalcPairHash(comb);
    }
    return CombatPathingRequestGeneric_uiclassType_9;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3

// @f4 0x14112fe10
namespace ns_CombatFlankingSearchData_GetClassType {
// The registered class id and the one-time initialization guard.
extern uint32_t CombatFlankingSearchData_GetClassType_uiclassType;
extern uint32_t CombatFlankingSearchData_GetClassType_local_static_guard;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetClassType()
{
    if ((CombatFlankingSearchData_GetClassType_local_static_guard & 1) == 0)
    {
        CombatFlankingSearchData_GetClassType_local_static_guard |= 1;
        CombatFlankingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return CombatFlankingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatFlankingSearchData_GetClassType

// @f4 0x14112fe50
namespace ns_CombatPathingGoalPolicyDistract_GetClassType {
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

uint32_t CombatPathingGoalPolicyDistract_GetClassType()
{
    if (!(CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t policyHash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&policyHash, "CombatPathingGoalPolicyDistract", 0, 0);
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = policyHash;
        return policyHash;
    }
    return CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyDistract_GetClassType

// @f4 0x14112fea0
namespace ns_CombatPathingGoalPolicyFlank_GetClassType {
extern unsigned int CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFlank", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFlank()
{
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathingGoalPolicyFlank", 0, 0);
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFlank_GetClassType

// @f4 0x14112fef0
namespace ns_CombatPathingGoalPolicyFlankDistant_GetClassType {
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* name, uint32_t encoding, uint32_t seed);

uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType()
{
    const uint32_t guard = CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
    if (!(guard & 1))
    {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard = guard | 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyFlankDistant", 0, 0);
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFlankDistant_GetClassType

// @f4 0x14112ff40
namespace ns_CombatPathingSearchPolicyDistract_GetClassType {
extern unsigned int CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;
extern unsigned int CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingSearchPolicyDistract", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingSearchPolicyDistract()
{
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathingSearchPolicyDistract", 0, 0);
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = crc;
    }
    return CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyDistract_GetClassType

// @f4 0x14112ff90
namespace ns_CombatPathingSearchPolicyFlank_GetClassType {
extern unsigned int CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
extern unsigned int CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingSearchPolicyFlank", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingSearchPolicyFlank()
{
    if (!(CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&crc, "CombatPathingSearchPolicyFlank", 0, 0);
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = crc;
    }
    return CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyFlank_GetClassType

// @f4 0x141130030
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorFlankingMovement {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorFlankingMovement

// @f4 0x141130080
namespace ns_CombatPathingGoalPolicyDistract_GetGoalLocation {
// src: REASONED copies three fields from the referenced object into the output.
bool CopyThreeDwordsFromPointerAt28(const uint32_t* const* fields, uint32_t* dest) {
    const uint32_t* values = fields[5];
    dest[0] = values[13];
    dest[1] = values[14];
    dest[2] = values[15];
    return true;
}
}   // namespace ns_CombatPathingGoalPolicyDistract_GetGoalLocation

// @f4 0x1411300a0
namespace ns_CombatPathingGoalPolicyFlankDistant_GetGoalLocation {
// Always false (a trivial override).
bool CombatPathingGoalPolicyFlankDistant_GetGoalLocation()
{
    return false;
}
}   // namespace ns_CombatPathingGoalPolicyFlankDistant_GetGoalLocation

// @f4 0x1411300b0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement {
struct DistractGoalInterface;

struct CombatPathingGoalPolicyDistract
{
    unsigned char pathRequestState[0x1d0];
    unsigned char distractInterface;
};

extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

DistractGoalInterface* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement(CombatPathingGoalPolicyDistract* request, uint32_t requestedType)
{
    uint32_t distractType;
    if ((CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingGoalPolicyDistract", 0, 0);
        distractType = hash;
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = distractType;
    }
    else
    {
        distractType = CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
    }

    if (distractType == requestedType && request)
        return reinterpret_cast<DistractGoalInterface*>(&request->distractInterface);
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement

// @f4 0x141130130
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_958[];
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_958, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_2

// @f4 0x1411301b0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_3 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_955[];
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_3(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_955, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_3

// @f4 0x141130230
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_4 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_955[];
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_4(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_955, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_4

// @f4 0x1411302b0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_5 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_957[];
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_5(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_957, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_5

// @f4 0x141130330
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_6 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_957[];
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_6(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_957, 0, 0);
        val = tmp;
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorFlankingMovement_6

// @f4 0x1411303b0
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorFlankingMovement {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorFlankingMovement()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorFlankingMovement

// @f4 0x141133120
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorFlankingMovement {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorFlankingMovement()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorFlankingMovement

// @f4 0x141133140
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement

// @f4 0x141133150
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_2 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_2();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_2(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_2

// @f4 0x141133160
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_3 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_3();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_3(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_3

// @f4 0x141133170
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_4 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_4();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_4(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_4();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_4

// @f4 0x141133180
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_5 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_5();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_5(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_5();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_5

// @f4 0x141133190
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_6 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_6();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_6(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_6();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_6

// @f4 0x1411331a0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_7 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_7();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_7(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_7();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_7

// @f4 0x1411331b0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_8 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_8();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_8(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_8();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_8

// @f4 0x1411331c0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_9 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_9();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_9(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_9();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_9

// @f4 0x1411331d0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_10 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_10();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_10(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_10();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_10

// @f4 0x1411331e0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_11 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_11();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_11(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_11();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_11

// @f4 0x1411331f0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_12 {
void CombatPathT_GetClassType_CombatBehaviorFlankingMovement_12();

void CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_12(void)
{
    CombatPathT_GetClassType_CombatBehaviorFlankingMovement_12();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorFlankingMovement_12

// @f4 0x141133200
namespace ns_CombatFlankingSearchData_GetObjectType {
// The registered class id and the one-time initialization guard.
extern uint32_t CombatFlankingSearchData_GetClassType_uiclassType;
extern uint32_t CombatFlankingSearchData_GetClassType_local_static_guard;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetObjectType()
{
    if ((CombatFlankingSearchData_GetClassType_local_static_guard & 1) == 0)
    {
        CombatFlankingSearchData_GetClassType_local_static_guard |= 1;
        CombatFlankingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return CombatFlankingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatFlankingSearchData_GetObjectType

// @f4 0x141133240
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement

// @f4 0x1411332b0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_2 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_2(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_2

// @f4 0x141133320
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_3 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_3(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 280;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_3

// @f4 0x141133390
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_4 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_4(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_4

// @f4 0x141133400
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_5 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_5(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_5

// @f4 0x141133470
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_6 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_6(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 224;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_6

// @f4 0x1411334e0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_7 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_7(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_7

// @f4 0x141133550
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_8 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_8(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_8

// @f4 0x1411335c0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_9 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_9(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 192;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_9

// @f4 0x141133630
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_10 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_10(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_10

// @f4 0x1411336a0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_11 {
extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_11(void* a1, int a2)
{
    int& flag = CombatPathDestinationActor_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_11

// @f4 0x141133710
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_12 {
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t string_513[];
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_12(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(string_513);
        CombatPathDestinationLocation_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 136;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorFlankingMovement_12

// @f4 0x141133780
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement {
struct PathRequest;

struct CombatPath
{
    PathRequest* GetRequest()
    {
        return reinterpret_cast<PathRequest*>(reinterpret_cast<uint8_t*>(this) + 0x110);
    }
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement(CombatPath* path);

PathRequest* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement(CombatPath* path, uint32_t requestType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement(path) == requestType && path)
        return path->GetRequest();
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement

// @f4 0x1411337c0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_2 {
extern "C" uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2(void* self);

extern "C" void* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_2(void* self, uint32_t value)
{
    uint32_t result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2(self);
    if (result == value && self != nullptr) {
        return reinterpret_cast<uint8_t*>(self) + 0x110;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141133800
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_3 {
// The path part of a combat path object.
struct CombatPathBase
{
    uint8_t pathData[0xd0];
};

// The destination interface of a combat path object.
struct CombatPathDestination
{
    uint64_t destinationData;
};

// A combat path combining a path with a destination (CombatPathT, RTTI).
struct CombatPath : CombatPathBase, CombatPathDestination
{
    CombatPathDestination* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_3(uint32_t type);
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(CombatPath* path);

// Returns the destination interface when the path is of the requested type, otherwise null.
CombatPathDestination* CombatPath::CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_3(uint32_t type)
{
    CombatPath* path = this;
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(path) == type)
        return static_cast<CombatPathDestination*>(path);
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141133840
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_4 {
struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_4(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement() == typeId && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_4

// @f4 0x141133880
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_5 {
struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_5(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2() == typeId && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_5

// @f4 0x1411338c0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_6 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_6(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_6

// @f4 0x141133900
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_7 {
// CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_7: combat path, virtual function slot 16: returns the path's request interface
// when the requested kind is this path's kind, null otherwise.

struct CombatPathPrimary
{
    unsigned char data[0xb8];
};

struct CombatPathRequestInterface
{
    unsigned char data[0x8];
};

struct CombatPathWithRequest : public CombatPathPrimary, public CombatPathRequestInterface
{
    CombatPathRequestInterface* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_7(int a_kind);
    int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
};

CombatPathRequestInterface* CombatPathWithRequest::CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_7(int a_kind)
{
    CombatPathWithRequest* self = this;
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement() == a_kind) {
        return self;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_7

// @f4 0x141133940
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_8 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_8(TypedObjectb8* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_8

// @f4 0x141133980
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_9 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_9(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_9

// @f4 0x1411339c0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_10 {
struct Actor
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement(Actor* object);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_10(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement(object) == typeId && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_10

// @f4 0x141133a00
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_11 {
struct Actor
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2(Actor* object);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_11(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2(object) == typeId && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_11

// @f4 0x141133a40
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_12 {
int CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(void* a1);

void* CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_12(void* a1, int a2)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorFlankingMovement_12

// @f4 0x141133a80
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlankingMovement(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement

// @f4 0x141133a90
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_2 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlankingMovement_2(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_2

// @f4 0x141133aa0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_3 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlankingMovement_3(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_3

// @f4 0x141133ab0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_4 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlankingMovement_4(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_4

// @f4 0x141133ac0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_5 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlankingMovement_5(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_5

// @f4 0x141133ad0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_6 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorFlankingMovement_6(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_6

// @f4 0x141133ae0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_7 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlankingMovement_7() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_7

// @f4 0x141133b20
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_8 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlankingMovement_8() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_8

// @f4 0x141133b60
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_9 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlankingMovement_9() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_9

// @f4 0x141133ba0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_10 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlankingMovement_10() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_10

// @f4 0x141133be0
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_11 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlankingMovement_11() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_11

// @f4 0x141133c20
namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_12 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorFlankingMovement_12() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorFlankingMovement_12

// @f4 0x141133c90
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement {
// CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement

// @f4 0x141133ca0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_2 {
// CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_2: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_2(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141133cb0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_3 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_3(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141133cc0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_4 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_4

// @f4 0x141133cd0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_5 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_5(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_5

// @f4 0x141133ce0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_6 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_6(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_6

// @f4 0x141133cf0
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_7 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_7(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_7

// @f4 0x141133d00
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_8 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_8(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_8

// @f4 0x141133d10
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_9 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_9(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_9

// @f4 0x141133d20
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_10 {
void *CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_10(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x80);
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_10

// @f4 0x141133d30
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_11 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_11(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_11

// @f4 0x141133d40
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_12 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_12(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorFlankingMovement_12

// @f4 0x141133d50
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement {
__int64 CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement

// @f4 0x141133d60
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement_2 {
__int64 CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141133d70
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement_3 {
__int64 CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement_3(const __int64* value)
{
    return *value;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141133d80
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement {
// CombatPathT_GetRequest_CombatBehaviorFlankingMovement: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatBehaviorFlankingMovement(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement

// @f4 0x141133d90
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_2 {
// CombatPathT_GetRequest_CombatBehaviorFlankingMovement_2: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long CombatPathT_GetRequest_CombatBehaviorFlankingMovement_2(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141133da0
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_3 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_3(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141133db0
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_4 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_4(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_4

// @f4 0x141133dc0
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_5 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_5(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_5

// @f4 0x141133dd0
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_6 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_6(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_6

// @f4 0x141133de0
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_7 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_7(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_7

// @f4 0x141133df0
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_8 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_8(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_8

// @f4 0x141133e00
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_9 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_9(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_9

// @f4 0x141133e10
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_10 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_10(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_10

// @f4 0x141133e20
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_11 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_11(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_11

// @f4 0x141133e30
namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_12 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatBehaviorFlankingMovement_12(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorFlankingMovement_12

// @f4 0x141133e40
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement

// @f4 0x141133e50
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_2 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_2(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_2

// @f4 0x141133e60
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_3 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_3(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_3

// @f4 0x141133e70
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_4 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_4(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_4

// @f4 0x141133e80
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_5 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_5(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_5

// @f4 0x141133e90
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_6 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_6(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_6

// @f4 0x141133ea0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_7 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_7(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_7

// @f4 0x141133eb0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_8 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_8(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_8

// @f4 0x141133ec0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_9 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_9(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_9

// @f4 0x141133ed0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_10 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_10(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_10

// @f4 0x141133ee0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_11 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_11(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_11

// @f4 0x141133ef0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_12 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();

void CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_12(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorFlankingMovement_12

// @f4 0x141133f00
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement {
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, uint32_t arg3, uint32_t arg4);

struct Policy;

struct Owner {
    uint8_t unk000[0x200];
    Policy * policy;
};

// The distract search policy part of the object when the type id names it, otherwise nothing.
Policy* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement(Owner* owner, uint32_t typeId)
{
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&id, "CombatPathingSearchPolicyDistract", 0, 0);
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = id;
    }
    if (CombatPathingSearchPolicyDistract_GetClassType_uiclassType == typeId && owner)
        return reinterpret_cast<Policy*>(&owner->policy);
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement

// @f4 0x141133f80
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_2 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_959[];
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_959, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 512;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_2

// @f4 0x141134000
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_3 {
struct FlankSearchInterface;

struct CombatPathingSearchPolicyFlank
{
    unsigned char pathRequestState[0x208];
    unsigned char flankInterface;
};

extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

FlankSearchInterface* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_3(CombatPathingSearchPolicyFlank* request, uint32_t requestedType)
{
    uint32_t flankType;
    if ((CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, "CombatPathingSearchPolicyFlank", 0, 0);
        flankType = hash;
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = flankType;
    }
    else
    {
        flankType = CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
    }

    if (flankType == requestedType && request)
        return reinterpret_cast<FlankSearchInterface*>(&request->flankInterface);
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_3

// @f4 0x141134080
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_4 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_956[];
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_4(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_956, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 520;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_4

// @f4 0x141134100
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_5 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_537[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_5(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_537, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_5

// @f4 0x141134180
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_6 {
extern "C" {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t string_537[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_6(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&tmp, string_537, 0, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorFlankingMovement_6

// @f4 0x141134200
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlankingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_17;
extern unsigned char CombatBehaviorTreeConditionalNode_type_17[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlankingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_17 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_17 = CombatBehaviorTreeConditionalNode_local_static_guard_17 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_17, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFlankingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_17;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFlankingMovement

// @f4 0x141134260
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_76;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_76 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_76 = CombatBehaviorTreeNodeObjectBase_local_static_guard_76 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetType

// @f4 0x1411342c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_74;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_61[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_74 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_74 = CombatBehaviorTreeNodeObjectBase_local_static_guard_74 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_61, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_61;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetType

// @f4 0x141134320
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_75;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_75 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_75 = CombatBehaviorTreeNodeObjectBase_local_static_guard_75 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_3);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetType

// @f4 0x141134380
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_77;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_62[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_77 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_77 = CombatBehaviorTreeNodeObjectBase_local_static_guard_77 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_62, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_62;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetType

// @f4 0x1411343e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_73;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_73 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_73 = CombatBehaviorTreeNodeObjectBase_local_static_guard_73 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_5);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetType

// @f4 0x141134440
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_78;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_63[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_78 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_78 = CombatBehaviorTreeNodeObjectBase_local_static_guard_78 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_63, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankingMovement_6);
    }
    return CombatBehaviorTreeNodeObjectBase_type_63;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetType

// @f4 0x1411344a0
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();

void CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement

// @f4 0x1411344b0
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement_2 {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();

void CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement_2(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_2();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement_2

// @f4 0x1411344c0
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement_3 {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();

void CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement_3(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorFlankingMovement_3();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorFlankingMovement_3

// @f4 0x141134530
namespace ns_CombatPathingGoalPolicyFlank_IsGoal {
extern "C" bool CombatPathingGoalPolicyFindTargetLocation_IsGoal(void* self);

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    void* ptr30;
};

struct Cls_aux {
    uint8_t unk00[0x68];
    uint32_t field68;
};

struct Cls_vt {
    uint8_t unk00[0x118];
    void* ptr118;
};

struct Cls_118 {
    uint8_t unk00[0x48];
    uint32_t field48;
};

struct Cls_58 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" uint32_t CombatPathingGoalPolicyFlank_IsGoal(Cls* self)
{
    uint32_t result = 0;
    void* p = self->ptr28;
    if (p != nullptr) {
        if (static_cast<Cls_aux*>(p)->field68 == 3) {
            result = 1;
        }
    } else {
        result = CombatPathingGoalPolicyFindTargetLocation_IsGoal(self) ? 1U : 0U;
    }
    if (result == 1) {
        Cls_vt* vt = static_cast<Cls_vt*>(self->vtable);
        Cls_58* r = static_cast<Cls_58*>(self->ptr30);
        Cls_118* q = static_cast<Cls_118*>(vt->ptr118);
        uint32_t v = q->field48 & 0xF;
        r->field58 = v;
    }
    return result;
}
}   // namespace ns_CombatPathingGoalPolicyFlank_IsGoal

// @f4 0x141134590
namespace ns_CombatPathingGoalPolicyFlankDistant_IsGoal {
struct BSFastNavmeshTriHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;
    uint32_t iLocationState;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

class CombatPathingGoalPolicy
{
public:
    uint64_t unk00;
};

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fFlankDistance;
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x141134590
bool CombatPathingGoalPolicyFlankDistant::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    NiPoint3 delta;
    delta.x = arNode.Position.x - GoalLocation.x;
    delta.y = arNode.Position.y - GoalLocation.y;
    delta.z = arNode.Position.z - GoalLocation.z;
    float distanceSq = delta.x * delta.x;
    distanceSq += delta.y * delta.y;
    distanceSq += delta.z * delta.z;
    bool result = false;
    __assume(distanceSq == distanceSq);
    if (distanceSq > fFlankDistance * fFlankDistance)
    {
        NiPoint3 direction;
        direction.x = StartLocation.x - GoalLocation.x;
        direction.z = StartLocation.z - GoalLocation.z;
        direction.y = StartLocation.y - GoalLocation.y;
        delta.y *= direction.y;
        delta.x *= direction.x;
        delta.z *= direction.z;
        if (!(delta.y + delta.x + delta.z >= 0.0f))
            result = true;
    }
    return result;
}
}   // namespace ns_CombatPathingGoalPolicyFlankDistant_IsGoal

// @f4 0x141134760
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_3 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_3

// @f4 0x141134820
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_4 {
// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_4

// @f4 0x1411348e0
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_5 {
extern "C" uint8_t CombatPathingGoalPolicyFlankDistant_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_2(Object* self, void* param)
{
    uint32_t result = CombatPathingGoalPolicyFlankDistant_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_5

// @f4 0x141134950
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_6 {
extern "C" uint8_t CombatPathingGoalPolicyFlankDistant_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* self);

struct Object {
    uint8_t unk000[0x1c0];
    void* field1c0;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_3(Object* self, void* param)
{
    uint32_t result = CombatPathingGoalPolicyFlankDistant_IsGoal(self->field1d0, (uint8_t*)param + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, param);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->field1c0 = param;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorFlankingMovement_6

// @f4 0x141134ad0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorChase_LoadGame(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x20;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
    }
    CombatBehaviorChase_LoadGame(object->base + object->unknown120, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_LoadGame

// @f4 0x141134bb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFlank_LoadGame(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x20;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
    }
    CombatBehaviorFlank_LoadGame(object->base + object->unknown120, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_LoadGame

// @f4 0x141134cf0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_LoadGame {
struct Buffer
{
    char* base;             // 0x00
    uint32_t pad8;
    uint32_t used;          // 0x0c
    char pad[0x110];
    uint32_t childOffset;   // 0x120
};

extern const float real_7f7fffff;
extern const float real_3e800000;

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size) throw();
void CombatBehaviorWatchTarget_ctor(void* obj, float a, float b, uint32_t c) throw();
void CombatBehaviorWatchTarget_LoadGame(void* obj, void* arg) throw();

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_LoadGame(void* self, Buffer* buffer, void* arg)
{
    uint32_t end = buffer->used + 0x10;
    CombatBehaviorStack_CheckBuffer(buffer, end);
    uint32_t start = buffer->used;
    buffer->used = end;
    void* obj = buffer->base + start;
    if (obj) {
        CombatBehaviorWatchTarget_ctor(obj, real_3e800000, real_7f7fffff, 0);
    }
    CombatBehaviorWatchTarget_LoadGame(buffer->base + buffer->childOffset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_LoadGame

// @f4 0x141134f40
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;


struct SubRecord38
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load_CombatObject(LoadSource* a_source);
void CombatPathingSearchPolicyFlank_LoadGame(SubRecord38* a_record, LoadSource* a_source);

class LoadedObject;

void CombatPathRequest_LoadGame_CombatBehaviorFlankingMovement(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame_CombatBehaviorFlankingMovement, then the object pointer at +0x30 and the record at +0x38 from the source.
class LoadedObject
{
public:
	void CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	SubRecord38            m_record;  // 38
};

void LoadedObject::CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement(LoadSource* a_source)
{
	CombatPathRequest_LoadGame_CombatBehaviorFlankingMovement(this, a_source);
	m_object = CombatObjectT_Load_CombatObject(a_source);
	CombatPathingSearchPolicyFlank_LoadGame(&m_record, a_source);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement

// @f4 0x141134fa0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatFlankingSearchData)
class CombatFlankingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;
class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyFlank
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatFlankingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatFlankingSearchData> spSearchData;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyFlank
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown_SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x141134fa0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2

// @f4 0x141135010
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_3 {
uint64_t CombatPathRequest_LoadGame_CombatBehaviorFlankingMovement_3();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_3(uint64_t arg1, uint64_t arg2)
{
    CombatPathRequest_LoadGame_CombatBehaviorFlankingMovement_3();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x28, 4, 4);
    return CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x30, arg2);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_3

// @f4 0x141135240
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_2 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_2

// @f4 0x1411353b0
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_3 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411353b0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_3

// @f4 0x141135730
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_5 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_5

// @f4 0x1411358a0
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_6 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411358a0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_6

// @f4 0x141135c10
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_8 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorFlankingMovement_2(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_8

// @f4 0x141135d80
namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_9 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x141135d80
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorFlankingMovement_9

// @f4 0x141137030
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_SaveGame {
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* ptr);
extern "C" void AITimer_SaveGame(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x120];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_SaveGame(Cls* self, void* arg2, void* arg3)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg2);
    uint8_t* p = base + *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(p));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(p + 8));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(p + 0x10));
    AITimer_SaveGame(p + 0x18, arg3);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_SaveGame

// @f4 0x141137080
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_SaveGame {
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x120];
    uint32_t offset;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_SaveGame(Cls* self, void* arg, void* out)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg);
    uint8_t* p = base + *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x120);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(out, *reinterpret_cast<void**>(p));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(out, *reinterpret_cast<void**>(p + 8));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(out, *reinterpret_cast<void**>(p + 0x10));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(out, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_SaveGame

// @f4 0x1411370d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_SaveGame {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(FrameSaveStream* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_SaveGame(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, entry->first);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_SaveGame

// @f4 0x141137110
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_SaveGame(void* self, void* arg2, void* arg3)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint8_t**>(arg2)) + offset;
    AITimer_SaveGame(obj + 8, arg3);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(obj));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(obj + 0x10));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_SaveGame

// @f4 0x141137160
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorWatchTarget_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorWatchTarget_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_SaveGame

// @f4 0x141137180
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement

// @f4 0x1411371e0
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement_2 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement_2(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement_2

// @f4 0x141137240
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement_3 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement_3(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorFlankingMovement_3

// @f4 0x1411372a0
namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement {
struct RefObject
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct Local;

struct LocalVtable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Local* self, RefObject** slot);
};

struct Local
{
    LocalVtable* vtable;
    uint64_t unk08;
};

struct Object
{
    RefObject* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
    void* unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
    void* unk58;
};

void PathingStreamSaveGame_ctor(Local* local);
void PathingStreamSaveGame_dtor(Local* local);
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* context, void* value);
void CombatPathingSearchPolicyStandard_SaveGame(void* field, void* context);

void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(Object* object, void* context)
{
    {
        Local local;
        PathingStreamSaveGame_ctor(&local);

        RefObject* slot = object->ptr;
        if (slot != 0)
            _InterlockedIncrement(&slot->refCount);

        local.vtable->unk60(&local, &slot);

        RefObject* released = slot;
        if (released != 0 && _InterlockedDecrement(&released->refCount) == 0)
            released->Release(1);

        PathingStreamSaveGame_dtor(&local);
    }

    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(context, object->unk30);
    CombatPathingSearchPolicyStandard_SaveGame(&object->unk38, context);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(context, object->unk58);
    return CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(context, object->unk50);
}
}   // namespace ns_CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement

// @f4 0x141137490
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(self + 272, arg);
    CombatPathDestinationActor_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement

// @f4 0x141137570
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_2 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_2(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(self + 272, arg);
    CombatPathDestinationActor_SaveGame(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_2

// @f4 0x141137650
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_3 {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_3(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(self + 208, arg);
    CombatPathDestinationLocation_SaveGame(self + 280, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_3

// @f4 0x141137730
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_4 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_4(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(self + 216, arg);
    CombatPathDestinationActor_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_4

// @f4 0x141137810
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_5 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_5(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(self + 216, arg);
    CombatPathDestinationActor_SaveGame(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_5

// @f4 0x1411378f0
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_6 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_6(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(self + 152, arg);
    CombatPathDestinationLocation_SaveGame(self + 224, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_6

// @f4 0x1411379d0
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_7 {
// src: RTTI. CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,
// CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>::Save, virtual slot 3.
// Saves the path's state into a pathing stream.

void CombatCoveredPath_SaveGame(void* path, void* stream);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(void* coveredPath, void* stream);
void CombatPathDestinationActor_SaveGame(void* request, void* stream);
void PathingStreamSaveGame_ctor(void* writer, void* stream);
void PathingStreamSaveGame_dtor(void* writer);
bool CombatPathManager_GetPath_CombatPath(void* manager, void* path, void** result);
void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* lock, void* flag);
void MemoryManager_Deallocate(void* allocator, void* object, unsigned char freeFlags);

extern void* BSTSingletonSDMBase_pinstanceS_112;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

typedef volatile long AtomicRefCount;

struct WriterArea {
    void* vtable;
    void* stream;
};

// Stream writer with a vtable; the vtable slot used below writes an object reference into the stream.
class BSPathingStreamWrite {
public:
    virtual void streamOperation00() = 0;
    virtual void streamOperation01() = 0;
    virtual void streamOperation02() = 0;
    virtual void streamOperation03() = 0;
    virtual void streamOperation04() = 0;
    virtual void streamOperation05() = 0;
    virtual void streamOperation06() = 0;
    virtual void streamOperation07() = 0;
    virtual void streamOperation08() = 0;
    virtual void streamOperation09() = 0;
    virtual void streamOperation10() = 0;
    virtual void streamOperation11() = 0;
    virtual void streamOperation12() = 0;
    virtual void writeObject(void** result) = 0;
};

// The subset of the path layout this function touches.
class CombatPathTDistract {
public:
    char beforeState[0x40];
    uint32_t state;
    char beforeRequest[0x34];
    char request[0x40];
    char destination[0x40];

    void Save(BSPathingStreamWrite* stream);
};

void CombatPathTDistract::Save(BSPathingStreamWrite* stream) {
    CombatCoveredPath_SaveGame(this, stream);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(destination, stream);
    CombatPathDestinationActor_SaveGame(request, stream);

    if (state != 8)
        return;

    WriterArea writerArea;
    PathingStreamSaveGame_ctor(&writerArea, stream);

    void* result = nullptr;
    CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &result);
    reinterpret_cast<BSPathingStreamWrite*>(&writerArea)->writeObject(&result);

    void* object = result;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<AtomicRefCount*>(object)) == 0) {
            BSPathingSolution_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    PathingStreamSaveGame_dtor(&writerArea);
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_7

// @f4 0x141137aa0
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_8 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_7(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(self + 184, arg);
    CombatPathDestinationActor_SaveGame(self + 120, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_8

// @f4 0x141137b70
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_9 {
extern "C" {
void CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_8(uint8_t* self, void* arg)
{
    CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(self + 120, arg);
    CombatPathDestinationLocation_SaveGame(self + 192, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_9

// @f4 0x141137c40
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_10 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_9(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(self + 128, arg);
    CombatPathDestinationActor_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_10

// @f4 0x141137d10
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_11 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(void* p, void* arg);
void CombatPathDestinationActor_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_10(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(self + 128, arg);
    CombatPathDestinationActor_SaveGame(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_11

// @f4 0x141137de0
namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_12 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(void* p, void* arg);
void CombatPathDestinationLocation_SaveGame(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorFlankingMovement_11(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3(self + 64, arg);
    CombatPathDestinationLocation_SaveGame(self + 136, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorFlankingMovement_12

// @f4 0x141137eb0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement {
struct Object;

struct Member198_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
	unsigned __int64 u1b0;
	unsigned __int64 u1b8;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(unsigned __int64, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u190);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k198, auiArg1);
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u1b8);
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(auiArg1, apThis->u1b0);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement

// @f4 0x141137f10
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void CombatPathingRequest_SaveGame(const void* self, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingGoalPolicyFindTargetLocation_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buf, void* ptr);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

class CombatPathingGoalPolicyFlank {
public:
    uint8_t base[0x30];
    void* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(base, buf);
        CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buf, obj);
    }
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t base[0x18];
    void* obj1;
    void* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
        CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buf, obj2);
        CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buf, obj1);
    }
};

template <class GoalT, class SearchT>
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void SaveGame_141137f10(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::SaveGame_141137f10(BGSSaveGameBuffer* buf) const {
    CombatPathingRequest_SaveGame(this, buf);
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2

// @f4 0x141137f90
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3 {
struct Object;

struct Member168_Object
{
	char data[0x28];
};

struct Member190_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member190_Object k190;
};

void CombatPathingRequest_SaveGame();
void CombatPathingGoalPolicyFlankDistant_SaveGame(void*, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_2(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatPathingGoalPolicyFlankDistant_SaveGame(&apThis->k168, auiArg1);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k190, auiArg1);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorFlankingMovement_3

// @f4 0x141137fd0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorFlankingMovement {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorFlankingMovement(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorFlankingMovement(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorFlankingMovement

// @f4 0x141138090
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_65d78d84(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_65d78d84(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_65d78d84(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    DistractTarget* pTarget;
    DistractHelper* pHelper;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138090
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pTarget->Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement

// @f4 0x141138350
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement_2 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_65d78d84(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_65d78d84(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_65d78d84(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    DistractTarget* pTarget;
    DistractHelper* pHelper;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138350
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pTarget->Location;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement_2

// @f4 0x141138c30
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement_5 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlankDistant {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138c30
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement_5

// @f4 0x141138da0
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement_6 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFlankDistant {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138da0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorFlankingMovement_6

// @f4 0x141139700
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyDistract_Setup {
// src: PC_PDB_2019 0x141139700 (declaration types; members are read and written at byte offsets)

extern float fCombatFlankingGoalAngleNear_uValue_str;
float CombatTunnelPathController_CalculateTunnelCost(uint8_t*);
void CombatFlankingSearchData_Setup(uint8_t*, uint8_t*, uint8_t*);
void CombatPathingSearchPolicyFlank_Setup(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyDistract_Setup(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    float r2;
    CombatPathingSearchPolicyFlank_Setup(self, a1);
    CombatFlankingSearchData_Setup((uint8_t*)*(uint64_t*)(self + 0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x168) + (uint64_t)0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x170) + (uint64_t)0x58));
    CombatPathingSearchPolicyFlank_Setup(self, a1);
    *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x44) = fCombatFlankingGoalAngleNear_uValue_str;
    t0 = *(uint64_t*)(self);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x170);
    r2 = CombatTunnelPathController_CalculateTunnelCost((uint8_t*)t1);
    *(uint8_t*)(self + 0x5c) = (uint8_t)0x0;
    *(float*)(self + 0x58) = r2;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyDistract_Setup

// @f4 0x141139780
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyFlank_Setup {
void CombatPathingSearchPolicyFlank_Setup();
float CombatTunnelPathController_CalculateTunnelCost(void* object);

struct Nested
{
    uint8_t unknown000[0x170];
    void* unknown170;
};

struct Object
{
    Nested* nested;
    uint8_t unknown008[0x50];
    float value058;
    uint8_t flag05c;
};

void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyFlank_Setup(Object* object)
{
    CombatPathingSearchPolicyFlank_Setup();
    void* target = object->nested->unknown170;
    float result = CombatTunnelPathController_CalculateTunnelCost(target);
    object->flag05c = 0;
    object->value058 = result;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyFlank_Setup

// @f4 0x1411397c0
namespace ns_CombatPathingSearchPolicyDistract_Setup {
extern "C" void CombatPathingSearchPolicyFlank_Setup(void* self, void* arg);
extern "C" void CombatFlankingSearchData_Setup(void* a, void* b, void* c);
extern "C" float fCombatFlankingGoalAngleNear_uValue_str;

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void CombatPathingSearchPolicyDistract_Setup(Cls* self, void* arg)
{
    CombatPathingSearchPolicyFlank_Setup(self, arg);
    void* v0 = self->unk00;
    void* v18 = self->unk18;
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x170);
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x168);
    rdx = reinterpret_cast<uint8_t*>(rdx) + 0x18;
    r8 = reinterpret_cast<uint8_t*>(r8) + 0x58;
    CombatFlankingSearchData_Setup(v18, rdx, r8);
    CombatPathingSearchPolicyFlank_Setup(self, arg);
    void* rax = self->unk18;
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0x44) = fCombatFlankingGoalAngleNear_uValue_str;
}
}   // namespace ns_CombatPathingSearchPolicyDistract_Setup

// @f4 0x141139820
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement

// @f4 0x141139830
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_2 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_2(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_2

// @f4 0x141139840
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_3 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_3(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 280, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_3

// @f4 0x141139850
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_4 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_4(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_4

// @f4 0x141139860
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_5 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_5(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_5

// @f4 0x141139870
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_6 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_6(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 224, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_6

// @f4 0x141139880
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_7 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_7(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_7

// @f4 0x141139890
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_8 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_8(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_8

// @f4 0x1411398a0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_9 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_9(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 192, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_9

// @f4 0x1411398b0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_10 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_10(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_10

// @f4 0x1411398c0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_11 {
// src: reasoned name

void* CombatPathDestinationActor_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_11(char* rcx)
{
    return CombatPathDestinationActor_SetupRequest(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_11

// @f4 0x1411398d0
namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_12 {
// src: reasoned name

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_12(char* rcx)
{
    return CombatPathDestinationLocation_SetupRequest(rcx + 136, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorFlankingMovement_12

// @f4 0x1411398e0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement

// @f4 0x1411398f0
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement_2 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement_2()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141139900
namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement_3 {
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement_3()
{
}
}   // namespace ns_CombatPathRequest_SetupRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141139910
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement

// @f4 0x141139920
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_2 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_2()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141139930
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_3 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_3()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141139940
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_4 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_4()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_4

// @f4 0x141139950
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_5 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_5()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_5

// @f4 0x141139960
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_6 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_6()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_6

// @f4 0x141139970
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_7 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_7()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_7

// @f4 0x141139980
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_8 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_8()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_8

// @f4 0x141139990
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_9 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_9()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_9

// @f4 0x1411399a0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_10 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_10()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_10

// @f4 0x1411399b0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_11 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_11()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_11

// @f4 0x1411399c0
namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_12 {
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_12()
{
}
}   // namespace ns_CombatPathT_SetupRequest_CombatBehaviorFlankingMovement_12

// @f4 0x1411399d0
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement {
extern "C" bool CombatPathingRequest_SetupSearch(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyDistract(void* sink);
extern "C" void CombatPathingGoalPolicyDistract_operator_assign(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyDistract(void* sink);
extern "C" void CombatPathingSearchPolicyFlank_operator_assign(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x168];
    uint8_t unk168[0x30];
    uint8_t unk198[0x8];
};

extern "C" bool CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement(Cls* self, void* sink)
{
    bool result = CombatPathingRequest_SetupSearch(self, sink);
    if (result) {
        void* p1 = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyDistract(sink);
        if (p1 != nullptr) {
            CombatPathingGoalPolicyDistract_operator_assign(p1, &self->unk168);
        }
        void* p2 = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyDistract(sink);
        if (p2 != nullptr) {
            CombatPathingSearchPolicyFlank_operator_assign(p2, &self->unk198);
        }
    }
    return result;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement

// @f4 0x141139a40
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_2 {
// Layout of the combat pathing request: only the policy subobjects this method touches are named.
// src: RTTI, ?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank
struct CombatPathingRequest {
    char reserved[0x168];
    void* goalPolicy;   // +0x168
    char reserved2[0x30];
    void* searchPolicy; // +0x1a0
};

bool CombatPathingRequest_SetupSearch(void* a1, void* a2);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlank(void* a1);
void CombatPathingGoalPolicyFlank_operator_assign(void* a1, void* a2);
void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyFlank(void* a1);
void CombatPathingSearchPolicyFlank_operator_assign(void* a1, void* a2);

bool CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_2(void* self, void* arg)
{
    CombatPathingRequest* request = (CombatPathingRequest*)self;
    const bool ok = CombatPathingRequest_SetupSearch(self, arg);
    if (ok) {
        void* goal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlank(arg);
        if (goal) {
            CombatPathingGoalPolicyFlank_operator_assign(goal, &request->goalPolicy);
        }
        void* search = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyFlank(arg);
        if (search) {
            CombatPathingSearchPolicyFlank_operator_assign(search, &request->searchPolicy);
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_2

// @f4 0x141139ab0
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_3 {
// src: reasoned name unknown; kept as the placeholder.

// Four packed values of the goal policy.
struct GoalValues {
    GoalValues& operator=(const GoalValues& arOther)
    {
        uiA = arOther.uiA;
        uiB = arOther.uiB;
        uiC = arOther.uiC;
        uiD = arOther.uiD;
        return *this;
    }
    uint32_t uiA;
    uint32_t uiB;
    uint32_t uiC;
    uint32_t uiD;
};

// The settings of the flank-distant goal policy.
struct CombatPathingGoalPolicyFlankDistant {
    CombatPathingGoalPolicyFlankDistant& operator=(const CombatPathingGoalPolicyFlankDistant& arOther)
    {
        uiTarget = arOther.uiTarget;
        uiX = arOther.uiX;
        uiY = arOther.uiY;
        uiZ = arOther.uiZ;
        Values = arOther.Values;
        return *this;
    }

    uint64_t uiTarget;
    uint32_t uiX;
    uint32_t uiY;
    uint32_t uiZ;
    GoalValues Values;
};

// The settings of the standard search policy.
class CombatPathingSearchPolicyStandard {
public:
    uint64_t auiData[3];
};

class CombatNavmeshSearch {
public:
    template <class T>
    T* GetSearchPolicy();
};

template <>
CombatPathingSearchPolicyStandard* CombatNavmeshSearch::GetSearchPolicy<CombatPathingSearchPolicyStandard>();

struct Request;

bool CombatPathingRequest_SetupSearch(Request* apRequest, CombatNavmeshSearch* apSearch);
CombatPathingGoalPolicyFlankDistant* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearch* apSearch);

// A pathing request that carries its goal and search policy settings.
struct Request {
    uint8_t unk000[0x168];
    CombatPathingGoalPolicyFlankDistant GoalPolicy;
    CombatPathingSearchPolicyStandard SearchPolicy;

    bool CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_3(CombatNavmeshSearch* apSearch);
};

// Sets the search up, then copies this request's policy settings into the search's policies.
bool Request::CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_3(CombatNavmeshSearch* apSearch)
{
    bool bResult = CombatPathingRequest_SetupSearch(this, apSearch);
    if (bResult) {
        if (CombatPathingGoalPolicyFlankDistant* pGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlankDistant(apSearch))
            *pGoal = GoalPolicy;
        if (CombatPathingSearchPolicyStandard* pSearch = apSearch->GetSearchPolicy<CombatPathingSearchPolicyStandard>())
            *pSearch = SearchPolicy;
    }
    return bResult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatBehaviorFlankingMovement_3

// @f4 0x141139e20
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement

// @f4 0x141139e30
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_2 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_2(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_2

// @f4 0x141139e40
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_3 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_3(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_3

// @f4 0x141139e50
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_4 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_4(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_4

// @f4 0x141139e60
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_5 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_5(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_5

// @f4 0x141139e70
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_6 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_6(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_6

// @f4 0x141139e80
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_7 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_7(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_7

// @f4 0x141139e90
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_8 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_8(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_8

// @f4 0x141139ea0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_9 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_9(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_9

// @f4 0x141139eb0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_StartRequest_CombatBehaviorFlankingMovement_10();
};

void CombatPathRequest_Start_CombatBehaviorFlankingMovement(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_StartRequest_CombatBehaviorFlankingMovement_10()
{
    CombatPathRequest_Start_CombatBehaviorFlankingMovement(&member, this);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_10

// @f4 0x141139ec0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_11 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_StartRequest_CombatBehaviorFlankingMovement_11();
};

void CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_StartRequest_CombatBehaviorFlankingMovement_11()
{
    CombatPathRequest_Start_CombatBehaviorFlankingMovement_2(&member, this);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_11

// @f4 0x141139ed0
namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_12 {
// src: reasoned name

void* CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorFlankingMovement_12(char* rcx)
{
    return CombatPathRequest_Start_CombatBehaviorFlankingMovement_3(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatBehaviorFlankingMovement_12

// @f4 0x141139ee0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement

// @f4 0x141139f30
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_2 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_2(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_2

// @f4 0x141139f80
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_3 {
struct Path;

class PathPolicy {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool IsComplete(Path* path);
};

struct Path {
    bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_3();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    void* result;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    PathPolicy* policy;
};

// Whether the path is done: it already has a result, or its policy says so.
bool Path::CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_3()
{
    bool done = result != 0;
    if (!done) {
        if (policy->IsComplete(this)) {
            done = true;
        }
    }
    return done;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_3

// @f4 0x141139fd0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_4 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_4(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_4

// @f4 0x14113a020
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_5 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_5(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_5

// @f4 0x14113a070
namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_6 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_6(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatBehaviorFlankingMovement_6

// @f4 0x14113a0d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update(BehaviorThread* thread)
{
    CombatBehaviorChase_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update

// @f4 0x14113a0e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDistract_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update(BehaviorThread* thread)
{
    CombatBehaviorDistract_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update

// @f4 0x14113a0f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlank_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update(BehaviorThread* thread)
{
    CombatBehaviorFlank_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update

// @f4 0x14113a100
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlankDistant_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update(BehaviorThread* thread)
{
    CombatBehaviorFlankDistant_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update

// @f4 0x14113a110
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorStalk_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update(BehaviorThread* thread)
{
    CombatBehaviorStalk_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update

// @f4 0x14113a120
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update(BehaviorThread* thread)
{
    CombatBehaviorIdle_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update

// @f4 0x14113a130
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlankingMovement {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_FlankingMovement_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorFlankingMovement

// @f4 0x14113a160
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement

// @f4 0x14113a1b0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_2 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_2(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown0d0, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_2

// @f4 0x14113a200
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_3 {
struct Stand {
    int GetMode() const { return (unk14 == 2 && (unk38 & 1)) ? 2 : 0; }

    void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_3();
    void CombatPath_Restart();
    void CombatPath_SetState(int value);

    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint8_t unk38;
};

// Dispatches on the current mode.
void Stand::CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_3()
{
    switch (GetMode()) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_3

// @f4 0x14113a230
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_4 {
// CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_4: asks the part at +0x98 about the object (CombatPathDestinationRef_Update); on answer 1 runs CombatPath_SetState with 6, on
// answer 2 runs CombatPath_Restart.
// src: reasoned (name unknown)

struct Object;

struct Part {
    uint64_t unk00;  // 00

    int32_t CombatPathDestinationRef_Update(Object* a_owner);
};

struct Object {
    void CombatPath_SetState(uint32_t a_value);
    void CombatPath_Restart();
    void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_4();

    uint64_t       unk00;  // 00
    uint64_t       unk08;  // 08
    uint64_t       unk10;  // 10
    uint64_t       unk18;  // 18
    uint64_t       unk20;  // 20
    uint64_t       unk28;  // 28
    uint64_t       unk30;  // 30
    uint64_t       unk38;  // 38
    uint64_t       unk40;  // 40
    uint64_t       unk48;  // 48
    uint64_t       unk50;  // 50
    uint64_t       unk58;  // 58
    uint64_t       unk60;  // 60
    uint64_t       unk68;  // 68
    uint64_t       unk70;  // 70
    uint64_t       unk78;  // 78
    uint64_t       unk80;  // 80
    uint64_t       unk88;  // 88
    uint64_t       unk90;  // 90
    Part part;   // 98
};

void Object::CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_4()
{
    switch (part.CombatPathDestinationRef_Update(this)) {
    case 1:
        CombatPath_SetState(6);
        break;
    case 2:
        CombatPath_Restart();
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_4

// @f4 0x14113a280
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_5 {
struct FlankCombatPath;

enum FlankUpdateResult
{
    kFlankBlocked = 1,
    kFlankComplete = 2
};

struct FlankRequest
{
};

FlankUpdateResult CombatPathDestinationRef_Update(FlankRequest* request, FlankCombatPath* path);
void CombatPath_Restart(FlankCombatPath* path);
void CombatPath_SetState(FlankCombatPath* path, int state);

struct FlankCombatPath
{
    void* vtable;
    uint64_t pathData08;
    uint32_t actorHandle;
    int state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    uint64_t pathData78;
    uint64_t pathData80;
    uint64_t pathData88;
    uint64_t pathData90;
    FlankRequest request;

    void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_5();
};

void FlankCombatPath::CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_5()
{
    switch (CombatPathDestinationRef_Update(&request, this))
    {
    case kFlankBlocked:
        return CombatPath_SetState(this, 6);
    case kFlankComplete:
        return CombatPath_Restart(this);
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_5

// @f4 0x14113a2d0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_6 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_6(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_6

// @f4 0x14113a300
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_7 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_7(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown078, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_7

// @f4 0x14113a350
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_8 {
struct FlankCombatPath;

enum FlankUpdateResult
{
    kFlankBlocked = 1,
    kFlankComplete = 2
};

struct FlankRequest
{
};

FlankUpdateResult CombatPathDestinationRef_Update(FlankRequest* request, FlankCombatPath* path);
void CombatPath_Restart(FlankCombatPath* path);
void CombatPath_SetState(FlankCombatPath* path, int state);

struct FlankCombatPath
{
    void* vtable;
    uint64_t pathData08;
    uint32_t actorHandle;
    int state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    FlankRequest request;

    void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_8();
};

void FlankCombatPath::CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_8()
{
    switch (CombatPathDestinationRef_Update(&request, this))
    {
    case kFlankBlocked:
        return CombatPath_SetState(this, 6);
    case kFlankComplete:
        return CombatPath_Restart(this);
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_8

// @f4 0x14113a3a0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_9 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_9(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_9

// @f4 0x14113a3d0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_10 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_10(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_10

// @f4 0x14113a420
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_11 {
int CombatPathDestinationRef_Update(uint8_t* field, void* object);
void CombatPath_SetState(void* object, int value);
void CombatPath_Restart(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_11(Object* object)
{
    int status = CombatPathDestinationRef_Update(&object->unknown040, object);
    switch (status)
    {
    case 1:
        CombatPath_SetState(object, 6);
        break;
    case 2:
        CombatPath_Restart(object);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_11

// @f4 0x14113a470
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_12 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_12(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorFlankingMovement_12

// @f4 0x14113a4a0
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlankingMovement {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlankingMovement: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlankingMovement(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFlankingMovement

// @f4 0x14113a4b0
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorFlankingMovement {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorFlankingMovement: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorFlankingMovement(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorFlankingMovement

// @f4 0x14113a4c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Validate {
class CombatBehaviorChase;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Validate

// @f4 0x14113a4d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Validate {
class CombatBehaviorDistract;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Validate

// @f4 0x14113a4e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Validate {
class CombatBehaviorFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Validate

// @f4 0x14113a4f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Validate {
class CombatBehaviorFlankDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Validate

// @f4 0x14113a500
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Validate {
class CombatBehaviorStalk;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Validate

// @f4 0x14113a510
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Validate {
class CombatBehaviorWatchTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Validate

// @f4 0x142abd600
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlankingMovement

// @f4 0x142abd630
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlankingMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlankingMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlankingMovement

// @f4 0x142abd640
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement {
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement();
int atexit_atonexit(void (*function)());

// Registers the exit-time cleanup routine.
void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement

// @f4 0x142abd650
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_2

// @f4 0x142abd660
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorFlankingMovement_3

// @f4 0x142abd670
namespace ns_init_DEG_15_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_15_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFlankingMovement()
{
    DEG_15_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorFlankingMovement

// @f4 0x142abd690
namespace ns_init_DEG_180_CombatBehaviorFlankingMovement {
extern float DEG_1_CombatBehaviorFlankingMovement;
extern float DEG_180_CombatBehaviorFlankingMovement;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorFlankingMovement()
{
    DEG_180_CombatBehaviorFlankingMovement = DEG_1_CombatBehaviorFlankingMovement * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorFlankingMovement
