// Functions of gamebryo/corelibs/nianimation/NiSequenceStreamHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c46230
namespace ns_NiSequenceStreamHelper_LoadBinary {
void NiObjectNET_LoadBinary();

void NiSequenceStreamHelper_LoadBinary(void)
{
    NiObjectNET_LoadBinary();
    return;
}
}   // namespace ns_NiSequenceStreamHelper_LoadBinary

// @f4 0x141c46240
namespace ns_NiSequenceStreamHelper_LinkObject {
void NiObjectNET_LinkObject();

void NiSequenceStreamHelper_LinkObject(void)
{
    NiObjectNET_LinkObject();
    return;
}
}   // namespace ns_NiSequenceStreamHelper_LinkObject

// @f4 0x141c46250
namespace ns_NiSequenceStreamHelper_RegisterStreamables {
void NiObjectNET_RegisterStreamables();

void NiSequenceStreamHelper_RegisterStreamables(void)
{
    NiObjectNET_RegisterStreamables();
    return;
}
}   // namespace ns_NiSequenceStreamHelper_RegisterStreamables

// @f4 0x141c46260
namespace ns_NiSequenceStreamHelper_SaveBinary {
void NiObjectNET_SaveBinary();

void NiSequenceStreamHelper_SaveBinary(void)
{
    NiObjectNET_SaveBinary();
    return;
}
}   // namespace ns_NiSequenceStreamHelper_SaveBinary

// @f4 0x141c46270
namespace ns_NiSequenceStreamHelper_IsEqual {
void NiObjectNET_IsEqual();

void NiSequenceStreamHelper_IsEqual(void)
{
    NiObjectNET_IsEqual();
    return;
}
}   // namespace ns_NiSequenceStreamHelper_IsEqual

// @f4 0x141c46280
namespace ns_NiSequenceStreamHelper_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiSequenceStreamHelper_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiObjectNET_ctor(void* obj);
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

// Allocates and initializes a NiSequenceStreamHelper instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiSequenceStreamHelper()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x28, 0, false);
    if (obj) {
        NiObjectNET_ctor(obj);
        obj->vtbl = NiSequenceStreamHelper_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiSequenceStreamHelper_CreateObject

// @f4 0x141c46330
namespace ns_CreateNS_NiSequenceStreamHelper_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiSequenceStreamHelper_CreateObject();

void CreateNS_NiSequenceStreamHelper_Create(void)
{
    NiSequenceStreamHelper_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiSequenceStreamHelper_Create

// @f4 0x141c46340
namespace ns_NiSequenceStreamHelper_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiObjectNET_ctor(ConstructedObject* object);

extern const char NiSequenceStreamHelper_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiSequenceStreamHelper_ctor(ConstructedObject* object)
{
    NiObjectNET_ctor(object);
    object->vtable = &NiSequenceStreamHelper_vftable;
    return object;
}
}   // namespace ns_NiSequenceStreamHelper_ctor

// @f4 0x141c46380
namespace ns_NiSequenceStreamHelper_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiObjectNET_dtor(void*, int);

void* NiSequenceStreamHelper_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiObjectNET_dtor(apArg1, apArg2);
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
}   // namespace ns_NiSequenceStreamHelper_scalar_deleting_dtor

// @f4 0x141c463e0
namespace ns_NiSequenceStreamHelper_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSequenceStreamHelper_ms_RTTI;

class NiSequenceStreamHelper {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSequenceStreamHelper::GetRTTI() const
{
    return &NiSequenceStreamHelper_ms_RTTI;
}
}   // namespace ns_NiSequenceStreamHelper_GetRTTI

// @f4 0x142af1cd0
namespace ns_init_NiSequenceStreamHelper_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSequenceStreamHelper_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSequenceStreamHelper type by name.  src: STRING "NiSequenceStreamHelper"
void init_NiSequenceStreamHelper_ms_RTTI()
{
    NiRTTI_ctor(&NiSequenceStreamHelper_ms_RTTI, "NiSequenceStreamHelper", &NiObjectNET_ms_RTTI);
}
}   // namespace ns_init_NiSequenceStreamHelper_ms_RTTI
