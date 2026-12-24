// Functions of shared/misc/BipedAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "OBJ_REFR.h"
#include "NiExtraData.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint4.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include <cstdint>
#include "Setting.h"

// @f4 0x1401bd700
namespace ns_BIPOBJECT_dtor {
class TESForm;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

// Base of the engine's intrusively counted scene objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// Scene graph object.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject
{
};

// Short-lived visual effect.  src: PC_PDB_2019 (class name)
class BSTempEffect : public NiRefObject
{
};

// A counted reference to an NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    NiPointer& operator=(T* other)
    {
        if (object != other) {
            T* old = object;
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return object; }

    T* object;
};

// Instance data attached to an object instance; counted, deleted through its virtual destructor.
// src: PC_PDB_2019 (class name)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// Object held by a BIPOBJECT at 0x40; counted at 0x10, deleted through its virtual destructor.
// src: reasoned name
class BipedRefCountedData
{
public:
    virtual ~BipedRefCountedData();

    uint64_t unk08;
    long refCount;
};

// A counted pointer to an intrusively counted object.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            delete released;
        }
    }

    T* object;
};

// A form paired with its instance data.  src: PC_PDB_2019 (class name)
class BGSObjectInstance
{
public:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

// Mod attachment data of an object instance.  src: PC_PDB_2019 (class name)
class BGSObjectInstanceExtra
{
public:
    virtual ~BGSObjectInstanceExtra();
};

namespace BSModelDB
{
    // List of model handles kept alive by their owner.  src: PC_PDB_2019 (class name)
    class HandleListHead
    {
    public:
        ~HandleListHead() { Clear(); }

        // src: PC_PDB_2019 0x1401c85b0
        void Clear();

        void* head;
    };
}

// Owner of the effect queue reached through BSTSingletonSDMBase_pinstanceS_15.  src: reasoned name
class TempEffectQueueOwner;

extern TempEffectQueueOwner* BSTSingletonSDMBase_pinstanceS_15;

// Queues the removal of a temporary effect.  src: reasoned description
void ProcessLists_RemoveTempEffect(TempEffectQueueOwner* owner, BSTempEffect* effect);

// One equipped biped object of an actor.  src: PC_PDB_2019 (class name)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance parent;
    BGSObjectInstanceExtra* modExtra;
    TESObjectARMA* armorAddon;
    TESModel* part;
    BGSTextureSet* skinTexture;
    NiPointer<NiAVObject> partClone;
    BSModelDB::HandleListHead handleList;
    BSTSmartPointer<BipedRefCountedData> data40;
    NiPointer<BSTempEffect> tempEffect;
    bool skinned;
};

// src: PC_PDB_2019 0x1401bd700
BIPOBJECT::~BIPOBJECT()
{
    if (tempEffect) {
        ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_15, tempEffect);
        tempEffect = 0;
    }
    delete modExtra;
}
}   // namespace ns_BIPOBJECT_dtor

// @f4 0x1401bd7d0
namespace ns_BIPOBJECT_Clear {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class TESForm;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long m_refCount;       // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && AtomicDecrement(&p->m_refCount) == 0)
            delete p;
    }

    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

class BGSObjectInstanceExtra
{
public:
    virtual ~BGSObjectInstanceExtra();
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
};

class NiAVObject : public NiRefObject {};
class ModelReferenceEffect : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(int)
    {
        T* p = m_pObject;
        if (p)
        {
            m_pObject = 0;
            if (AtomicDecrement(&p->m_uiRefCount) == 0)
                p->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

class WeaponAnimationGraphManagerHolder
{
public:
    virtual ~WeaponAnimationGraphManagerHolder();
    char pad08[8];
    volatile long m_uiRefCount;     // 0x10
};

struct HandleListHead { void* pHead; };

struct BIPOBJECT
{
    void Clear();

    BGSObjectInstance Parent;                           // 0x00
    BGSObjectInstanceExtra* pModExtra;                  // 0x10
    TESObjectARMA* pArmorAddon;                         // 0x18
    TESModel* pPart;                                    // 0x20
    BGSTextureSet* pSkinTexture;                        // 0x28
    NiPointer<NiAVObject> spPartClone;                  // 0x30
    HandleListHead HandleList;                          // 0x38
    WeaponAnimationGraphManagerHolder* spObjectGraphManager; // 0x40
    NiPointer<ModelReferenceEffect> spHitEffect;        // 0x48
    bool bSkinned;                                      // 0x50
};

// src: PC_PDB_2019 0x1401bd7d0
void BIPOBJECT::Clear()
{
    if (pModExtra)
    {
        delete pModExtra;
        pModExtra = 0;
    }
    {
        BGSObjectInstance empty(0, 0);
        Parent = empty;
    }
    pArmorAddon = 0;
    pPart = 0;
    pSkinTexture = 0;
    spPartClone = 0;
    if (WeaponAnimationGraphManagerHolder* p = spObjectGraphManager)
    {
        spObjectGraphManager = 0;
        if (AtomicDecrement(&p->m_uiRefCount) == 0)
            delete p;
    }
    spHitEffect = 0;
    bSkinned = false;
}
}   // namespace ns_BIPOBJECT_Clear

// @f4 0x1401bde30
namespace ns_BipedAnim_RunBiped3DDetach {
class BGSLocation;
class AIProcess;
class HandleManager;
class TESObjectCELL;
class NiNode;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    IAnimationGraphManagerHolder animationGraphManagerHolder;   // 48
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void RefreshClothExtraDataCache(const Actor& arActor);   // src: PC_PDB_2019 0x140e78fb0
};

// src: PC_PDB_2019 (NiAVObject)
// src: modding-community layout (the parent at 28; 3c virtual functions before the node's DetachChild, none of them
// used here)
class NiAVObject
{
public:
    virtual ~NiAVObject();                  // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();

    void* pName;                // 08
    void* spControllers;        // 10
    void* ppExtra;              // 18
    uint64_t extraCounts;       // 20
    NiNode* m_pkParent;         // 28
};

// src: PC_PDB_2019 (NiNode)
// src: modding-community layout (DetachChild in virtual slot 3d)
class NiNode : public NiAVObject
{
public:
    virtual void DetachChild(NiAVObject* apChild);   // 3d
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    // src: PC_PDB_2019 0x140f0de40
    void SuspendReferenceTempEffects(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: PC_PDB_2019 0x1458cee98 (ProcessLists::pinstance)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    // src: PC_PDB_2019 0x141d70d60
    static bool RemoveObjects(NiAVObject* apObject, bool abRemoveFromWorld, bool abRecurse);
};

namespace BSClothUtils
{
    bool RemoveClothFromWorld(NiAVObject& arObject);   // src: PC_PDB_2019 0x141daaf90
}

namespace
{
    // src: PC_PDB_2019 (anonymous namespace RemoveDecalsFunctor)
    struct RemoveDecalsFunctor
    {
    };
}

// src: PC_PDB_2019 0x1401c7050 (BSVisit::TraverseScenegraphGeometries<RemoveDecalsFunctor>)
void BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor(NiAVObject* apObject, RemoveDecalsFunctor& arFunctor);

// src: PC_PDB_2019 0x14081d450 (IAnimationGraphManagerHolder::Retarget3D)
bool IAnimationGraphManagerHolder_Retarget3D(IAnimationGraphManagerHolder* apHolder, bool abForce);

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    static void RunBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* ap3D, bool abShouldRetarget3D);
};

// src: PC_PDB_2019 0x1401bde30
void BipedAnim::RunBiped3DDetach(BSPointerHandle<TESObjectREFR> ahOwner, NiAVObject* ap3D, bool abShouldRetarget3D)
{
    if (!ap3D)
        return;

    // Take the geometry out of the physics world, and strip its decals while it is still attached.
    bhkWorld::RemoveObjects(ap3D, true, true);
    if (ap3D->m_pkParent) {
        RemoveDecalsFunctor functor;
        BSVisit_TraverseScenegraphGeometries_RemoveDecalsFunctor(ap3D, functor);
    }
    // Stop the temporary effects playing on the owner.
    BSTSingletonSDMBase_pinstanceS_15->SuspendReferenceTempEffects(ahOwner);

    // Find the owner.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor handed straight to the lookup compiles to different code.
    NiPointer<TESObjectREFR> splookup;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahOwner, splookup);
    BSScopedHandleRef<TESObjectREFR> spactorRef(splookup);

    // With an owner, its cloth leaves the world too.
    bool doRemoveDecals = false;
    if (spactorRef)
        doRemoveDecals = BSClothUtils::RemoveClothFromWorld(*ap3D);

    // Detach the geometry from its parent node.
    if (ap3D->m_pkParent)
        ap3D->m_pkParent->DetachChild(ap3D);

    if (spactorRef) {
        // Point the owner's animation graphs at its new 3D.
        if (abShouldRetarget3D)
            IAnimationGraphManagerHolder_Retarget3D(&spactorRef->animationGraphManagerHolder, true);
        // An actor whose cloth was removed refreshes its cloth data.
        if (doRemoveDecals) {
            // Q14: the actor cast is a conditional expression; an if that sets the pointer compiles to different code.
            Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(spactorRef.m_pObject) : 0;
            if (pActor && pActor->pCurrentProcess)
                pActor->pCurrentProcess->RefreshClothExtraDataCache(*pActor);
        }
    }
}
}   // namespace ns_BipedAnim_RunBiped3DDetach

// @f4 0x1401be6d0
namespace ns_BipedAnim_InitNaked {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
}

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	uint32_t uiHandle;
};

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}

	volatile long uiRefCount;
};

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
	T* operator->() const { return m_pObject; }
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class TESForm
{
public:
	virtual ~TESForm();

	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
};

class TESBoundObject : public TESForm
{
public:
	uint8_t unk20[0x48];
};

class TESRace;
class NiAVObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual NiAVObject* Get3D(bool abFirstPerson) const;
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* GetFullyLoaded3D() const;
};

class TBO_InstanceData
{
public:
	virtual void DeleteThis(uint32_t auiFlags);

	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
			DeleteThis(1);
	}

	volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apObject) { apObject->IncRef(); }
	template <class T>
	static void Release(T* apObject) { apObject->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
			pObject->IncRef();
	}
	~BSTSmartPointer()
	{
		if (pObject)
			pObject->DecRef();
	}

	T* pObject;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

enum SEX
{
	SEX_MALE,
	SEX_FEMALE
};

class BipedAnim;

class TESObjectARMO : public TESBoundObject
{
public:
	static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO>& arArmor, TESRace* apRace, const BSTSmartPointer<BipedAnim>& arBiped, SEX aeSex, unsigned short ausRating);

	uint8_t unk68[0x23e];
	unsigned short usRating;
	uint8_t unk2a8[0x38];
};

struct BIPOBJECT
{
	~BIPOBJECT();
	BIPOBJECT& operator=(const BIPOBJECT& arObject);
	void Clear();

	TESForm* pParent;
	uint8_t unk08[0x50];
};

class NiNode;

class BipedAnim
{
public:
	~BipedAnim()
	{
		pRoot = 0;
		RemoveAllParts();
	}

	void IncRef() { _InterlockedIncrement(&uiRefCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&uiRefCount) == 0)
		{
			this->~BipedAnim();
			GetMemoryManager().Deallocate(this, false);
		}
	}

	void RemoveAllParts();
	void InitNaked(TESRace* apRace, TESObjectARMO* apSkin, SEX aeSex);

	volatile long uiRefCount;
	NiNode* pRoot;
	BIPOBJECT object[44];
	BIPOBJECT bufferedObjects[44];
	BSPointerHandle<TESObjectREFR> hActorRef;
};

// src: PC_PDB_2019 0x1401be6d0
void BipedAnim::InitNaked(TESRace* apRace, TESObjectARMO* apSkin, SEX aeSex)
{
	if (!apSkin)
		return;

	bool bBufferEmpty = true;
	for (int i = 0; i < 44; ++i)
	{
		if (bufferedObjects[i].pParent)
			bBufferEmpty = false;
	}

	NiPointer<TESObjectREFR> spactorRef;
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
	if (spactorRef && spactorRef->GetFullyLoaded3D())
	{
		for (int i = 0; i < 44; ++i)
		{
			if (bBufferEmpty)
				bufferedObjects[i] = object[i];
			object[i].Clear();
		}
	}
	else
	{
		if (bBufferEmpty)
		{
			for (int i = 0; i < 44; ++i)
				bufferedObjects[i].Clear();
		}
		for (int i = 0; i < 44; ++i)
			object[i].Clear();
	}

	BSTSmartPointer<BipedAnim> apbipedAnim(this);
	TESObjectARMO::AddToBiped(BGSObjectInstanceT<TESObjectARMO>(apSkin, 0), apRace, apbipedAnim, aeSex, apSkin->usRating);
}
}   // namespace ns_BipedAnim_InitNaked

// @f4 0x1401bfa40
namespace ns_BipedAnim_QueueBipedParts {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

class TESModel {
public:
  char modelState[0x2c];
  unsigned char flags;
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
          performProcess : 1, createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true,
               bool aFaceGen = false, bool aErrorMarker = true,
               bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare),
            faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
            performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  void AddRequest(TESModel *apTESModel,
                  const BSModelDB::DBTraits::ArgsType &arArgs);
};
} // namespace TESModelDB

namespace BSTextureDB {
class QueuedHandles : public QueuedFile {};
} // namespace BSTextureDB

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

class Actor;
class BGSInventoryInterface;
class BGSInventoryItem;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class FindEquippedExtraDataFunctor;
class QueuedFile;
class TESBipedModelForm;
class TESForm;
class TESModel;
class TESObjectARMA;
class TESObjectREFR;
struct QueueData;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *aHandle, void *spSmartPointerOut);
extern void TESModel_QueueTextures(TESModel const *self, void *arQueuedTask,
                          unsigned int auiLoadLevel);
extern int Actor_GetSex(Actor const *self);
extern class TESModel *TESObjectARMA_GetFacebonesTESModel(TESObjectARMA *self, int aSex);
extern class TESBipedModelForm *TESBipedModelForm_GetFormAsBipedModel(class TESForm *apForm);
extern int BSModelDB_QueuedHandles_AddRequest(void *self, char const *apNameText, void *arArgs);
extern class BGSInventoryItem const *
BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface const *self,
              unsigned int const &arHandleID);
extern int BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(BGSInventoryItem const *self,
                         class FindEquippedExtraDataFunctor &arFunctor);
extern unsigned int BGSObjectInstanceExtra_Queue_QueueData(BGSObjectInstanceExtra const *self,
                                  struct QueueData const &arData);
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long refs;
};
class RefHandle {
public:
  unsigned id;
  RefHandle(const RefHandle &r) : id(r.id) {}
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  HandleRef handle;
  char refData[0xb0];
  TESForm *base;
  BGSObjectInstance GetEquippedObject(int bodyPart, int formType) const;
  RefHandle GetHandle();
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x330];
  struct Race {
    char raceData[0x1d8];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
  } *race;
};
struct ActorPointer {
  TESObjectREFR *ptr;
  ActorPointer() : ptr(0) {}
  explicit ActorPointer(unsigned &handle) {
    ActorPointer resolved;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &resolved);
    ptr = resolved.ptr;
    resolved.ptr = 0;
  }
  ~ActorPointer() {
    if (ptr) {
      HandleRef *handle = &ptr->handle;
      unsigned remaining = _InterlockedDecrement(&handle->refs);
      if (!(remaining & 0x3ff))
        handle->DeleteThis();
    }
  }
};
class TESObjectARMA {
public:
  char addonState[0x210];
  class BGSArtObjectBase {
    char boundObjectAndKeywords[0x88];
  };
  class BGSArtObject : public BGSArtObjectBase, public TESModel{} * artObject;
};
class TESBipedModelForm {
  struct Constraint;
  struct Methods {
    void *component[7];
    const char *(*GetPath)(Constraint *);
  };
  struct Constraint {
    Methods *methods;
  };

public:
  char bipedData[0xd8];
  Constraint constraint;
  const char *GetConstraint() {
    return constraint.methods->GetPath(&constraint);
  }
};
class InventoryHandle;
extern void InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryHandle *, const RefHandle &, TESForm *);
extern void InventoryInterface_Handle_dtor(InventoryHandle *);
class InventoryHandle {
public:
  unsigned id;
  InventoryHandle(const RefHandle &actor, TESForm *item) {
    InventoryInterface_Handle_ctor_BGSInventoryInterface(this, actor, item);
  }
  ~InventoryHandle() { InventoryInterface_Handle_dtor(this); }
};
class FindEquippedExtraDataFunctor {
public:
  BGSObjectInstanceExtra *found;
  unsigned index;
  unsigned char type;
};
struct QueueData {
  TESObjectREFR *actor;
  QueuedFile *parent;
  BSModelDB::DBTraits::ArgsType *args;
  unsigned index;
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern __declspec(thread) unsigned ModelLoader_uiTextureLoadLevel;
class QueuedReference : public QueuedFile {};
struct BIPOBJECT {
  BGSObjectInstance parent;
  void *modExtra;
  TESObjectARMA *armorAddon;
  TESModel *part;
  char objectState[0x30];
};
class BipedAnim {
public:
  long refCount;
  void *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  unsigned hActorRef;
  void QueueBipedParts(IO_TASK_PRIORITY aePriority, QueuedReference *apParent);
};

// src: PC_PDB_2019 0x1401bfa40
void BipedAnim::QueueBipedParts(IO_TASK_PRIORITY aePriority,
                                QueuedReference *apParent) {
  ActorPointer spactorRef(hActorRef);
  TESObjectREFR *const &reference = spactorRef.ptr;
  if (!reference || !reference->base)
    return;
  unsigned loadLevel = ModelLoader_uiTextureLoadLevel;
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(
      apParent, aePriority);
  BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(
      apParent, aePriority);
  for (int i = 0; i < 44; ++i) {
    BIPOBJECT &slot = object[i];
    TESModel *modelPart = slot.part;
    if (!modelPart || !slot.parent.object ||
        slot.parent.object->formType == 105 ||
        modelPart == reinterpret_cast<TESModel *>(-1LL))
      continue;
    bool face = (modelPart->flags & 1) != 0;
    TESModel_QueueTextures(modelPart, &queuedtex, loadLevel);
    BSModelDB::DBTraits::ArgsType args(3, 0, false, face, true, true,
                                       slot.parent.object->formType == 43,
                                       true);
    queued->AddRequest(slot.part, args);
    Actor *actor =
        reference->formType == 65 ? static_cast<Actor *>(reference) : 0;
    if (face && actor->race->HasFlag(18) && slot.armorAddon) {
      TESModel *model = TESObjectARMA_GetFacebonesTESModel(slot.armorAddon, Actor_GetSex(actor));
      if (model)
        queued->AddRequest(model, args);
    }
    TESObjectARMA::BGSArtObject *art =
        slot.armorAddon ? slot.armorAddon->artObject : 0;
    if (art)
      queued->AddRequest(static_cast<TESModel *>(art), args);
    TESBipedModelForm *biped = TESBipedModelForm_GetFormAsBipedModel(slot.parent.object);
    if (biped) {
      const char *path = biped->GetConstraint();
      if (*path)
        BSModelDB_QueuedHandles_AddRequest(queued.operator->().ptr, path, &args);
    }
    InventoryHandle hitem(reference->GetHandle(),
                          reference->GetEquippedObject(i, 0).object);
    const BGSInventoryItem *item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_49, hitem.id);
    if (item) {
      FindEquippedExtraDataFunctor findExtra = {0, 0, 0x35};
      BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(item, findExtra);
      if (findExtra.found) {
        QueueData qd = {reference, apParent, &args, 0};
        BGSObjectInstanceExtra_Queue_QueueData(findExtra.found, qd);
      }
    }
  }
}
}   // namespace ns_BipedAnim_QueueBipedParts

// @f4 0x1401bfdb0
namespace ns_BipedAnim_LoadBipedAnimationGraphs {
class BSIntrusiveRefCounted
{
public:
    long iRefCount;
};

class NiNode;

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint16_t unk1A;
    uint32_t unk1C;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

enum BIPED_OBJECT
{
    kBipedObjectCount = 44
};

struct BIPOBJECT
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* pAnimGraphHolder;
    uint64_t unk48;
    uint64_t unk50;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    uint32_t uiPad04;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;

private:
    bool CreateAnimationGraphManagerHolder(BIPED_OBJECT aeSlot, TESObjectREFR& arRef);

public:
    void LoadBipedAnimationGraphs();
};

// src: PC_PDB_2019 0x1401bfdb0
void BipedAnim::LoadBipedAnimationGraphs()
{
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, sprefr);
    for (uint32_t i = 0; i < kBipedObjectCount; ++i)
    {
        if (!sprefr)
        {
            break;
        }
        if (!object[i].pAnimGraphHolder)
        {
            CreateAnimationGraphManagerHolder(static_cast<BIPED_OBJECT>(i), *sprefr);
        }
    }
    sprefr = 0;
}
}   // namespace ns_BipedAnim_LoadBipedAnimationGraphs

// @f4 0x1401bfee0
namespace ns_BipedAnim_SetBipedWeapon {
class HandleManager;
class BipedAnim;
class NiAVObject;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData;

// src: PC_PDB_2019 (BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;                 // 00
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here)
class TESForm
{
public:
    virtual ~TESForm();         // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (TESBoundObject; 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    // src: PC_PDB_2019 (the bounds and the rest of TESBoundObject, 20 to 68)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
};

// src: PC_PDB_2019 (TESFullName; 0x10 bytes)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* fullName;             // 08  BSFixedString
};

// src: PC_PDB_2019 (TESModel)
class TESModel
{
public:
    virtual ~TESModel();
};

// src: PC_PDB_2019 (TESObjectWEAP: TESBoundObject at 0, TESFullName at 68, BGSModelMaterialSwap at 78)
// src: modding-community layout (the animation type at 2cf, the first-person model at 2d0)
class TESObjectWEAP : public TESBoundObject, public TESFullName, public TESModel
{
public:
    // src: PC_PDB_2019 (the rest of BGSModelMaterialSwap, the other base sub-objects and the weapon data, 80 to 2c8)
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    uint64_t unk128;                // 128
    uint64_t unk130;                // 130
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t unk160;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    uint64_t unk180;                // 180
    uint64_t unk188;                // 188
    uint64_t unk190;                // 190
    uint64_t unk198;                // 198
    uint64_t unk1a0;                // 1a0
    uint64_t unk1a8;                // 1a8
    uint64_t unk1b0;                // 1b0
    uint64_t unk1b8;                // 1b8
    uint64_t unk1c0;                // 1c0
    uint64_t unk1c8;                // 1c8
    uint64_t unk1d0;                // 1d0
    uint64_t unk1d8;                // 1d8
    uint64_t unk1e0;                // 1e0
    uint64_t unk1e8;                // 1e8
    uint64_t unk1f0;                // 1f0
    uint64_t unk1f8;                // 1f8
    uint64_t unk200;                // 200
    uint64_t unk208;                // 208
    uint64_t unk210;                // 210
    uint64_t unk218;                // 218
    uint64_t unk220;                // 220
    uint64_t unk228;                // 228
    uint64_t unk230;                // 230
    uint64_t unk238;                // 238
    uint64_t unk240;                // 240
    uint64_t unk248;                // 248
    uint64_t unk250;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2a0;                // 2a0
    uint64_t unk2a8;                // 2a8
    uint64_t unk2b0;                // 2b0
    uint64_t unk2b8;                // 2b8
    uint64_t unk2c0;                // 2c0
    uint32_t unk2c8;                        // 2c8
    uint16_t unk2cc;                        // 2cc
    uint8_t unk2ce;                         // 2ce
    int8_t animationType;                   // 2cf
    TESModel* firstPersonModel;             // 2d0
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned name (virtual slot a1 returns the biped of the first- or third-person 3D, as the bound
// PlayerCharacter::GetBiped(bool) does)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;   // a1
};

// src: RTTI (PlayerCharacter, a TESObjectREFR through Actor)
class PlayerCharacter : public TESObjectREFR
{
};

// src: reasoned name (the player character)
extern PlayerCharacter* pPlayer_2;
// src: reasoned name (set while the biped keeps its current parts)
extern bool bSkipRemovePart_2;

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BGSObjectInstance: the object, then a counted pointer to its instance data)
class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                       // 00
    TBO_InstanceData* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019 (BIPOBJECT; 0x58 bytes)
// src: modding-community layout (the part's model at 20, the attached 3D at 30)
struct BIPOBJECT
{
    BGSObjectInstance parent;               // 00
    void* modExtra;                         // 10
    void* armorAddon;                       // 18
    TESModel* part;                         // 20
    void* skinTexture;                      // 28
    NiAVObject* partClone;                  // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;                       // 00
};

// src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT
{
    // src: reasoned name (no biped slot)
    BIPED_OBJECT_NONE = -1
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    // src: PC_PDB_2019 0x1401bdf50
    void RemovePart(BIPOBJECT* apObject, bool abQueueDetach);
    // src: PC_PDB_2019 0x1401c2dd0
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* apRef, TESForm* apObject, BGSEquipIndex aEquipIndex);
    void SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    long refCount;                                  // 00  BSIntrusiveRefCounted
    void* pRoot;                                    // 08
    BIPOBJECT object[44];                           // 10
    BIPOBJECT bufferedObjects[44];                  // f30
    BSPointerHandle<TESObjectREFR> hActorRef;       // 1e50
};

// src: PC_PDB_2019 0x1401bfee0
void BipedAnim::SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
{
    // Only a weapon with an animation type is shown on the biped.
    if (arWeapon.pObject && arWeapon.pObject->formType == 0x2b &&
        static_cast<TESObjectWEAP*>(arWeapon.pObject)->animationType > -1) {
        // Find the actor that owns this biped.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor handed straight to the lookup compiles to different code.
        NiPointer<TESObjectREFR> splookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, splookup);
        BSScopedHandleRef<TESObjectREFR> spactorRef(splookup);
        if (spactorRef) {
            // The biped slot the weapon goes to for this equip index.
            BIPED_OBJECT eSlot = GetBipedObject(spactorRef, arWeapon.pObject, aEquipIndex);
            if (eSlot != BIPED_OBJECT_NONE) {
                // Nothing to do when the slot already shows this weapon instance with its 3D attached.
                // Q14: the slot's instance is named by a reference for the two compares; indexing the slot there, or
                // naming the whole slot by a reference, gives other register roles.
                BGSObjectInstance& rParent = object[eSlot].parent;
                if (rParent.pObject != arWeapon.pObject ||
                    rParent.spInstanceData != arWeapon.spInstanceData || !object[eSlot].partClone) {
                    // Take the old part off unless the biped keeps its parts.
                    if (!bSkipRemovePart_2)
                        RemovePart(&object[eSlot], true);
                    // The weapon's own model, or its first-person model on the player's bipeds.
                    TESModel* pModel = static_cast<TESObjectWEAP*>(arWeapon.pObject);
                    if (pPlayer_2->GetBiped(true).pObject == this ||
                        pPlayer_2->GetBiped(false).pObject == this) {
                        TESModel* pFirstPerson = static_cast<TESObjectWEAP*>(arWeapon.pObject)->firstPersonModel;
                        if (pFirstPerson)
                            pModel = pFirstPerson;
                    }
                    // Put the weapon into the slot.
                    object[eSlot].parent = arWeapon;
                    object[eSlot].part = pModel;
                }
            }
        }
    }
}
}   // namespace ns_BipedAnim_SetBipedWeapon

// @f4 0x1401c0640
namespace ns_BipedAnim_ClearDroppedWeapons {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const NiPoint3 NiPoint3_ZERO_2;   // all-zero point
extern const NiMatrix3 NiMatrix3_IDENTITY;  // identity rotation

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPresetHeldStill = 2   // reasoned name: the part is held still, not simulated
    };
};

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class bhkNPCollisionObject;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    // Name is a guess: null in NiCollisionObject, returns this in bhkNPCollisionObject.
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
};

class NiCollisionObject : public NiObject
{
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // meaning unknown (world bound, previous world transform)
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

int TESObjectREFR_GetShieldObject(TESObjectREFR*); // TESObjectREFR::GetPipboyObject

class HandleManager;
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
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TBO_InstanceData;
class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class BGSObjectInstanceExtra;
struct BIPOBJECT
{
    BGSObjectInstance item;
    BGSObjectInstanceExtra* pInstanceExtra; // name is a guess
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    NiPointer<NiAVObject> spPart3D; // name is a guess: the 3D of the equipped part
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    unsigned char uiUnknown50; // meaning unknown
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void ClearDroppedWeapons();
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;
};

// src: PC_PDB_2019 0x1401c0640
void BipedAnim::ClearDroppedWeapons()
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (spactorRef)
    {
        int iPipboy = TESObjectREFR_GetShieldObject(spactorRef);
        if (iPipboy != -1 && iPipboy <= 32 && object[iPipboy].spPart3D)
        {
            NiCollisionObject* pCollision = object[iPipboy].spPart3D->m_spCollisionObject;
            if (pCollision)
            {
                bhkNPCollisionObject* pNPCollision = pCollision->IsbhkNPCollisionObject();
                if (pNPCollision)
                    pNPCollision->SetMotionType(hknpMotionPropertiesId::kPresetHeldStill);
            }
            object[iPipboy].spPart3D->m_kLocal.m_Translate = NiPoint3_ZERO_2;
            object[iPipboy].spPart3D->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        }
    }
    for (int i = 32; i < 40; ++i)
    {
        if (object[i].spPart3D)
        {
            NiCollisionObject* pCollision = object[i].spPart3D->m_spCollisionObject;
            if (pCollision)
            {
                bhkNPCollisionObject* pNPCollision = pCollision->IsbhkNPCollisionObject();
                if (pNPCollision)
                    pNPCollision->SetMotionType(hknpMotionPropertiesId::kPresetHeldStill);
            }
            object[i].spPart3D->m_kLocal.m_Translate = NiPoint3_ZERO_2;
            object[i].spPart3D->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        }
    }
}
}   // namespace ns_BipedAnim_ClearDroppedWeapons

// @f4 0x1401c0960
namespace ns_BipedAnim_SetBipedAmmo {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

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
class TESForm;
class TESObjectREFR;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted at 0x08)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;   // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
            RefManager::Release(pOld);
    }

    T* pObject;
};

// src: PC_PDB_2019 (BGSObjectInstance: a form and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                  // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // 0x08
};

class TESModel;

// src: PC_PDB_2019 (BIPOBJECT, 88 bytes: the part's object at 0x00 and its model at 0x20)
struct BIPOBJECT
{
    BGSObjectInstance parent;   // 0x00
    char cData10[0x20 - 0x10];
    TESModel* pPart;            // 0x20: part
    char cData28[0x58 - 0x28];
};

// src: PC_PDB_2019 (ExtraDataList::GetInstanceData)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the extra data at 0x100)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0x100 - 0x30];
    ExtraDataList* pExtraList;            // 0x100: spExtraList
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

class BGSKeyword;

// src: PC_PDB_2019 (TESModel, BGSModelMaterialSwap: 64 bytes)
class TESModel
{
public:
    virtual ~TESModel();

    char cModelData[0x40 - 8];
};

class BGSModelMaterialSwap : public TESModel
{
};

// src: PC_PDB_2019 (BGSKeywordForm: slot 1 tests a keyword for an instance)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;   // slot 1

    char cKeywordData[0x20 - 8];
};

// src: PC_PDB_2019 (TESAmmo, 432 bytes: form type 0x2c; its BGSModelMaterialSwap base at 0x78, BGSKeywordForm base at 0x138)
class TESAmmo
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;                      // 0x1a
    char cAmmoData1B[0x78 - 0x1b];
    BGSModelMaterialSwap kModelMaterialSwap;      // 0x78
    char cAmmoDataB8[0x138 - 0xb8];
    BGSKeywordForm kKeywordForm;                  // 0x138
};

extern bool bSkipRemovePart_2;
extern BGSKeyword* AmmoWornKeyword_pForm;   // the keyword the ammo needs to show on the biped

enum BIPED_OBJECT
{
    BIPED_OBJECT_AMMO = 40
};

class NiNode;

// src: PC_PDB_2019 (BipedAnim, 7768 bytes)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
    void RemovePart(BIPOBJECT* apPart, bool abQueue) throw();

    unsigned int uiRefCount;                    // 0x00: BSIntrusiveRefCounted
    NiNode* pRoot;                              // 0x08
    BIPOBJECT object[44];                       // 0x10
    BIPOBJECT bufferedObjects[44];              // 0xf30
    BSPointerHandle<TESObjectREFR> hActorRef;   // 0x1e50
};

// Puts the ammo on the biped's ammo slot when the actor's weapon instance has the ammo keyword.
// src: PC_PDB_2019 0x1401c0960
void BipedAnim::SetBipedAmmo(TESAmmo* apAmmo)
{
    if (apAmmo && apAmmo->cFormType == 0x2c)
    {
        if (!bSkipRemovePart_2)
            RemovePart(&object[BIPED_OBJECT_AMMO], true);
        NiPointer<TESObjectREFR> spActor;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spActor);
        BGSKeyword* pKeyword = AmmoWornKeyword_pForm;
        if (pKeyword && spActor)
        {
            TBO_InstanceData* pInstanceData = spActor->pExtraList->GetInstanceData();
            if (apAmmo->kKeywordForm.HasKeyword(pKeyword, pInstanceData))
            {
                {
                    const BGSObjectInstance kAmmo(reinterpret_cast<TESForm*>(apAmmo), 0);
                    object[BIPED_OBJECT_AMMO].parent = kAmmo;
                }
                object[BIPED_OBJECT_AMMO].pPart = &apAmmo->kModelMaterialSwap;
            }
        }
    }
}
}   // namespace ns_BipedAnim_SetBipedAmmo

// @f4 0x1401c0d00
namespace ns_BipedAnim_SetBipedTorch {
class TESModel {
public:
  char modelData[0x20];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[2];
  unsigned char formType;
  char formPad[5];
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}


class TESObjectLIGH : public TESForm {
public:
  char lightState[0x68 - 0x20];
  TESModel model;
  char weaponState[0x2cf - 0x88];
  signed char animationType;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
  TESForm *object;
  TBO_InstanceData *instanceData;
};
class BGSEquipIndex {
public:
  unsigned index;
};
struct BIPOBJECT {
  BGSObjectInstance parent;
  void *modExtra;
  void *armorAddon;
  TESModel *part;
  void *skinTexture;
  char partData[0x28];
};
class BipedAnim {
public:
  long refCount;
  void *pRoot;
  BIPOBJECT object[44], bufferedObjects[44];
  BSPointerHandle<TESObjectREFR> hActorRef;
  void RemovePart(BIPOBJECT *apObj, bool abQueue3DTasks);
  void SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
};
extern int TESObjectREFR_GetShieldObject(TESObjectREFR *self);
extern int weaponToBipedObject[];
extern bool bSkipRemovePart_2;

// src: PC_PDB_2019 0x1401c0d00
void BipedAnim::SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex) {
  if (!apTorch || apTorch->formType != 34)
    return;
  NiPointer<TESObjectREFR> spactorRef;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
  if (!spactorRef)
    return;
  int slot;
  if (apTorch->formType != 43)
    slot = aEquipIndex.index > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : 32;
  else
    slot = aEquipIndex.index > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : weaponToBipedObject[apTorch->animationType];
  if (slot == -1)
    return;
  if (!bSkipRemovePart_2)
    RemovePart(&object[slot], true);
  {
    BGSObjectInstance instance(apTorch, 0);
    object[slot].parent = instance;
  }
  object[slot].part = &apTorch->model;
}
}   // namespace ns_BipedAnim_SetBipedTorch

// @f4 0x1401c12c0
namespace ns_BipedAnim_RemoveBipedTorch {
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
class HandleManager;


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

    T* m_pObject;
};

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class NiNode;
class NiLight;
class BSLight;
class NiRTTI;
class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class TESFile;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void SetLight(NiLight*, BSLight*);
};

int TESObjectREFR_GetShieldObject(TESObjectREFR*); // TESObjectREFR::GetPipboyObject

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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 for TESObjectREFR).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TBO_InstanceData;
class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class BGSObjectInstanceExtra;
struct BIPOBJECT
{
    BGSObjectInstance item;
    BGSObjectInstanceExtra* pModExtra;
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    NiPointer<NiAVObject> pPartClone; // name is a guess
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    unsigned char uiUnknown50; // meaning unknown
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
        {
            this->~BipedAnim();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
    ~BipedAnim();
    void RemovePart(BIPOBJECT*, bool);
    void RemoveBipedTorch(BGSEquipIndex);
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR> hActorRef;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    T* pPtr;
};

class PlayerCharacter
{
public:
    bool Is1stPersonBiped(const BSTSmartPointer<BipedAnim>&);
    void SetLightPointer(BSLight*, bool);
};
class ShadowSceneNode
{
public:
    void FindAndCullLight(NiNode*, bool, bool);
};

extern ShadowSceneNode* BSShaderManager_St;
extern bool bSkipRemovePart_2;
extern PlayerCharacter* pPlayer_2;
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

// src: PC_PDB_2019 0x1401c12c0
void BipedAnim::RemoveBipedTorch(BGSEquipIndex aEquipIndex)
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
    if (!spactorRef)
        return;
    int slot = aEquipIndex.uiIndex > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : 32;
    if (slot == -1)
        return;
    if (object[slot].pPartClone)
    {
        ShadowSceneNode* pScene = BSShaderManager_St;
        pScene->FindAndCullLight(object[slot].pPartClone->IsNode(), true, true);
        spactorRef->SetLight(0, 0);
    }
    if (!bSkipRemovePart_2)
        RemovePart(&object[slot], true);
    if (hActorRef.uiHandle == hPlayer_2.uiHandle)
    {
        BSTSmartPointer<BipedAnim> spthis(this);
        PlayerCharacter* pPlayer = pPlayer_2;
        pPlayer->SetLightPointer(0, pPlayer->Is1stPersonBiped(spthis));
    }
}
}   // namespace ns_BipedAnim_RemoveBipedTorch

// @f4 0x1401c1440
namespace ns_BipedAnim_GetTorchObject {
// src: PC_PDB_2019 0x1401c1440 (function name, parameter names, local name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor from a pointer, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
class NiAVObject;
class NiNode;
class TBO_InstanceData;
class TESModel;
class BGSTextureSet;
class TESObjectARMA;
class BGSObjectInstanceExtra;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_EDITOR_COUNT = 0x20,
    BO_WEAPON_HAND = 0x20,
    BIPED_OBJECT_COUNT = 0x2c
};

// src: PDB 1.10.155 (member, QIndex; the size, 0x4)
class BGSEquipIndex
{
public:
    unsigned int QIndex() const { return uiIndex; }

    unsigned int uiIndex;
};

// src: PDB 1.10.155 (bases, TESObjectREFR_GetShieldObject for GetShieldObject with its return; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::GetShieldObject (src: PDB 1.10.155, with its return): the shared map does not name this copy
    BIPED_OBJECT TESObjectREFR_GetShieldObject();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, in both overloads); GetSmartPointer as the
// engine's header defines it, with the bodies of the game's own copies of these instances (0x14000ab60 and
// 0x14000ac90): the handle's entry gives the object, kept only while the entry is in use, of the handle's age, and
// still names that entry; the non-const overload also clears a stale handle, the const overload only clears the
// smart pointer
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructors from a handle, in both overloads)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }

    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject; the size, 0x10)
// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    unsigned char unknown028[0xf8];
};

namespace BSModelDB
{
    // src: PDB 1.10.155 (member; the size, 0x8)
    class HandleListHead
    {
    public:
        class HandleList;

        HandleList* pHead;
    };
}

// src: PDB 1.10.155 (members; the size, 0x10)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (members and their offsets, the destructor; the size, 0x58)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
    unsigned char unknown051[0x7];
};

// src: PDB 1.10.155 (base, members and their offsets, GetTorchObject and its parameters; the size, 0x1e58)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject>& arspTorch) const;

    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// src: PC_PDB_2019 0x1401c1440
void BipedAnim::GetTorchObject(BGSEquipIndex aEquipIndex, NiPointer<NiAVObject>& arspTorch) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
    if (!spactorRef)
    {
        arspTorch = (NiAVObject*)0;
        return;
    }

    BIPED_OBJECT eBipObject;
    if (aEquipIndex.QIndex() > 0)
    {
        eBipObject = spactorRef->TESObjectREFR_GetShieldObject();
        if (eBipObject == BO_NONE)
        {
            arspTorch = (NiAVObject*)0;
            return;
        }
    }
    else
        eBipObject = BO_WEAPON_HAND;

    arspTorch = object[eBipObject].Parent.pObject && object[eBipObject].Parent.pObject->cFormType == 0x22   // LIGH_ID
        ? NiPointer<NiAVObject>(object[eBipObject].spPartClone)
        : NiPointer<NiAVObject>();
}
}   // namespace ns_BipedAnim_GetTorchObject

// @f4 0x1401c2e60
namespace ns_BipedAnim_ApplySkinnedObjects {
// src: PC_PDB_2019 0x1401c2e60 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESObjectREFR;
class HandleManager;

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, the reference-count policy)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, operator!= with its parameter, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale entry clears the handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructor from a handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

namespace BSVisit
{
    // src: PDB 1.10.155 (enumeration BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (members)
class NiRTTI
{
private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (members, the destructor)
template <class T, class TStorage>
class NiTArray
{
public:
    virtual ~NiTArray();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;

// src: PDB 1.10.155 (base over the shared NiRefObject, the destructor, virtual slots 2 to 39 with their parameters
// (the IsNode pair in descending slot order))
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};


class NiTimeController;

// src: PDB 1.10.155 (base, the destructor, PrependController, GetExtraData, AddExtraData, RemoveExtraData and their
// parameters; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    void PrependController(NiTimeController* pkControl);
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    bool AddExtraData(NiExtraData* pkExtra);
    bool RemoveExtraData(const BSFixedString& kKey);

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57 with their parameters, TOP_FADENODE, m_pkParent,
// m_uFlags, GetParent, QTopFadeNode, IsTopFadeNode; the size, 0x120); the flag's value is read from the bit the game's
// code tests (the PDB gives only its declaration)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 TOP_FADENODE = 0x4000;

    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* GetParent() { return m_pkParent; }
    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }
    BSFadeNode* IsTopFadeNode() { return QTopFadeNode() ? IsFadeNode() : 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class lambda_8a2b0c07a04a53207c7c700ccae44fb2;

// src: PDB 1.10.155 (base, the destructor, virtual slots 58 to 66 with their parameters (overload pairs in descending
// slot order), m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    // NiNode::ForEachChild<lambda_8a2b0c07a04a53207c7c700ccae44fb2> (src: PDB 1.10.155, with its parameter): an instance
    // over the lambda type that the shared map does not name
    BSContainer::ForEachResult ForEachChild(const lambda_8a2b0c07a04a53207c7c700ccae44fb2& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    unsigned char unknown140[0x80];
};

// src: PDB 1.10.155 (base, the destructor; the size, 0x48)
class NiTimeController : public NiObject
{
public:
    virtual ~NiTimeController();

    unsigned char unknown010[0x38];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 42 with their parameters; the size, 0x10)
class NiAVObjectPalette : public NiObject
{
public:
    virtual ~NiAVObjectPalette();
    virtual NiAVObject* GetAVObject(const BSFixedString&) = 0;
    virtual void SetAVObject(const BSFixedString&, NiAVObject*) = 0;
    virtual void ResetAndFillFromScenegraph();
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 44 with their parameters; the size, 0x48)
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual ~NiDefaultAVObjectPalette();
    virtual NiAVObject* GetAVObject(const BSFixedString&);
    virtual void SetAVObject(const BSFixedString&, NiAVObject*);
    virtual void SetScene(NiAVObject*);
    virtual NiAVObject* GetScene();
    virtual void ResetAndFillFromScenegraph();

    unsigned char unknown010[0x38];
};

// src: PDB 1.10.155 (base, the destructor, GetNiControllerManager and its parameter, m_spObjectPalette,
// GetObjectPalette; the size, 0xc8)
class NiControllerManager : public NiTimeController
{
public:
    virtual ~NiControllerManager();

    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiAVObjectPalette* GetObjectPalette() const { return m_spObjectPalette; }

    unsigned char unknown048[0x78];
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 43 with their parameters; the size, 0x18)
// BSBehaviorGraphExtraData::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSBehaviorGraphExtraData_TagS;

// src: PDB 1.10.155 (base, QTag; the size, 0x28)
class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    static const BSFixedString& QTag() { return BSBehaviorGraphExtraData_TagS; }

    unsigned char unknown018[0x10];
};

// BSClothExtraData::ExtraDataStr (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSClothExtraData_ExtraDataStr;

// src: PDB 1.10.155 (base, the destructor, QExtraDataStr; the size, 0x80)
class BSClothExtraData : public NiExtraData
{
public:
    virtual ~BSClothExtraData();

    static const BSFixedString& QExtraDataStr() { return BSClothExtraData_ExtraDataStr; }

    unsigned char unknown018[0x68];
};

// BSConnectPoint::Parents::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString BSConnectPoint_Parents_TagS;

namespace BSConnectPoint
{
// src: PDB 1.10.155 (base, the default constructor, Add, Tag, FindWritable and their parameters; the size, 0x30)
class Parents : public NiExtraData
{
public:
    Parents();

    void Add(const Parents& arAddParents);

    static const BSFixedString& Tag() { return BSConnectPoint_Parents_TagS; }
    static Parents* FindWritable(const NiAVObject* apObject)
    {
        if (apObject)
            return static_cast<Parents*>(apObject->GetExtraData(Tag()));
        return 0;
    }

    unsigned char unknown018[0x18];
};
}

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_COUNT = 0x2c
};


class TESModel;
class BGSTextureSet;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};


// src: PDB 1.10.155 (members)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

namespace BSModelDB
{
// src: PDB 1.10.155 (member)
class HandleListHead
{
public:
    struct HandleList;

    HandleList* pHead;
};
}

// src: PDB 1.10.155 (members, the destructor)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};


// src: PDB 1.10.155 (base, members, the destructor, FindSkinnedNode, ApplySkinnedObjects, AttachSkinnedObject and their
// parameters)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    static bool FindSkinnedNode(NiAVObject* apAVObject);
    NiAVObject* ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

protected:
    NiAVObject* AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

public:
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::FindSkinnedNode.
// src: PDB 1.10.155 (its class key, the capture bretVal, the constructor and the call operator's declaration); the
// closure only carries the capture here: its call operator is inlined into the instance below
class lambda_bf3ef7aab69c4ec82789f7803a8defc9
{
public:
    lambda_bf3ef7aab69c4ec82789f7803a8defc9(bool& _BretVal) : bretVal(_BretVal) {}
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;

    bool& bretVal;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_bf3ef7aab69c4ec82789f7803a8defc9> (src: PDB 1.10.155, with its
// parameters): an instance over the lambda type that the shared map does not name
BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(NiAVObject* apAVObject, const lambda_bf3ef7aab69c4ec82789f7803a8defc9& visitor);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::ApplySkinnedObjects.
// src: PDB 1.10.155 (its class key, the captures pskinObj, __this, aeBipedObject and abFirstPerson, the constructor and the call
// operator's declaration); the closure only carries the captures here: its call operator is inlined into the instance NiNode
// declares above
class lambda_8a2b0c07a04a53207c7c700ccae44fb2
{
public:
    lambda_8a2b0c07a04a53207c7c700ccae44fb2(NiAVObject*& _PskinObj, BipedAnim* _This, BIPED_OBJECT& _AeBipedObject,
                                            bool& _AbFirstPerson)
        : pskinObj(_PskinObj), __this(_This), aeBipedObject(_AeBipedObject), abFirstPerson(_AbFirstPerson) {}
    BSContainer::ForEachResult operator()(NiAVObject* apObject) const;

    NiAVObject*& pskinObj;
    BipedAnim* __this;
    BIPED_OBJECT& aeBipedObject;
    bool& abFirstPerson;
};

// src: PDB 1.10.155 (FindSkinnedNode, its parameter and its local bretVal; its own copy, which the shared map does not
// name, is the same code)
bool BipedAnim::FindSkinnedNode(NiAVObject* apAVObject)
{
    bool bretVal = false;
    BSVisit_TraverseScenegraphAVObjects_lambda_bf3ef7aa(apAVObject, lambda_bf3ef7aab69c4ec82789f7803a8defc9(bretVal));
    return bretVal;
}

// src: PC_PDB_2019 0x1401c2e60
NiAVObject* BipedAnim::ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson)
{
    if (!apClone)
        return 0;

    const bool bskinned = FindSkinnedNode(apClone);
    if (aeBipedObject != BO_NONE)
        object[aeBipedObject].bSkinned = bskinned;

    NiAVObject* presult = apClone;   // Q14: the result, kept for the bytes (the PDB lists no such local)
    if (pRoot)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
        if (spactorRef)
        {
            BSFadeNode* pfadeNode = apClone->IsTopFadeNode();
            NiAVObject* pskinnedClone;   // Q14: the skinned object, kept for the bytes (the PDB lists no such local)
            if (bskinned)
            {
                NiPointer<NiNode> spskeleton;
                if (pRoot && pRoot->GetParent())
                {
                    spskeleton = pRoot->GetParent();
                    if (!spskeleton->IsTopFadeNode())
                        spskeleton = spskeleton->GetParent();
                }

                NiAVObject* pskinObj = 0;
                if (pfadeNode)
                    pfadeNode->ForEachChild(lambda_8a2b0c07a04a53207c7c700ccae44fb2(pskinObj, this, aeBipedObject, abFirstPerson));
                else
                    pskinObj = AttachSkinnedObject(apClone, spskeleton, aeBipedObject, abFirstPerson);

                pskinnedClone = pskinObj;
                if (pskinnedClone != apClone)
                {
                    if (pskinnedClone)
                    {
                        NiControllerManager* pcontrollerManager = NiControllerManager::GetNiControllerManager(apClone);
                        if (pcontrollerManager)
                        {
                            pskinnedClone->PrependController(pcontrollerManager);
                            NiDefaultAVObjectPalette* ppalette =
                                static_cast<NiDefaultAVObjectPalette*>(pcontrollerManager->GetObjectPalette());
                            if (ppalette)
                                ppalette->SetScene(pskinnedClone);
                        }

                        NiExtraData* pbehaviorGraph = apClone->GetExtraData(BSBehaviorGraphExtraData::QTag());
                        if (pbehaviorGraph)
                            pskinnedClone->AddExtraData(pbehaviorGraph);

                        BSConnectPoint::Parents* pcloneParents = BSConnectPoint::Parents::FindWritable(apClone);
                        if (pcloneParents)
                        {
                            BSConnectPoint::Parents* pskinParents = BSConnectPoint::Parents::FindWritable(pskinnedClone);
                            if (!pskinParents)
                            {
                                pskinnedClone->AddExtraData(pcloneParents);
                            }
                            else
                            {
                                BSConnectPoint::Parents* pparents = new BSConnectPoint::Parents();
                                pparents->Add(*pskinParents);
                                pparents->Add(*pcloneParents);
                                pskinnedClone->RemoveExtraData(BSConnectPoint::Parents::Tag());
                                pskinnedClone->AddExtraData(pparents);
                            }
                        }

                        NiPointer<BSClothExtraData> spclothData =
                            static_cast<BSClothExtraData*>(apClone->GetExtraData(BSClothExtraData::QExtraDataStr()));
                        if (spclothData != 0)
                        {
                            apClone->RemoveExtraData(BSClothExtraData::QExtraDataStr());
                            pskinnedClone->AddExtraData(spclothData);
                        }
                    }

                    apClone->IncRefCount();
                    apClone->DecRefCount();
                }
            }
            else
            {
                pskinnedClone = 0;
            }
            presult = pskinnedClone;
        }
    }
    return presult;
}
}   // namespace ns_BipedAnim_ApplySkinnedObjects

// @f4 0x1401c3240
#pragma push_macro("VSLOT")
namespace ns_BipedAnim_InitHavok {
#define VSLOT(n) virtual void VirtualSlot##n();

// src: PC_PDB_2019 0x1401c3240

class NiAVObject;
class bhkNPCollisionObject;

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;   // invalid handle

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // noalias: the caller keeps the smart pointer in a register after this call (NOALIAS-ON-ADDRESS-TAKER recipe)
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_NONE = -1
};

class CFilter
{
public:
    CFilter() {}
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    unsigned short GetSystemGroup() const { return (unsigned short)(uiFilter >> 16); }

    unsigned int uiFilter;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BIPED_OBJECT GetShieldObject() const;   // GetPipboyObject

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const;
    CFilter GetCollisionFilter() const;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct InitHavokClosure
{
    InitHavokClosure(bhkWorld* apWorld, CFilter aFilter) : pWorld(apWorld), kFilter(aFilter) {}
    bhkWorld* pWorld;
    CFilter kFilter;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08(NiAVObject* apObject, const InitHavokClosure& arClosure);   // BSVisit::TraverseScenegraphNPCollision<lambda>

class BipedAnim
{
public:
    static void InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped, BIPED_OBJECT aeBipedObject, NiAVObject* ap3d);

    BSPointerHandle<TESObjectREFR> GetActorRef() const { return ActorRef; }

    uint8_t pad0000[0x1e50];
    BSPointerHandle<TESObjectREFR> ActorRef;   // 1E50
};

void BipedAnim::InitHavok(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped, BIPED_OBJECT aeBipedObject, NiAVObject* ap3d)
{
    if (bhkUtilFunctions::FindFirstCollisionObject(ap3d))
    {
        bool bWeapon = false;
        switch (aeBipedObject)
        {
        case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
        case 41: case 42: case 43:
            bWeapon = true;
            break;
        default:
            break;
        }

        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(), spactorRef);

        bool bPipboy = false;
        if (apBiped)
        {
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apBiped->GetActorRef(), spactorRef);
            if (spactorRef)
            {
                BIPED_OBJECT ePipboyObject = spactorRef->GetShieldObject();
                if (aeBipedObject != BIPED_OBJECT_NONE && aeBipedObject == ePipboyObject)
                    bPipboy = true;
            }
        }
        int iQuality = bPipboy ? 18 : (bWeapon ? 20 : 0);

        if (spactorRef)
        {
            TESObjectCELL* pCell = spactorRef->pParentCell;
            if (pCell)
            {
                bhkWorld* pWorld = pCell->GetHavokWorld();
                if (pWorld)
                {
                    bhkAutoWorldMark mark(pWorld, bhkAutoWorldMark::kWrite);
                    unsigned int uiGroup = 0;
                    Actor* pActor = spactorRef->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorRef)) : 0;
                    NiPointer<Actor> spmount;
                    if (pActor)
                    {
                        if (pActor->GetMount(spmount))
                            uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
                        else
                            uiGroup = pActor->GetCollisionFilter().GetSystemGroup();
                    }
                    BSVisit_TraverseScenegraphNPCollision_lambda_1de7ca08(ap3d, InitHavokClosure(pWorld, CFilter((iQuality << 8) | 8 | (uiGroup << 16))));
                }
            }
        }
    }
}
}   // namespace ns_BipedAnim_InitHavok
#pragma pop_macro("VSLOT")

// @f4 0x1401c4840
namespace ns_lambda_46f8217d_operator_call {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ref
{
    uint8_t unk000[0x10];
    uint8_t name[0x130]; // 0x10
    void*   unk140;      // 0x140
};

BSFixedString StripFaceBonesName(const void* name);
void          NiObjectNET_SetName_NiObjectNET_2(Ref* ref, const BSFixedString& name);

struct Object
{
    int lambda_46f8217d_operator_call(Ref* ref);
};

int Object::lambda_46f8217d_operator_call(Ref* ref)
{
    if (ref && ref->unk140)
    {
        NiObjectNET_SetName_NiObjectNET_2(ref, StripFaceBonesName(ref->name));
    }
    return 0;
}
}   // namespace ns_lambda_46f8217d_operator_call

// @f4 0x1401c4890
namespace ns_lambda_46f8217d_helper_func_cdecl {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ref
{
    uint8_t unk000[0x10];
    uint8_t name[0x130]; // 0x10
    void*   unk140;      // 0x140
};

BSFixedString StripFaceBonesName(const void* name);
void          NiObjectNET_SetName_NiObjectNET_2(Ref* ref, const BSFixedString& name);

int lambda_46f8217d_helper_func_cdecl(Ref* ref)
{
    if (ref && ref->unk140)
    {
        NiObjectNET_SetName_NiObjectNET_2(ref, StripFaceBonesName(ref->name));
    }
    return 0;
}
}   // namespace ns_lambda_46f8217d_helper_func_cdecl

// @f4 0x1401c4cd0
namespace ns_AttachModsForBipedObject {
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };
enum ENUM_FORM_ID { kNONE = 0 };

class NiAVObject;
class NiNode;
class bhkWorld;
class BGSInventoryInterface;
class BGSInventoryItem;
class TESObjectREFR;
struct BSModelDB {
  struct DBTraits {
    struct ArgsType;
  };
  class HandleListHead;
};

class TESBoundObject {
public:
  virtual ~TESBoundObject();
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
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
  virtual void Unk2D();
  virtual bool IsBoundObject() const;
  bool IsBound() const throw() { return IsBoundObject(); }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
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
  virtual void PostAttach3D(NiAVObject *apObj3D, TESObjectREFR *apRef) const;
  void PostAttach(NiAVObject *apObj3D, TESObjectREFR *apRef) const throw() { PostAttach3D(apObj3D, apRef); }
  long refCount;
};

class BGSObjectInstance {
public:
  TESBoundObject *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};

class BGSObjectInstanceExtra;
class FindEquippedExtraDataFunctor {
public:
  const BGSObjectInstanceExtra *found;
  unsigned index;
  unsigned char type;
};

class TESObjectCELL;
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();
extern unsigned int BGSObjectInstanceExtra_LoadAndAttach3D(BGSObjectInstanceExtra const *self, NiNode *apParent, BSModelDB::DBTraits::ArgsType const &arArgs, TESObjectREFR *apOwnerRef, BSModelDB::HandleListHead *apHandleList, bool abFirstPerson, TBO_InstanceData const *apOverrideInstanceData, bool aForceHiResLOD) throw();
extern void TESObjectREFR_InitModHavok(bhkWorld *apWorld, NiAVObject *apRoot, BGSObjectInstanceExtra const *apExtra, bool) throw();
extern BGSInventoryItem const *BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface const *self, unsigned int const &arHandleID) throw();
extern int BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(BGSInventoryItem const *self, FindEquippedExtraDataFunctor &arFunctor) throw();
extern TBO_InstanceData *BGSInventoryItem_GetInstanceData(BGSInventoryItem const *self, unsigned int auiStackID) throw();

class RefHandle {
public:
  unsigned id;
  RefHandle(const RefHandle &r) throw() : id(r.id) {}
};

class TESObjectREFR {
public:
  char refData[0xb8];
  TESObjectCELL *parentCell;
  BGSObjectInstance GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const throw();
  RefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {};

class InventoryHandle;
extern void InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryHandle *, const RefHandle &, TESBoundObject *) throw();
extern void InventoryInterface_Handle_dtor(InventoryHandle *) throw();
class InventoryHandle {
public:
  unsigned id;
  InventoryHandle(const RefHandle &actor, TESBoundObject *item) throw() { InventoryInterface_Handle_ctor_BGSInventoryInterface(this, actor, item); }
  ~InventoryHandle() throw() { InventoryInterface_Handle_dtor(this); }
};

extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;

// src: PC_PDB_2019 0x1401c4cd0
const BGSObjectInstanceExtra *AttachModsForBipedObject(BIPED_OBJECT aePart, Actor &arActor, NiNode *apAttachNode, const BSModelDB::DBTraits::ArgsType &arArgs, bool abFirstPerson, const BGSObjectInstance &arObjectInstance, BSModelDB::HandleListHead *apHandleList) {
  const BGSObjectInstanceExtra *result = 0;
  if (apAttachNode) {
    TESBoundObject *object = arObjectInstance.object && arObjectInstance.object->IsBound()
                                 ? arObjectInstance.object
                                 : arActor.GetEquippedObject(aePart, kNONE).object;
    InventoryHandle hitem(arActor.GetHandle(), object);
    const BGSInventoryItem *item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_49, hitem.id);
    if (item) {
      FindEquippedExtraDataFunctor findExtra = {0, 0, 0x35};
      BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor(item, findExtra);
      const BGSObjectInstanceExtra *extra = findExtra.found;
      if (extra) {
        result = extra;
        TBO_InstanceData *instance = arObjectInstance.instanceData;
        if (!instance)
          instance = BGSInventoryItem_GetInstanceData(item, findExtra.index);
        BGSObjectInstanceExtra_LoadAndAttach3D(extra, apAttachNode, arArgs, &arActor, apHandleList, abFirstPerson, instance, false);
        if (instance)
          instance->PostAttach((NiAVObject *)apAttachNode, &arActor);
        if (&arActor != TESObjectREFR_pBackgroundLoadingRef) {
          bhkWorld *world = 0;
          if (arActor.parentCell)
            world = TESObjectCELL_GetbhkWorld(arActor.parentCell);
          TESObjectREFR_InitModHavok(world, (NiAVObject *)apAttachNode, extra, false);
        }
      }
    }
  }
  return result;
}
}   // namespace ns_AttachModsForBipedObject

// @f4 0x1401c4fc0
namespace ns_lambda_626d7614_operator_call {
// lambda_626d7614_operator_call: per-bone callback that resolves an attach bone by name in the flattened bone tree and records
// its object and world transform; a missing bone is reported to the root.

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

extern const NiTransform NiTransform_IDENTITY;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = NULL) : m_pObject(apObject) {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    void* m_spControllers;
    void* m_spExtra;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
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
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void HandleMissingAttachBone(NiAVObject* apBone, bool abWarn);

    void* m_pkParent;
    NiTransform m_local;
    NiTransform m_world;
    NiBound m_kWorldBound;
    NiTransform m_previousWorld;
    void* m_spCollisionObject;
    unsigned long long m_flags;
};

class NiNode : public NiAVObject {
public:
    void* m_pChildrenVTable;
    void* m_pChildrenBase;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenTSize;
    unsigned short m_usChildrenGrowBy;
    void* m_pExtraNodeData128;
    void* m_pExtraNodeData130;
    void* m_pExtraNodeData138;
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        NiTransform m_local;
        NiTransform m_world;
        short m_sParentIndex;
        short m_sChildIndex;
        short m_sNextIndex;
        short m_sFlags;
        NiPointer<NiAVObject> m_spNode;
        BSFixedString m_name;
        void* m_pUserData;
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, class BSFlattenedBoneRef& arFoundBone);

    unsigned int m_uiNumBones;
    unsigned int m_uiBonePad;
    BoneEntry* m_pBones;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spTree(NULL), iBoneIndex(-1) {}

    const NiTransform& GetWorldTransform() const {
        const NiTransform* pTransform = &NiTransform_IDENTITY;
        if (spTree) {
            if (iBoneIndex >= 0) {
                const BSFlattenedBoneTree::BoneEntry& rEntry = spTree->m_pBones[iBoneIndex];
                pTransform = rEntry.m_spNode ? &rEntry.m_spNode->m_world : &rEntry.m_world;
            } else {
                pTransform = &spTree->m_world;
            }
        }
        return *pTransform;
    }

    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

struct BoneAttachData {
    void* m_pUnk00;
    void* m_pUnk08;
    BSTArray<NiAVObject*> m_kBoneObjects;
    BSTArray<const NiTransform*> m_kTransforms;
};

// The object the bones are looked up under (only its root is used here).
struct AttachBoneOwner {
    void* m_pUnk00;
    NiAVObject* m_pRoot;
};

struct AttachBoneClosure {
    AttachBoneOwner* m_pOwner;
    BoneAttachData** m_ppData;
    uint32_t* m_pIndex;
};

inline void SetBoneEntry(BoneAttachData* pData, uint32_t uiIndex, NiAVObject* pObj) {
    pData->m_kBoneObjects[uiIndex] = pObj;
    pData->m_kTransforms[uiIndex] = pObj ? &pObj->m_world : NULL;
}

// src: PC_PDB_2019 0x1401c4fc0
BSContainer::ForEachResult lambda_626d7614_operator_call(AttachBoneClosure* pThis, const NiPointer<NiAVObject>& apBone) {
    BSFlattenedBoneRef foundBone;
    if (BSFlattenedBoneTree::GetBoneByName(pThis->m_pOwner->m_pRoot, apBone->m_name, foundBone)) {
        if (foundBone.iBoneIndex < 0) {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, foundBone.spTree);
        } else {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, NULL);
            (*pThis->m_ppData)->m_kTransforms[*pThis->m_pIndex] = &foundBone.GetWorldTransform();
        }
    } else {
        if (NiAVObject* pRoot = pThis->m_pOwner->m_pRoot)
            pRoot->HandleMissingAttachBone(apBone, true);
    }
    ++(*pThis->m_pIndex);
    return BSContainer::CONTINUE;
}
}   // namespace ns_lambda_626d7614_operator_call

// @f4 0x1401c51e0
namespace ns_lambda_85d514ab_operator_call {
template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (NiTransform: rotate, translate, scale; 0x40 bytes)
class NiTransform
{
public:
    float afData[16];
};

// src: reasoned (NiTransform::IDENTITY)
extern const NiTransform NiTransform_IDENTITY;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;           // 0x10
    unsigned char unk18[0x58];
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform m_kWorld;            // 0x70
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 BSFlattenedBoneTree::BoneData (0xa0 bytes)
struct BSFlattenedBoneData
{
    unsigned char unk00[0x40];
    NiTransform kWorld;              // 0x40
    unsigned char unk80[0x8];
    NiAVObject* pNode;               // 0x88
    unsigned char unk90[0x10];
};

class BSFlattenedBoneRef;

class BSFlattenedBoneTree : public NiNode
{
public:
    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arBoneRef);

    unsigned char unkb0[0x98];
    BSFlattenedBoneData* pBones;   // 0x148

    // src: reasoned (the transform twin of GetBoneWorldTranslate 0x140e0d6c0)
    const NiTransform& GetBoneWorldTransform(int aiBone) const
    {
        const BSFlattenedBoneData& kBone = pBones[aiBone];
        return kBone.pNode ? kBone.pNode->m_kWorld : kBone.kWorld;
    }
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(0), iBone(-1) {}

    // compiles to its kept copy 0x1401750e0
    const NiTransform& GetWorldTransform() const
    {
        const NiTransform* pkWorld = &NiTransform_IDENTITY;
        if (spBaseObj)
        {
            if (iBone >= 0)
                pkWorld = &static_cast<BSFlattenedBoneTree*>(spBaseObj.m_pObject)->GetBoneWorldTransform(iBone);
            else
                pkWorld = &spBaseObj->m_kWorld;
        }
        return *pkWorld;
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

namespace BSSkin
{
    // src: PC_PDB_2019 BSSkin::Instance (bones and their world transforms)
    class Instance : public NiObject
    {
    public:
        void SetBone(unsigned int auiIndex, NiAVObject* apBone)
        {
            kBonesA[auiIndex] = apBone;
            kWorldTransformsA[auiIndex] = apBone ? &apBone->m_kWorld : 0;
        }

        BSTArray<NiAVObject*> kBonesA;                     // 0x10
        BSTArray<const NiTransform*> kWorldTransformsA;    // 0x28
    };
}

namespace BSContainer
{
    // src: reasoned (the engine's ForEach result: an int-sized enum, kContinue = 1)
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The biped's bone-binding lambda (captures the root, the skin instance and the running index by reference).
struct lambda_85d514ab1754718b91a3565984871ead
{
    NiAVObject*& rpRoot;
    BSSkin::Instance*& rpSkin;
    unsigned int& ruiIndex;

    BSContainer::ForEachResult operator()(NiAVObject* const& apBone) const;
};

// src: PC_PDB_2019 0x1401c51e0
BSContainer::ForEachResult lambda_85d514ab1754718b91a3565984871ead::operator()(NiAVObject* const& apBone) const
{
    if (apBone)
    {
        BSFlattenedBoneRef foundBone;
        if (BSFlattenedBoneTree::GetBoneByName(rpRoot, apBone->m_kName, foundBone))
        {
            if (foundBone.iBone < 0)
                rpSkin->SetBone(ruiIndex, foundBone.spBaseObj);
            else
            {
                rpSkin->SetBone(ruiIndex, 0);
                rpSkin->kWorldTransformsA[ruiIndex] = &foundBone.GetWorldTransform();
            }
        }
        else
            rpSkin->SetBone(ruiIndex, rpRoot);
    }
    ++ruiIndex;
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_85d514ab_operator_call

// @f4 0x1401c66a0
namespace ns_BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// One piece of extra data.  src: RTTI
class BSExtraData;

// A lock that many readers or one writer can hold.  src: RTTI; layout src: reasoned (8 bytes)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB, name)
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

// The extra data entries of a list.  src: RTTI; layout src: reasoned (0x18 bytes)
class BaseExtraList {
public:
    // BaseExtraList::GetExtraData  // src: modding community (Buffout 4 PDB)
    BSExtraData* GetExtraData(uint8_t type);

    uint8_t pad00[0x18];
};

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetByType: the extra data of one type, read under the list's lock.  src: modding community
    // (CommonLibF4, name)
    BSExtraData* GetByType(uint8_t type)
    {
        BSAutoReadLock locker(&lock);
        return list.GetExtraData(type);
    }

    uint8_t pad00[0x8];
    BaseExtraList list;     // src: reasoned (+0x8)
    BSReadWriteLock lock;   // src: reasoned (+0x20)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds extra data of one type on the equipped stack.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindEquippedExtraDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if ((stack.flags & 7) != 0) {
            found = stack.extra->GetByType(type);
            return BSContainer::kStop;
        }
        ++stackIndex;
        return BSContainer::kContinue;
    }

    BSExtraData* found;
    int32_t stackIndex;  // src: reasoned (+0x8)
    uint8_t type;        // src: reasoned (+0xc)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindEquippedExtraDataFunctor>(FindEquippedExtraDataFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_FindEquippedExtraDataFunctor

// @f4 0x1401c7c10
namespace ns_DoAdjustSkinComplexion_operator_call {
class NiRTTI;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiNode;
class NiProperty;
class BSTextureSet;
class BSShaderData;
class TESNPC;
class NiTexture;
class BSGeometry;
class BSLightingShaderMaterialBase;
class BSLightingShaderProperty;
class HandleManager;

namespace BGSCharacterTint {
    class Entry;
}

namespace BSVisit {
    enum BSVisitControl
    {
        BS_CONTINUE = 0,
        BS_SKIP = 1,
        BS_STOP = 2
    };
}

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arRhs)
    {
        T* pOld = m_pObject;
        T* pNew = arRhs.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias models link-time knowledge that GetSmartPointer does not retain &arSmartPointer
    static __declspec(noalias) bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointer);
};

class NiTexture : public NiRefObject
{
};

class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)
    virtual const NiNode* IsNodeConst() const;      // +0x18 (slot 3)
    virtual NiNode* IsNode();                       // +0x20 (slot 4)
    virtual void* IsSwitchNode();                   // +0x28 (slot 5)
    virtual void* IsFadeNode();                     // +0x30 (slot 6)
    virtual void* IsMultiBoundNode();               // +0x38 (slot 7)
    virtual BSGeometry* IsGeometry();               // +0x40 (slot 8)

    BSFixedString m_kName;                          // +0x10
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    NiNode* m_pkParent;                             // +0x28
    NiTransform m_kLocal;                           // +0x30
    NiTransform m_kWorld;                           // +0x70
    NiPoint4 m_kWorldBound;                         // +0xb0
    NiTransform m_kPreviousWorld;                   // +0xc0
    NiCollisionObject* m_spCollisionObject;         // +0x100
    uint64_t m_uFlags;                              // +0x108
    uint64_t uiUserData;                            // +0x110
    float fFadeAmount;                              // +0x118
    uint8_t eMultType;                              // +0x11c
    uint8_t cMeshLODFadingLevel;                    // +0x11d
    uint8_t ucCurrentMeshLODLevel;                  // +0x11e
    uint8_t ucPreviousMeshLODLevel;                 // +0x11f
};

class BSGeometry : public NiAVObject
{
public:
    NiPoint4 kModelBound;                           // +0x120
    NiProperty* spProperties[2];                    // +0x130
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class BSLightingShaderMaterialBase
{
public:
    void LoadTextureSet(const char* apTextureFile, BSTextureSet* apTextureSet, bool abUseTextureSet);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    NiPointer<NiTexture> spDiffuseTexture;          // +0x48
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    NiColorA kBodyTintColor;                        // +0xc0
};

class BSShaderProperty : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)

    void SetFlag(unsigned int auiFlag, bool abSet);
    bool QFlag(unsigned int auiFlag) const { return (ulFlags & (1ULL << auiFlag)) > 0; }

    BSFixedString m_kName;                          // +0x10
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    uint64_t unk28;                                 // +0x28
    uint64_t ulFlags;                               // +0x30
    uint64_t unk38, unk40, unk48, unk50;            // +0x38..+0x57
    BSLightingShaderMaterialBase* pMaterial;        // +0x58
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void MakeValidForRendering(BSGeometry* apGeometry);
};

class BSShaderData
{
public:
    void ApplyWetnessMaterialData(BSLightingShaderProperty* apProperty);
};

class BGSTextureSet
{
public:
    BSTextureSet* GetAsShaderTextureSet();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    BSFixedString cMaterialName;                    // +0x78
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    BSShaderData MaterialData;                      // +0x170
};

class TESNPC
{
public:
    void CalculateBodyTintColor(
        NiColorA& arColor,
        BGSCharacterTint::Entry* apTintEntries,
        bool abTintMask,
        bool abBodyTint);
};

struct BIPOBJECT
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    BGSTextureSet* pSkinTexture;                    // +0x28
    uint64_t unk30, unk38, unk40, unk48, unk50;
};

enum BIPED_OBJECT
{
    BO_NONE = -1
};

class DoAdjustSkinComplexion
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);

    BIPED_OBJECT eBipObj;                           // +0x0
    BIPOBJECT* pBipObj;                             // +0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // +0x10
};

extern "C" NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern "C" NiRTTI BSLightingShaderProperty_ms_RTTI;

TESNPC* TESNPC_GetRootFaceNPC_TESNPC(TESNPC* apNPC);

// src: PC_PDB_2019 0x1401c7c10
BSVisit::BSVisitControl DoAdjustSkinComplexion::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    if (pGeometry)
    {
        NiProperty* pProp = pGeometry->spProperties[1];
        BSLightingShaderProperty* pLightingProperty =
            (pProp && reinterpret_cast<BSShaderProperty*>(pProp)->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
                ? reinterpret_cast<BSLightingShaderProperty*>(pProp)
                : 0;
        if (!pLightingProperty)
            return BSVisit::BS_CONTINUE;

        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (!spactorRef)
            return BSVisit::BS_CONTINUE;

        TESBoundObject* pBaseObject = spactorRef->data.pObjectReference;
        TESNPC* pRootFaceNPC = TESNPC_GetRootFaceNPC_TESNPC(reinterpret_cast<TESNPC*>(pBaseObject));
        if (pLightingProperty->QFlag(21))
        {
            BSLightingShaderMaterialBase* pMaterial = pLightingProperty->pMaterial;
            pRootFaceNPC->CalculateBodyTintColor(pMaterial->kBodyTintColor, 0, false, false);
            if (eBipObj != BO_NONE)
            {
                BGSTextureSet* pSkinTexture = pBipObj[eBipObj].pSkinTexture;
                if (pSkinTexture)
                {
                    pMaterial->spDiffuseTexture = BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
                    pMaterial->LoadTextureSet(0, pSkinTexture->GetAsShaderTextureSet(), true);
                    if (pSkinTexture->cMaterialName.QLength())
                        pSkinTexture->MaterialData.ApplyWetnessMaterialData(pLightingProperty);
                    pLightingProperty->MakeValidForRendering(pGeometry);
                }
            }
        }
        else if (pLightingProperty->QFlag(10))
        {
            pLightingProperty->SetFlag(10, false);
            pLightingProperty->MakeValidForRendering(pGeometry);
        }
    }
    return BSVisit::BS_CONTINUE;
}
}   // namespace ns_DoAdjustSkinComplexion_operator_call

// @f4 0x1401c7db0
namespace ns_FindEquippedExtraDataFunctor_operator_call {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Obj01c7db0 {
    void* ptr0;
    uint32_t cnt8;
    uint8_t b_c;
};

struct Inner18 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Arg2 {
    uint8_t unk00[0x18];
    Inner18* obj18;
    uint32_t unk20;
    uint32_t flags24;
};

extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);

// src: PC_PDB_2019 0x1401c7db0
uint32_t fn_1401c7db0(Obj01c7db0* self, Arg2* a2) {
    if (a2->flags24 & 7) {
        uint8_t k = self->b_c;
        Inner18* o = a2->obj18;
        void* p;
        {
            ScopedReadLock guard(&o->lock20);
            p = BaseExtraList_GetExtraData(o->sub8, k);
        }
        self->ptr0 = p;
        return 0;
    }
    self->cnt8++;
    return 1;
}
}   // namespace ns_FindEquippedExtraDataFunctor_operator_call

// @f4 0x1401c80e0
namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    // src: PC_PDB_2019
    BGSObjectInstance(const BGSObjectInstance& other);

    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1401c80e0
template <>
uint32_t BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::Add(const BGSObjectInstance& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSObjectInstance));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSObjectInstance*>(data) + index) BGSObjectInstance(value);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Add

// @f4 0x1429af810
namespace ns_init_sHandToHandIcon {
// src: PC_PDB_2019 0x1429af810: sHandToHandIcon. One definition, two functions: its dynamic initializer 0x1429af810 and its atexit
// destructor 0x142b59b20.
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
}   // namespace ns_init_sHandToHandIcon

// @f4 0x142b59ae0
namespace ns_atexit_fBodyMorphWeaponAdjustMult {
// src: PC_PDB_2019 0x1429af720: fBodyMorphWeaponAdjustMult. One definition, two functions: its dynamic initializer 0x1429af720 and its atexit
// destructor 0x142b59ae0.
SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
}   // namespace ns_atexit_fBodyMorphWeaponAdjustMult

// @f4 0x142b59b20
namespace ns_atexit_sHandToHandIcon {
// src: PC_PDB_2019 0x1429af810: sHandToHandIcon. One definition, two functions: its dynamic initializer 0x1429af810 and its atexit
// destructor 0x142b59b20.
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
}   // namespace ns_atexit_sHandToHandIcon
