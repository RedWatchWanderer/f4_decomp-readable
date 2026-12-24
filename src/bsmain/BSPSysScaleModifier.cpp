// Functions of bsmain/BSPSysScaleModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfe280
namespace ns_BSPSysScaleModifier_CopyMembers {
uint64_t NiPSysModifier_CopyMembers();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSPSysScaleModifier_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_CopyMembers();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value211 == value251)) {
        if (!(value251 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value251;
        if (!(value211 == 0)) {
            const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
            if (!(atomicValue521 != 0)) {
                const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                reinterpret_cast<DispatchInterface_3d*>(value211)->Invoke();
            }
        }
    }
}
}   // namespace ns_BSPSysScaleModifier_CopyMembers

// @f4 0x141cfe2e0
namespace ns_BSPSysScaleModifier_LoadBinary {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiPSysModifier_LoadBinary(void*, void*);
Object2* BSTableCurve_ctor(void*);
void BSTableCurve_LoadBinary(void*, void*);

void BSPSysScaleModifier_LoadBinary(Object* apArg1, void* apArg2)
{
    NiPSysModifier_LoadBinary(apArg1, apArg2);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
    Object2* value5 = (Object2*)result3;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)BSTableCurve_ctor(result3);
        value5 = result4;
    }
    if ((void*)apArg1->m30 != (void*)value5)
    {
        Object3* value7 = apArg1->m30;
        if (value5 != 0)
        {
            void* value6 = apArg1->m30;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object3*)value6;
        }
        apArg1->m30 = (Object3*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m8);
            if (count0 == 0)
            {
                value7->vf1();
            }
        }
    }
    BSTableCurve_LoadBinary(apArg1->m30, apArg2);
}
}   // namespace ns_BSPSysScaleModifier_LoadBinary

// @f4 0x141cfe380
namespace ns_BSPSysScaleModifier_LinkObject {
void NiPSysModifier_LinkObject();

void BSPSysScaleModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace ns_BSPSysScaleModifier_LinkObject

// @f4 0x141cfe390
namespace ns_BSPSysScaleModifier_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void BSPSysScaleModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_BSPSysScaleModifier_RegisterStreamables

// @f4 0x141cfe3a0
namespace ns_BSPSysScaleModifier_SaveBinary {
// The effect modifier that owns the emitter this virtual slot forwards to.
// src: RTTI (BSPSysScaleModifier, virtual function slot 30)
struct BSPSysScaleModifier {
    char pad00[0x30];  // +0x00
    void* emitter;     // +0x30
};

// Sets up the modifier from its creation data.  src: reasoned name
extern "C" void NiPSysModifier_SaveBinary(BSPSysScaleModifier* self, void* data);

// Forwards the creation data to the modifier's emitter.  src: reasoned name
extern "C" void BSTableCurve_SaveBinary(void* emitter, void* data);

// Initialises the scale modifier.  src: reasoned name
void InitializeScaleModifier(BSPSysScaleModifier* self, void* data)
{
    NiPSysModifier_SaveBinary(self, data);
    BSTableCurve_SaveBinary(self->emitter, data);
}
}   // namespace ns_BSPSysScaleModifier_SaveBinary

// @f4 0x141cfe3e0
namespace ns_BSPSysScaleModifier_IsEqual {
extern uint64_t NiPSysModifier_IsEqual(void);

uint8_t BSPSysScaleModifier_IsEqual(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = NiPSysModifier_IsEqual();
  if ((char)value1 == '\0') {
    return (uint8_t)(value1);
  }
  return (*(int64_t *)(argument2 + 0x30) == *(int64_t *)(argument1 + 0x30));
}
}   // namespace ns_BSPSysScaleModifier_IsEqual

// @f4 0x141cfe420
namespace ns_BSPSysScaleModifier_CreateObject {
// BSPSysScaleModifier::CreateObject  // src: PDB 1.10.155
// Creates a scale modifier through the game's memory manager.

extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS_2;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char BSPSysScaleModifier_vftable[];     // BSPSysScaleModifier vftable  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                  // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void NiPSysModifier_ctor_void(void* object);                                        // NiPSysModifier::NiPSysModifier  // src: PDB 1.10.155

struct BSPSysScaleModifier
{
    const void* volatile vftable;       // 0x00
    char pad[0x28];                     // 0x08
    void* volatile tableCurveObject;    // 0x30  NiPointer<BSTableCurve>::m_pObject
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS_2) { etMemContextS_2 = 0x3b; }
};

void* BSPSysScaleModifier_CreateObject()
{
    Marker marker;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSPSysScaleModifier* object = (BSPSysScaleModifier*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (object != nullptr)
    {
        NiPSysModifier_ctor_void(object);
        object->vftable = BSPSysScaleModifier_vftable;
        object->tableCurveObject = nullptr;
        etMemContextS_2 = marker.saved;
        return object;
    }

    etMemContextS_2 = marker.saved;
    return object;
}
}   // namespace ns_BSPSysScaleModifier_CreateObject

// @f4 0x141cfe4e0
namespace ns_BSPSysScaleModifier_ctor_char_BSTableCurve {
extern uint8_t BSPSysScaleModifier_vftable[];
uint64_t BSFixedString_ctor_char(uint64_t);
void NiPSysModifier_ctor_BSFixedString_u_int(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t * BSPSysScaleModifier_ctor_char_BSTableCurve(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8));
  NiPSysModifier_ctor_BSFixedString_u_int((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(3000));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  *argument1 = (uint64_t)BSPSysScaleModifier_vftable;
  argument1[6] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  return argument1;
}
}   // namespace ns_BSPSysScaleModifier_ctor_char_BSTableCurve

// @f4 0x141cfe540
namespace ns_BSPSysScaleModifier_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSPSysScaleModifier@@6B@ at BSPSysScaleModifier_vftable, the vtable this teardown installs).
extern const void* BSPSysScaleModifier_vftable;

// A BSPSysScaleModifier: the base part (torn down by NiPSysModifier_dtor) up to +0x30, then a reference-counted pointer of its own.
struct BSPSysScaleModifier
{
	const void* m_vtable;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject> m_object30;  // 30

	void* BSPSysScaleModifier_dtor();
	void* NiPSysModifier_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x30 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* BSPSysScaleModifier::BSPSysScaleModifier_dtor()
{
	m_vtable = &BSPSysScaleModifier_vftable;
	NiRefObject* old = m_object30.m_object;
	if (old) {
		m_object30.m_object = 0;
		old->DecRefCount();
	}
	m_object30.Release();
	return NiPSysModifier_dtor();
}
}   // namespace ns_BSPSysScaleModifier_dtor

// @f4 0x141cfe5b0
namespace ns_BSPSysScaleModifier_Update {
// src: reasoned layout. One particle of a particle system (32 bytes): its age and life span.
struct ParticleRecord {
    float unk00;
    float unk04;
    float unk08;
    float age;       // 0C
    float lifeSpan;  // 10
    float unk14;
    float unk18;
    float unk1C;
};

// src: reasoned layout. The particle data a modifier updates.
struct ParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;       // 14
    uint16_t unk16;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    float* sizes;               // 50
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    ParticleRecord* particles;  // 90
};

class BSScaleCurve;
float BSTableCurve_GetSample(BSScaleCurve* curve, float time);  // samples the scale curve

// src: RTTI (.?AVBSPSysScaleModifier@@); fields from this function
class BSPSysScaleModifier {
public:
    virtual ~BSPSysScaleModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSScaleCurve* scales;  // 30
};

// src: RTTI (slot 40 of BSPSysScaleModifier's vtable) and a reasoned name. Sets every active particle's size from the
// scale curve at the particle's relative age.
bool Update(BSPSysScaleModifier* modifier, float time, ParticleData* data)
{
    float* sizes = data->sizes;
    if (sizes) {
        uint32_t count = data->activeCount;
        for (uint32_t i = 0; i < count; ++i) {
            const ParticleRecord& particle = data->particles[i];
            sizes[i] = BSTableCurve_GetSample(modifier->scales, particle.age / particle.lifeSpan);
        }
    }
    return true;
}
}   // namespace ns_BSPSysScaleModifier_Update

// @f4 0x141cfe650
namespace ns_BSPSysScaleModifier_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	volatile unsigned __int64 uiValue;
};
extern void* BSPSysScaleModifier_vftable[];
void NiPSysModifier_ctor_void(Object* apThis);

Object* BSPSysScaleModifier_ctor_void(Object* apThis)
{
	NiPSysModifier_ctor_void(apThis);
	apThis->pVtable = BSPSysScaleModifier_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_BSPSysScaleModifier_ctor_void

// @f4 0x141cfe680
namespace ns_CreateNS_BSPSysScaleModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysScaleModifier_CreateObject();

void CreateNS_BSPSysScaleModifier_Create(void)
{
    BSPSysScaleModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPSysScaleModifier_Create

// @f4 0x141cfe6d0
namespace ns_NiPointer_BSTableCurve_operator_assign_NiPointer_BSTableCurve {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTableCurve_operator_assign_NiPointer_BSTableCurve(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSTableCurve_operator_assign_NiPointer_BSTableCurve

// @f4 0x141cfe710
namespace ns_NiPointer_BSTableCurve_operator_assign_BSTableCurve {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTableCurve_operator_assign_BSTableCurve(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTableCurve_operator_assign_BSTableCurve

// @f4 0x141cfe770
namespace ns_BSPSysScaleModifier_scalar_deleting_dtor {
extern "C" const void* const BSPSysScaleModifier_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

struct RefCountedHandle
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct ScaleModifier
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    RefCountedHandle* unk30;
};

extern "C" void NiPSysModifier_dtor(ScaleModifier* object);
void MemoryManager_UpdateInitState(void*, int*);
extern "C" void MemoryManager_Deallocate(uint64_t* heap, ScaleModifier* object, int mode);

void* BSPSysScaleModifier_scalar_deleting_dtor(ScaleModifier* object, uint32_t flags)
{
    object->vtable = BSPSysScaleModifier_vftable;

    RefCountedHandle* handle = object->unk30;
    if (handle)
    {
        object->unk30 = 0;
        long count0 = _InterlockedDecrement(&handle->refCount);
        if (count0 == 0)
            handle->unk08();
    }

    handle = object->unk30;
    if (handle)
    {
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->unk08();
    }

    NiPSysModifier_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }

    return object;
}
}   // namespace ns_BSPSysScaleModifier_scalar_deleting_dtor

// @f4 0x141cfe820
namespace ns_BSPSysScaleModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSPSysScaleModifier_ms_RTTI;

class BSPSysScaleModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysScaleModifier::GetRTTI() const
{
    return &BSPSysScaleModifier_ms_RTTI;
}
}   // namespace ns_BSPSysScaleModifier_GetRTTI

// @f4 0x141cfe830
namespace ns_NiPointer_BSTableCurve_Release {
// NiPointer_BSTableCurve_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTableCurve_Release(Inner* a_object);
};

void Object::NiPointer_BSTableCurve_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTableCurve_Release

// @f4 0x142af59c0
namespace ns_init_BSPSysScaleModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysScaleModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysScaleModifier type by name.  src: STRING "BSPSysScaleModifier"
void init_BSPSysScaleModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysScaleModifier_ms_RTTI, "BSPSysScaleModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_BSPSysScaleModifier_ms_RTTI
