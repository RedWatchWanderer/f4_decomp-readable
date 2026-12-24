// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include <math.h>
#include "Actor.h"

// @f4 0x1411bb7a0
namespace ns_CombatBehaviorContextCover_ShouldMoveInCover {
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
    // Q14: the copy constructor is written out; with the implicit one the handle is copied through other
    // registers and the function comes out 3 bytes shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the state flags at 134; bits 14 to 17 hold a state number)
class Actor : public TESObjectREFR
{
public:
    // src: reasoned name (the state number kept in bits 14 to 17 of the state flags)
    uint32_t GetStateNumber() const { return (uiStateFlags >> 14) & 0xf; }

    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint32_t unk130;                    // 130
    uint32_t uiStateFlags;              // 134
};

// src: PC_PDB_2019 (NiPointer<T>)
// Q14: this stand-in has no destructor; the looked-up reference is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint32_t uiFlags;                   // 150  state flags
    uint32_t unk154;                    // 154
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatSharedObject)
// src: reasoned layout (the reference count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();

    uint32_t uiRefCount;                // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior)
// src: reasoned layout (the suppressor's and the requester's handles at 1c and 20)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    // src: reasoned name (true when a suppressor has taken the behavior over)
    bool HasSuppressor() const
    {
        return hSuppressor.m_handle.m_handle &&
            uiRefCount >= (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle ? 1u : 2u);
    }

    float ThreatLocation[3];                // 10
    BSPointerHandle<Actor> hSuppressor;     // 1c
    BSPointerHandle<Actor> hRequester;      // 20
};

// src: reasoned name (the time the AI timers compare against)
extern float real_ff7fffff;

// src: PC_PDB_2019 (AITimer; 8 bytes)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes)
class AITimeStamp
{
public:
    float fTime;                // 00
};

class CombatCoverLocation;

// src: PC_PDB_2019 (CombatBehaviorContextCover; 0x28 bytes)
class CombatBehaviorContextCover
{
public:
    bool ShouldMoveInCover() const;

    NiPointer<CombatCoverLocation> spCoverLocation;                 // 00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // 08
    AITimer UpdateTimer;                                               // 10
    AITimeStamp fEnteredCoverTimeStamp;                                // 18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // 1c
    uint8_t ucAttackFromCoverFailedCount;                              // 20
    bool bAttackLocationThreatened;                                    // 21
    bool bAttackLocationInvalid;                                       // 22
};

// src: PC_PDB_2019 0x1411bb7a0
bool CombatBehaviorContextCover::ShouldMoveInCover() const
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> attacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Q14: a separate holder takes over the looked-up pointer; built from the proxy's NiPointer as a whole, the
    // pointer lands in rax instead of rdx and the function is 2 bytes longer.
    BSScopedHandleRef<Actor> spattacker(attacker.spObject.m_pObject);
    // Stay put while a suppressor provides covering fire.
    if (spSuppressiveFireBehavior && spSuppressiveFireBehavior->HasSuppressor())
        return false;
    // Stay put when the attack from cover was stamped at the current time.
    if (real_ff7fffff == fAttackedFromCoverTimeStamp.fTime)
        return false;
    // Stay put while the attacker is in state 4.
    if (attacker.GetPointer()->GetStateNumber() == 4)
        return false;
    return true;
}
}   // namespace ns_CombatBehaviorContextCover_ShouldMoveInCover

// @f4 0x1411bc0d0
namespace ns_CombatBehaviorContextCover_RequestSuppressiveFire {
// src: PC_PDB_2019 0x1411bc0d0
// CombatBehaviorContextCover::RequestSuppressiveFire
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Ask for a suppressive fire behaviour on a destination: take the combat attacker (the controller's
// cached pointer when it has one, otherwise resolved from its actor handle into a smart pointer held
// for the length of the call), and when the attacker may request suppressive fire at all and the
// destination is further away than the minimum range, build a suppressive fire request for it -
// marked as a first request while no cover attack has been made recently - and hand it to the
// tactical utilities, storing the behaviour it returns.  The attacker's own suppressive fire bit is
// cleared across the request and put back afterwards.  The call reports whether a behaviour is held.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        const float fCurrentTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
        fStartTime = fCurrentTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

    float fTimeStamp;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// The actor's own flag word at +0x43c: bit 20 is the suppressive fire bit a request must not see.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    unsigned char unk138[0x304];

    unsigned int unk43c_00 : 20;
    unsigned int bSuppressiveFire : 1;
    unsigned int unk43c_21 : 11;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatCoverEdge;
class CombatCoverEdgeSegment;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    uint64_t CoverEdge[11];              // +0x010  CombatCoverEdge
    uint64_t CoverEdgeSegment[3];        // +0x068  CombatCoverEdgeSegment
    NiPoint3 CoverLocation;              // +0x080
    NiPoint3 AttackLocation;             // +0x08c
    NiPoint3 ThreatLocation;             // +0x098
    ActorHandle hActor;                  // +0x0a4
    int eActorStance;                    // +0x0a8
    CombatFlagsT<int> Flags;             // +0x0ac
    float fCoverOffset;                  // +0x0b0
    float fAttackOffset;                 // +0x0b4
    unsigned char ucMinHeight;           // +0x0b8
    unsigned char ucMaxHeight;           // +0x0b9
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    const NiPoint3& GetTargetLocation() const;     // 0x14108d7a0
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    CombatState* pCombatState;                       // +0x048
    uint64_t unk050;
    uint64_t unk058;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController->hAttacker;
    }

    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController
            ->spCachedAttacker.m_pObject;
    }

    static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;

        Actor* pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pAttacker = arAttacker.spActor.m_pObject;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }
};

// The engine's dynamic array on the shared bases.  The base and allocator destructors are the
// game's own out-of-line ones, under the placeholder names the pack resolves by address.
void BSTArrayBase_dtor(BSTArrayBase* apBase);                 // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }

        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
        BSTArrayHeapAllocator_dtor(static_cast<Allocator*>(this));
    }
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireRequest  (game/ai/combat/combatsuppressivefire.h)
// Built out of line by the game; only its members' destruction is this unit's code.
class CombatSuppressiveFireRequest
{
public:
    CombatSuppressiveFireRequest(Actor& arAttacker, const NiPoint3& arTargetLocation,
                                 const NiPoint3& arDestination, CombatFlagsT<int> aFlags);

    BSTArray<ActorHandle> ActorArray;              // +0x00
    Actor* pAttacker;                              // +0x18
    NiPoint3 kTargetLocation;                      // +0x20
    NiPoint3 kDestination;                         // +0x2c
    CombatFlagsT<int> Flags;                       // +0x38
    unsigned int unk3c;
    NiPointer<CombatCoverLocation> spCoverLocation; // +0x40
    float fRadius;                                 // +0x48
    unsigned int unk4c;

private:
    CombatSuppressiveFireRequest(const CombatSuppressiveFireRequest&);
    CombatSuppressiveFireRequest& operator=(const CombatSuppressiveFireRequest&);
};

class CombatTacticalUtilities
{
public:
    static bool CanRequestSuppressiveFire(Actor* apActor);                             // 0x1409b5b90
    static CombatSuppressiveFireBehavior* RequestSuppressiveFireBehavior(
        CombatSuppressiveFireRequest& arRequest);                                      // 0x1409b5c40
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef,
                                          const NiPoint3& arPoint);                    // 0x1410b6b10
};

// The suppressive fire settings: the minimum range a request needs, and the time an attack from
// cover keeps a request from counting as the first one.  Neither address is in the shared symbol
// map, so both keep their placeholder names.
extern float fCombatCoverSuppressiveFireMinTravelDistance_uValue_str;
extern float fCombatCoverAttackedFromCoverRecently_uValue_str;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// src: PC_PDB_2019 0x1411bc0d0
bool CombatBehaviorContextCover::RequestSuppressiveFire(
    const NiPoint3& arDestination,
    NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatActorPtr spattacker;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    Actor* pAttacker = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    if (CombatTacticalUtilities::CanRequestSuppressiveFire(pAttacker))
    {
        const float fMinRange = fCombatCoverSuppressiveFireMinTravelDistance_uValue_str;

        if (CombatUtilities::CalculateDistanceSquared(pAttacker, arDestination) >
            fMinRange * fMinRange)
        {
            const bool bSuppressiveFire = pAttacker->bSuppressiveFire != 0;
            pAttacker->bSuppressiveFire = 0;

            CombatSuppressiveFireRequest request(
                *pAttacker, CombatBehaviorAccessors::GetCombatState()->GetTargetLocation(), arDestination,
                !spCoverLocation.m_pObject ||
                    fAttackedFromCoverTimeStamp.GetElapsedTime() < fCombatCoverAttackedFromCoverRecently_uValue_str);

            arspBehavior = CombatTacticalUtilities::RequestSuppressiveFireBehavior(request);

            if (bSuppressiveFire)
                pAttacker->bSuppressiveFire = 1;
            else
                pAttacker->bSuppressiveFire = 0;
        }
    }

    return arspBehavior.m_pObject != 0;
}
}   // namespace ns_CombatBehaviorContextCover_RequestSuppressiveFire

// @f4 0x1411be920
namespace ns_CombatBehaviorCoverRush_Enter {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRefCount();
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr) {
      if (!_InterlockedDecrement(&ptr->refCount))
        ptr->DeleteThis();
    }
  }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer;
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!out.ptr || !(entry.state & 0x4000000) ||
          (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatAimController : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void aimSlot5();
  virtual void aimSlot6();
  virtual void aimSlot7();
  virtual void aimSlot8();
  virtual void aimSlot9();
  virtual void aimSlot10();
  virtual void aimSlot11();
  virtual void aimSlot12();
  virtual void Update();
  virtual void ClearCombatController();
  virtual CombatAimController *Clone() const;
  char targetAndPriority[0x24];
  unsigned Flags;
};
class CombatInventory {
public:
  char itemsAndEquipment[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char offensiveRanges[0x1c];
  float fDetectionRange;
};
class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char steering[0x10];
  unsigned hAttacker, hTarget;
  char controllerState[0x40];
  CombatAimController *pActiveAimController;
  char actorState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool CombatController_CheckMovement_NiPoint3_float(const CombatController *, const NiPoint3 &,
                          float) throw();
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool) throw();
extern void CombatBehaviorThread_Ascend_void(CombatBehaviorThread *) throw();

extern void CombatAIFormulas_CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &) throw();
class CombatPathingRequest;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void vf16();
  virtual CombatPathingRequest *GetPathingRequest();
};

extern NiPoint3 NiPoint3_ZERO_2;
extern float AITimer_fTimer;
extern SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance;
extern SettingT<GameSettingCollection> fCombatCoverRushSearchDistance;
extern SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime;
extern void *BSTScatterTableKernel_deadbeef_266[];
extern bool CombatState_GetTargetLastSuspectedLocation(CombatState const *, NiPoint3 &) throw();
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(Actor const *, NiPoint3 const &) throw();
extern void CombatAimController_ClearAim(CombatAimController *) throw();
extern TESForm *TESObjectREFR_GetSpace(Actor const *) throw();
extern void CombatPath_SetSearchDistance(CombatPath *, float) throw();
extern void *NiPointer_CombatPath_operator_assign_CombatPath(NiPointer<CombatPath> *, CombatPath *) throw();

class CombatPathingRequest {
public:
  char searchParameters[0xba];
  unsigned short Flags;
};
struct NodeMap {
  char allocatorState[12];
  unsigned capacity, freeEntries, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  NodeMap()
      : capacity(0), freeEntries(0), freeIndex(0), sentinel(BSTScatterTableKernel_deadbeef_266),
        entries(0) {}
};
class CombatPathingGoalPolicyFindAttackLocation {
public:
  void *pRequest;
  char searchState[0x20];
  NiPointer<CombatAimController> spAimController;
  CombatRange OptimalRange, MaximumRange;
  Actor *spAttacker, *spTarget;
  NiPoint3 LOSLocationOffset, GoalLocation;
  NodeMap nodes;
  CombatPathingGoalPolicyFindAttackLocation(CombatAimController *aim,
                                            const CombatRange &optimal,
                                            const CombatRange &maximum)
      : pRequest(0), spAimController(aim), OptimalRange(optimal),
        MaximumRange(maximum), spAttacker(0), spTarget(0),
        LOSLocationOffset(NiPoint3_ZERO_2), GoalLocation(NiPoint3_ZERO_2) {}
  __declspec(noalias) CombatPathingGoalPolicyFindAttackLocation(
      const CombatPathingGoalPolicyFindAttackLocation &) throw();
  __declspec(noalias) ~CombatPathingGoalPolicyFindAttackLocation() throw();
};
struct PathTarget {
  virtual ~PathTarget();
  long references;
};
struct PathReference {
  PathTarget *ptr;
  PathReference() : ptr(0) {}
  ~PathReference() {
    PathTarget *p = ptr;
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct CombatPathingSearchPolicy {
  void *pState;
  CombatPathingSearchPolicy() : pState(0) {}
};
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingSearchPolicyStandard()
      : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template <class Goal, class Search> class CombatPathRequestGeneric {
  PathReference spRequest;
  Goal GoalData;
  Search SearchData;

public:
  CombatPathRequestGeneric(const Goal &g, const Search &s)
      : GoalData(g), SearchData(s) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
                                 CombatPathingSearchPolicyStandard>
    PathRequest;
struct BGSWorldLocation {
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation(const NiPoint3 &p, TESForm *space)
      : Point(p), pSpace(space) {}
};
struct CombatPathDestinationLocation {
  BGSWorldLocation location;
  float radius;
  CombatPathDestinationLocation(const NiPoint3 &p, TESForm *s, float r)
      : location(p, s), radius(r) {}
};
template <class T> struct CombatFlagsT {
  T bits;
};
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatBehaviorFindAttackLocation(Actor *, const PathRequest &,
                                 const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>) throw();
class CombatBehaviorCoverRush {
public:
  NiPointer<CombatPath> spPath;
  void *spSuppressiveFireBehavior;
  struct {
    float fStartTime, fTargetTime;
  } CheckPathTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1411be920
void CombatBehaviorCoverRush::Enter() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));

  NiPoint3 targetLocation(NiPoint3_ZERO_2);
  controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  if (controller->pActiveAimController &&
      CombatState_GetTargetLastSuspectedLocation(controller->pCombatState, targetLocation)) {
    CombatRange optimalRange;
    CombatAIFormulas_CalcOptimalRanges(attacker, targetLocation, optimalRange);
    const CombatRange *pOptimalRange = &optimalRange;
    float limit =
        pOptimalRange->fMaxRange * fCombatCoverRushOptimalRangeMult.uValue.f;
    if (limit >= controller->pCombatInventory->fDetectionRange)
      limit = controller->pCombatInventory->fDetectionRange;
    float square = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_NiPoint3(attacker, targetLocation);
    if (square > limit * limit) {
      const float detection = controller->pCombatInventory->fDetectionRange;
      float high = controller->pCombatInventory->fMaxRange;
      if (high >= detection)
        high = detection;
      float distance = sqrtf(square);
      float approach = distance - fCombatCoverRushMinAdvanceDistance.uValue.f;
      if (approach <= high)
        high = approach < pOptimalRange->fMaxRange
                   ? pOptimalRange->fMaxRange
                   : approach;
      CombatRange maximumRange;
        if ((reinterpret_cast<unsigned __int64>(attacker) & 8) != 0) {
          if ((reinterpret_cast<unsigned __int64>(attacker) & 4) != 0) {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          } else {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          }
        } else {
          if ((reinterpret_cast<unsigned __int64>(attacker) & 4) != 0) {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          } else {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          }
        }
      if (CombatController_CheckMovement_NiPoint3_float(controller, targetLocation, high)) {
        NiPointer<CombatAimController> aim(
            controller->pActiveAimController->Clone());
        aim.ptr->Flags |= 2;
        CombatAimController_ClearAim(aim.ptr);
        CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(
            aim.ptr, optimalRange, maximumRange);
        CombatPathDestinationLocation findAttackLocationDestination(
            targetLocation, TESObjectREFR_GetSpace(sptarget.actor),
            controller->pCombatInventory->fActorExtents);
        CombatFlagsT<__int64> parameters = {5};
        CombatPath *path =
            CombatPathUtilities_CreateCombatPath_CombatBehaviorFindAttackLocation(spattacker.actor,
                          PathRequest(findAttackLocationGoal,
                                      CombatPathingSearchPolicyStandard()),
                          findAttackLocationDestination, parameters);
        NiPointer_CombatPath_operator_assign_CombatPath(&spPath, path);
        spPath.ptr->GetPathingRequest()->Flags |= 0x10;
        CombatPath_SetSearchDistance(spPath.ptr, distance - limit +
                                      fCombatCoverRushSearchDistance.uValue.f);
        spPath.ptr->Queue();
        float interval = fCombatCoverRushInitialUpdateTime.uValue.f;
        CheckPathTimer.fStartTime = AITimer_fTimer;
        CheckPathTimer.fTargetTime = interval;
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend_void(thread);
  }
}
}   // namespace ns_CombatBehaviorCoverRush_Enter

// @f4 0x1411bee00
namespace ns_CombatBehaviorCoverRush_Update {
// src: PC_PDB_2019 0x1411bee00
// CombatBehaviorCoverRush::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the rush out of cover: run the path, and react to the state it reports.  A failed
// path fails the behaviour thread; a path that found no cover stamps the cover search delay on the
// blackboard and aborts the thread.  While the path is still searching, the rush destination is
// offered to the cover context for suppressive fire, and the path is restarted whenever there is
// no destination to suppress or no behaviour to wait for.  Once the suppressive fire behaviour is
// ready the path is restarted as well, and on the check timer the rush is stopped when the
// attacker has come inside its optimal range of the target's last suspected location.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    bool CheckExpired() const
    {
        return AITimer_fTimer - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();                 // 0x142488da0
    ~BSPathingLocation();                // 0x1424891c0

    NiPoint3 Location;                   // +0x00
    unsigned int unk00c;                 // +0x0c
    const BSNavmeshInfo* pNavMesh;       // +0x10
    const void* pNavMeshes;              // +0x18
    BSPathingCell* pCell;                // +0x20
    unsigned short usTriangle;           // +0x28
    unsigned char uiFlags;               // +0x2a
    unsigned char uiClientData;          // +0x2b
    unsigned int unk02c;                 // +0x2c

private:
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation& operator=(const BSPathingLocation&);
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                                   // 0x1411d91a0
    virtual void Unk_008();
    virtual bool GetRushDestination(BSPathingLocation& arDestination) const;

    void Stop();                                                            // 0x1411d9300

    __forceinline bool QDestinationUnreachable() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                              // +0x10
    unsigned int eState;                             // +0x14
    unsigned int eLastState;                         // +0x18
    unsigned int eSpeed;                             // +0x1c
    AITimer RetryTimer;                              // +0x20
    AITimer WaitTimer;                               // +0x28
    NiPointer<CombatPathController> spPathController; // +0x30
    CombatFlagsT<int> Flags;                         // +0x38
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;                         // 0x1409b4fc0

    NiPoint3 ThreatLocation;                         // +0x10
    ActorHandle hSuppressor;                         // +0x1c
    ActorHandle hRequester;                          // +0x20
    AITimer WaitTimer;                               // +0x24
    unsigned int eType;                              // +0x2c
    CombatFlagsT<int> Flags;                         // +0x30
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
class CombatBlackboardMemberBase;

template <class T>
class CombatBlackboardKey
{
public:
    const CombatBlackboardMemberBase* pMember;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) void Set(const CombatBlackboardKey<T>& arKey,
                                const T& arValue);                     // 0x1409bb070
};

// The blackboard key the cover search delay is stamped under; the shared symbol map has no name
// for it, so it keeps its placeholder name.
extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Abort();                       // 0x1410c7e40

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of one step: the smart pointer that keeps a resolved actor alive,
// and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // The attacker for the length of one expression: the controller's cached pointer when it has
    // one, otherwise resolved from its handle, which the resolve's own reference is released at
    // once because the controller keeps the actor alive for the step either way.
    __forceinline static Actor* GetAttacker()
    {
        CombatActorPtr kAttacker;
        Actor* pHeldAttacker;
        Actor* pAttacker;
        const ActorHandle hController = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hController;
        kAttacker.spActor.m_pObject = 0;
        pHeldAttacker = 0;
        pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, kAttacker.spActor);
            pHeldAttacker = kAttacker.spActor.m_pObject;
            pAttacker = pHeldAttacker;
            kAttacker.pActor = pAttacker;
        }
        else
        {
            kAttacker.pActor = pAttacker;
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();

        return kAttacker.pActor;
    }
};

// bsmath/nimath.h
template <class T>
__forceinline T Square(T aValue)
{
    return aValue * aValue;
}

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x141241830
    static float CalcOptimalMaxRange(Actor& arActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
// (game/ai/combat/combatbehaviorfindattacklocation.h)
class CombatBehaviorContextFindAttackLocation
{
public:
    static bool CheckTargetVisible();                 // 0x1411079c0
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bc0d0
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// How long the rush waits between path checks, and how long it waits before searching for cover
// again once the path found none.
extern SettingT<GameSettingCollection> fCombatCoverRushUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime;

// src: PC_PDB_2019 CombatBehaviorCoverRush  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverRush : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

protected:
    void StartPath();                                                   // 0x1411bf280

public:
    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer CheckPathTimer;                                             // +0x10
};

// src: PC_PDB_2019 0x1411bee00
void CombatBehaviorCoverRush::Update()
{
    spPath->Update();

    const CombatPath* const pPath = spPath.m_pObject;
    const unsigned int eState = pPath->eState;

    if (eState == 6)
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (eState == 5)
    {
        {
            AITimer kCoverSearchDelay;
            kCoverSearchDelay.Reset(fCombatCoverRushCoverSearchDelayTime.uValue.f);
            CombatBehaviorAccessors::GetCombatController()->pCombatBlackboard->Set(
                CoverSearchFailedTimerKey, kCoverSearchDelay);
        }
        CombatBehaviorThread::GetCurrentThread()->Abort();
    }
    else if (pPath->eLastState == 7 && eState != 1 && eState != 3 && eState != 7 && eState != 9)
    {
        BSPathingLocation rushDestination;
        const CombatPath* const pRushPath = spPath.m_pObject;

        if (pRushPath->QDestinationUnreachable() ||
            !pRushPath->GetRushDestination(rushDestination) ||
            !GetContext()->RequestSuppressiveFire(rushDestination.Location,
                                                 spSuppressiveFireBehavior) ||
            (spSuppressiveFireBehavior->Flags.Flags & 1) != 0)
        {
            StartPath();
        }
    }
    else if (eState == 8)
    {
        if (!spSuppressiveFireBehavior.m_pObject || spSuppressiveFireBehavior->CheckReady())
            StartPath();
    }
    else if (CheckPathTimer.CheckExpired())
    {
        NiPoint3 targetLocation;
        if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(
                targetLocation))
        {
            Actor* const pRangeAttacker = CombatBehaviorAccessors::GetAttacker();

            const float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(
                CombatBehaviorAccessors::GetAttacker(), targetLocation);

            if (fDistanceSquared <
                    Square(CombatAIFormulas::CalcOptimalMaxRange(*pRangeAttacker,
                                                                 targetLocation)) &&
                CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
            {
                spPath->Stop();
            }
        }

        CheckPathTimer.Reset(fCombatCoverRushUpdateTime.uValue.f);
    }
}
}   // namespace ns_CombatBehaviorCoverRush_Update

// @f4 0x1411bf540
namespace ns_CombatBehaviorCoverPairedRush_Update {
// src: PC_PDB_2019 0x1411bf540
// CombatBehaviorCoverPairedRush::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the paired rush out of cover: run the path, and react to the state it reports.  A
// failed path, or a target that changed, fails the behaviour thread; a path that found no cover
// stamps the cover search delay on both partners' blackboards under the partner lock and aborts
// the thread.  The path is restarted whenever the previous state was the searching one and the
// current one is none of the running states, and on the check timer the rush is stopped once the
// attacker has come inside its optimal range of the target's last suspected location.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    bool CheckExpired() const
    {
        return AITimer_fTimer - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class CombatController;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    CombatController* pCombatController;    // +0x328
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer, the overload that takes
// the handle by non-const reference, under the placeholder name the pack resolves by address.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// src: PC_PDB_2019 CombatHandlePtr<Actor>  (game/ai/combat/combatdefs.h)
// An object held for the length of one step: the smart pointer that keeps the resolved object
// alive, and the pointer to use.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() { }

    __forceinline void Set(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject = arHandle;
        spObject.m_pObject = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hObject, spObject);
        pObject = spObject.m_pObject;
    }

    __forceinline void Reset()
    {
        pObject = 0;
        spObject = 0;
    }

    NiPointer<T> spObject;      // +0x00
    T* pObject;                 // +0x08

private:
    CombatHandlePtr(const CombatHandlePtr&);
    CombatHandlePtr& operator=(const CombatHandlePtr&);
};

class BSSpinLock;

// src: PC_PDB_2019 CombatAutoSwapSpinlocks  (game/ai/combat/combatevent.h)
struct CombatAutoSwapSpinlocks
{
    BSSpinLock* pSpinLock1;     // +0x00
    BSSpinLock* pSpinLock2;     // +0x08
};

// src: PC_PDB_2019 AcquirePartnerLock  (game/ai/combat/combatsharedpath.inl)
// Both partners' combat locks, taken in a fixed order; the destructor releases whatever it holds.
class AcquirePartnerLock : public CombatAutoSwapSpinlocks
{
public:
    __forceinline AcquirePartnerLock(
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arActor,
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arPartner)
    {
        pSpinLock1 = 0;
        pSpinLock2 = 0;
        spActor.Set(arActor);
        spPartner.Set(arPartner);
    }

    __declspec(noalias) ~AcquirePartnerLock();                  // 0x1408631e0
    __declspec(noalias) bool Lock();                            // 0x140878bf0

    // Both actors resolved and still in combat, or nothing held at all.
    __forceinline bool Setup(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arActor,
                             const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arPartner)
    {
        spActor.Set(arActor);
        spPartner.Set(arPartner);

        if (!spActor.pObject || !spPartner.pObject ||
            !spActor.pObject->pCombatController || !spPartner.pObject->pCombatController)
        {
            spPartner.Reset();
            spActor.Reset();
            return false;
        }

        return true;
    }

    CombatHandlePtr<Actor> spActor;         // +0x10
    CombatHandlePtr<Actor> spPartner;       // +0x20

private:
    AcquirePartnerLock(const AcquirePartnerLock&);
    AcquirePartnerLock& operator=(const AcquirePartnerLock&);
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();                 // 0x142488da0
    ~BSPathingLocation();                // 0x1424891c0

    NiPoint3 Location;                   // +0x00
    unsigned int unk00c;                 // +0x0c
    const BSNavmeshInfo* pNavMesh;       // +0x10
    const void* pNavMeshes;              // +0x18
    BSPathingCell* pCell;                // +0x20
    unsigned short usTriangle;           // +0x28
    unsigned char uiFlags;               // +0x2a
    unsigned char uiClientData;          // +0x2b
    unsigned int unk02c;                 // +0x2c

private:
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation& operator=(const BSPathingLocation&);
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                                   // 0x1411d91a0
    virtual void Unk_008();
    virtual bool GetRushDestination(BSPathingLocation& arDestination) const;

    void Stop();                                                            // 0x1411d9300

    __forceinline bool QDestinationUnreachable() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                              // +0x10
    unsigned int eState;                             // +0x14
    unsigned int eLastState;                         // +0x18
    unsigned int eSpeed;                             // +0x1c
    AITimer RetryTimer;                              // +0x20
    AITimer WaitTimer;                               // +0x28
    NiPointer<CombatPathController> spPathController; // +0x30
    CombatFlagsT<int> Flags;                         // +0x38
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;                         // 0x1409b4fc0

    NiPoint3 ThreatLocation;                         // +0x10
    ActorHandle hSuppressor;                         // +0x1c
    ActorHandle hRequester;                          // +0x20
    AITimer WaitTimer;                               // +0x24
    unsigned int eType;                              // +0x2c
    CombatFlagsT<int> Flags;                         // +0x30
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
class CombatBlackboardMemberBase;

template <class T>
class CombatBlackboardKey
{
public:
    const CombatBlackboardMemberBase* pMember;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) void Set(const CombatBlackboardKey<T>& arKey,
                                const T& arValue);                     // 0x1409bb070
};

// The blackboard key the cover search delay is stamped under; the shared symbol map has no name
// for it, so it keeps its placeholder name.
extern const CombatBlackboardKey<AITimer> CoverSearchFailedTimerKey;

class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Abort();                       // 0x1410c7e40

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of one step: the smart pointer that keeps a resolved actor alive,
// and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    static void CopyHandle(ActorHandle* apOut, const ActorHandle& arHandle)
    {
        apOut->iBits = arHandle.iBits;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle()
    {
        ActorHandle hAttacker;
        CopyHandle(&hAttacker, GetCombatController()->hAttacker);
        return hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // The attacker for the length of one expression: the controller's cached pointer when it has
    // one, otherwise resolved from its handle, which the resolve's own reference is released at
    // once because the controller keeps the actor alive for the step either way.
    __forceinline static Actor* GetAttacker()
    {
        CombatActorPtr kAttacker;
        Actor* pHeldAttacker;
        Actor* pAttacker;
        const ActorHandle hController = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hController;
        kAttacker.spActor.m_pObject = 0;
        pHeldAttacker = 0;
        pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, kAttacker.spActor);
            pHeldAttacker = kAttacker.spActor.m_pObject;
            pAttacker = pHeldAttacker;
            kAttacker.pActor = pAttacker;
        }
        else
        {
            kAttacker.pActor = pAttacker;
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();

        return kAttacker.pActor;
    }
};

// bsmath/nimath.h
template <class T>
__forceinline T Square(T aValue)
{
    return aValue * aValue;
}

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x141241830
    static float CalcOptimalMaxRange(Actor& arActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
// (game/ai/combat/combatbehaviorfindattacklocation.h)
class CombatBehaviorContextFindAttackLocation
{
public:
    static bool CheckTargetVisible();                 // 0x1411079c0
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bc0d0
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// game/ai/combat/combatbehavior.h
class CombatBehavior : public CombatBehaviorAccessors
{
protected:
    bool CheckTargetChanged();              // 0x1410bf000
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};
// The partner the shared path was built for.
namespace CombatSharedPath
{
    ActorHandle GetPartner(const CombatPath& arPath);        // 0x1409b4350
}

// How long the paired rush waits between path checks, how long it waits for the first one, and
// how long it waits before searching for cover again once the path found none.
extern SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime;

// The states the rush path reports while it is still running.
__forceinline bool CheckStateNotRunning(unsigned int eState)
{
    return eState != 1 && eState != 3 && eState != 7 && eState != 9;
}

// src: PC_PDB_2019 CombatBehaviorCoverPairedRush  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverPairedRush : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

protected:
    void StartPath();                                        // 0x1411bfa50

public:
    NiPointer<CombatPath> spPath;                            // +0x00
    AITimer CheckPathTimer;                                  // +0x08
};

// src: PC_PDB_2019 0x1411bf540
void CombatBehaviorCoverPairedRush::Update()
{
    spPath->Update();

    if (spPath->eState == 6 || CheckTargetChanged())
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
    const CombatPath* const pPath = spPath.m_pObject;

    if (spPath->eState == 5)
    {
        {
            AITimer kCoverSearchDelay;
            kCoverSearchDelay.Reset(fCombatCoverPairedRushCoverSearchDelayTime.uValue.f);
            GetCombatController()->pCombatBlackboard->Set(CoverSearchFailedTimerKey, kCoverSearchDelay);
        }
        CombatBehaviorThread::GetCurrentThread()->Abort();

        AcquirePartnerLock partnerLock(GetAttackerHandle(),
                                       CombatSharedPath::GetPartner(*spPath.m_pObject));

        if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
            partnerLock.spActor.pObject->pCombatController &&
            partnerLock.spPartner.pObject->pCombatController)
        {
            partnerLock.Lock();

            if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject)
            {
                CombatController* const pPartnerController =
                    partnerLock.spPartner.pObject->pCombatController;
                AITimer kPartnerCoverSearchDelay;
                kPartnerCoverSearchDelay.Reset(
                    fCombatCoverPairedRushCoverSearchDelayTime.uValue.f);
                pPartnerController->pCombatBlackboard->Set(
                    CoverSearchFailedTimerKey, kPartnerCoverSearchDelay);
            }
        }
        else
        {
            if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                partnerLock.spPartner.Reset();
            else
                partnerLock.spPartner.Reset();

            partnerLock.spActor.Reset();
        }
    }
    else if (pPath->eLastState == 7 && CheckStateNotRunning(pPath->eState))
    {
        CheckPathTimer.Reset(fCombatCoverPairedRushInitialUpdateTime.uValue.f);
        StartPath();
    }
    else if (-3.402823466e+38F < CheckPathTimer.fTargetTime && CheckPathTimer.CheckExpired())
    {
        NiPoint3 targetLocation;
        if (GetCombatState()->GetTargetLastSuspectedLocation(targetLocation))
        {
            Actor* const pRangeAttacker = GetAttacker();

            const float fDistanceSquared =
                CombatUtilities::CalculateDistanceSquared(GetAttacker(), targetLocation);

            if (fDistanceSquared <
                    Square(CombatAIFormulas::CalcOptimalMaxRange(*pRangeAttacker,
                                                                 targetLocation)) &&
                CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
            {
                spPath->Stop();
            }
        }

        CheckPathTimer.Reset(fCombatCoverPairedRushUpdateTime.uValue.f);
    }
    }
}
}   // namespace ns_CombatBehaviorCoverPairedRush_Update

// @f4 0x1411c0b20
namespace ns_CombatBehaviorAttackFromCover_Enter {
// src: PC_PDB_2019 0x1411c0b20
// CombatBehaviorAttackFromCover::Enter
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Entering the attack-from-cover behaviour: take the combat attacker (the controller's cached
// pointer when it has one, otherwise resolved from its actor handle into a smart pointer that is
// held for the length of the step), and while the actor is not in a sit or sleep stance, path it
// from its cover location to its attack location.  Then arm the wait timer with the attack wait
// time (the shorter failed-attack setting once an attack from cover has failed) and ask the cover
// context to start the attack; a context that refuses fails the behaviour thread.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    bool operator!=(const NiPoint3& arPoint) const
    {
        return x != arPoint.x || y != arPoint.y || z != arPoint.z;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        const float fCurrentTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
        fStartTime = fCurrentTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();      // 0x1411d91a0
};

class CombatCoverEdge;
class CombatCoverEdgeSegment;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    uint64_t CoverEdge[11];              // +0x010  CombatCoverEdge
    uint64_t CoverEdgeSegment[3];        // +0x068  CombatCoverEdgeSegment
    NiPoint3 CoverLocation;              // +0x080
    NiPoint3 AttackLocation;             // +0x08c
    NiPoint3 ThreatLocation;             // +0x098
    ActorHandle hActor;                  // +0x0a4
    int eActorStance;                    // +0x0a8
    CombatFlagsT<int> Flags;             // +0x0ac
    float fCoverOffset;                  // +0x0b0
    float fAttackOffset;                 // +0x0b4
    unsigned char ucMinHeight;           // +0x0b8
    unsigned char ucMaxHeight;           // +0x0b9
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController->hAttacker;
    }

    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController
            ->spCachedAttacker.m_pObject;
    }

    static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;

        Actor* pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pAttacker = arAttacker.spActor.m_pObject;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f7920
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arLocation, float afDistance,
                                  CombatFlagsT<__int64> aFlags);
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool StartAttackFromCover();                                       // 0x1411bbc10

    NiPointer<CombatCoverLocation> spCoverLocation;                    // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                               // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                        // +0x20
    bool bAttackLocationThreatened;                                    // +0x21
    bool bAttackLocationInvalid;                                       // +0x22
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& GetContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

template <class TClass, class TEvent>
class CombatBehaviorEventSink
{
};

class CombatSuppressiveFireRequest;
class CombatActorHitEvent;

// The attack wait times: the second one once an attack from cover has already failed.
extern SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime;

// src: PC_PDB_2019 CombatBehaviorAttackFromCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorAttackFromCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
public:
    void Enter();

    AITimer WaitTimer;                       // +0x04
    AITimer AttackTimer;                     // +0x0c
    NiPointer<CombatPath> spPath;            // +0x18
};

// src: PC_PDB_2019 0x1411c0b20
void CombatBehaviorAttackFromCover::Enter()
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatActorPtr spattacker;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    Actor* pAttacker = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    CombatBehaviorContextCover& rContext =
        (reinterpret_cast<uintptr_t>(this) & 1) != 0 ? GetContext() : GetContext();

    // Stances 2 to 5 are the sit and sleep states: no path is started from one of those.
    const unsigned int uiStance = pAttacker->nStance - 2;
    if (uiStance > 3)
    {
        if (rContext.spCoverLocation->CoverLocation.x !=
                rContext.spCoverLocation->AttackLocation.x ||
            rContext.spCoverLocation->CoverLocation.y !=
                rContext.spCoverLocation->AttackLocation.y ||
            rContext.spCoverLocation->CoverLocation.z !=
                rContext.spCoverLocation->AttackLocation.z)
        {
            spPath = CombatPathUtilities::CreatePath(
                pAttacker, rContext.spCoverLocation->AttackLocation, -1.0f, 2);
            spPath->Start();
        }
    }

    WaitTimer.Reset(rContext.ucAttackFromCoverFailedCount > 0
                        ? fCombatCoverAttackFailedMaxWaitTime.uValue.f
                        : fCombatCoverAttackMaxWaitTime.uValue.f);

    if (!GetContext().StartAttackFromCover())
        CombatBehaviorAccessors::Fail();
}
}   // namespace ns_CombatBehaviorAttackFromCover_Enter
