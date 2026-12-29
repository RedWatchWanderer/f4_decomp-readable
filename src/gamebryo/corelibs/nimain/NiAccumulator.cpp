// Functions of gamebryo/corelibs/nimain/NiAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "fields/NiAccumulator.h"

// @f4 0x141bda5b0
namespace ns_NiAccumulator_CopyMembers {
void NiObject_CopyMembers();

void NiAccumulator_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace ns_NiAccumulator_CopyMembers

// @f4 0x141bda5c0
namespace ns_NiAccumulator_LoadBinary {
void NiObject_LoadBinary();

void NiAccumulator_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace ns_NiAccumulator_LoadBinary

// @f4 0x141bda5d0
namespace ns_NiAccumulator_LinkObject {
void NiObject_LinkObject();

void NiAccumulator_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiAccumulator_LinkObject

// @f4 0x141bda5e0
namespace ns_NiAccumulator_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiAccumulator_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiAccumulator_RegisterStreamables

// @f4 0x141bda5f0
namespace ns_NiAccumulator_SaveBinary {
void NiObject_SaveBinary();

void NiAccumulator_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace ns_NiAccumulator_SaveBinary

// @f4 0x141bda600
namespace ns_NiAccumulator_IsEqual {
void NiObject_IsEqual();

void NiAccumulator_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_NiAccumulator_IsEqual

// @f4 0x141bda610
namespace ns_NiAccumulator_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* NiAccumulator_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiAccumulator_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiAccumulator_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_NiAccumulator_ctor

// @f4 0x141bda640
namespace ns_NiAccumulator_StartAccumulating {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void NiAccumulator_StartAccumulating(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace ns_NiAccumulator_StartAccumulating

// @f4 0x141bda650
namespace ns_NiAccumulator_FinishAccumulating {
void NiAccumulator_FinishAccumulating(void* rcx)
{
    *(void* *)&((fields::NiAccumulator *)rcx)->m_pkCamera = nullptr;
}
}   // namespace ns_NiAccumulator_FinishAccumulating

// @f4 0x141bda660
namespace ns_NiAccumulator_IsAccumulating {
struct Object
{
    bool NiAccumulator_IsAccumulating() const;

    uint8_t unk00[0x10];
    void* value; // 0x10
};

// Whether the field is set.
bool Object::NiAccumulator_IsAccumulating() const
{
    return value ? true : false;
}
}   // namespace ns_NiAccumulator_IsAccumulating

// @f4 0x141bda670
namespace ns_NiAccumulator_dtor {
struct Obj {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiAccumulator_dtor(Obj* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiAccumulator_dtor

// @f4 0x141bda690
namespace ns_NiAccumulator_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiAccumulator; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiAccumulator(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiAccumulator_scalar_deleting_dtor

// @f4 0x141bda6f0
namespace ns_NiAccumulator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAccumulator_ms_RTTI;

class NiAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAccumulator::GetRTTI() const
{
    return &NiAccumulator_ms_RTTI;
}
}   // namespace ns_NiAccumulator_GetRTTI

// @f4 0x141bda700
namespace ns_NiAccumulator_RegisterObject {
class NiAccumulator;

bool NiAccumulator_RegisterObject(const NiAccumulator*)
{
    return false;
}
}   // namespace ns_NiAccumulator_RegisterObject

// @f4 0x142af0360
namespace ns_init_NiAccumulator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAccumulator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAccumulator type by name.  src: STRING "NiAccumulator"
void init_NiAccumulator_ms_RTTI()
{
    NiRTTI_ctor(&NiAccumulator_ms_RTTI, "NiAccumulator", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiAccumulator_ms_RTTI
