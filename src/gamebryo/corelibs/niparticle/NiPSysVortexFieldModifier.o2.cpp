// Functions of gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c7c3b0
namespace ns_NiPSysVortexFieldModifier_ProcessClone {
// NiPSysVortexFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysVortexFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysVortexFieldModifier_ProcessClone(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysVortexFieldModifier* dest = (NiPSysVortexFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysVortexFieldModifier_ProcessClone

// @f4 0x141c7c4c0
namespace ns_NiPSysVortexFieldModifier_ctor_void {
uint64_t NiPSysFieldModifier_ctor_void();

extern unsigned char NiPSysVortexFieldModifier_vftable[];
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

uint64_t NiPSysVortexFieldModifier_ctor_void(uint64_t arg1)
{
    NiPSysFieldModifier_ctor_void();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiPSysVortexFieldModifier_vftable);
    const float value3 = NiPoint3_ZERO_2;
    *reinterpret_cast<float*>(arg1 + 0x50) = value3;
    const float value5 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>(arg1 + 0x54) = value5;
    const float value7 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>(arg1 + 0x58) = value7;
    return arg1;
}
}   // namespace ns_NiPSysVortexFieldModifier_ctor_void

// @f4 0x141c7cef0
namespace ns_CreateNS_NiPSysVortexFieldModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysVortexFieldModifier_CreateObject();

void CreateNS_NiPSysVortexFieldModifier_Create(void)
{
    NiPSysVortexFieldModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysVortexFieldModifier_Create

// @f4 0x141c7cf10
namespace ns_NiPSysVortexFieldModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysVortexFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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
}   // namespace ns_NiPSysVortexFieldModifier_scalar_deleting_dtor

// @f4 0x141c7cf70
namespace ns_NiPSysVortexFieldModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysVortexFieldModifier_ms_RTTI;

class NiPSysVortexFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVortexFieldModifier::GetRTTI() const
{
    return &NiPSysVortexFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysVortexFieldModifier_GetRTTI

// @f4 0x142af3e80
namespace ns_init_NiPSysVortexFieldModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysVortexFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVortexFieldModifier type by name.  src: STRING "NiPSysVortexFieldModifier"
void init_NiPSysVortexFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysVortexFieldModifier_ms_RTTI, "NiPSysVortexFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysVortexFieldModifier_ms_RTTI
