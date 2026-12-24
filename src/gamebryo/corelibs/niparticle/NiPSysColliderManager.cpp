// Functions of gamebryo/corelibs/niparticle/NiPSysColliderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c6d1d0
namespace ns_NiPSysColliderManager_CopyMembers {
uint64_t NiPSysModifier_CopyMembers();
class DispatchInterface141c6d1d0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c6d1d0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiPSysColliderManager_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = NiPSysModifier_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value291 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value291);
        const uint64_t callResult441 = reinterpret_cast<DispatchInterface141c6d1d0_2c*>(value291)->Invoke(arg3);
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
        if (!(value501 == callResult441)) {
            if (!(callResult441 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult441)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x30) = callResult441;
            if (!(value501 == 0)) {
                const uint32_t atomicValue771 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
                if (!(atomicValue771 != 0)) {
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult861 = reinterpret_cast<DispatchInterface141c6d1d0_56*>(value501)->Invoke();
                    return callResult861;
                } else {
                    return callResult441;
                }
            } else {
                return callResult441;
            }
        } else {
            return callResult441;
        }
    } else {
        return callResult241;
    }
}
}   // namespace ns_NiPSysColliderManager_CopyMembers

// @f4 0x141c6d240
namespace ns_NiPSysColliderManager_LoadBinary {
// NiPSysColliderManager::LoadBinary (vtable slot 27): loads the base modifier data, then reads
// the link id of the first collider.

struct NiPSysColliderManager;
struct NiStream;

void NiPSysModifier_LoadBinary(NiPSysColliderManager* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysColliderManager_LoadBinary(NiPSysColliderManager* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
}
}   // namespace ns_NiPSysColliderManager_LoadBinary

// @f4 0x141c6d270
namespace ns_NiPSysColliderManager_LinkObject {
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

NiRefObject* NiStream_GetObjectFromLinkID(LoadSource* a_source);

class LoadedObject_141c6d270;

void NiPSysModifier_LinkObject(LoadedObject_141c6d270* a_object, LoadSource* a_source);

// Loads the first part through NiPSysModifier_LinkObject, then the object pointer at +0x30 from the source.
class LoadedObject_141c6d270
{
public:
	void NiPSysColliderManager_LinkObject(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
};

void LoadedObject_141c6d270::NiPSysColliderManager_LinkObject(LoadSource* a_source)
{
	NiPSysModifier_LinkObject(this, a_source);
	m_object = NiStream_GetObjectFromLinkID(a_source);
}
}   // namespace ns_NiPSysColliderManager_LinkObject

// @f4 0x141c6d2d0
namespace ns_NiPSysColliderManager_RegisterStreamables {
// An object reached through the owner's field at 0x30.  src: reasoned name
struct InnerObject {
    void** vtbl;  // 0x00
};

// The owner: its state up to the pointer to the inner object.  src: reasoned name
struct OwnerObject {
    unsigned char field00[0x30];  // 0x00
    InnerObject* inner;           // 0x30
};

extern "C" bool NiPSysModifier_RegisterStreamables(OwnerObject* self);

// Validates the owner and forwards the argument to the inner object.  src: reasoned name
bool NiPSysColliderManager_RegisterStreamables(OwnerObject* self, void* arg)
{
    if (!NiPSysModifier_RegisterStreamables(self))
        return false;
    InnerObject* inner = self->inner;
    if (inner) {
        typedef void (__fastcall* Method)(InnerObject*, void*);
        ((Method)inner->vtbl[0x1d])(inner, arg);
    }
    return true;
}
}   // namespace ns_NiPSysColliderManager_RegisterStreamables

// @f4 0x141c6d320
namespace ns_NiPSysColliderManager_SaveBinary {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

void NiPSysModifier_SaveBinary();

void NiPSysColliderManager_SaveBinary(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_SaveBinary();
	apArg1->V11(apThis->u30);
}
}   // namespace ns_NiPSysColliderManager_SaveBinary

// @f4 0x141c6d360
namespace ns_NiPSysColliderManager_IsEqual {
// NiPSysColliderManager::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both collider chains are equal (or both empty).

struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};

struct NiPSysColliderManager
{
	char pad00[0x30];
	NiObject* colliders;  // +0x30
};

bool NiPSysModifier_IsEqual(NiPSysColliderManager* self, NiPSysColliderManager* other);

bool NiPSysColliderManager_IsEqual(NiPSysColliderManager* self, NiPSysColliderManager* other)
{
	if (!NiPSysModifier_IsEqual(self, other))
		return false;
	if (self->colliders && !other->colliders || !self->colliders && other->colliders)
		return false;
	if (self->colliders && other->colliders && !self->colliders->IsEqual(other->colliders))
		return false;
	return true;
}
}   // namespace ns_NiPSysColliderManager_IsEqual

// @f4 0x141c6d3d0
namespace ns_NiPSysColliderManager_CreateObject {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext_141c6d3d0
{
    explicit ScopedMemoryContext_141c6d3d0(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext_141c6d3d0() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Stand-in for NiPSysCollider base (src: RTTI); its constructor is NiPSysModifier_ctor_void.
class NiPSysColliderManager_Base_NiPSysModifier_ctor_void
{
public:
    NiPSysColliderManager_Base_NiPSysModifier_ctor_void() throw();
    virtual ~NiPSysColliderManager_Base_NiPSysModifier_ctor_void();

    char pad08[0x30 - 0x8];
};

struct Ptr_141c6d3d0 { Ptr_141c6d3d0() throw() : p(0) {} void* p; };

// src: RTTI (class name)
class NiPSysColliderManager : public NiPSysColliderManager_Base_NiPSysModifier_ctor_void
{
public:
    NiPSysColliderManager() throw();
    virtual ~NiPSysColliderManager();

    Ptr_141c6d3d0 collider;     // 0x30
};

NiPSysColliderManager::NiPSysColliderManager() throw()
    : NiPSysColliderManager_Base_NiPSysModifier_ctor_void()
{
}

NiPSysColliderManager* NiPSysColliderManager_CreateObject()
{
    ScopedMemoryContext_141c6d3d0 scope(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x38, 0, false);
    return memory ? new (memory) NiPSysColliderManager() : 0;
}
}   // namespace ns_NiPSysColliderManager_CreateObject

// @f4 0x141c6d490
namespace ns_NiPSysColliderManager_ctor_char_NiPSysCollider {
extern uint8_t NiPSysColliderManager_vftable[];
uint64_t BSFixedString_ctor_char(uint64_t);
void NiPSysModifier_ctor_BSFixedString_u_int(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t * NiPSysColliderManager_ctor_char_NiPSysCollider(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8));
  NiPSysModifier_ctor_BSFixedString_u_int((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(5000));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  *argument1 = (uint64_t)NiPSysColliderManager_vftable;
  argument1[6] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  return argument1;
}
}   // namespace ns_NiPSysColliderManager_ctor_char_NiPSysCollider

// @f4 0x141c6d4f0
namespace ns_NiPSysColliderManager_Update {
class NiAVObject;
class NiNode;
class NiStream;
class NiCloningProcess;
class NiColorA;
class NiPSysData;
class NiPSysModifier;
class NiPSysSpawnModifier;
struct NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual NiObject* AsGeometry();
    virtual NiObject* AsTriStrips();
    virtual NiObject* AsTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    short m_sSubtextureStep;
    unsigned short m_usSubtextureSteps;
};

class __declspec(align(16)) NiParticlesData : public NiObject
{
public:
    unsigned short GetActiveVertexCount() const { return m_usActive; }

private:
    unsigned char m_particleCounts[4];
    unsigned short m_usActive;
    unsigned char m_particleData[0x7a];
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* GetParticleInfo() const { return m_pkParticleInfo; }

private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiParticles : public NiObject
{
    unsigned char m_particleGeometry[0x160];
};

class NiParticleSystem : public NiParticles
{
public:
    float GetLastTime() const { return m_fLastTime; }

private:
    struct ModifierList
    {
        struct Link;
        Link* head;
        Link* tail;
        unsigned int count;
    } m_kModifierList;

    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float time, NiPSysData* data, NiPoint3* positions, NiPoint3* velocities,
                        NiColorA* colors) = 0;

protected:
    const char* m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysCollider : public NiObject
{
public:
    virtual NiPSysCollider* Resolve(float lastTime, float& collisionTime, NiPSysData* data,
                                    unsigned short index, const NiPoint3& position) = 0;
    virtual void Update(float time, NiPSysData* data, unsigned short index, NiPoint3* positions,
                        NiPoint3* velocities, NiColorA* colors);
    virtual void SetResolveConstants() = 0;
};

class NiPSysColliderManager : public NiPSysModifier
{
public:
    virtual bool Update(float time, NiPSysData* data, NiPoint3* positions, NiPoint3* velocities,
                        NiColorA* colors);

private:
    NiPointer<NiPSysCollider> m_spColliders;
};

// src: PC_PDB_2019 0x141c6d4f0
bool NiPSysColliderManager::Update(float time, NiPSysData* data, NiPoint3* positions,
                                   NiPoint3* velocities, NiColorA* colors)
{
    if (m_spColliders && data->GetActiveVertexCount() > 0)
        m_spColliders->SetResolveConstants();

    for (unsigned short index = 0; index < data->GetActiveVertexCount(); ++index) {
        const float lastTime = m_pkTarget->GetLastTime();
        float collisionTime = time;
        NiPSysCollider* collider;
        if (m_spColliders &&
            (collider = m_spColliders->Resolve(lastTime, collisionTime, data, index, positions[index])))
            collider->Update(time, data, index, positions, velocities, colors);
        else
            collisionTime = lastTime;
        data->GetParticleInfo()[index].m_fLastUpdate = collisionTime;
    }
    return true;
}
}   // namespace ns_NiPSysColliderManager_Update

// @f4 0x141c6d6c0
namespace ns_NiPSysColliderManager_ProcessClone {
uint64_t NiPSysModifier_ProcessClone();
class DispatchInterface141c6d6c0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t NiPSysColliderManager_ProcessClone(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiPSysModifier_ProcessClone();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value2 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c6d6c0_24*>(value2)->Invoke(arg2);
    return callResult2;
}
}   // namespace ns_NiPSysColliderManager_ProcessClone

// @f4 0x141c6d700
namespace ns_NiPSysColliderManager_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	volatile unsigned __int64 uiValue;
};
extern void* NiPSysColliderManager_vftable[];
void NiPSysModifier_ctor_void(Object* apThis);

Object* NiPSysColliderManager_ctor_void(Object* apThis)
{
	NiPSysModifier_ctor_void(apThis);
	apThis->pVtable = NiPSysColliderManager_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_NiPSysColliderManager_ctor_void

// @f4 0x141c6d730
namespace ns_CreateNS_NiPSysColliderManager_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysColliderManager_CreateObject();

void CreateNS_NiPSysColliderManager_Create(void)
{
    NiPSysColliderManager_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysColliderManager_Create

// @f4 0x141c6d780
namespace ns_NiPSysColliderManager_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x30];
	NiRefObject* p30;
};
void NiPSysModifier_dtor(Object* apThis);

void NiPSysColliderManager_dtor(Object* apThis)
{
	if (NiRefObject* p30 = apThis->p30)
	{
		if (_InterlockedDecrement(&p30->m_uiRefCount) == 0)
			p30->DeleteThis();
	}
	NiPSysModifier_dtor(apThis);
}
}   // namespace ns_NiPSysColliderManager_dtor

// @f4 0x141c6d7b0
namespace ns_NiPointer_NiPSysCollider_operator_assign {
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
RefCell42a* NiPointer_NiPSysCollider_operator_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiPSysCollider_operator_assign

// @f4 0x141c6d810
namespace ns_NiPSysColliderManager_scalar_deleting_dtor {
// A reference-counted object whose vtable slot 1 releases it.
struct NiRefObject {
    virtual void Unused00();
    virtual void Unref();
    uint32_t refCount;
};

// Particle-system collider manager: one reference-counted collider at 0x30.
struct NiPSysColliderManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiRefObject* collider;

    NiPSysColliderManager* ScalarDeletingDestructor(unsigned int flags);
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void NiPSysModifier_dtor(NiPSysColliderManager* self);
void MemoryManager_UpdateInitState(void* heap, int* lock);
void MemoryManager_Deallocate(void* heap, void* mem, bool aligned);

// Releases the held collider, runs the base destructor and frees the object when asked to.
// src: RTTI (NiPSysColliderManager) and its vtable slot 0: the flag-and-free shape of the deleting destructor.
NiPSysColliderManager* NiPSysColliderManager::ScalarDeletingDestructor(unsigned int flags)
{
    NiRefObject* heldCollider = collider;
    if (heldCollider) {
        if (_InterlockedDecrement((long*)&heldCollider->refCount) == 0)
            heldCollider->Unref();
    }
    NiPSysModifier_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_NiPSysColliderManager_scalar_deleting_dtor

// @f4 0x141c6d8a0
namespace ns_NiPSysColliderManager_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysColliderManager_ms_RTTI;

class NiPSysColliderManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysColliderManager::GetRTTI() const
{
    return &NiPSysColliderManager_ms_RTTI;
}
}   // namespace ns_NiPSysColliderManager_GetRTTI

// @f4 0x141c6d8b0
namespace ns_NiPointer_NiPSysCollider_Release {
// NiPointer_NiPSysCollider_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c6d8b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c6d8b0 {
    uint64_t unk00;  // 00

    void NiPointer_NiPSysCollider_Release(Inner_141c6d8b0* a_object);
};

void Object_141c6d8b0::NiPointer_NiPSysCollider_Release(Inner_141c6d8b0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiPSysCollider_Release

// @f4 0x141c6d8d0
namespace ns_NiPSysCollider_SetManager {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    void* unk30;
};

void NiPSysCollider_SetManager(C* self, void* value)
{
    self->unk30 = value;
}
}   // namespace ns_NiPSysCollider_SetManager

// @f4 0x141c6d8e0
namespace ns_NiPSysCollider_SetNext {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x38];
    RefCounted* refCounted;
};

void NiPSysCollider_SetNext(Object* object, RefCounted* source)
{
    RefCounted* previous = object->refCounted;
    if (previous != source)
    {
        if (source != NULL)
        {
            _InterlockedIncrement(&source->refCount);
        }
        object->refCounted = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
            {
                previous->unknown008();
            }
        }
    }
}
}   // namespace ns_NiPSysCollider_SetNext

// @f4 0x142af30d0
namespace ns_init_NiPSysColliderManager_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysColliderManager_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysColliderManager type by name.  src: STRING "NiPSysColliderManager"
void init_NiPSysColliderManager_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysColliderManager_ms_RTTI, "NiPSysColliderManager", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysColliderManager_ms_RTTI
