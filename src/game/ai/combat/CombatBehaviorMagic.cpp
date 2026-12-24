// Functions of game/ai/combat/CombatBehaviorMagic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <string.h>

// @f4 0x14115e6c0
namespace ns_lambda_3763db3e_ctor_CombatBehaviorMagic {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorMagic(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorMagic

// @f4 0x14115e6e0
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorMagic {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorMagic(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorMagic(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorMagic

// @f4 0x14115e720
namespace ns_lambda_3917b636_ctor_CombatBehaviorMagic {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_CombatBehaviorMagic(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorMagic

// @f4 0x14115e730
namespace ns_lambda_3917b636_operator_call_CombatBehaviorMagic {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatBehaviorMagic(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorMagic

// @f4 0x14115e780
namespace ns_lambda_4b841932_operator_call_CombatBehaviorMagic {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatBehaviorMagic(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorMagic

// @f4 0x14115e7d0
namespace ns_CombatBehaviorContextMagic_ctor_void {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
};
void CombatStaticBlackboard_ctor_CombatBehaviorMagic(Object* apThis);

Object* CombatBehaviorContextMagic_ctor_void(Object* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorMagic(apThis);
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextMagic_ctor_void

// @f4 0x14115ebd0
namespace ns_CombatBehaviorContextMagic_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10;
    Object2* m18;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    uint8_t pad8[0x8];
    unsigned int m10;
};

Object4* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();

void CombatBehaviorContextMagic_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    Object4* result3 = BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
    if (result3->m10 != 0)
    {
        for (unsigned int cur = 0; cur < result3->m10; cur = cur + 1)
        {
            Object5* sub = ((Object5**)result3->m0)[cur];
            sub->vf4((uint8_t*)apArg1 + sub->m10);
        }
    }
}
}   // namespace ns_CombatBehaviorContextMagic_dtor

// @f4 0x14115f150
namespace ns_CombatBehaviorContextMagic_StopCast {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
void MagicCaster_InterruptCast(uint64_t, uint64_t);

void CombatBehaviorContextMagic_StopCast(uint64_t *argument1)

{
  uint32_t *destination1;
  MagicCaster_InterruptCast((uint64_t)(*argument1),(uint64_t)(0));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)argument1[2] + 0x60)))((uint64_t)((int64_t *)argument1[2]), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (CombatBehaviorController_pCurrentThread + 0x158) + 0x68)));
  if (argument1[3] != 0) {
    destination1 = (uint32_t *)(argument1[3] + 0x34);
    *destination1 = *destination1 & 0xfffffebf;
  }
  return;
}
}   // namespace ns_CombatBehaviorContextMagic_StopCast

// @f4 0x14115f1c0
namespace ns_CombatBehaviorContextMagic_GetTarget {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorContextMagic_GetTarget(int64_t argument1,uint64_t argument2)

{
  (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)(argument1 + 0x10) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)
              (*(int64_t *)
                (CombatBehaviorController_pCurrentThread + 0x158) + 0x68)));
  return argument2;
}
}   // namespace ns_CombatBehaviorContextMagic_GetTarget

// @f4 0x14115f210
namespace ns_CombatBehaviorContextMagic_GetCastingType {
class MagicSystem
{
public:
    enum CastingType : int;
};
class MagicItem
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual void unkVirtual08();
    virtual void unkVirtual09();
    virtual void unkVirtual0a();
    virtual void unkVirtual0b();
    virtual void unkVirtual0c();
    virtual void unkVirtual0d();
    virtual void unkVirtual0e();
    virtual void unkVirtual0f();
    virtual void unkVirtual10();
    virtual void unkVirtual11();
    virtual void unkVirtual12();
    virtual void unkVirtual13();
    virtual void unkVirtual14();
    virtual void unkVirtual15();
    virtual void unkVirtual16();
    virtual void unkVirtual17();
    virtual void unkVirtual18();
    virtual void unkVirtual19();
    virtual void unkVirtual1a();
    virtual void unkVirtual1b();
    virtual void unkVirtual1c();
    virtual void unkVirtual1d();
    virtual void unkVirtual1e();
    virtual void unkVirtual1f();
    virtual void unkVirtual20();
    virtual void unkVirtual21();
    virtual void unkVirtual22();
    virtual void unkVirtual23();
    virtual void unkVirtual24();
    virtual void unkVirtual25();
    virtual void unkVirtual26();
    virtual void unkVirtual27();
    virtual void unkVirtual28();
    virtual void unkVirtual29();
    virtual void unkVirtual2a();
    virtual void unkVirtual2b();
    virtual void unkVirtual2c();
    virtual void unkVirtual2d();
    virtual void unkVirtual2e();
    virtual void unkVirtual2f();
    virtual void unkVirtual30();
    virtual void unkVirtual31();
    virtual void unkVirtual32();
    virtual void unkVirtual33();
    virtual void unkVirtual34();
    virtual void unkVirtual35();
    virtual void unkVirtual36();
    virtual void unkVirtual37();
    virtual void unkVirtual38();
    virtual void unkVirtual39();
    virtual void unkVirtual3a();
    virtual void unkVirtual3b();
    virtual void unkVirtual3c();
    virtual void unkVirtual3d();
    virtual void unkVirtual3e();
    virtual void unkVirtual3f();
    virtual void unkVirtual40();
    virtual void unkVirtual41();
    virtual void unkVirtual42();
    virtual void unkVirtual43();
    virtual void unkVirtual44();
    virtual void unkVirtual45();
    virtual void unkVirtual46();
    virtual void unkVirtual47();
    virtual void unkVirtual48();
    virtual void unkVirtual49();
    virtual void unkVirtual4a();
    virtual void unkVirtual4b();
    virtual void unkVirtual4c();
    virtual void unkVirtual4d();
    virtual void unkVirtual4e();
    virtual void unkVirtual4f();
    virtual void unkVirtual50();
    virtual void unkVirtual51();
    virtual void unkVirtual52();
    virtual void unkVirtual53();
    virtual void unkVirtual54();
    virtual void unkVirtual55();
    virtual void unkVirtual56();
    virtual void unkVirtual57();
    virtual void unkVirtual58();
    virtual void unkVirtual59();
    virtual void unkVirtual5a();
    virtual void unkVirtual5b();
    virtual void unkVirtual5c();
    virtual void unkVirtual5d();
    virtual void unkVirtual5e();
    virtual void unkVirtual5f();
    virtual void unkVirtual60();
    virtual void unkVirtual61();
    virtual void unkVirtual62();
    virtual void unkVirtual63();
    virtual void unkVirtual64();
    virtual void unkVirtual65();
    virtual void unkVirtual66();
    virtual void unkVirtual67();
    virtual void unkVirtual68();
    virtual MagicSystem::CastingType GetCastingType() const;    // slot 105
};
class CombatBehaviorContextMagic
{
public:
    MagicSystem::CastingType GetCastingType() const;

    uint64_t unk00;
    MagicItem* magicItem;       // 0x08
};

// Selector of the "Casting Type Selector" node.
MagicSystem::CastingType CombatBehaviorContextMagic::GetCastingType() const
{
    return magicItem->GetCastingType();
}
}   // namespace ns_CombatBehaviorContextMagic_GetCastingType

// @f4 0x14115f3c0
namespace ns_CombatBehaviorContextMagic_CheckDetection {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle() throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatState: whether the target is detected at 0x22; name assumed)
class CombatState
{
public:
    char cData[0x22];
    bool bTargetDetected;   // 0x22
};

// src: PC_PDB_2019 (CombatController: pCombatState 0x48, hAttacker 0x68, hTarget 0x6c, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x48];
    CombatState* pCombatState;              // 0x48
    char cControllerData50[0x68 - 0x50];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    BSPointerHandle<Actor> hTarget;         // 0x6c
    char cControllerData2[0x178 - 0x70];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatMagicCaster: slot 10 gives the target of the spell; its name assumed)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual CombatTargetPtrProxy GetTarget(CombatController* apController) const;   // slot 10
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic, 32 bytes: spCaster at 0x10)
class CombatBehaviorContextMagic
{
public:
    bool CheckDetection() const;

    char cContextData[0x10];
    NiPointer<CombatMagicCaster> spCaster;   // 0x10
};

// Whether the target can be cast at: true unless it is the controller's target and is not detected.
// src: PC_PDB_2019 0x14115f3c0
bool CombatBehaviorContextMagic::CheckDetection() const
{
    bool bDetected = true;
    const CombatTargetPtrProxy kTarget = spCaster->GetTarget(CombatBehaviorController_pCurrentThread->pContext->pController);
    CombatTargetPtr sptarget(kTarget);
    CombatController* pController = CombatBehaviorController_pCurrentThread->pContext->pController;
    if (sptarget.pActor)
    {
        const unsigned int uiTarget = pController->hTarget.kHandle.uiBits;
        if (sptarget->GetHandle().kHandle.uiBits == uiTarget)
            bDetected = pController->pCombatState->bTargetDetected;
    }
    return bDetected;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckDetection

// @f4 0x14115f4b0
namespace ns_CombatBehaviorContextMagic_CheckAim {
// src: PC_PDB_2019 0x14115f4b0

class Actor;
class HandleManager;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

struct ActorLayout {
    char m_pad00[0x20];
    BSHandleRefObject m_refObject;
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    operator T*() const { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw()
{
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle const& handle, NiPointer<Actor>& out) throw();
};

struct PlayerHolder {
    char m_pad00[0x6c];
    unsigned int m_handle;
    char m_pad01[0x180 - 0x70];
    void* m_pDirect;
};

struct PlayerInner {
    char m_pad00[0x68];
    PlayerHolder* m_pHolder;
};

struct PlayerManager {
    char m_pad00[0x158];
    PlayerInner* m_pInner;
};

extern "C" __declspec(thread) PlayerManager* CombatBehaviorController_pCurrentThread;

struct TargetResult {
    void* m_p00;
    ActorPtrHandle m_handle;
};

class CombatMagicCaster {
public:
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
    virtual void GetTarget(TargetResult& out, PlayerHolder* holder);
};

class CombatProjectileAimController {
public:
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
    virtual bool CheckAim(float angle);
};

class CombatBehaviorContextMagic {
public:
    void* m_p00;
    void* m_p08;
    CombatMagicCaster* m_spCaster;
    CombatProjectileAimController* m_spAimController;

    bool CheckAim(float afMaxAngle) const throw();
};

// src: PC_PDB_2019 0x14115f4b0
bool CombatBehaviorContextMagic::CheckAim(float afMaxAngle) const throw()
{
    bool result = true;
    if (m_spAimController)
    {
        TargetResult target;
        PlayerHolder* holder = CombatBehaviorController_pCurrentThread->m_pInner->m_pHolder;
        m_spCaster->GetTarget(target, holder);

        NiPointer<Actor> sptarget;
        if (target.m_handle.m_handle.m_handle)
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(target.m_handle, sptarget);

        Actor* pTarget = sptarget.m_pObject;
        result = m_spAimController->CheckAim(afMaxAngle);
        if (pTarget)
            releaseActor(pTarget);
    }
    return result;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckAim

// @f4 0x14115f580
namespace ns_CombatBehaviorContextMagic_CalcCastMagicChance {
class CombatController;
class CombatMagicCaster
{
public:
    virtual void unkVirtual00();
    virtual void unkVirtual01();
    virtual void unkVirtual02();
    virtual void unkVirtual03();
    virtual void unkVirtual04();
    virtual void unkVirtual05();
    virtual void unkVirtual06();
    virtual void unkVirtual07();
    virtual bool CheckCast(CombatController* controller);       // slot 8
};
struct CombatBehaviorOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
    CombatController* controller;       // 0x68
};
class CombatBehaviorThread
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    CombatBehaviorOwner* behavior;      // 0x158
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;      // the combat behavior thread that runs now

class CombatBehaviorContextMagic
{
public:
    bool CalcCastMagicChance() const;

    uint64_t unk00, unk08;
    CombatMagicCaster* caster;          // 0x10
};

// Asks the caster with the combat controller of the behavior that runs now.
bool CombatBehaviorContextMagic::CalcCastMagicChance() const
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->behavior->controller;
    return caster->CheckCast(controller);
}
}   // namespace ns_CombatBehaviorContextMagic_CalcCastMagicChance

// @f4 0x14115f5c0
namespace ns_CombatBehaviorContextMagic_CalcDualCastMagicChance {
// Per-thread object holding the world state (TLS offset 0x8f0).  src: reasoned name
extern "C" { extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; }

// Scale applied to the sampled value.  src: reasoned name
extern "C" float fCombatMagicDualCastChance_uValue_str;

// Virtual table of the first object.  src: reasoned name
struct FirstVtbl {
    void* pad000[0x16];                 // +0x00 .. +0xaf
    int (*isReady)(void* self);         // +0xb0
};

struct First {
    FirstVtbl* vtable;
};

// Virtual table of the second object.  src: reasoned name
struct SecondVtbl {
    void* pad000[8];                            // +0x00 .. +0x3f
    float (*sample)(void* self, void* context); // +0x40
};

struct Second {
    SecondVtbl* vtable;
};

// Object sampled by this function.  src: reasoned name
struct Sampler {
    First* first;       // +0
    char pad008[8];
    Second* second;     // +0x10
};

// Returns the scaled sample from the thread's world state.  src: reasoned name
float CombatBehaviorContextMagic_CalcDualCastMagicChance(Sampler* self)
{
    First* first = self->first;
    if (!first->vtable->isReady(first)) {
        float scale = fCombatMagicDualCastChance_uValue_str;
        Second* second = self->second;
        void* world = CombatBehaviorController_pCurrentThread;
        void* holder = *(void**)((char*)world + 0x158);
        void* context = *(void**)((char*)holder + 0x68);
        return second->vtable->sample(second, context) * scale;
    }
    return 0.0f;
}
}   // namespace ns_CombatBehaviorContextMagic_CalcDualCastMagicChance

// @f4 0x14115f890
namespace ns_CombatBehaviorContextMagic_SaveGame {
struct SaveStream;
struct SavedReference;
struct SavedPathA;
struct SavedPathB;

// Object with a numeric ID at virtual slot 22.
class IdentifiedObject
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
    virtual uint32_t GetID();
};

void BGSSaveGameBuffer_SaveDataEndian(SaveStream* stream, void* data, uint32_t size, uint32_t count, uint32_t flags);
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(SaveStream* stream, SavedReference* reference, uint32_t flags);
void CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(SaveStream* stream, SavedPathA* path);
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(SaveStream* stream, SavedPathB* path);

struct PathSaveState
{
    IdentifiedObject* owner;
    SavedReference* reference;  // 0x08
    SavedPathA* firstPath;      // 0x10
    SavedPathB* secondPath;     // 0x18

    void CombatBehaviorContextMagic_SaveGame(SaveStream* stream);
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorMagic(PathSaveState* state, SaveStream* stream);

// Writes the base state, the owner ID, the reference and both paths.
void PathSaveState::CombatBehaviorContextMagic_SaveGame(SaveStream* stream)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorMagic(this, stream);
    uint32_t ownerID = owner->GetID();
    BGSSaveGameBuffer_SaveDataEndian(stream, &ownerID, 4, 4, 0);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(stream, reference, 0);
    CombatObjectT_Save_BGSSaveFormBuffer_CombatFormObject(stream, firstPath);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(stream, secondPath);
}
}   // namespace ns_CombatBehaviorContextMagic_SaveGame

// @f4 0x14115fac0
namespace ns_CombatBehaviorCastImmediateSpell_Enter {
class CombatController;

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController
{
public:
    bool CheckRange() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextMagic: the aim controller at 0x18)
class CombatBehaviorContextMagic
{
public:
    bool CheckStartCast() const throw();
    bool CastSpell(bool abImmediate) const throw();

    char cContextData[0x18];
    CombatProjectileAimController* pAimController;   // 0x18
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStackEntries
{
    unsigned int uiAllocSize;
    unsigned int uiPad04;
    union
    {
        CombatBehaviorStackEntry* pHeap;
        CombatBehaviorStackEntry kLocal[1];
    };

    const CombatBehaviorStackEntry* GetData() const { return (uiAllocSize & 0x80000000) ? kLocal : pHeap; }
};

struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    CombatBehaviorStackEntries kEntries;

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        return reinterpret_cast<T*>(pBuffer + kEntries.GetData()[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130, the tree context at 0x158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { unsigned int i = uiStackIndex; return pStack->GetContext<T>(i); }
    void SetFailed(bool abFailed) throw();
    void Ascend() throw();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
    char cThreadData2[0x158 - 0x134];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorCastImmediateSpell: its cast flag at 0x8)
class CombatBehaviorCastImmediateSpell
{
public:
    void Enter();

    char cBehaviorData[8];
    bool bDualCast;   // 0x08
};

// Casts the spell at once when the target is in range and the cast can start; else fails the behavior.
// src: PC_PDB_2019 0x14115fac0
void CombatBehaviorCastImmediateSpell::Enter()
{
    CombatBehaviorContextMagic* pContext = CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextMagic>();
    CombatProjectileAimController* pAimController = pContext->pAimController;
    if ((!pAimController || pAimController->CheckRange()) && pContext->CheckStartCast() && pContext->CastSpell(bDualCast))
        return;
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_Enter

// @f4 0x14115fb80
namespace ns_CombatBehaviorCastImmediateSpell_Update {
// CombatBehaviorThread and the small-array frame stack of the behaviour tree.
// src: PDB 1.10.155
struct CombatBehaviorThread;

struct CombatBehaviorStack
{
    unsigned __int8* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

struct CombatBehaviorObjectPtr
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        unsigned int uiStackIndex;     // 0x08
        unsigned __int64 uiStackIndexAndPad;
    };
};

struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        unsigned __int8 InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame   // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>
{
    const void* pNode;
    unsigned int uiOffset;
    unsigned int uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    unsigned __int8 InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                                       // 0x108
};

struct CombatController;

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned __int8 gapResourceAndThreadArrays[0x68];  // ResourceMap, ThreadArray, CurrentThreadStack, pDefaultThread
    CombatController* pCombatController;               // 0x68
};

struct CombatBehaviorThread   // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    unsigned int uiStackPosition;                  // 0x120
    unsigned int uiReserved;                       // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
    unsigned __int8 gapAfterContext[0x158 - 0x138];
    CombatBehaviorController* pController;         // 0x158
};

// src: PDB 1.10.155
struct MagicCaster
{
    enum State
    {
        NO_SPELL = 0x0,
        REQUEST = 0x1,
        CHARGE = 0x2,
        CAST = 0x4,
        RELEASE = 0x5,
        FIND_TARGETS = 0x6,
        ERR_SPELL_DISABLED = 0x7,
        ERR_ALREADY_CASTING = 0x8,
        ERR_CANNOT_CAST = 0x9,
    };

    void* vftable;                    // 0x00
    BSTArrayHeapAllocator hSounds;    // 0x08
    BSTArrayBase hSoundsBase;         // 0x18
    unsigned int hDesiredTarget;      // 0x20
    unsigned int uiReserved;          // 0x24
    void* pCurrentSpell;              // 0x28  (MagicItem *)
    State eState;                     // 0x30
};

struct CombatMagicCaster;

// src: PDB 1.10.155 (entries of CombatMagicCaster's vtable up to CalcMagicHoldTime)
struct CombatMagicCasterVtbl
{
    void (__fastcall* Destroy)(CombatMagicCaster*);
    void (__fastcall* DeleteThis)(CombatMagicCaster*);
    unsigned int (__fastcall* GetObjectType)(CombatMagicCaster*);
    void (__fastcall* SaveGame)(CombatMagicCaster*, void*);
    void (__fastcall* LoadGame)(CombatMagicCaster*, void*);
    int (__fastcall* GetCategory)(CombatMagicCaster*);
    bool (__fastcall* CheckStartCast)(CombatMagicCaster*, const CombatController*);
    bool (__fastcall* CheckStopCast)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcCastMagicChance)(CombatMagicCaster*, const CombatController*);
    float (__fastcall* CalcMagicHoldTime)(CombatMagicCaster*, const CombatController*);
};

struct CombatMagicCaster   // src: PDB 1.10.155
{
    CombatMagicCasterVtbl* vftable;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: PDB 1.10.155 (its bases are empty, so pMagicCaster is the first member)
struct CombatBehaviorContextMagic
{
    MagicCaster* pMagicCaster;                        // 0x00
    void* pMagic;                                     // 0x08  (MagicItem *)
    NiPointer<CombatMagicCaster> spCaster;            // 0x10
    NiPointer<void> spAimController;                  // 0x18
};

struct AITimer   // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 0x14115fb80
struct CombatBehaviorCastImmediateSpell
{
    void Update();

    AITimer HoldTimer;   // 0x00
    bool bDualCast;      // 0x08
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the running behaviour thread
extern float AITimer_fTimer;                                      // AITimer::fTimer
extern float fCombatMagicProjectileFiringArc_uValue_str;                                      // fCombatMagicProjectileFiringArc
extern const float real_ff7fffff;                                // -FLT_MAX

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* pThread);                             // CombatBehaviorThread::Ascend
void CombatBehaviorThread_SetFailed(CombatBehaviorThread* pThread, bool bFailed);               // CombatBehaviorThread::SetFailed
void CombatBehaviorContextMagic_ReadyCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReadyCast
void CombatBehaviorContextMagic_ReleaseCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::ReleaseCast
void CombatBehaviorContextMagic_StopCast(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::StopCast
bool CombatBehaviorContextMagic_CheckDetection(CombatBehaviorContextMagic* pContext);                      // CombatBehaviorContextMagic::CheckDetection
bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* pContext, float fFiringArc);    // CombatBehaviorContextMagic::CheckAim

// src: PC_PDB_2019 0x14115fb80
void CombatBehaviorCastImmediateSpell::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
    CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
        pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

    if (!(HoldTimer.fTargetTime > real_ff7fffff))
    {
        MagicCaster::State eState = pContext->pMagicCaster->eState;
        if (eState == (MagicCaster::CHARGE | MagicCaster::REQUEST))
        {
            CombatBehaviorContextMagic_ReadyCast(pContext);

            CombatMagicCaster* pCaster = pContext->spCaster.m_pObject;
            const CombatController* pCombatController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            float fHoldTime = pCaster->vftable->CalcMagicHoldTime(pCaster, pCombatController);

            HoldTimer.fStartTime = AITimer_fTimer;
            HoldTimer.fTargetTime = fHoldTime;
        }
        else if (eState == MagicCaster::NO_SPELL)
        {
            CombatBehaviorContextMagic_StopCast(pContext);
            CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
        }
    }
    else if (AITimer_fTimer - HoldTimer.fStartTime >= HoldTimer.fTargetTime)
    {
        if (pContext->pMagicCaster->eState == MagicCaster::NO_SPELL)
        {
            CombatBehaviorThread_SetFailed(pThread, true);
            CombatBehaviorThread_Ascend_void(pThread);
        }
        else if (CombatBehaviorContextMagic_CheckDetection(pContext) && CombatBehaviorContextMagic_CheckAim(pContext, fCombatMagicProjectileFiringArc_uValue_str))
        {
            CombatBehaviorContextMagic_ReleaseCast(pContext);
            HoldTimer.fStartTime = -FLT_MAX;
            HoldTimer.fTargetTime = -FLT_MAX;
        }
        else
        {
            float fCurrentTime = AITimer_fTimer;
            HoldTimer.fTargetTime = 0.25f;
            HoldTimer.fStartTime = fCurrentTime;
        }
    }
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_Update

// @f4 0x14115fd50
namespace ns_CombatBehaviorCastImmediateSpell_SaveGame {
// The source object whose byte value is appended.  src: reasoned name
struct Source {
    char pad00[8];
    uint8_t value;        // +0x08
};

// A growable array of bytes.  src: reasoned name
struct ByteArray {
    char pad00[8];
    uint8_t* data;        // +0x08
    uint32_t capacity;    // +0x10
    uint32_t count;       // +0x14
};

extern "C" void AITimer_SaveGame(Source* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(ByteArray* array, uint32_t count);

// Appends the source's byte value to the array, growing it when full.
// src: reasoned name
void CombatBehaviorCastImmediateSpell_SaveGame(Source* self, ByteArray* array)
{
    AITimer_SaveGame(self);

    uint8_t value = self->value;
    uint32_t newCount = array->count + 1;

    if (newCount > array->capacity)
        BGSSaveGameBuffer_ExpandBuffer(array, newCount);

    array->data[array->count] = value;
    array->count = newCount;
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_SaveGame

// @f4 0x14115fdb0
namespace ns_CombatBehaviorCastImmediateSpell_LoadGame {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void AITimer_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorCastImmediateSpell_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace ns_CombatBehaviorCastImmediateSpell_LoadGame

// @f4 0x14115fdf0
namespace ns_CombatBehaviorCastConcentrationSpell_Enter {
// The per-thread holder whose indexed entry is inspected here (TLS offset 0x8f0).
// src: reasoned name
struct TlsHolder;

// The resolved display object.  src: reasoned name
struct DisplayObject {
    uint8_t pad000[0x18];
    void* m_pLinked;            // 0x18
};

// The container that owns the indexed entry table.  src: reasoned name
struct EntryContainer {
    uint8_t* m_pBase;           // 0x00
    uint8_t pad008[0x8];
    uint32_t m_uiFlags;         // 0x10
    uint8_t pad014[0x4];
    void* m_pInline;            // 0x18
};

// One entry of the container's index table: the byte offset of the object.
struct Entry {
    uint8_t pad000[0x8];
    uint32_t m_uiOffset;        // 0x08
    uint8_t pad00c[0x4];
};

struct TlsHolder {
    uint8_t pad000[0x128];
    EntryContainer* m_pContainer;   // 0x128
    uint32_t m_uiIndex;             // 0x130
};

// The two-value result written on success.  src: reasoned name
struct PointResult {
    float m_fX;                 // 0x00
    float m_fY;                 // 0x04
    uint8_t m_bMode;            // 0x08
};

// Threshold and result constants.  src: reasoned name
extern "C" float fCombatMagicProjectileFiringArc_uValue_str;
extern "C" float AITimer_fTimer;

// The per-thread holder (TLS offset 0x8f0).  src: reasoned name
extern "C" __declspec(thread) TlsHolder* CombatBehaviorController_pCurrentThread;

extern "C" bool CombatProjectileAimController_CheckRange(void* linked);
extern "C" bool CombatBehaviorContextMagic_CheckStartCast(DisplayObject* object);
extern "C" bool CombatBehaviorContextMagic_CheckDetection(DisplayObject* object);
extern "C" bool CombatBehaviorContextMagic_CheckAim(DisplayObject* object, float limit);
extern "C" bool CombatBehaviorContextMagic_CastSpell(DisplayObject* object, uint8_t mode);
extern "C" void CombatBehaviorThread_SetFailed(TlsHolder* holder, bool flag);
extern "C" void CombatBehaviorThread_Ascend_void(TlsHolder* holder);

// Resolves the current entry and writes its position when it is displayable.
// src: reasoned name
void CombatBehaviorCastConcentrationSpell_Enter(PointResult* result)
{
    TlsHolder* holder = CombatBehaviorController_pCurrentThread;
    EntryContainer* container = holder->m_pContainer;
    Entry* pEntries = (container->m_uiFlags & 0x80000000) ? (Entry*)&container->m_pInline : (Entry*)container->m_pInline;
    DisplayObject* object = (DisplayObject*)(holder->m_pContainer->m_pBase + pEntries[holder->m_uiIndex].m_uiOffset);

    if ((object->m_pLinked == 0 || CombatProjectileAimController_CheckRange(object->m_pLinked))
        && CombatBehaviorContextMagic_CheckStartCast(object)
        && CombatBehaviorContextMagic_CheckDetection(object)
        && CombatBehaviorContextMagic_CheckAim(object, fCombatMagicProjectileFiringArc_uValue_str)
        && CombatBehaviorContextMagic_CastSpell(object, result->m_bMode))
    {
        result->m_fX = AITimer_fTimer;
        result->m_fY = 1.0f;
    }
    else
    {
        TlsHolder* current = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(current, 1);
        CombatBehaviorThread_Ascend_void(current);
    }
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_Enter

// @f4 0x14115fee0
namespace ns_CombatBehaviorCastConcentrationSpell_Update {
// CombatBehaviorCastConcentrationSpell::Update  // src: PC_PDB_2019 0x14115fee0
// A concentration spell that is already casting is stopped and the behaviour thread
// leaves the context when the caster is done, the target is out of range or out of the
// firing arc; otherwise the check timer is restarted.

struct CombatController;
struct CombatProjectileAimController;

// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;   // 0x00
    float fTargetTime;  // 0x04
};

// src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// Combat caster state; 0 = the caster holds no spell.  // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char pad00[0x30];
    int eState;  // 0x30
};

// src: PDB 1.10.155 (CombatMagicCaster_vtbl)
struct CombatMagicCaster
{
    virtual void Destructor();                                              // 0x00
    virtual void DeleteThis();                                              // 0x08
    virtual unsigned int GetObjectType();                                   // 0x10
    virtual void SaveGame(void* pBuffer);                                   // 0x18
    virtual void LoadGame(void* pBuffer);                                   // 0x20
    virtual int GetCategory();                                              // 0x28
    virtual bool CheckStartCast(const CombatController* pCombatController); // 0x30
    virtual bool CheckStopCast(const CombatController* pCombatController);  // 0x38
};

// src: PDB 1.10.155
struct CombatBehaviorContextMagic
{
    ActorMagicCaster* pMagicCaster;                            // 0x00
    void* pMagic;                                              // 0x08
    NiPointer<CombatMagicCaster> spCaster;                     // 0x10
    NiPointer<CombatProjectileAimController> spAimController;  // 0x18
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;      // 0x00
    unsigned int uiBufferSize;   // 0x08
    unsigned int uiSize;         // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorObjectPtr
{
    struct CombatBehaviorThread* pThread;  // 0x00
    unsigned int uiStackIndex;             // 0x08
};

// src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  // src: PDB 1.10.155
struct CombatBehaviorStackFrame
{
    const void* pNode;   // 0x00
    unsigned int uiOffset;  // 0x08
    unsigned int uiPad;     // 0x0c
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  // src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;  // 0x000
    unsigned char InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    unsigned int uiSize;                       // 0x108
};

// src: PDB 1.10.155
struct CombatBehaviorController
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;  // 0x68

    CombatController* GetCombatController() const { return pCombatController; }
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;                      // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;  // 0x010
    unsigned int uiStackPosition;                   // 0x120
    unsigned int uiReserved;                        // 0x124
    CombatBehaviorObjectPtr ContextPtr;             // 0x128
    const void* pCurrentNode;                       // 0x138
    const void* pPreviousNode;                      // 0x140
    int eStatus;                                    // 0x148
    int eState;                                     // 0x14c
    int Flags;                                      // 0x150
    unsigned int uiThreadID;                        // 0x154
    CombatBehaviorController* pController;          // 0x158
};

// src: PC_PDB_2019 0x14115fee0
struct CombatBehaviorCastConcentrationSpell
{
    AITimer CheckCastTimer;  // 0x00
    bool bDualCast;          // 0x08

    void Update();
};

extern float AITimer_fTimer;  // AITimer::fTimer  // src: PDB 1.10.155
extern float fCombatMagicProjectileFiringArc_uValue_str;  // fCombatMagicProjectileFiringArc, 30 degrees  // src: PDB 1.10.155
extern float fCombatMagicConcentrationFiringArcMult_uValue_str;  // fCombatMagicConcentrationFiringArcMult, 1.5  // src: PDB 1.10.155

// behaviour thread of the calling thread  // src: reasoned
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CombatProjectileAimController::CheckRange  // src: PDB 1.10.155
extern "C" bool CombatProjectileAimController_CheckRange(CombatProjectileAimController* pAimController);
// CombatBehaviorThread::Ascend  // src: PDB 1.10.155
extern "C" void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* pThread);
// CombatBehaviorContextMagic::StopCast  // src: PDB 1.10.155
extern "C" void CombatBehaviorContextMagic_StopCast(CombatBehaviorContextMagic* pContext);
// CombatBehaviorContextMagic::CheckAim  // src: PDB 1.10.155
extern "C" bool CombatBehaviorContextMagic_CheckAim(CombatBehaviorContextMagic* pContext, float fArc);

// src: PC_PDB_2019 0x14115fee0
void CombatBehaviorCastConcentrationSpell::Update()
{
    if ( AITimer_fTimer - CheckCastTimer.fStartTime >= CheckCastTimer.fTargetTime )
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread* pContextThread = pThread->ContextPtr.pThread;
        CombatBehaviorStackFrame* pFrames =
            pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
                ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
                : reinterpret_cast<CombatBehaviorStackFrame*>(
                      pContextThread->StackFrameArray.Allocator.Buffer.pExternal);
        CombatBehaviorContextMagic* pContext = reinterpret_cast<CombatBehaviorContextMagic*>(
            pContextThread->Stack.pBuffer + pFrames[pThread->ContextPtr.uiStackIndex].uiOffset);

        if ( pContext->pMagicCaster->eState == 0
             || pContext->spCaster.m_pObject->CheckStopCast(pThread->pController->GetCombatController())
             || (pContext->spAimController.m_pObject != NULL
                 && !CombatProjectileAimController_CheckRange(pContext->spAimController.m_pObject))
             || !CombatBehaviorContextMagic_CheckAim(pContext, fCombatMagicProjectileFiringArc_uValue_str * fCombatMagicConcentrationFiringArcMult_uValue_str) )
        {
            CombatBehaviorContextMagic_StopCast(pContext);
            CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
        }

        float fTimerNow = AITimer_fTimer;
        CheckCastTimer.fTargetTime = 0.25f;
        CheckCastTimer.fStartTime = fTimerNow;
    }
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_Update

// @f4 0x141160050
namespace ns_CombatBehaviorCastConcentrationSpell_SaveGame {
// Growable byte buffer that values are appended to.
struct WriteBuffer
{
    void* owner;        // 0x00
    uint8_t* data;      // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14

    void Write(uint8_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(WriteBuffer* buffer, uint32_t newCapacity);

inline void WriteBuffer::Write(uint8_t value)
{
    uint32_t newSize = size + 1;
    if (newSize > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, newSize);
    data[size] = value;
    size = newSize;
}

struct SavedRecord
{
    void* vtable;    // 0x00
    uint8_t value;   // 0x08

    void CombatBehaviorCastConcentrationSpell_SaveGame(WriteBuffer* buffer);
};

void AITimer_SaveGame(SavedRecord* record, WriteBuffer* buffer);

// Writes the base record, then appends the one-byte value.
void SavedRecord::CombatBehaviorCastConcentrationSpell_SaveGame(WriteBuffer* buffer)
{
    AITimer_SaveGame(this, buffer);
    buffer->Write(value);
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_SaveGame

// @f4 0x1411600b0
namespace ns_CombatBehaviorCastConcentrationSpell_LoadGame {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void AITimer_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorCastConcentrationSpell_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 1, 1);
}
}   // namespace ns_CombatBehaviorCastConcentrationSpell_LoadGame

// @f4 0x141161230
namespace ns_lambda_14e183bb_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_14e183bb_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_14e183bb_operator_call

// @f4 0x1411612b0
namespace ns_lambda_3013e347_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3013e347_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3013e347_operator_call

// @f4 0x141161330
namespace ns_lambda_877a01e6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_877a01e6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_877a01e6_operator_call

// @f4 0x1411613c0
namespace ns_lambda_3ff29791_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_3ff29791_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_3ff29791_operator_call

// @f4 0x1411613e0
namespace ns_lambda_3ff29791_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_3ff29791_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_3ff29791_helper_func_cdecl

// @f4 0x141161430
namespace ns_lambda_bb457d99_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb457d99_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_bb457d99_operator_call

// @f4 0x141161480
namespace ns_lambda_bb457d99_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb457d99_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_bb457d99_helper_func_cdecl

// @f4 0x1411614e0
namespace ns_lambda_50634135_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50634135_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_50634135_operator_call

// @f4 0x141161530
namespace ns_lambda_50634135_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_50634135_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_50634135_helper_func_cdecl

// @f4 0x141161760
namespace ns_CombatBehaviorExpression_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x141161760
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic

// @f4 0x1411617c0
namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x1411617c0
template <>
template <>
EquipItemFunc::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_CombatInventoryItem_CombatInventoryItem_CombatBehaviorMagic

// @f4 0x141161820
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMagic {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x141161820
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMagic

// @f4 0x141161880
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorMagic {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

// src: PC_PDB_2019 0x141161880
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> >::operator bool() const;
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorMagic

// @f4 0x1411619f0
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorMagic {
struct CombatBehaviorTree_AddValueNode_CombatBehaviorMagic_Object;

void CombatBehaviorTree_AddValueNodeT_CombatBehaviorMagic(CombatBehaviorTree_AddValueNode_CombatBehaviorMagic_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
CombatBehaviorTree_AddValueNode_CombatBehaviorMagic_Object* CombatBehaviorTree_AddValueNode_CombatBehaviorMagic(CombatBehaviorTree_AddValueNode_CombatBehaviorMagic_Object* object)
{
    CombatBehaviorTree_AddValueNodeT_CombatBehaviorMagic(object);
    return object;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorMagic

// @f4 0x141161a10
namespace ns_CombatBehaviorTree_AddValueNode_MagicSystem_CastingType {
void CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType(void* apThis);

void* CombatBehaviorTree_AddValueNode_MagicSystem_CastingType(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_MagicSystem_CastingType

// @f4 0x141161a30
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorMagic {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_22;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorMagic(void* result, const char* name, void** value, Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_22;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_BSFixedString_2(&owner->field_08, BSFixedString_ctor_char(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf_char_u_int64_char(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorMagic

// @f4 0x141161b20
namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType {
// BSFixedString // src: PDB 1.10.155
struct BSFixedString {
    char* pData;
};

// CombatBehaviorTreeNode base (8 bytes: vftable pointer) // src: PDB 1.10.155
// The allocated block is 0x38 bytes: node at offset 0, then a second struct at offset 0x8
// with vtable slot at +0x28 (offset 0x28 from node base = offset 0x20 from second struct)
// and value at +0x30 (offset 0x28 from second struct)
struct CombatBehaviorTreeNode {
    void* vftable;
};

// CombatBehaviorTree::TreeBuilder // src: PDB 1.10.155
struct TreeBuilder;

// --- Forward declarations ---

extern const char string_526[];
extern const unsigned char CombatBehaviorTreeValueNodeT_vftable_23[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* pInitialized, uint32_t* puiinitFence);
void* MemoryManager_Allocate(void* pBuffer, uint32_t size, uint32_t alignment, bool zeroInit);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* thisptr);
BSFixedString* BSFixedString_ctor_char(BSFixedString* thisptr, const char* apName);
void BSFixedString_dtor(BSFixedString* thisptr);
BSFixedString* BSFixedString_operator_assign_BSFixedString_2(BSFixedString* thisptr, const BSFixedString* src);
void BSsprintf_char_u_int64_char(char* buf, uint32_t bufSize, const char* fmt, ...);
void CombatBehaviorTree_AddNode(TreeBuilder* builder, const char* name, CombatBehaviorTreeNode* node);

// CombatBehaviorTree::AddValueNodeT<unsigned int,enum MagicSystem::CastingType> // src: PDB 1.10.155
TreeBuilder* CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType(TreeBuilder* result, const char* apName, uint32_t* arValue, const unsigned char* apNode)
{
    CombatBehaviorTreeNode* node;
    char pname[272];

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* pAlloc = MemoryManager_Allocate((void*)&MemoryManager_Instance_cbuffer, 0x38, 0, false);
    node = (CombatBehaviorTreeNode*)pAlloc;

    if (pAlloc != nullptr) {
        CombatBehaviorTreeNode_ctor(node);
        *(const unsigned char**)((char*)node + 0x28) = apNode;
        node->vftable = (void*)&CombatBehaviorTreeValueNodeT_vftable_23;
        *(uint32_t*)((char*)node + 0x30) = *arValue;
    } else {
        node = nullptr;
    }

    BSFixedString v13;
    BSFixedString* pStr = BSFixedString_ctor_char(&v13, apName);
    BSFixedString_operator_assign_BSFixedString_2((BSFixedString*)((char*)apNode + 8), pStr);
    BSFixedString_dtor(&v13);

    BSsprintf_char_u_int64_char(pname, 0x104, string_526, apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_MagicSystem_CastingType

// @f4 0x141161c10
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend_void();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that casts a concentration spell.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastConcentrationSpell {
public:
    CombatBehaviorCastConcentrationSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastConcentrationSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastConcentrationSpell) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastConcentrationSpell;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell

// @f4 0x141161c70
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell_bool {
// Allocates a concentration-spell casting behavior on a combat behavior stack: the stack's buffer is made big enough,
// the new object's position is taken and the size advanced, the behavior is built in place (its cast timer unset, the
// dual-cast flag from the argument), and a pointer object (stack and position) is returned.
// Names from the PDB (src: PDB 1.10.155): CombatBehaviorStack with Allocate, CheckBuffer (in a comment), pBuffer,
// uiBufferSize and uiSize, its ObjectPtr with pStack, uiPosition and QPosition, CombatBehaviorCastConcentrationSpell
// with CheckCastTimer and bDualCast, AITimer with its members. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155 (members and constructor)
class CombatBehaviorCastConcentrationSpell
{
public:
    CombatBehaviorCastConcentrationSpell(bool dualCast) : bDualCast(dualCast) {}

    AITimer CheckCastTimer;
    bool    bDualCast;
};

// src: PDB 1.10.155 (class, members and methods)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        uint32_t QPosition() const { return uiPosition; }

        const CombatBehaviorStack* pStack;
        uint32_t                   uiPosition;
    };

    template <class T, class Data1>
    ObjectPtr Allocate(const Data1& data1);

    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // CheckBuffer (src: PDB 1.10.155)

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell, bool>(
    const bool& data1)
{
    uint32_t newSize = uiSize + sizeof(CombatBehaviorCastConcentrationSpell);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object(this, uiSize);
    uiSize = newSize;
    new (pBuffer + object.QPosition()) CombatBehaviorCastConcentrationSpell(data1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastConcentrationSpell_bool

// @f4 0x141161ce0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend_void();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that casts a spell at once.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastImmediateSpell {
public:
    CombatBehaviorCastImmediateSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastImmediateSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastImmediateSpell) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastImmediateSpell;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell

// @f4 0x141161d40
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool {
struct BehaviorBuffer;

struct SampleHandle
{
    BehaviorBuffer* buffer;
    uint32_t offset;
};

struct SampleState
{
    float minimum;
    float maximum;
    uint8_t mode;

    explicit SampleState(uint8_t sampleMode)
        : minimum(-FLT_MAX), maximum(-FLT_MAX), mode(sampleMode) {}
};

struct BehaviorBuffer
{
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;

    SampleHandle CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool(const uint8_t& mode);
};

void CombatBehaviorStack_CheckBuffer(BehaviorBuffer* buffer, uint32_t requiredCapacity);

SampleHandle BehaviorBuffer::CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool(const uint8_t& mode)
{
    const uint32_t newSize = size + sizeof(SampleState);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = size;
    SampleHandle result = { this, offset };
    size = newSize;
    new (bytes + offset) SampleState(mode);
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCastImmediateSpell_bool

// @f4 0x141161db0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMagic {
struct PayloadLayout
{
    void* fields;
    uint64_t field08;
    uint32_t fieldCount;
    uint32_t field14;
    uint32_t payloadSize;
};

struct Entry
{
    uint64_t field00;
    uint64_t field08;
    void* owner;
    void* next;
};

struct EntryArena;
struct EntryHandle
{
    EntryArena* arena;
    uint32_t offset;
};

struct EntryArena
{
    uint8_t* storage;
    uint32_t capacity;
    uint32_t used;

    EntryHandle CombatBehaviorStack_Allocate_CombatBehaviorContextMagic();
};

const PayloadLayout* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
void CombatBehaviorStack_CheckBuffer(EntryArena* arena, uint32_t capacity);
void CombatStaticBlackboard_ctor_CombatBehaviorMagic(Entry* entry);

inline uint32_t AlignToWord(uint32_t size)
{
    return (size + 3) & ~3u;
}

EntryHandle EntryArena::CombatBehaviorStack_Allocate_CombatBehaviorContextMagic()
{
    const uint32_t payloadSize = AlignToWord(BSTSingletonImplicit_QInstance_CombatBehaviorMagic()->payloadSize);
    const uint32_t newSize = used + AlignToWord(sizeof(Entry) + payloadSize);
    CombatBehaviorStack_CheckBuffer(this, newSize);

    const uint32_t offset = used;
    used = newSize;
    EntryHandle handle = { this, offset };

    Entry* entry = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(storage) + offset);
    if (entry)
    {
        CombatStaticBlackboard_ctor_CombatBehaviorMagic(entry);
        entry->owner = 0;
        entry->next = 0;
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMagic

// @f4 0x141161e20
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMagic {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_CombatBehaviorMagic(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextMagic_ctor_CombatInventoryItem(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_CombatBehaviorMagic(Callback* cb)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorMagic(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextMagic_ctor_CombatInventoryItem(ptr, *res);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMagic

// @f4 0x141161ee0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPrepareDualCast {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorPrepareDualCast(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPrepareDualCast

// @f4 0x141161f30
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMagic {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* CombatBehaviorTreeConditionalNode_vftable_23[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = CombatBehaviorTreeConditionalNode_vftable_23;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMagic(const NodeExpression* condition, bool negated)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMagic

// @f4 0x141161fd0
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorMagic {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_5;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorMagic(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_5;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorMagic

// @f4 0x141162080
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCastConcentrationSpell;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell

// @f4 0x141162170
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorCastImmediateSpell;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell

// @f4 0x1411621e0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell_bool {
// src: PC_PDB_2019 0x1411621e0 (declaration types; members are read and written at byte offsets)

extern uint8_t CombatBehaviorTreeNodeObject1_vftable_8[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell_bool(uint8_t* a0)
{
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    uint8_t* r0 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x30), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        CombatBehaviorTreeNode_ctor(r0);
        *(uint64_t*)(r0) = (uint64_t)CombatBehaviorTreeNodeObject1_vftable_8;
        *(uint8_t*)(r0 + 0x28) = (uint8_t)*(uint8_t*)(a0);
        return r0;
    } else {
        return r0;
    }
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastImmediateSpell_bool

// @f4 0x141162260
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPrepareDualCast {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorPrepareDualCast;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPrepareDualCast

// @f4 0x1411622f0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMagic {
struct Header
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t size;
};

struct Info
{
    uint8_t unknown000[0x18];
    uint32_t length;
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();

void CombatBehaviorContextMagic_dtor(void* buffer);

void CombatBehaviorStack_Deallocate_CombatBehaviorContextMagic(Header* object)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
    uint32_t blockSize = (info->length + 3) & 0xfffffffc;
    blockSize += 0x20;
    void* buffer = object->base + (object->size - blockSize);
    CombatBehaviorContextMagic_dtor(buffer);
    object->size -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMagic

// @f4 0x141162340
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e857d47e {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e857d47e(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e857d47e

// @f4 0x1411623c0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_5aee167e_lambda_a905c00a

// @f4 0x1411625b0
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMagic {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMagic()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMagic

// @f4 0x1411625d0
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMagic {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMagic()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMagic

// @f4 0x141162610
namespace ns_CombatObjectT_Load_BGSLoadFormBuffer_NiPointer_CombatMagicCaster {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load_BGSLoadFormBuffer(void* apThis);

void CombatObjectT_Load_BGSLoadFormBuffer_NiPointer_CombatMagicCaster(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load_BGSLoadFormBuffer(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_BGSLoadFormBuffer_NiPointer_CombatMagicCaster

// @f4 0x141162660
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorMagic(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextMagic_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorMagic(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_ctor

// @f4 0x1411626f0
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorMagic {
void CombatStaticBlackboard_ctor_CombatBehaviorMagic(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorMagic(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorMagic(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorMagic

// @f4 0x141162710
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMagic {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_23[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMagic(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_23;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMagic

// @f4 0x141162760
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorMagic {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_5[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorMagic(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_5;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorMagic

// @f4 0x1411627a0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_ctor

// @f4 0x1411627d0
namespace ns_CombatBehaviorTreeNodeObject1_ctor_bool {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject1_vftable_9[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_ctor_bool(Object* apThis, Arg1* apArg1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_9;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_bool

// @f4 0x141162810
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorCastImmediateSpell_bool_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* CombatBehaviorTreeNodeObject1_vftable_8[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject1_CombatBehaviorCastImmediateSpell_bool_ctor(Object* apThis, Arg1* apArg1)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_8;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorCastImmediateSpell_bool_ctor

// @f4 0x141162850
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObject_vftable_17[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_vftable_17;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_ctor

// @f4 0x141162880
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_ctor

// @f4 0x1411628b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_ctor

// @f4 0x1411628e0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMagic {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_25[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMagic();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMagic()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_25;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMagic

// @f4 0x141162910
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_ctor {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::`vftable`  // src: PDB 1.10.155
extern const unsigned char CombatBehaviorTreeNodeObjectBase_vftable_24[];

// CombatBehaviorCastImmediateSpell  // src: PDB 1.10.155
class CombatBehaviorCastImmediateSpell;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
class CombatBehaviorTreeNode
{
public:
    const void* __vftable;  // 0x00
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* this_);

// CombatBehaviorTreeNodeObjectBase<T>  // src: PDB 1.10.155
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase();
};

template <class T>
CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase()
{
    CombatBehaviorTreeNode_ctor(this);
    this->__vftable = CombatBehaviorTreeNodeObjectBase_vftable_24;
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_ctor

// @f4 0x141162940
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_ctor

// @f4 0x141162970
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorMagic {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141162970 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_22[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBA?AW4CastingType@MagicSystem@@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_141162970* ConstructCombatBehaviorTreeValueNodeT(CombatBehaviorTreeValueNodeT_141162970* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_22;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorMagic

// @f4 0x1411629c0
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem_CastingType_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_23[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem_CastingType_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_23;
	apThis->u30 = apArg1->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_MagicSystem_CastingType_ctor

// @f4 0x141162a10
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorMagic {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* CombatStaticBlackboard_ctor_CombatBehaviorMagic(LayoutData20* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorMagic

// @f4 0x141162a90
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorMagic {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorMagic(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorMagic

// @f4 0x141162b00
namespace ns_CombatBehaviorTreeMagic_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const CombatBehaviorTreeMagic_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Magic": constructor of CombatBehaviorTreeMagic
CombatBehaviorTreeMagic* ConstructCombatBehaviorTreeMagic(CombatBehaviorTreeMagic* tree)
{
    CombatBehaviorTree_ctor(tree, "Magic");
    tree->vtable = CombatBehaviorTreeMagic_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeMagic_ctor

// @f4 0x141162b40
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(void* object);

void CombatBehaviorContext_CombatBehaviorContextMagic_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorMagic(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_dtor

// @f4 0x141162ba0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorMagic {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorMagic(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorMagic(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorMagic

// @f4 0x141162cd0
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorMagic {
struct CombatStaticBlackboard_dtor_CombatBehaviorMagic_Owner;

struct CombatStaticBlackboard_dtor_CombatBehaviorMagic_Member {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Visit(void* target);

    uint64_t reserved;
    uint32_t offset;
};

struct CombatStaticBlackboard_dtor_CombatBehaviorMagic_List {
    CombatStaticBlackboard_dtor_CombatBehaviorMagic_Member** data;
    uint64_t capacity;
    uint32_t size;
};

CombatStaticBlackboard_dtor_CombatBehaviorMagic_List* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(CombatStaticBlackboard_dtor_CombatBehaviorMagic_Owner* owner);

// Visits every registered member of the owner with the address of its field inside the owner.
void CombatStaticBlackboard_dtor_CombatBehaviorMagic(CombatStaticBlackboard_dtor_CombatBehaviorMagic_Owner* owner)
{
    CombatStaticBlackboard_dtor_CombatBehaviorMagic_List* list = BSTSingletonImplicit_QInstance_CombatBehaviorMagic(owner);
    if (list->size) {
        for (uint32_t i = 0; i < list->size; ++i) {
            CombatStaticBlackboard_dtor_CombatBehaviorMagic_Member* member = list->data[i];
            member->Visit((char*)owner + member->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorMagic

// @f4 0x141162d30
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorMagic {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorMagic(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorMagic

// @f4 0x141162da0
namespace ns_NiPointer_CombatMagicCaster_operator_assign {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectPointer
{
    RefCountedObject* object;

    ObjectPointer& NiPointer_CombatMagicCaster_operator_assign(RefCountedObject* replacement);
};

ObjectPointer& ObjectPointer::NiPointer_CombatMagicCaster_operator_assign(RefCountedObject* replacement)
{
    RefCountedObject* previous = object;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        object = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace ns_NiPointer_CombatMagicCaster_operator_assign

// @f4 0x141162e00
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBAMXZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141162e60
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextMagic@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141162ec0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMagic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141162f20
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastConcentrationSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141162f80
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorMagic_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastImmediateSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorMagic_2

// @f4 0x141162fe0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastConcentrationSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141163040
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMagic_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMagic_2

// @f4 0x1411630a0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMagic_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMagic_3

// @f4 0x141163100
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic {
struct BehaviorObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(BehaviorObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BehaviorObject* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic(BehaviorObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141163160
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorCastImmediateSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic_2

// @f4 0x1411631c0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPrepareDualCast@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMagic_3

// @f4 0x141163220
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMagic {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMagic(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMagic

// @f4 0x141163280
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMagic_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMagic_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorMagic_2

// @f4 0x1411632e0
namespace ns_CombatBehaviorContextMagic_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMagic_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMagic_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMagic_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextMagic_scalar_deleting_dtor

// @f4 0x141163340
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Abort {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_CombatBehaviorContextMagic_Abort();
    void CombatBehaviorContext_CombatBehaviorContextMagic_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextMagic_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_CombatBehaviorContextMagic_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Abort

// @f4 0x1411633b0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMagic_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextMagic_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Abort

// @f4 0x1411633c0
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMagic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMagic

// @f4 0x1411633f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Abort

// @f4 0x141163420
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Abort

// @f4 0x141163450
namespace ns_NiPointer_CombatMagicCaster_Acquire {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* NiPointer_CombatMagicCaster_Acquire(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace ns_NiPointer_CombatMagicCaster_Acquire

// @f4 0x141163460
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorMagic {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorMagic(Obj* self, int a) { memset_2(self->m_arr, 0, a); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorMagic

// @f4 0x141163470
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorMagic {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorMagic()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorMagic

// @f4 0x141163480
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Enter {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMagic_Enter()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Enter

// @f4 0x141163490
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMagic {
struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;

struct TraversalState
{
    uint8_t traversalData[0x148];
    uint32_t skipChildren;
};

void CombatBehaviorThread_Ascend_void(TraversalState* traversal);
void CombatBehaviorThread_Descend_u_int(TraversalState* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMagic(TraversalState* traversal);
};

void TraversalVisitor::CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMagic(TraversalState* traversal)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return CombatBehaviorThread_Descend_u_int(traversal, 0);

    if (skipChildren)
        traversal->skipChildren = 1;
    return CombatBehaviorThread_Ascend_void(traversal);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMagic

// @f4 0x141163530
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorMagic {
// src: PC_PDB_2019 0x141163530

class CombatBehaviorThread;
class CombatInventoryItem;
class CombatBehaviorContextMagic;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class CombatBehaviorEquipContext;

template <class Context, class Func>
class CombatBehaviorMemberFunc
{
public:
    Func pFunc;
};

template <class Func>
class CombatBehaviorExpression
{
public:
    Func Function;
};

// The byte stack the contexts of a behaviour thread live on.
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class Context, class Arg>
    ObjectPtr Allocate(const Arg& arArg);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = (T*)(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiPosition) : pThread(apThread), uiPosition(auiPosition) {}

        CombatBehaviorThread* pThread;
        unsigned int uiPosition;
    };

    void Descend(unsigned int auiFlags);

    CombatBehaviorStack Stack;
    char StackFrameArray[0x108];
    unsigned int uiStackFrameCount;
    unsigned int unk11c;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const void* pCurrentNode;
    const void* pPreviousNode;
    int eStatus;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Unk1() const;
    virtual void Enter(CombatBehaviorThread* apThread) const;

    char unk08[0x20];
};

template <class Context, class Arg>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    Arg Argument;
};

template <class Context, class Arg>
void CombatBehaviorTreeCreateContextNode1<Context, Arg>::Enter(CombatBehaviorThread* apThread) const
{
    {
        CombatBehaviorStack::ObjectPtr pcontextPtr = apThread->Stack.Allocate<Context>(Argument);
    }
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

typedef const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*EquipItemFunc)() const;

template class CombatBehaviorTreeCreateContextNode1<
    CombatBehaviorContextMagic,
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, EquipItemFunc> > >;
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorMagic

// @f4 0x141163680
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorMagic {
// The behavior stack the node appends its state to.  src: reasoned name
struct BehaviorStack
{
    uint8_t* m_pData;        // 0x00
    uint32_t m_uiCapacity;   // 0x08
    uint32_t m_uiSize;       // 0x0c
    uint8_t m_auGap10[0x110];
    uint32_t m_uiOffset120;  // 0x120
};

// One appended stack element: two coordinates and the node type.
// src: reasoned name
struct StackEntry
{
    float m_fA;        // 0x00
    float m_fB;        // 0x04
    uint8_t m_ucType;  // 0x08
    uint8_t m_auGap09[3];
};

// The behavior node whose type is pushed.  src: reasoned name
struct BehaviorNode
{
    uint8_t m_auGap00[0x28];
    uint8_t m_ucType;  // 0x28
};

// Grows the stack's data buffer to at least the requested size.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);

// Processes the stack's active element.  src: reasoned name
extern "C" void CombatBehaviorCastConcentrationSpell_Enter(uint8_t* element);

// src: reasoned name — pushes the node's state onto the behavior stack.
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorMagic(BehaviorNode* self, BehaviorStack* stack)
{
    uint32_t newSize = stack->m_uiSize + 12;
    CombatBehaviorStack_CheckBuffer(stack, newSize);

    StackEntry* entry = (StackEntry*)(stack->m_pData + stack->m_uiSize);
    stack->m_uiSize = newSize;

    if (entry != NULL)
    {
        entry->m_ucType = self->m_ucType;
        entry->m_fA = -FLT_MAX;
        entry->m_fB = -FLT_MAX;
    }

    CombatBehaviorCastConcentrationSpell_Enter(stack->m_pData + stack->m_uiOffset120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorMagic

// @f4 0x1411636f0
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorMagic_2 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCastImmediateSpell_Enter(void* self);

struct Cls {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct Cls_b {
    void* unk00;
    uint8_t unk08[0x4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorMagic_2(Cls* self, Cls_b* other)
{
    uint32_t ebx = other->unk0c + 0xc;
    CombatBehaviorStack_CheckBuffer(other, ebx);
    uint32_t edx = other->unk0c;
    other->unk0c = ebx;
    uint8_t* rdx = static_cast<uint8_t*>(other->unk00) + edx;
    if (rdx != nullptr) {
        uint8_t al = self->unk28;
        *reinterpret_cast<uint32_t*>(rdx) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rdx + 4) = 0xff7fffff;
        rdx[8] = al;
    }
    uint32_t ecx = other->unk120;
    void* rcx = static_cast<uint8_t*>(other->unk00) + ecx;
    CombatBehaviorCastImmediateSpell_Enter(rcx);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorMagic_2

// @f4 0x141163760
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_Enter {
struct ConcentrationSpellFrame {
    float startTime;
    float updateTime;
    bool started;

    ConcentrationSpellFrame() : startTime(-FLT_MAX), updateTime(-FLT_MAX), started(false)
    {}
};

struct BehaviorStack {
    unsigned char* storage;
    uint32_t unknown08;
    uint32_t usedBytes;
};

class CombatBehaviorCastConcentrationSpell;

template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(BehaviorStack& stack);
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t bytes);
void CombatBehaviorCastConcentrationSpell_Enter(void* behaviorData);

// src: RTTI (owning behavior type) and the creation of its active frame.
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Enter(BehaviorStack& stack)
{
    const uint32_t end = stack.usedBytes + sizeof(ConcentrationSpellFrame);
    CombatBehaviorStack_CheckBuffer(&stack, end);

    const uint32_t frameOffset = stack.usedBytes;
    stack.usedBytes = end;
    ::new (stack.storage + frameOffset) ConcentrationSpellFrame();

    const uint32_t behaviorDataOffset = *reinterpret_cast<const uint32_t*>(
        reinterpret_cast<unsigned char*>(&stack) + 0x120);
    CombatBehaviorCastConcentrationSpell_Enter(stack.storage + behaviorDataOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastConcentrationSpell_Enter

// @f4 0x1411637c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorCastImmediateSpell_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_Enter(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0xc;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0;
    }
    CombatBehaviorCastImmediateSpell_Enter(object->base + object->unknown120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCastImmediateSpell_Enter

// @f4 0x141163820
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_Enter {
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
class CombatBehaviorPrepareDualCast {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorPrepareDualCast::Enter  // src: modding community (Buffout 4 PDB)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorPrepareDualCast::Context>();
    thread->GetObject<CombatBehaviorPrepareDualCast>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPrepareDualCast_Enter

// @f4 0x141163860
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorMagic {
class CombatBehaviorThread;

class CombatBehaviorStack
{
public:
    // A position inside a behavior stack.
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition) : pStack(apStack), uiPosition(auiPosition) {}

        const CombatBehaviorStack* pStack;  // 00
        unsigned int uiPosition;            // 08
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T>
    void Push(const T& arValue)
    {
        unsigned int uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* pValue = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = uiNewSize;
        *pValue = arValue;
    }

    char* pBuffer;          // 00
    unsigned int uiCapacity; // 08
    unsigned int uiSize;    // 0C
};

class CombatBehaviorThread
{
public:
    // A position inside the thread's stack frames.
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiFrame) : pThread(apThread), uiFrame(auiFrame) {}

        CombatBehaviorThread* pThread;  // 00
        unsigned int uiFrame;           // 08
    };

    enum STATUS { STATUS_ZERO = 0, STATUS_ONE = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;                  // 000
    char StackFrameArrayHead[0x118 - 0x10];     // 010 BSTSmallArray<...,16> (capacity + inline frames)
    unsigned int uiFrameCount;                  // 118 StackFrameArray size
    unsigned int pad11c;
    unsigned int uiStackPosition;               // 120
    unsigned int pad124;
    ObjectPtr ContextPtr;                       // 128
    const void* pCurrentNode;                   // 138
    const void* pPreviousNode;                  // 140
    STATUS eStatus;                             // 148
};

class CombatBehaviorContextMagic;

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    char pad00[0x28];
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
protected:
    void EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

// src: PC_PDB_2019 0x141163860
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::EnterContext(CombatBehaviorThread* apThread,
                                                                                  CombatBehaviorStack::ObjectPtr apContextPtr) const
{
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiFrameCount - 1);
    if (apThread->eStatus != CombatBehaviorThread::STATUS_ONE)
        apThread->Descend(0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorMagic

// @f4 0x1411638f0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Exit {
class CombatBehaviorContextBase;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorContextMagic
{
public:
    ~CombatBehaviorContextMagic();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x20;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1411638f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextMagic>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Exit

// @f4 0x141163970
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMagic {
struct SpellCastState {
    unsigned char castingData[0x30];
    unsigned active;
};
struct SpellContext {
    SpellCastState* cast;
};
extern void CombatBehaviorContextMagic_StopCast(SpellContext*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorCastConcentrationSpell {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x141163970
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    SpellContext* context = reinterpret_cast<SpellContext*>(frames->stack.pBuffer + entries[current.index].stackOffset);
    if (context->cast->active)
        CombatBehaviorContextMagic_StopCast(context);
    apThread->stack.uiSize -= sizeof(CombatBehaviorCastConcentrationSpell);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMagic

// @f4 0x1411639e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit {
struct CombatAction
{
    uint64_t actionData[6];
    uint32_t activeCount;
};

struct CombatSpellRecord
{
    CombatAction* action;
};

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    const RecordEntry* Entries() const
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint64_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;
void CombatBehaviorContextMagic_StopCast(CombatSpellRecord* spell);

struct TraversalState
{
    void* data;
    uint32_t depth;
    uint32_t byteOffset;
};

struct ImmediateSpellBehavior
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit(TraversalState& traversal);
};

void ImmediateSpellBehavior::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit(TraversalState& traversal)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    const uint64_t index = cursor->index;
    CombatSpellRecord* spell = reinterpret_cast<CombatSpellRecord*>(
        storage->data + storage->Entries()[static_cast<uint32_t>(index)].offset);
    if (spell->action->activeCount != 0)
        CombatBehaviorContextMagic_StopCast(spell);

    traversal.byteOffset -= 12;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCastImmediateSpell_Exit

// @f4 0x141163a50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Exit {
// Virtual function slot 3 of the combat behavior tree node object base used
// with CombatBehaviorPrepareDualCast (RTTI): lowers the signed child counter
// at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_Exit

// @f4 0x141163a60
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend_void(ScrapStack* stack);
void CombatBehaviorThread_Abort(ScrapStack* stack);

void CombatBehaviorContext_CombatBehaviorContextMagic_Fail(void* address)
{
    ScrapStack* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend_void(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_Fail

// @f4 0x141163ad0
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorMagic {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorMagic(EntryArray* array, void* key)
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
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorMagic

// @f4 0x141163b90
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMagic {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_23;
extern unsigned char CombatBehaviorTreeConditionalNode_type_23[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMagic()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_23 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_23 = CombatBehaviorTreeConditionalNode_local_static_guard_23 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_23, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic);
    }
    return CombatBehaviorTreeConditionalNode_type_23;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMagic

// @f4 0x141163bf0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_105;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_83[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_105 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_105 = CombatBehaviorTreeNodeObjectBase_local_static_guard_105 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_83, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic);
    }
    return CombatBehaviorTreeNodeObjectBase_type_83;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic

// @f4 0x141163c50
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_104;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_82[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_104 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_104 = CombatBehaviorTreeNodeObjectBase_local_static_guard_104 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_82, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_82;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic_2

// @f4 0x141163cb0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_103;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_81[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_103 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_103 = CombatBehaviorTreeNodeObjectBase_local_static_guard_103 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_81, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_81;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMagic_3

// @f4 0x141163e00
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorMagic {
struct Data {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data* BSTSingletonImplicit_QInstance_CombatBehaviorMagic(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorMagic(void* object)
{
    return BSTSingletonImplicit_QInstance_CombatBehaviorMagic(object)->value;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorMagic

// @f4 0x141163e20
namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_GetObjectExtraSize {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorMagic();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorContextMagic_GetObjectExtraSize()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMagic_GetObjectExtraSize

// @f4 0x141163e40
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMagic {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_23;
extern unsigned char CombatBehaviorTreeConditionalNode_type_23[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMagic()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_23 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_23 = CombatBehaviorTreeConditionalNode_local_static_guard_23 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_23, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic);
    }
    return CombatBehaviorTreeConditionalNode_type_23;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMagic

// @f4 0x141163ea0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMagic {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_105;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_83[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMagic()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_105 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_105 = CombatBehaviorTreeNodeObjectBase_local_static_guard_105 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_83, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic);
    }
    return CombatBehaviorTreeNodeObjectBase_type_83;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMagic

// @f4 0x141163f00
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMagic_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_104;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_82[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMagic_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_104 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_104 = CombatBehaviorTreeNodeObjectBase_local_static_guard_104 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_82, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_82;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMagic_2

// @f4 0x141163f60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_103;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_81[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_103 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_103 = CombatBehaviorTreeNodeObjectBase_local_static_guard_103 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_81, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_81;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPrepareDualCast_GetType

// @f4 0x141163fc0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMagic {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
struct MagicSystem { public: enum CastingType { kCastingType }; };
class CombatBehaviorContextMagic {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x141163fc0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextMagic>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMagic

// @f4 0x142abe240
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic

// @f4 0x142abe270
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMagic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMagic()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMagic

// @f4 0x142abe280
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic

// @f4 0x142abe290
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2

// @f4 0x142abe2a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3

// @f4 0x142abe2b0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic();

void init_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic

// @f4 0x142abe2c0
namespace ns_init_DEG_15_CombatBehaviorMagic {
extern float DEG_1_CombatBehaviorMagic;
extern float DEG_15_CombatBehaviorMagic;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMagic()
{
    DEG_15_CombatBehaviorMagic = DEG_1_CombatBehaviorMagic * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMagic

// @f4 0x142abe2e0
namespace ns_init_DEG_1_CombatBehaviorMagic {
extern float DEG_TO_RAD_CombatBehaviorMagic;
extern float DEG_1_CombatBehaviorMagic;

void init_DEG_1_CombatBehaviorMagic()
{
    DEG_1_CombatBehaviorMagic = DEG_TO_RAD_CombatBehaviorMagic;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMagic

// @f4 0x142abe300
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMagic {
extern unsigned char EmptyIdentifierSC_CombatBehaviorMagic[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMagic()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorMagic, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMagic

// @f4 0x142abe310
namespace ns_init_MagicTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMagic MagicTree;
// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const CombatBehaviorTreeMagic_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MagicTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Magic": dynamic initializer of the global CombatBehaviorTreeMagic
void InitCombatBehaviorTreeMagic()
{
    CombatBehaviorTree_ctor(&MagicTree, "Magic");
    MagicTree.vtable = CombatBehaviorTreeMagic_vftable;
    atexit_atonexit(atexit_MagicTree);
}
}   // namespace ns_init_MagicTree

// @f4 0x142abe350
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMagic {
extern float fHk2BSScaleSC_CombatBehaviorMagic;
extern float fBS2HkScaleSC_CombatBehaviorMagic;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMagic()
{
    fBS2HkScaleSC_CombatBehaviorMagic = 1.0f / fHk2BSScaleSC_CombatBehaviorMagic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMagic

// @f4 0x142abe370
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMagic {
extern float DEG_15_CombatBehaviorMagic;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMagic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMagic()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMagic = DEG_15_CombatBehaviorMagic;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMagic

// @f4 0x142abe390
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMagic {
extern float DEG_1_CombatBehaviorMagic;
extern float fSmallAngleS_CombatBehaviorMagic;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMagic()
{
    fSmallAngleS_CombatBehaviorMagic = DEG_1_CombatBehaviorMagic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMagic

// @f4 0x142abe3b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMagic {
extern float DEG_1_CombatBehaviorMagic;
extern float fSmallAngleSpeedS_CombatBehaviorMagic;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMagic()
{
    fSmallAngleSpeedS_CombatBehaviorMagic = DEG_1_CombatBehaviorMagic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMagic

// @f4 0x142abe3d0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMagic {
extern float fBS2HkScaleSC_CombatBehaviorMagic;
extern float vBS2HkScaleSC_CombatBehaviorMagic;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMagic;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMagic;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMagic()
{
	vBS2HkScaleSC_CombatBehaviorMagic = fBS2HkScaleSC_CombatBehaviorMagic;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMagic = fBS2HkScaleSC_CombatBehaviorMagic;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMagic = fBS2HkScaleSC_CombatBehaviorMagic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMagic

// @f4 0x142abe400
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMagic {
extern float fHk2BSScaleSC_CombatBehaviorMagic;
extern float vHk2BSScaleSC_CombatBehaviorMagic;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMagic;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMagic;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMagic()
{
	vHk2BSScaleSC_CombatBehaviorMagic = fHk2BSScaleSC_CombatBehaviorMagic;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMagic = fHk2BSScaleSC_CombatBehaviorMagic;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMagic = fHk2BSScaleSC_CombatBehaviorMagic;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMagic

// @f4 0x142bec910
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic {
// A slot in the global registration table: an object pointer plus bookkeeping.
struct TableEntry {
    void* obj;
    uint64_t unk08;
};

// Registered objects carry an atomic reference count and a virtual table.
struct RegisteredObject {
    virtual void unk00();
    virtual void onReleased();
    long refcount;
};

extern char BSTSingletonSDMBase_pinstanceS_3;

// Walks the registration table backwards, releasing every live entry.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic() {
    int i = 0x1fffff;
    TableEntry* cursor = reinterpret_cast<TableEntry*>(&BSTSingletonSDMBase_pinstanceS_3);
    for (; i >= 0; --i) {
        TableEntry* entry = --cursor;
        RegisteredObject* object = reinterpret_cast<RegisteredObject*>(entry->obj);
        if (object) {
            if ((_InterlockedDecrement(&object->refcount) & 0x3ff) == 0)
                object->onReleased();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMagic

// @f4 0x142bec970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic

// @f4 0x142bec980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_2

// @f4 0x142bec990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorMagic_3

// @f4 0x142bec9a0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_CombatBehaviorMagic;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_CombatBehaviorMagic); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatBehaviorMagic

// @f4 0x142bec9b0
namespace ns_atexit_MagicTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MagicTree() { CombatBehaviorTree_dtor(&MagicTree); }
}   // namespace ns_atexit_MagicTree

// @f4 0x142bec9c0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorMagic {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_37;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorMagic()
{
    if (BSTSingletonImplicit_instance_37.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_37, 0, BSTSingletonImplicit_instance_37.base.size);
        BSTSingletonImplicit_instance_37.heap.Deallocate();
        BSTSingletonImplicit_instance_37.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_37.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_37.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorMagic

// @f4 0x142beca20
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_23;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_23); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMagic

// @f4 0x142beca30
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_83;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_83); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic

// @f4 0x142beca40
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_82;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_82); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_2

// @f4 0x142beca50
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_81;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_81); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMagic_3
