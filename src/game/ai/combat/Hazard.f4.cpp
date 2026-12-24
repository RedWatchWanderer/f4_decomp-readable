// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140fbb2f0
namespace ns_Hazard_ctor_BGSHazard_TESObjectCELL_NiPoint3_ActorCause {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class BGSHazard;
class TESObjectCELL;
class TESBoundObject;
class NiPoint3;
class NiNode;
class NiLight;
class Actor;

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

template <class T, int Bits1 = 21, int Bits2 = 5>
class BSPointerHandle {
public:
    BSPointerHandle() : handle(0) {}
    uint32_t handle;
};

struct BSSoundHandle {
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), bState(false) {}
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    bool bState;
};

namespace BSModelDB {
struct DBTraits {};
}

namespace BSResource {
template <class T, class DB> class Entry {};
template <class DBTraits> class EntryDB {};
template <class DBTraits, class DB> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT, class DB> class RHandleType {
public:
    RHandleType() : data(0) {}
    uint64_t data;
};
}

class ActorCause {
public:
    BSPointerHandle<Actor> hActor;
    float kOrigin[3];
    int iActorCauseID;
    int iRefCount;
};

class BGSHazard {
public:
    char pad00[0xc8];
    float fLifetime;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() {}
    uint64_t pad08;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder() {}
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() {}
};

class TESForm {
public:
    virtual ~TESForm() {}

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[5];
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner {
public:
    TESObjectREFR();
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void SetActorCause(ActorCause* apActorCause);
    void SetLocationOnReference(NiPoint3 const& arLocation);

    char pad60[0x110 - 0x60];
};

class TESObjectCELL {
public:
    void AddReference(TESObjectREFR* apRef, bool abOnTop);
};

class Hazard : public TESObjectREFR {
public:
    Hazard(BGSHazard* apHazard, TESObjectCELL* apCell, NiPoint3 const& arLocation, ActorCause* apActorCause);

    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> > hHazardDBHandle; // 0x110
    BSPointerHandle<Actor> hOwnerActor;                             // 0x118
    float fAge;                                                     // 0x11c
    float fLifetime;                                                // 0x120
    float fTargetTimer;                                             // 0x124
    float fRadius;                                                  // 0x128
    float fMagnitude;                                               // 0x12c
    BGSHazard* pHazard;                                             // 0x130
    NiPointer<NiLight> spLight;                                     // 0x138
    BSSoundHandle hSound;                                           // 0x140
    unsigned int uiFlags;                                           // 0x148
};

// src: PC_PDB_2019 0x140fbb2f0
Hazard::Hazard(BGSHazard* apHazard, TESObjectCELL* apCell, NiPoint3 const& arLocation, ActorCause* apActorCause)
    : TESObjectREFR()
    , hHazardDBHandle()
    , hOwnerActor()
    , fAge(0.0f)
    , fTargetTimer(0.0f)
    , fRadius(0.0f)
    , fMagnitude(0.0f)
    , pHazard(apHazard)
    , spLight(0)
    , hSound()
    , uiFlags(0)
{
    formType = 0x49;
    SetObjectReference(reinterpret_cast<TESBoundObject*>(apHazard));
    SetLocationOnReference(arLocation);
    hOwnerActor.handle = apActorCause ? apActorCause->hActor.handle : BSUntypedPointerHandle_21_5_hNull;
    SetActorCause(apActorCause);
    if (apCell) {
        apCell->AddReference(this, false);
    }
    fLifetime = apHazard->fLifetime;
}
}   // namespace ns_Hazard_ctor_BGSHazard_TESObjectCELL_NiPoint3_ActorCause

// @f4 0x140fbb840
namespace ns_Hazard_Initialize {
// src: PC_PDB_2019 0x140fbb840

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_HAZARD = 0x5B
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS_2;
        etMemContextS_2 = memContext;
    }
    void Leave() { etMemContextS_2 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

enum ENUM_LOD_MULT
{
    LOD_MULT_DEFAULT = 0
};

namespace BSModelDB
{
// src: PDB 1.10.155 (the traits and its argument type: members and bit fields)
struct DBTraits
{
    struct ArgsType
    {
        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0
};

template <class T>
class EntryDB
{
};

template <class Traits, class DB>
class EntryDBTraits
{
public:
    struct CArgs
    {
    };
};

template <class Payload, class Arguments>
class Entry
{
};

template <class E, class DB>
class RHandleType
{
public:
    E* pEntry;
};
}

typedef BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiNode>,
                      BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSModelDB
{
// src: PDB 1.10.155 (Request with its parameters)
BSResource::ErrorCode Request(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiFlags);
}


// src: PDB 1.10.155 (the model component's virtual slots up to GetModel); the slots before it are named by their offsets
class TESModel
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel() const;
};

// the bases of BGSHazard before its model component, as one gap; the name is ours
class BGSHazardLeadingBases
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x70];
};

// src: PDB 1.10.155 (the base order and the offsets)
class BGSHazard : public BGSHazardLeadingBases, public TESModel
{
};

// src: PDB 1.10.155 (members, Initialize)
class Hazard
{
public:
    void Initialize();

    uint8_t unknown000[0x110];
    ModelHandle hHazardDBHandle;
    uint8_t unknown118[0x18];
    BGSHazard* pHazard;
};

void Hazard::Initialize()
{
    AutoMemContext memContext(MC_GAME_HAZARD, false, __FILE__, __LINE__);
    BSModelDB::DBTraits::ArgsType args;
    args.eLODFadeMult = LOD_MULT_DEFAULT;
    args.uiLoadLevel = 0;
    args.bPrepareAfterLoad = true;
    args.bFaceGenModel = false;
    args.bUseErrorMarker = true;
    args.bPerformProcess = true;
    args.bCreateFadeNode = false;
    args.bLoadTextures = true;
    BSModelDB::Request(pHazard->GetModel(), hHazardDBHandle, args, 0);
}
}   // namespace ns_Hazard_Initialize

// @f4 0x140fbc3c0
namespace ns_Hazard_QueuedClear {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing, and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A queued task with its packed arguments.  src: PC_PDB_2019 BSPackedTask
struct BSPackedTask {
    // src: PC_PDB_2019 BSPackedTask::PackedTaskVariantData
    union PackedTaskVariantData {
        bool bData;
        char pcDataA[4];
        short psDataA[4];
        int iData;
        float fData;
        void* pData;
        unsigned int uiData;
    };

    PackedTaskVariantData pTaskDataA[16];
};

// A hazard placed in the world.  src: PC_PDB_2019 Hazard
class Hazard : public TESObjectREFR {
public:
    static void QueuedClear(const BSPackedTask& arTask);

private:
    // src: f4decomp_symbols.json (Hazard::KillNow)
    void KillNow();
};

// Removes the hazard the task names, if it still exists.
// src: PC_PDB_2019 0x140fbc3c0
void Hazard::QueuedClear(const BSPackedTask& arTask)
{
    BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > hHazard;
    hHazard.iBits = arTask.pTaskDataA[1].uiData;
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(hHazard, sphazard);
    if (sphazard) {
        sphazard->KillNow();
    }
}
}   // namespace ns_Hazard_QueuedClear

// @f4 0x140fbd310
namespace ns_FindTargetsHighProcessVisitor_ctor {
// The handle-counted part of a reference.  src: modding community (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x18];
    BSHandleRefObject handleRef;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder() {
        if (object) {
            object->handleRef.DecRef();
        }
    }

    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, RefHolder* result);

extern float fBSUnitsPerFoot_uValue_str;

struct ProjectileSource {
    uint8_t unk000[0x118];
    uint32_t targetHandle;
    uint8_t unk11c[0xc];
    float range;
};

struct RangeCheck {
    RangeCheck(ProjectileSource* source);

    TESObjectREFR* target;
    ProjectileSource* source;
    float range;
    float rangeSquared;
};

RangeCheck::RangeCheck(ProjectileSource* owner) : target(0), source(owner), rangeSquared(0.0f) {
    if (owner) {
        range = fBSUnitsPerFoot_uValue_str * owner->range;
        rangeSquared = range * range;
        uint32_t handle = owner->targetHandle;
        RefHolder found;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &found);
        target = found.object;
    }
}
}   // namespace ns_FindTargetsHighProcessVisitor_ctor

// @f4 0x142ab5470
namespace ns_init_bHazardDebug {
// src: PC_PDB_2019 0x142ab5470: bHazardDebug. One definition, two functions: its dynamic initializer 0x142ab5470 and its atexit
// destructor 0x142be8950.
SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);
}   // namespace ns_init_bHazardDebug

// @f4 0x142be8950
namespace ns_atexit_bHazardDebug {
// src: PC_PDB_2019 0x142ab5470: bHazardDebug. One definition, two functions: its dynamic initializer 0x142ab5470 and its atexit
// destructor 0x142be8950.
SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);
}   // namespace ns_atexit_bHazardDebug
