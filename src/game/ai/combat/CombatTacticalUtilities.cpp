// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409b4d80
namespace ns_lambda_3917b636_operator_call_CombatTacticalUtilities {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_CombatTacticalUtilities(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatTacticalUtilities

// @f4 0x1409b4dd0
namespace ns_lambda_4b841932_operator_call_CombatTacticalUtilities {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatTacticalUtilities(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_CombatTacticalUtilities

// @f4 0x1409b4e20
namespace ns_CombatSuppressiveFireBehavior_ctor {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count
extern float AITimer_fTimer;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    long refCount;   // 0x08
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

class Actor;

template <class T, class U>
class BSPointerHandle
{
public:
    uint32_t bits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class AITimer
{
public:
    AITimer() : fStart(AITimer_fTimer), fEnd(3.402823466e+38f) {}
    float fStart;
    float fEnd;
};

class CombatSuppressiveFireBehavior;

template <class T>
class CombatBlackboardKey
{
public:
    int id;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value) throw();
};

struct ActorCombat
{
    char pad[0x58];
    CombatBlackboard* pCombatBlackboard;
};

class Actor
{
public:
    ActorHandle GetActorHandle() throw();

    char pad[0x328];
    ActorCombat* combat;        // 0x328
};

extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> CombatSuppressiveFireBehaviorKey;

// src: RTTI (vtable ??_7CombatSuppressiveFireBehavior@@6B@)
class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    enum TYPE { TYPE_0 };

    CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags);
    virtual ~CombatSuppressiveFireBehavior();

    float tx, ty, tz;           // 0x10
    ActorHandle hSuppressor;    // 0x1c
    ActorHandle hRequester;     // 0x20
    AITimer WaitTimer;          // 0x24
    TYPE eType;                 // 0x2c
    CombatFlagsT<int> Flags;    // 0x30
};

// src: PC_PDB_2019 0x1409b4e20
CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags)
    : tx(arThreatLocation.x), ty(arThreatLocation.y), tz(arThreatLocation.z), hSuppressor(apSuppressor->GetActorHandle()), hRequester(apRequester->GetActorHandle()), eType(aeType), Flags(aFlags)
{
    ActorCombat* combat = apSuppressor->combat;
    if (combat)
        combat->pCombatBlackboard->Set<CombatSuppressiveFireBehavior*>(CombatSuppressiveFireBehaviorKey, this);
    if (apSuppressor == apRequester)
        Flags.Flags &= ~1;
}
}   // namespace ns_CombatSuppressiveFireBehavior_ctor

// @f4 0x1409b4ef0
namespace ns_CombatSuppressiveFireBehavior_dtor {
extern void* CombatSuppressiveFireBehavior_vftable[];
void CombatSuppressiveFireBehavior_ClearSuppressor(void* apThis);
void CombatObjectBase_dtor(void* apThis);

void CombatSuppressiveFireBehavior_dtor(void** apThis)
{
	*apThis = CombatSuppressiveFireBehavior_vftable;
	CombatSuppressiveFireBehavior_ClearSuppressor(apThis);
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatSuppressiveFireBehavior_dtor

// @f4 0x1409b4f20
namespace ns_CombatSuppressiveFireBehavior_ClearSuppressor {
// addr: 0x1409b4f20
// src: RTTI (CombatSuppressiveFireBehavior); PC_PDB_2019 0x1409b4f20 (CombatSuppressiveFireBehavior::ClearSuppressor); Gamebryo (NiPointer<T>)

struct HandleRef {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Blackboard;
struct Controller {
    char pad00[0x58];
    Blackboard* blackboard;
};

struct Actor {
    char pad00[0x20];
    HandleRef handleRef;
    char pad01[0x328 - 0x20 - sizeof(HandleRef)];
    Controller* controller;
};

struct NiPointer_1409b4f20 {
    Actor* m_pObject;
};
struct Pair {
    NiPointer_1409b4f20 sp;
    void* extra;
};

struct CombatSuppressiveFireBehavior_1409b4f20 {
    char pad00[0x1c];
    uint32_t handle;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern char CombatSuppressiveFireBehaviorKey[];

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, NiPointer_1409b4f20& out) throw();
void CombatBlackboard_Remove_CombatSuppressiveFireBehavior(Blackboard* bb, const void* key) throw();

void CombatSuppressiveFireBehavior_ClearSuppressor(CombatSuppressiveFireBehavior_1409b4f20* self) {
    if (self->handle) {
        Pair pr;
        uint32_t h = self->handle;
        pr.sp.m_pObject = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(h, pr.sp);
        Actor* actor = pr.sp.m_pObject;
        if (actor) {
            if (actor->controller) {
                CombatBlackboard_Remove_CombatSuppressiveFireBehavior(actor->controller->blackboard, CombatSuppressiveFireBehaviorKey);
            }
        }
        self->handle = BSUntypedPointerHandle_21_5_hNull;
        if (actor) {
            HandleRef* ref = &actor->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatSuppressiveFireBehavior_ClearSuppressor

// @f4 0x1409b4fc0
namespace ns_CombatSuppressiveFireBehavior_CheckReady {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;    // src: PC_PDB_2019 0x140e00b50
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the current AI clock in seconds)
extern float AITimer_fTimer;
// src: reasoned name (the equip index the attack check uses)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatSharedObject; 0x10 bytes)
// src: reasoned name (a counted object shared by combat members; the count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior; 0x38 bytes)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;

    NiPoint3 ThreatLocation;                // 10
    BSPointerHandle<Actor> hSuppressor;     // 1c
    BSPointerHandle<Actor> hRequester;      // 20
    AITimer WaitTimer;                      // 24
    uint32_t eType;                         // 2c
    int Flags;                              // 30
};

// src: PC_PDB_2019 0x1409b4fc0
bool CombatSuppressiveFireBehavior::CheckReady() const
{
    // One member is needed when the suppressor also made the request, two otherwise.
    uint32_t uiNeeded = (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) ? 1 : 2;
    // Q14: the result is assigned in every branch; with it preset to true and only cleared when the wait is not
    // over, the 'true' return is placed after the 'false' return.
    bool bReady;
    if (!hSuppressor.m_handle.m_handle || uiRefCount < uiNeeded) {
        // No suppressor yet, or not enough members: nothing to wait for.
        bReady = true;
    } else if (AITimer_fTimer - WaitTimer.fStartTime >= WaitTimer.fTargetTime) {
        // The wait is over. A suppressor that made the request itself must not be starting an attack.
        bReady = true;
        if (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) {
            CombatHandlePtrProxy<Actor> suppressor(hSuppressor);
            // Q14: the looked-up pointer is copied out and its reference dropped by hand; with an owning holder
            // that drops it in its destructor, the saved registers for the actor and the result are exchanged.
            Actor* spsuppressor = suppressor.spObject;
            bReady = spsuppressor && !spsuppressor->IsStartingAttack(BGSEquipIndex_INVALID);
            if (spsuppressor)
                spsuppressor->DecRefCount();
        }
    } else {
        // Still waiting.
        bReady = false;
    }
    return bReady;
}
}   // namespace ns_CombatSuppressiveFireBehavior_CheckReady
