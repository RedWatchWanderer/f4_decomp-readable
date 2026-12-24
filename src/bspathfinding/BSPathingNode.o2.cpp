// Functions of bspathfinding/BSPathingNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1424cb020
namespace ns_BSPathingNode_SetActionAtNode {
struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Assigns a reference-counted pointer to the member at +0x30: takes a reference on the new object and releases the
// old one (the last reference destroys it).
void BSPathingNode_SetActionAtNode(char* object, Counted* const* source)
{
    Counted* incoming = *source;
    Counted* old = *reinterpret_cast<Counted**>(object + 0x30);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted**>(object + 0x30) = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_BSPathingNode_SetActionAtNode

// @f4 0x1424cb060
namespace ns_BSPathingNode_IsTeleportDoorNode {
struct Source {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t MovementMessageActivateDoor_GetClassType();

// Answers whether the object's source (+0x30) reports the id MovementMessageActivateDoor_GetClassType returns.
bool BSPathingNode_IsTeleportDoorNode(char* object)
{
    Source* source = *reinterpret_cast<Source**>(object + 0x30);
    if (source) {
        uint32_t id = source->GetId();
        if (id == MovementMessageActivateDoor_GetClassType()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingNode_IsTeleportDoorNode

// @f4 0x1424cb0a0
namespace ns_BSPathingNode_SetTeleportDoor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual unsigned char vf10(void*);
};

struct Object3
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_ctor_void(void*, void*);
void* BSPathingLocation_dtor(void*);
void* BSPathingLocation_SetLocation(void*, void*);
Object4* MovementMessageActivateDoor_ctor(void*, void*);

void BSPathingNode_SetTeleportDoor(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[48];
    BSPathingLocation_ctor_void(tmp, apArg2);
    if (apArg2->m0 != 0)
    {
        unsigned char result2 = apArg2->m0->vf10(tmp);
        if (result2 != 0)
        {
            BSPathingLocation_SetLocation(apArg1, tmp);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
        Object4* value7 = (Object4*)result5;
        if (result5 != 0)
        {
            Object4* result6 = (Object4*)(MovementMessageActivateDoor_ctor(result5, apArg2));
            value7 = result6;
        }
        if ((void*)value7 != (void*)apArg1->m30)
        {
            Object5* value9 = apArg1->m30;
            if (value7 != 0)
            {
                void* value8 = apArg1->m30;
                _InterlockedIncrement((long*)&value7->m8);
                value9 = (Object5*)value8;
            }
            apArg1->m30 = (Object5*)value7;
            if (value9 != 0)
            {
                if (_InterlockedDecrement((long*)&value9->m8) == 0)
                {
                    value9->vf0(1);
                }
            }
        }
    }
    BSPathingLocation_dtor(tmp);
}
}   // namespace ns_BSPathingNode_SetTeleportDoor

// @f4 0x1424cb170
namespace ns_BSPathingNode_GetActionAtNode {
struct Object
{
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Source
{
    char pad00[0x30];
    Object* object;       // 0x30

    bool BSPathingNode_GetActionAtNode(Object** out);
};

bool Source::BSPathingNode_GetActionAtNode(Object** out)
{
    Object* newObj = object;
    if (newObj)
    {
        Object* old = *out;
        if (newObj != old)
        {
            _InterlockedIncrement(&newObj->refCount);
            *out = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSPathingNode_GetActionAtNode
