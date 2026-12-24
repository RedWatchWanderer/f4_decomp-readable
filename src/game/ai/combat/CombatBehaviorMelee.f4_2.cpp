// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141164d70
namespace ns_CombatBehaviorContextMelee_dtor {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }

    T* m_pObject;
};

class TESForm;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance
{
public:
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = pInstanceData;
        if (data)
        {
            long count = _InterlockedDecrement(&data->uiRefCount);
            if (count == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

struct CombatAttackData
{
    uint32_t unk00[4];
};

template <class T>
class CombatAttackDataArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~CombatAttackDataArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class CombatBehaviorContextBase;
class CombatMeleeAimController;

// Per-context member handler: tears down one blackboard member at its offset in the context.
class CombatBehaviorStaticBlackboardMember
{
public:
    virtual ~CombatBehaviorStaticBlackboardMember();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* apMember);

    void* pName;
    uint32_t uiOffset;
};

template <class T, class Base>
class CombatBehaviorStaticBlackboardBase
{
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    CombatBehaviorStaticBlackboardMember** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >& members =
            BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance();
        if (members.uiSize)
        {
            for (uint32_t i = 0; i < members.uiSize; ++i)
            {
                CombatBehaviorStaticBlackboardMember* member = members.pData[i];
                member->Destroy(reinterpret_cast<char*>(this) + member->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
    enum ATTACK_TYPE
    {
        ATTACK_NONE = 0
    };

    ~CombatBehaviorContextMelee();

    CombatAttackDataArray<CombatAttackData> AttackDataArray;
    CombatAttackDataArray<CombatAttackData> ChargeAttackDataArray;
    ATTACK_TYPE eType;
    float fReach;
    float fMinAttackDistance;
    float fMaxAttackDistance;
    float fSpeedMult;
    uint64_t CurrentEquipmentSet;
    BGSObjectInstance Item;
    uint32_t EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
};

class CombatMeleeAimController : public NiRefObject
{
};

// src: PC_PDB_2019 0x141164d70
CombatBehaviorContextMelee::~CombatBehaviorContextMelee()
{
}
}   // namespace ns_CombatBehaviorContextMelee_dtor

// @f4 0x141169130
namespace ns_BSTArray_Add_CombatAttackData_BGSAttackData {
struct RefCounted_141169130
{
    virtual void Unk00();
    virtual void Release();         // slot 1
    volatile long refCount;         // 0x08
};

struct SmartPointer_141169130
{
    SmartPointer_141169130(const SmartPointer_141169130& other)
    {
        RefCounted_141169130* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }
    ~SmartPointer_141169130()
    {
        RefCounted_141169130* p = pointer;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->Release();
        }
    }

    RefCounted_141169130* pointer;
};

struct ItemArray_141169130 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct RawPointer_141169130
{
    RefCounted_141169130* pointer;
};

void BSTArray_ConstructItems_CombatAttackData(ItemArray_141169130* self, uint32_t index, uint32_t count, RawPointer_141169130* item);

uint32_t BSTArray_Add_CombatAttackData_BGSAttackData(ItemArray_141169130* self, SmartPointer_141169130 item)
{
    uint32_t capacity = self->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, capacity, 0x30);
    if (index != 0xffffffff)
    {
        RawPointer_141169130 copy;
        RefCounted_141169130* p = item.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        copy.pointer = p;
        BSTArray_ConstructItems_CombatAttackData(self, index, 1, &copy);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatAttackData_BGSAttackData

// @f4 0x14116b9b0
namespace ns_BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, class A>
class BSTArray {
    A allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

class Actor;
template<unsigned Bits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class H> class BSPointerHandle { H handle; };
class CombatMeleeDebugData : public CombatObject {
public:
    virtual ~CombatMeleeDebugData();
    struct AttackData;
    NiPoint3 AttackerLocation, AttackerRotation, TargetLocation;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSTArray<AttackData, BSTArrayHeapAllocator> ResultArray;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14116b9b0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatMeleeDebugData_CombatObjectBase_Create
