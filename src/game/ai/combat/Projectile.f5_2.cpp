// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include <immintrin.h>
#include "NiRefObject.h"

// @f4 0x140fcb850
namespace ns_Projectile_Init3D {

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140fcb850 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names of the stand-in types,
// and the layouts of the stand-in types whose members are named; untouched ranges are gaps named by their offset)
class ActorCause;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSScene;
class BSAnimationGraphManager;
class BSFaceGenNiNode;
class BSFixedString;
class BGSOutfit;
class DialogueResponse;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class NiNode;
class NiRTTI;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BGSEquipIndex {};
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum RESET_3D_FLAGS {};
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0
};
class BGSExplosion;
class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the assignment and the member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members, the union and SetXMVector)
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    NiPoint4& operator=(const NiPoint4& arOther)
    {
        m_pt[0] = arOther.m_pt[0];
        m_pt[1] = arOther.m_pt[1];
        m_pt[2] = arOther.m_pt[2];
        m_pt[3] = arOther.m_pt[3];
        return *this;
    }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, the assignment, FromEulerAnglesZXY)
class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        m_pEntry[0] = arOther.m_pEntry[0];
        m_pEntry[1] = arOther.m_pEntry[1];
        m_pEntry[2] = arOther.m_pEntry[2];
        return *this;
    }

    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }
    void FromEulerAnglesZXY(float, float, float);

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (class, the new virtual functions up to IsNode in the PDB's order, overloads in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// src: PDB 1.10.155 (class, the base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (class, the base, SetSelectiveUpdate with its parameter, members at their offsets, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 2;

    virtual ~NiAVObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    void SetSelectiveUpdate(bool bUpdate)
    {
        unsigned __int64& uFlags = m_uFlags; // Q14: the flags word, kept for the bytes (the PDB lists no such local)
        if (bUpdate)
            uFlags |= SELECTIVE_UPDATE_MASK;
        else
            uFlags &= ~SELECTIVE_UPDATE_MASK;
    }

    uint8_t unknown028[0x8];
    NiTransform m_kLocal;
    uint8_t unknown070[0x98];
    unsigned __int64 m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (class, the bases, the size, 0xe0)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    uint8_t unknown010[0xe0 - 0x10];
};

// src: PDB 1.10.155 (class, virtual slots 0 to 4, GetAnimationGraphManager with its parameter); a private stand-in
// for the kit header, whose slot 4 is unresolved there
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspAnimGraphMgr) const
    {
        return GetAnimationGraphManagerImpl(aspAnimGraphMgr);
    }
};

// src: PDB 1.10.155 (class, the bases, the new virtual functions from Predestroy in the PDB's order, overload groups in
// descending slot order, the size, 0x110); a private stand-in for the flag-only kit header, which does not declare
// these virtual functions or the holder's slot 4
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;

    static bool HasAddonFlags(NiNode*);
    static bool AddMasterParticleAddonNodes(NiNode*, bool);

    uint8_t unknown060[0x60];
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class, Apply)
class BSMagicShaderParticles
{
public:
    void Apply(TESObjectREFR*, unsigned int);
};

// src: PDB 1.10.155 (class, StartAnimations)
class NiTimeController
{
public:
    static void StartAnimations(NiObjectNET*);
};

namespace BSPrecomputedVisibility
{
    // src: PDB 1.10.155 (class, RegisterDynamicObject)
    class MultiCellVisibilityData
    {
    public:
        void RegisterDynamicObject(NiAVObject*);
    };
}

// The singleton manager's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised static pinstanceS of the singleton base's QInstancePtr for the multi-cell
// visibility data (src: PDB 1.10.155).
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_31;

// src: PDB 1.10.155 (class, the base, members at their offsets, the size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    void Init3D();

private:
    uint8_t unknown110[0xe8];
    BSMagicShaderParticles* pParticles;
    uint8_t unknown200[0x5c];
    float fScale;
    uint8_t unknown260[0x10];
};

// src: PC_PDB_2019 0x140fcb850
void Projectile::Init3D()
{
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        p3D->m_kLocal.m_fScale = fabsf(fScale);

        NiAVObject* p3D2 = Get3D();
        if (p3D2)
        {
            p3D2->m_kLocal.m_Translate = data.Location;
            NiMatrix3 rotate;
            rotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
            p3D2->m_kLocal.m_Rotate = rotate;
            // Q14: a never-run loop keeps the game's aligned join label.
            for (int i = 0; i < 0; ++i) {}
        }

        p3D->SetSelectiveUpdate(false);
        if (p3D->IsNode() && HasAddonFlags(p3D->IsNode()))
            AddMasterParticleAddonNodes(p3D->IsNode(), false);

        if (pParticles)
            pParticles->Apply(this, 1);

        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        if (!GetAnimationGraphManager(spmanager))
            NiTimeController::StartAnimations(p3D);

        BSTSingletonSDMBase_pinstanceS_31->RegisterDynamicObject(p3D);
    }
}
}   // namespace ns_Projectile_Init3D

// @f4 0x140fcd350
namespace ns_Projectile_UpdateInInventory {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class BGSLocation;
class NiNode;
class NiAVObject;
class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class QueuedFile;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class BSMagicShaderParticles;
class TESAmmo;
class TESObjectWEAP;
class TBO_InstanceData;
class TESIdleForm;
class BGSDialogueBranch;
namespace MagicSystem { enum CastingSource : int; }
namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }
enum DIALOGUE_TYPE : int;
enum DIALOGUE_SUBTYPE : int;
enum DEFAULT_OBJECT : int;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    long uiRefCount;  // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // +00
    NiPoint3 m_Translate;    // +30
    float m_fScale;          // +3C
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};


struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class Actor;

class AIProcess
{
public:
    void SetPlantedExplosive(bool abPlanted);
    bool ProcessGreet(Actor* apTarget, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apRefr,
                      BGSDialogueBranch* apBranch, bool abForce, bool abA, bool abB, bool abC);
    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeIdle, TESIdleForm* apIdle, bool abTestConditions,
                          TESObjectREFR* apTarget);
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;         // meaning unknown
    unsigned char ucUnknown10;    // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BSSoundHandle
{
public:
    unsigned int iSoundID;       // +00
    bool bAssumeSuccess;         // +04
    unsigned char eState;        // +05
};

class BGSObjectInstance
{
public:
    TESForm* pObject;                                // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData; // +08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;   // name is a guess
};

class Projectile;

class CombatThreatMap
{
public:
    void AddThreat(Projectile* apProjectile);
};

extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_46;   // the CombatThreatMap singleton (name reasoned)

extern SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime;

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    void UpdateInInventory();

    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 BSResource::RHandleType, not used here
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
    TESAmmo* pAmmoSource;                              // +248
    BGSEquipIndex EquipIndex;                          // +250
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    uint64_t uiFlags;                                  // +260
    bool bArtRequested;                                // +268
    bool bAnimationsLoaded;                            // +269
};

// src: PC_PDB_2019 0x140fcd350
void Projectile::UpdateInInventory()
{
    // Flag bit 10: a live grenade held in an inventory; bit 11: its target was already alerted (meanings are guesses).
    if ((bool)((uiFlags >> 10) & 1) && fAge > fProjectileInventoryGrenadeFreakoutTime.uValue.f && !(bool)((uiFlags >> 11) & 1))
    {
        uiFlags |= 1ui64 << 11;
        BSTSingletonSDMBase_pinstanceS_46->AddThreat(this);

        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hDesiredTarget), sptarget);
        if (sptarget)
        {
            // 0x41 is the form type of an actor reference.
            Actor* pActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(sptarget.m_pObject) : 0;
            if (pActor)
            {
                AIProcess* pProcess = pActor->pCurrentProcess;
                if (pProcess)
                {
                    pProcess->SetPlantedExplosive(true);
                    pProcess->ProcessGreet(pActor, (DIALOGUE_TYPE)3, (DIALOGUE_SUBTYPE)0x1F, pActor, 0, false, false, false, false);
                    pProcess->SetupSpecialIdle(*pActor, (DEFAULT_OBJECT)0x2B, 0, true, 0);
                }
            }
        }
    }
}
}   // namespace ns_Projectile_UpdateInInventory

// @f4 0x140fce320
namespace ns_Projectile_GetDistanceDamageMult {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

template <class T>
class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H {};

template <class H>
class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern const __m128 DirectX_g_XMInfinity;
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  float Length() const {
    __m128 v = _mm_load_ps(&x);
    __m128 squares = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(squares, squares, 0x66);
    squares = _mm_add_ss(squares, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    __m128 sum = _mm_add_ss(squares, yz);
    __m128 result = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 finite = _mm_cmp_ps(DirectX_g_XMInfinity, result, _CMP_NEQ_UQ);
    return _mm_cvtss_f32(_mm_and_ps(finite, result));
  }
};

struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  char refState[0xc0 - 0x30];

public:
  OBJ_REFR data;
  char refTail[0x110 - 0xe0];
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT {
public:
  T *pObject;
  void *spInstanceData;
};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { kEntryPoint_ProjectileDistanceDamage = 0x93 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};
class CombatFormulas {
public:
  static float CalcWeaponRangeDamageMult(Actor *apShooter, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDistance);
};

class Projectile : public TESObjectREFR {
public:
  class ImpactData {
  public:
    NiPoint3 kLocation;
    NiPoint3 kNormal;
    unsigned long long hImpactDecalQuery;
    ObjectRefHandle hCollidee;
    char collisionState[0x3c];
  };
  struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    ImpactData *begin() const { return empty() ? 0 : static_cast<ImpactData *>(data); }
    ImpactData *end() const { return empty() ? 0 : static_cast<ImpactData *>(data) + size; }
  };
  ImpactArray ImpactsA;
  char movementState[0x80];
  ObjectRefHandle hShooter;
  char effectState[0x8c];
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  void *pAmmoSource;
  unsigned int EquipIndex;
  float fDistanceMoved;
  float fMovementDelta;
  float fScale;
  unsigned long long uiFlags;
  bool GetCheckImpactDistance() const { return ((uiFlags >> 38) & 1) != 0; }
  float GetDistanceDamageMult(TESObjectREFR *apTarget) const;
};

// src: PC_PDB_2019 0x140fce320
float Projectile::GetDistanceDamageMult(TESObjectREFR *apTarget) const {
  float result = 1.0f;
  if (WeaponSource.pObject) {
    NiPointer<TESObjectREFR> spshooter;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hShooter, spshooter);
    Actor *shooter = 0;
    if (spshooter && spshooter->cFormType == 0x41)
      shooter = static_cast<Actor *>(spshooter.m_pObject);
    float distance = fDistanceMoved;
    if (apTarget && GetCheckImpactDistance()) {
      float ffullDamage = 0;
      if (shooter)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPoint_ProjectileDistanceDamage, shooter, &WeaponSource, &ffullDamage);
      if (!shooter || ffullDamage != 1.0f) {
        float targetDistance = FLT_MAX, nearest = FLT_MAX;
        for (const ImpactData &impact : ImpactsA) {
          NiPointer<TESObjectREFR> spimpactRef;
          BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(impact.hCollidee, spimpactRef);
          NiPoint3A delta;
          delta.x = impact.kLocation.x - data.Location.x;
          delta.y = impact.kLocation.y - data.Location.y;
          delta.z = impact.kLocation.z - data.Location.z;
          float length = delta.Length();
          if (spimpactRef == apTarget && length < targetDistance)
            targetDistance = length;
          if (length < nearest)
            nearest = length;
        }
        if (targetDistance < FLT_MAX && nearest < targetDistance)
          distance = FLT_MAX;
      }
    }
    result = CombatFormulas::CalcWeaponRangeDamageMult(shooter, WeaponSource, distance);
  }
  return result;
}
}   // namespace ns_Projectile_GetDistanceDamageMult

// @f4 0x140fce690
namespace ns_Projectile_GetDesiredTargetWorldLoc {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class NiNode;
class bhkNPCollisionObject;
class NiLight;
class ActorCause;

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3& arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // +00
    NiPoint3 m_Translate;    // +30
    float m_fScale;          // +3C
};

class NiBound
{
public:
    NiPoint3 m_kCenter;      // +00
    float m_fRadius;         // +0C
};

class NiAVObject : public NiRefObject
{
public:
    uint64_t uiUnknown10;            // meaning unknown (NiObjectNET part)
    uint64_t uiUnknown18;            // meaning unknown (NiObjectNET part)
    uint64_t uiUnknown20;            // meaning unknown (NiObjectNET part)
    NiNode* m_pkParent;              // +28
    NiTransform m_kLocal;            // +30
    NiTransform m_kWorld;            // +70
    NiBound m_kWorldBound;           // +B0
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    uint64_t uiUnknown20;             // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

enum ACTOR_LOS_LOCATION : int;
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_HIGH = 3   // name is a guess
};

class Actor : public TESObjectREFR
{
public:
    // Placeholders for Actor virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728(), UnknownVirtual730(), UnknownVirtual738(), UnknownVirtual740(), UnknownVirtual748();
    virtual void UnknownVirtual750(), UnknownVirtual758(), UnknownVirtual760(), UnknownVirtual768(), UnknownVirtual770(), UnknownVirtual778();
    virtual void UnknownVirtual780(), UnknownVirtual788(), UnknownVirtual790(), UnknownVirtual798(), UnknownVirtual7A0(), UnknownVirtual7A8();
    virtual void UnknownVirtual7B0(), UnknownVirtual7B8(), UnknownVirtual7C0(), UnknownVirtual7C8(), UnknownVirtual7D0(), UnknownVirtual7D8();
    virtual void UnknownVirtual7E0(), UnknownVirtual7E8(), UnknownVirtual7F0(), UnknownVirtual7F8(), UnknownVirtual800(), UnknownVirtual808();
    virtual void UnknownVirtual810(), UnknownVirtual818(), UnknownVirtual820(), UnknownVirtual828(), UnknownVirtual830(), UnknownVirtual838();
    virtual void UnknownVirtual840(), UnknownVirtual848(), UnknownVirtual850(), UnknownVirtual858(), UnknownVirtual860(), UnknownVirtual868();
    virtual void UnknownVirtual870(), UnknownVirtual878(), UnknownVirtual880(), UnknownVirtual888(), UnknownVirtual890();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    ACTOR_LOS_LOCATION RequestLOSLocation(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    void GetDesiredTargetWorldLoc(Actor* apCaster, NiPoint3& arLocation);

    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
};

// src: PC_PDB_2019 0x140fce690
void Projectile::GetDesiredTargetWorldLoc(Actor* apCaster, NiPoint3& arLocation)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hDesiredTarget), spref);
    arLocation = NiPoint3_ZERO_2;
    if (spref && apCaster)
    {
        Actor* pTarget = spref->cFormType == ACHR_ID ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pTarget)
        {
            ACTOR_LOS_LOCATION eLocation = apCaster->RequestLOSLocation(pTarget, DETECTION_PRIORITY_HIGH);
            arLocation = pTarget->CalculateLOSLocation(eLocation);
        }
    }
    if (arLocation == NiPoint3_ZERO_2 && spref)
    {
        NiAVObject* p3D = spref->Get3D();
        arLocation = p3D ? p3D->m_kWorldBound.m_kCenter : spref->data.Location;
    }
}
}   // namespace ns_Projectile_GetDesiredTargetWorldLoc
