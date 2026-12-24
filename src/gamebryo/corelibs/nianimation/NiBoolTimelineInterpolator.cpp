// Functions of gamebryo/corelibs/nianimation/NiBoolTimelineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>

// @f4 0x141c348d0
namespace ns_NiBoolTimelineInterpolator_LoadBinary {
void NiBoolInterpolator_LoadBinary();

void NiBoolTimelineInterpolator_LoadBinary(void)
{
    NiBoolInterpolator_LoadBinary();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_LoadBinary

// @f4 0x141c348e0
namespace ns_NiBoolTimelineInterpolator_LinkObject {
void NiBoolInterpolator_LinkObject();

void NiBoolTimelineInterpolator_LinkObject(void)
{
    NiBoolInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_LinkObject

// @f4 0x141c348f0
namespace ns_NiBoolTimelineInterpolator_RegisterStreamables {
void NiBoolInterpolator_RegisterStreamables();

void NiBoolTimelineInterpolator_RegisterStreamables(void)
{
    NiBoolInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_RegisterStreamables

// @f4 0x141c34900
namespace ns_NiBoolTimelineInterpolator_SaveBinary {
void NiBoolInterpolator_SaveBinary();

void NiBoolTimelineInterpolator_SaveBinary(void)
{
    NiBoolInterpolator_SaveBinary();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_SaveBinary

// @f4 0x141c34910
namespace ns_NiBoolTimelineInterpolator_IsEqual {
void NiBoolInterpolator_IsEqual();

void NiBoolTimelineInterpolator_IsEqual(void)
{
    NiBoolInterpolator_IsEqual();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_IsEqual

// @f4 0x141c34920
namespace ns_NiBoolTimelineInterpolator_CreateObject {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiBoolTimelineInterpolator {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t m30;
    uint8_t m34;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char NiBoolTimelineInterpolator_vftable[];
extern __declspec(thread) int etMemContextS_2;
void NiBoolInterpolator_ctor_NiBoolData(void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS_2; etMemContextS_2 = value; }
    ~ContextGuard() { etMemContextS_2 = saved; }
};

NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_CreateObject()
{
    ContextGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiBoolTimelineInterpolator* obj = (NiBoolTimelineInterpolator*)MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    if (obj)
    {
        NiBoolInterpolator_ctor_NiBoolData(obj, 0);
        ((void**)obj)[0] = (void*)NiBoolTimelineInterpolator_vftable;
        obj->m30 = 0;
        obj->m34 = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_NiBoolTimelineInterpolator_CreateObject

// @f4 0x141c349e0
namespace ns_NiBoolTimelineInterpolator_ctor_NiBoolData {
extern "C" uint8_t NiBoolTimelineInterpolator_vftable[];

extern "C" void NiBoolInterpolator_ctor_NiBoolData(void* self);

// src: RTTI (??_7NiBoolTimelineInterpolator@@6B@)
struct NiBoolTimelineInterpolator
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;  // 0x30
    uint8_t m_uField34;   // 0x34
};

// src: reasoned name — initialises the interpolator.
NiBoolTimelineInterpolator* NiBoolTimelineInterpolator_ctor_NiBoolData(NiBoolTimelineInterpolator* self)
{
    NiBoolInterpolator_ctor_NiBoolData(self);
    self->m_pVtable = NiBoolTimelineInterpolator_vftable;
    self->m_uField30 = 0;
    self->m_uField34 = 0;
    return self;
}
}   // namespace ns_NiBoolTimelineInterpolator_ctor_NiBoolData

// @f4 0x141c34a20
namespace ns_NiBoolTimelineInterpolator_ctor_bool {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned char u34;
};
extern void* NiBoolTimelineInterpolator_vftable[];
void NiBoolInterpolator_ctor_bool(Object* apThis);

Object* NiBoolTimelineInterpolator_ctor_bool(Object* apThis)
{
	NiBoolInterpolator_ctor_bool(apThis);
	apThis->pVtable = NiBoolTimelineInterpolator_vftable;
	apThis->u30 = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace ns_NiBoolTimelineInterpolator_ctor_bool

// @f4 0x141c34c20
namespace ns_CreateNS_NiBoolTimelineInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolTimelineInterpolator_CreateObject();

void CreateNS_NiBoolTimelineInterpolator_Create(void)
{
    NiBoolTimelineInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBoolTimelineInterpolator_Create

// @f4 0x141c34c30
namespace ns_NiBoolTimelineInterpolator_dtor {
extern "C" {
    void NiKeyBasedInterpolator_dtor(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void NiBoolTimelineInterpolator_dtor(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace ns_NiBoolTimelineInterpolator_dtor

// @f4 0x141c34c60
namespace ns_NiBoolTimelineInterpolator_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiKeyBasedInterpolator_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiBoolTimelineInterpolator_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiKeyBasedInterpolator_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiBoolTimelineInterpolator_scalar_deleting_dtor

// @f4 0x141c34cd0
namespace ns_NiBoolTimelineInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBoolTimelineInterpolator_ms_RTTI;

class NiBoolTimelineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolTimelineInterpolator::GetRTTI() const
{
    return &NiBoolTimelineInterpolator_ms_RTTI;
}
}   // namespace ns_NiBoolTimelineInterpolator_GetRTTI

// @f4 0x141c34ce0
namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBoolTimelineInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c34cf0
namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c34d00
namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c34d10
namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c34d20
namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBoolTimelineInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x142af15b0
namespace ns_init_NiBoolTimelineInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBoolTimelineInterpolator_ms_RTTI;
extern TypeInfo NiBoolInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBoolTimelineInterpolator type by name.  src: STRING "NiBoolTimelineInterpolator"
void init_NiBoolTimelineInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBoolTimelineInterpolator_ms_RTTI, "NiBoolTimelineInterpolator", &NiBoolInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBoolTimelineInterpolator_ms_RTTI
