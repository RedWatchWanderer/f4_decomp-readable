// Functions of gamebryo/corelibs/niparticle/NiParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c581b0
namespace ns_NiParticleSystem_UpdateSystemTransform {
class NiUpdateData;
class NiNode;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct NiPoint4 {
    float x, y, z, w;

    NiPoint4& operator=(const NiPoint4& other)
    {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }

    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row)
            m_rows[row] = matrix.m_rows[row];
        return *this;
    }

private:
    NiPoint4 m_rows[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const NiPoint3 NiPoint3_ZERO_2; // NiPoint3::ZERO
extern const NiMatrix3 NiMatrix3_IDENTITY; // NiMatrix3::IDENTITY

class NiAVObject {
public:
    virtual ~NiAVObject();
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

protected:
    unsigned char objectState[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char worldState[0x70];
};

class NiNode : public NiAVObject {};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateWorldData(NiUpdateData* update);

private:
    unsigned char geometryState[0x48];
};

class NiParticles : public BSGeometry {
private:
    unsigned short particleSettings[4];
};

class NiParticleSystem : public NiParticles {
protected:
    void UpdateSystemTransform(NiUpdateData& update);

private:
    unsigned char modifierList[0x18];
    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
    bool m_bResetSystem;
    bool m_bDynamicBounds;
    bool m_bWorldSpace;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(NiParticles) == 0x170, "NiParticles layout");
static_assert(sizeof(NiParticleSystem) == 0x1A0, "NiParticleSystem layout");

// src: PC_PDB_2019 0x141c581b0
void NiParticleSystem::UpdateSystemTransform(NiUpdateData& update)
{
    if (m_bWorldSpace) {
        m_kWorld.m_Translate = NiPoint3_ZERO_2;
        m_kWorld.m_Rotate = NiMatrix3_IDENTITY;
        m_kWorld.m_fScale = (m_pkParent ? m_pkParent->GetWorldTransform().m_fScale : 1.0f) * m_kLocal.m_fScale;
    } else {
        BSGeometry::UpdateWorldData(&update);
    }
}
}   // namespace ns_NiParticleSystem_UpdateSystemTransform

// @f4 0x141c582f0
namespace ns_CreateNS_NiParticleSystem_Create {
void NiParticleSystem_CreateObject();

void CreateNS_NiParticleSystem_Create(void)
{
    NiParticleSystem_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiParticleSystem_Create

// @f4 0x141c58300
namespace ns_NiPointer_NiPSysModifier_ctor {
struct RefCounted {
    void* unk00;
    long refCount;
};

struct Holder {
    RefCounted* ptr;
};

Holder* NiPointer_NiPSysModifier_ctor(Holder* holder, RefCounted* p) {
    holder->ptr = p;
    if (p)
        _InterlockedIncrement(&p->refCount);
    return holder;
}
}   // namespace ns_NiPointer_NiPSysModifier_ctor

// @f4 0x141c58320
namespace ns_NiTListBase_ctor {
// src: RTTI
struct Foo
{
    unsigned long long a;
    unsigned long long b;
    unsigned int c;
};

Foo* NiTListBase_ctor(Foo* self)
{
    self->c = 0;
    self->a = 0;
    self->b = 0;
    return self;
}
}   // namespace ns_NiTListBase_ctor

// @f4 0x141c58330
namespace ns_NiTPointerList_NiPointer_NiPSysModifier_ctor {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};


Object* NiTPointerList_NiPointer_NiPSysModifier_ctor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_NiTPointerList_NiPointer_NiPSysModifier_ctor

// @f4 0x141c58340
namespace ns_NiTPointerListBase_ctor {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};


Object* NiTPointerListBase_ctor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_NiTPointerListBase_ctor

// @f4 0x141c58350
namespace ns_NiPointer_NiPSysModifier_dtor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiPSysModifier_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiPSysModifier_dtor

// @f4 0x141c58370
namespace ns_NiTListBase_dtor {
// Does nothing (an empty override or callback).
void NiTListBase_dtor()
{
}
}   // namespace ns_NiTListBase_dtor

// @f4 0x141c58380
namespace ns_NiTPointerList_NiPointer_NiPSysModifier_dtor {
void NiTPointerListBase_RemoveAll_NiParticleSystem();

void NiTPointerList_NiPointer_NiPSysModifier_dtor(void)
{
    NiTPointerListBase_RemoveAll_NiParticleSystem();
    return;
}
}   // namespace ns_NiTPointerList_NiPointer_NiPSysModifier_dtor

// @f4 0x141c58390
namespace ns_NiTPointerListBase_dtor_NiParticleSystem {
void NiTPointerListBase_RemoveAll_NiParticleSystem();

void NiTPointerListBase_dtor_NiParticleSystem(void)
{
    NiTPointerListBase_RemoveAll_NiParticleSystem();
    return;
}
}   // namespace ns_NiTPointerListBase_dtor_NiParticleSystem

// @f4 0x141c583a0
namespace ns_NiParticleSystem_dtor {
// NiParticleSystem_dtor: runs NiTPointerListBase_RemoveAll_NiParticleSystem on its part at +0x170, then NiParticles_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void NiTPointerListBase_RemoveAll_NiParticleSystem();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    Inner part;  // 170

    void NiParticles_dtor();
    void NiParticleSystem_dtor();
};

void Object::NiParticleSystem_dtor()
{
    part.NiTPointerListBase_RemoveAll_NiParticleSystem();
    NiParticles_dtor();
}
}   // namespace ns_NiParticleSystem_dtor

// @f4 0x141c583d0
namespace ns_NiPointer_NiPSysModifier_operator_assign_NiPointer_NiPSysModifier {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiPSysModifier_operator_assign_NiPointer_NiPSysModifier(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace ns_NiPointer_NiPSysModifier_operator_assign_NiPointer_NiPSysModifier

// @f4 0x141c58410
namespace ns_NiPointer_NiPSysModifier_operator_assign_NiPSysModifier {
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
RefCell42a* NiPointer_NiPSysModifier_operator_assign_NiPSysModifier(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiPSysModifier_operator_assign_NiPSysModifier

// @f4 0x141c58450
namespace ns_NiParticleSystem_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ParticleSystemBase_NiParticles_dtor {
    ~ParticleSystemBase_NiParticles_dtor() throw();
    char reserved[0x170];
};

struct ParticleState_NiTPointerListBase_RemoveAll_NiParticleSystem {
    ~ParticleState_NiTPointerListBase_RemoveAll_NiParticleSystem() throw();
    char reserved[8];
};

// src: RTTI
struct NiParticleSystem : ParticleSystemBase_NiParticles_dtor {
    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, true);
    }

    void* NiParticleSystem_scalar_deleting_dtor(unsigned int flags);
    ParticleState_NiTPointerListBase_RemoveAll_NiParticleSystem state;
};

void* NiParticleSystem::NiParticleSystem_scalar_deleting_dtor(unsigned int flags) {
    this->NiParticleSystem::~NiParticleSystem();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_NiParticleSystem_scalar_deleting_dtor

// @f4 0x141c584d0
namespace ns_NiTPointerListBase_AddHead_NiPointer_NiPSysModifier {
uint64_t BSPointerAllocator_Allocate(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint32_t field10;
};

uint64_t NiTPointerListBase_AddHead_NiPointer_NiPSysModifier(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint64_t callResult301 = BSPointerAllocator_Allocate((reinterpret_cast<uintptr_t>(typed1) + 16));
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(callResult301 + 0x10);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value381 == value421)) {
        if (!(value421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult301 + 0x10) = value421;
        if (!(value381 == 0)) {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
            if (!(atomicValue681 != 0)) {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value381);
                reinterpret_cast<DispatchInterface_4d*>(value381)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(callResult301 + 0x8) = 0;
    const uint64_t value881 = typed1->field0;
    *reinterpret_cast<uint64_t*>(callResult301) = value881;
    const uint64_t value941 = typed1->field0;
    if (!(value941 == 0)) {
        *reinterpret_cast<uint64_t*>(value941 + 0x8) = callResult301;
    } else {
        typed1->field8 = callResult301;
    }
    typed1->field10 = (typed1->field10 + 1);
    typed1->field0 = callResult301;
    return value941;
}
}   // namespace ns_NiTPointerListBase_AddHead_NiPointer_NiPSysModifier

// @f4 0x141c585f0
namespace ns_NiTPointerListBase_AddTail_NiPointer_NiPSysModifier {
struct RefObject {
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    RefObject* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* BSPointerAllocator_Allocate(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void NiTPointerListBase_AddTail_NiPointer_NiPSysModifier(List* list, RefObject** value)
{
    ListNode* node = BSPointerAllocator_Allocate(&list->count);
    RefObject* old = node->item;
    RefObject* item = *value;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->refCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace ns_NiTPointerListBase_AddTail_NiPointer_NiPSysModifier

// @f4 0x141c58680
namespace ns_NiPSysData_ClearAllParticles {
struct UpdateTarget;

// Object with a deep virtual interface; only slot 40 is used here.
class ResettableObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void SetTarget(UpdateTarget* target);

    void NiPSysData_ClearAllParticles();

    uint8_t pad08[0x98];
    uint32_t pendingCount : 16;  // 0xA0
    uint32_t pendingFlags : 16;
};

// Clears the target and the pending count and flags.
void ResettableObject::NiPSysData_ClearAllParticles()
{
    SetTarget(0);
    pendingCount = 0;
    pendingFlags = 0;
}
}   // namespace ns_NiPSysData_ClearAllParticles

// @f4 0x141c586b0
namespace ns_NiTPointerListBase_DeleteItem_NiTListItem_NiPointer_NiPSysModifier {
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

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

struct EntryListOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void NiTPointerListBase_DeleteItem_NiTListItem_NiPointer_NiPSysModifier(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner::NiTPointerListBase_DeleteItem_NiTListItem_NiPointer_NiPSysModifier(ListEntry* a_entry)
{
	NiRefObject* old = a_entry->m_object10.m_object;
	if (old) {
		a_entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(a_entry);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_NiTListItem_NiPointer_NiPSysModifier

// @f4 0x141c58760
namespace ns_NiParticleSystem_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiParticleSystem_ms_RTTI;

class NiParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleSystem::GetRTTI() const
{
    return &NiParticleSystem_ms_RTTI;
}
}   // namespace ns_NiParticleSystem_GetRTTI

// @f4 0x141c58770
namespace ns_NiTPointerListBase_InsertBefore {
uint64_t BSPointerAllocator_Allocate(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint32_t field10;
};

uint64_t NiTPointerListBase_InsertBefore(ObservedLayout1* typed1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult311 = BSPointerAllocator_Allocate((reinterpret_cast<uintptr_t>(typed1) + 16));
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(callResult311 + 0x10);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value361 == value431)) {
        if (!(value431 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult311 + 0x10) = value431;
        if (!(value361 == 0)) {
            const uint32_t atomicValue691 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value361)->value));
            if (!(atomicValue691 != 0)) {
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value361);
                reinterpret_cast<DispatchInterface_4e*>(value361)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(callResult311) = arg2;
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(callResult311 + 0x8) = value841;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value921 == 0)) {
        *reinterpret_cast<uint64_t*>(value921) = callResult311;
    } else {
        typed1->field0 = callResult311;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = callResult311;
    typed1->field10 = (typed1->field10 + 1);
    return callResult311;
}
}   // namespace ns_NiTPointerListBase_InsertBefore

// @f4 0x141c58800
namespace ns_NiParticleSystem_IsParticleSystem {
class NiParticleSystem;

NiParticleSystem* NiParticleSystem_IsParticleSystem(NiParticleSystem* self)
{
    return self;
}
}   // namespace ns_NiParticleSystem_IsParticleSystem

// @f4 0x141c58810
namespace ns_NiTPointerListBase_NewItem_NiParticleSystem {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerListBase_NewItem_NiParticleSystem(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m10);
}
}   // namespace ns_NiTPointerListBase_NewItem_NiParticleSystem

// @f4 0x141c58820
namespace ns_NiPointer_NiPSysModifier_Release {
// NiPointer_NiPSysModifier_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiPSysModifier_Release(Inner* a_object);
};

void Object::NiPointer_NiPSysModifier_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiPSysModifier_Release

// @f4 0x141c58840
namespace ns_NiTPointerListBase_RemoveAll_NiParticleSystem {
// Ref-counted object; the release path is the engine's
// DecRefCount(): atomic decrement, DeleteThis() at zero.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08

    void DecRefCount()
    {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0)
            DeleteThis();
    }
};

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void BSPointerAllocator_Deallocate(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void NiTPointerListBase_RemoveAll_NiParticleSystem(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        BSPointerAllocator_Deallocate(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_NiParticleSystem
