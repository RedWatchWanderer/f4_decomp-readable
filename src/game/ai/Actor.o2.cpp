// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <type_traits>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <math.h>
#include <emmintrin.h>
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140db03e0
namespace ns_Actor_GetCurrentPathfindingGoal_NiPoint3 {
void ActorMover_GetCurrentGoal_NiPoint3(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathfindingGoal_NiPoint3(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentGoal_NiPoint3(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathfindingGoal_NiPoint3

// @f4 0x140db0410
namespace ns_Actor_GetCurrentPathfindingGoal_BSPathingLocation {
void ActorMover_GetCurrentGoal_BSPathingLocation(void*, void*);
void* Actor_GetCurrentActorMover(void*, void*);

void Actor_GetCurrentPathfindingGoal_BSPathingLocation(void* apArg1, void* apArg2)
{
    void* result = Actor_GetCurrentActorMover(apArg1, apArg2);
    ActorMover_GetCurrentGoal_BSPathingLocation(result, apArg2);
}
}   // namespace ns_Actor_GetCurrentPathfindingGoal_BSPathingLocation

// @f4 0x140db0440
namespace ns_Actor_GetNextNodeLocation {
// src: PC_PDB_2019 0x140db0440

extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

void* Actor_GetCurrentActorMover(void* self);

class Actor
{
public:
    NiPoint3 GetNextNodeLocation();
};

NiPoint3 Actor::GetNextNodeLocation()
{
    Actor_GetCurrentActorMover(this);
    NiPoint3 p;
    p.x = NiPoint3_INFINITY_POINT3;
    p.y = NiPoint3_INFINITY_POINT3_y;
    p.z = NiPoint3_INFINITY_POINT3_z;
    return p;
}
}   // namespace ns_Actor_GetNextNodeLocation

// @f4 0x140db0490
namespace ns_Actor_GetCurrentNodeIndex {
void Actor_GetCurrentActorMover();

int Actor_GetCurrentNodeIndex()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_GetCurrentNodeIndex

// @f4 0x140db04b0
namespace ns_Actor_GetNodeLocation {
void Actor_GetCurrentActorMover();

uint8_t Actor_GetNodeLocation()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_GetNodeLocation

// @f4 0x140db04d0
namespace ns_Actor_GetFailedPathDestination {
void Actor_GetCurrentActorMover();

int Actor_GetFailedPathDestination()
{
    Actor_GetCurrentActorMover();
    return 0;
}
}   // namespace ns_Actor_GetFailedPathDestination

// @f4 0x140db05a0
namespace ns_Actor_ComputePathLookAtPoint {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSFixedString;
extern "C" const BSFixedString IMovementQueryPathFollowing_TypeString;
extern "C" float fLookAtPointZOffsetS_uValue_str;

enum ACTOR_LOS_LOCATION { kEyes = 1 };

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementQueryPathFollowing : public IMovementInterface {
public:
    virtual bool IsFinished() const = 0;
    virtual void Slot02() const = 0;
    virtual void Slot03() const = 0;
    virtual void Slot04() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void Slot06() const = 0;
    virtual void Slot07() const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual void Slot10() const = 0;
    virtual void Slot11() const = 0;
    virtual void Slot12() const = 0;
    virtual void Slot13() const = 0;
    virtual void Slot14() const = 0;
    virtual bool GetPointAtPathDistance(float, NiPoint3A&) const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual IMovementInterface* GetMutableInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void Slot01() const;
    virtual void Slot02() const;
    virtual void Slot03() const;
    virtual void Slot04() const;
    virtual float GetMovementSpeed() const;
};

class Actor {
public:
    const NiPoint3& GetLocationOnActor() const;
    bool ComputePathLookAtPoint(float, float, float, NiPoint3A&) const;

private:
    typedef NiPoint3* (*LOSMethod)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
    struct VTable {
        void* precedingLOS[0x898 / sizeof(void*)];
        LOSMethod calculateLOSLocation;
    };
    const VTable* vtable;
    char precedingActorState[0x128 - sizeof(void*)];
    ActorState actorState;
    char precedingMovementController[0x318 - 0x128 - sizeof(ActorState)];
    const IMovementControllerRegisterInterface* movementController;
};

// src: PC_PDB_2019 0x140db05a0
bool Actor::ComputePathLookAtPoint(float minDistance, float maxDistance, float lookAheadTime, NiPoint3A& point) const
{
    const IMovementQueryPathFollowing* path = movementController ?
        static_cast<const IMovementQueryPathFollowing*>(movementController->GetInterface(IMovementQueryPathFollowing_TypeString)) : nullptr;
    bool found = path != nullptr;
    if (found) {
        float distance = actorState.GetMovementSpeed() * lookAheadTime;
        if (distance > maxDistance)
            distance = maxDistance;
        else if (!(distance >= minDistance))
            distance = minDistance;

        struct {
            float goalRadius;
            NiPoint3 eyeLocation;
        } lookAt;

        found = path->GetPointAtPathDistance(distance, point);
        if (!found) {
            float goalDistance = 0.0f;
            if (path->GetDistanceToCurrentGoal(goalDistance) && goalDistance >= minDistance) {
                lookAt.goalRadius = 0.0f;
                found = path->GetCurrentGoalAndRadius(point, lookAt.goalRadius);
            }
        }
        if (found) {
            const float heightOffset = fLookAtPointZOffsetS_uValue_str;
            const NiPoint3* eyeLocation = vtable->calculateLOSLocation(this, &lookAt.eyeLocation, kEyes);
            point.z += eyeLocation->z - GetLocationOnActor().z - heightOffset;
        }
    }
    return found;
}
}   // namespace ns_Actor_ComputePathLookAtPoint

// @f4 0x140db0710
namespace ns_Actor_GetWantKnockedDownMovementDelta {
// The state word whose bit 8 selects the extra sub-object step.  src: reasoned name
struct Flags43c {
    uint32_t low : 8;       // bits 0..7
    uint32_t blocked : 1;   // bit 8
    uint32_t high : 23;     // bits 9..31
};

// The object's vtable, addressed by the slot the game calls.  src: reasoned name
struct ObjectVtable {
    void* pad2d0[0x2d0 / sizeof(void*)];
    bool (*check)(void* self);
};

// The sub-object's vtable.  src: reasoned name
struct SubVtable {
    void* pad88[0x88 / sizeof(void*)];
    bool (*apply)(void* self, uint32_t id, uint8_t* result);
};

// The sub-object at +0x48.  src: reasoned name
struct SubObject {
    void* vtable;   // +0x00
};

// The object whose state is tested.  src: reasoned name
struct StateObject {
    void* vtable;            // +0x00
    char pad08[0x40];        // +0x08
    SubObject sub;           // +0x48
    char pad50[0x130 - 0x50];
    uint32_t flags130;       // +0x130
    uint8_t byte134;         // +0x134
    char pad135[0x300 - 0x135];
    void* field300;          // +0x300
    char pad308[0x43c - 0x308];
    Flags43c flags43c;       // +0x43c
};

extern "C" bool Actor_ShouldBeRagdolled(StateObject* self);

// Reads the extra-step flag.  src: reasoned name
static inline bool IsBlocked(const Flags43c& flags)
{
    return flags.blocked != 0;
}

// Tells whether the object may still change state.
bool Actor_GetWantKnockedDownMovementDelta(StateObject* self)
{
    uint8_t result = 0;

    return (self->field300 != NULL
            && (Actor_ShouldBeRagdolled(self)
                || (self->byte134 & 1) != 0
                || (!((ObjectVtable*)self->vtable)->check(self)
                    && (self->flags130 & 0x1e00000) == 0xc00000)))
        && (!IsBlocked(self->flags43c)
            || !((SubVtable*)self->sub.vtable)->apply(&self->sub, 0x21, &result)
            || result == 0);
}
}   // namespace ns_Actor_GetWantKnockedDownMovementDelta

// @f4 0x140db0910
namespace ns_Actor_SetSpeakingAnimArchType {
// Minimal stand-in for the owning object; the field of interest is at offset 0x310.
struct Fun_Owner {
    char pad[0x310];
    void* field_310;
};

// Releases the contents held by the object when the held pointer is cleared.
void Actor_SetFaceToArchetypeExpression(Fun_Owner* obj);

void Actor_SetSpeakingAnimArchType(Fun_Owner* obj, void* value) {
    if (obj->field_310 != value) {
        if (!value)
            Actor_SetFaceToArchetypeExpression(obj);
        obj->field_310 = value;
    }
}
}   // namespace ns_Actor_SetSpeakingAnimArchType

// @f4 0x140db0a90
namespace ns_Actor_CalculateCachedRadius {
class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};
class TESForm {
public:
    virtual ~TESForm();
    unsigned __int64 unk08, unk10, unk18;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    unsigned int uiRefCount;
};
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template<class T> class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectCELL;
class BGSInventoryList;
struct OBJ_REFR {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    BGSInventoryList* pInventoryList;
    float GetScale() const;
    ExtraDataList* spExtraList;
    unsigned __int64 unk108;
};

class AIProcess;

class MagicTarget { public: virtual ~MagicTarget(); unsigned __int64 unk08, unk10; };
class ActorState { public: virtual ~ActorState(); unsigned __int64 state; };
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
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
    public BSTEventSource<ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord, EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    float CalculateCachedRadius() const;
};
class TESPackage;
class ActorPackageData;
class ActorPackage {
public:
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    unsigned int hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
};
class CachedValues {
public:
    float fCachedRadius, fCachedWidth, fCachedLength, fCachedForwardLength;
    float fCachedDPS, fCachedEyeLevel, fCachedWalkSpeed, fCachedRunSpeed;
    float fCachedJogSpeed, fCachedFastWalkSpeed;
    unsigned int uiBooleanValues, iFlags;
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    CachedValues* QCachedValues() const { return pCachedValues; }
};

// src: PC_PDB_2019 0x140db0a90
float Actor::CalculateCachedRadius() const {
    NiPoint3 boundMax, boundMin;
    typedef void (*GetBound)(const Actor*, NiPoint3*);
    const void* const* vtable = *reinterpret_cast<const void* const* const*>(this);
    reinterpret_cast<GetBound>(const_cast<void*>(vtable[0x94]))(this, &boundMax);
    vtable = *reinterpret_cast<const void* const* const*>(this);
    reinterpret_cast<GetBound>(const_cast<void*>(vtable[0x93]))(this, &boundMin);
    float width = (boundMax.x > -boundMin.x ? boundMax.x : -boundMin.x) * 2.0f;
    float length = (boundMax.y > -boundMin.y ? boundMax.y : -boundMin.y) * 2.0f;
    float radius = width > length ? width : length;
    if (radius > 0.0f) {
        radius = GetScale() * radius * 0.5f;
        radius = radius > 16.0f ? radius : 16.0f;
        CachedValues* cache = pCurrentProcess ? pCurrentProcess->QCachedValues() : 0;
        if (cache) {
            cache->fCachedRadius = radius;
            cache->iFlags |= 1;
        }
        return radius;
    }
    return 16.0f;
}
}   // namespace ns_Actor_CalculateCachedRadius

// @f4 0x140db0b80
namespace ns_Actor_CalculateCachedWidth {
template<class T> inline T f4b_ld(const void* p, __int64 off) { return *(const T*)((const char*)p + off); }

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Obj {
    void** vtable;
};

float TESObjectREFR_GetScale(Obj* self);

float Actor_CalculateCachedWidth(Obj* self)
{
    Vec3 v1;
    Vec3 v2;
    ((void (*)(Obj*, Vec3*))self->vtable[148])(self, &v1);
    ((void (*)(Obj*, Vec3*))self->vtable[147])(self, &v2);

    float negX = -v2.x;
    float w = (v1.x > negX) ? v1.x : negX;
    w = w * 2.0f;
    float r = 32.0f;
    if (w > 0.0f) {
        r = TESObjectREFR_GetScale(self) * w;
        if (r > 32.0f) {
        } else {
            r = 32.0f;
        }
        void* mid = *(void**)((uint8_t*)self + 0x300);
        void* inner = mid ? f4b_ld<void*>((const void*)(mid), 0x58) : nullptr;
        if (inner) {
            *(float*)((uint8_t*)inner + 4) = r;
            *(uint32_t*)((uint8_t*)inner + 0x2c) |= 2;
        }
    }
    return r;
}
}   // namespace ns_Actor_CalculateCachedWidth

// @f4 0x140db0c40
namespace ns_Actor_CalculateCachedLength {
template<class T> inline T f4b_ld(const void* p, __int64 off) { return *(const T*)((const char*)p + off); }

struct Vec3 {
    uint8_t gap1[0x4];
    float x;
    float y;
    float z;
};

struct Obj {
    void** vtable;
    float Actor_CalculateCachedLength();
    ~Obj() throw() {}
};

float TESObjectREFR_GetScale(Obj* self);

float Obj::Actor_CalculateCachedLength()
{
    Vec3 v1;
    ((void (*)(Obj*, Vec3*))this->vtable[148])(this, &v1);
    union {
    Vec3 v2;
    uint8_t pad_1[4]; };
    ((void (*)(Obj*, Vec3*))this->vtable[147])(this, &v2);

    float negX = -v2.x;
    float w = (v1.x > negX) ? v1.x : negX;
    w = w * 2.0f;
    float r = 32.0f;
    if (w > 0.0f) {
        r = TESObjectREFR_GetScale(this) * w;
        if (r > 32.0f) {
        } else {
            r = 32.0f;
        }
        void* mid;
        {
          mid = *(void**)(((uint8_t*)this) + 0x300);
        }
        void* inner = mid ? f4b_ld<void*>((const void*)(mid), 0x58) : nullptr;
        if (inner) {
            *(float*)((uint8_t*)inner + 8) = r;
            *(uint32_t*)((uint8_t*)inner + 0x2c) |= 4;
        }
    }
    return r;
}
}   // namespace ns_Actor_CalculateCachedLength

// @f4 0x140db0d00
namespace ns_Actor_CalculateCachedForwardLength {
extern float real_41800000;

struct Object {
    float x;
    float y;
    float z;
};

// src: RTTI
class TESObjectREFR;

struct RefVtbl {
    void* unk000[147];
    void (*unk498)(const TESObjectREFR* self, Object* out);
    void (*unk4a0)(const TESObjectREFR* self, Object* out);
};

// src: PC_PDB_2019 0x1403f8540
class TESObjectREFR {
public:
    RefVtbl* vtbl;

    float GetScale() const;  // src: PC_PDB_2019 0x1403f8540
};

struct MiddleHigh {
    char unk00[0xc];
    float cachedForwardLength;
    char unk10[0x1c];
    uint32_t flags;
};

struct Process {
    char unk00[0x58];
    MiddleHigh* middleHigh;
};

// src: RTTI
class Actor : public TESObjectREFR {
public:
    char unk008[0x2f8];
    Process* pCurrentProcess;

    float CalculateCachedForwardLength() const;
};

// src: PC_PDB_2019 0x140db0d00
float Actor::CalculateCachedForwardLength() const
{
    Object boundMax;
    vtbl->unk4a0(this, &boundMax);
    Object boundMin;
    vtbl->unk498(this, &boundMin);
    float result;
    float length = boundMax.y;
    if (length - boundMin.y > 0.0f) {
        length *= GetScale();
        MiddleHigh* middleHigh = pCurrentProcess ? pCurrentProcess->middleHigh : 0;
        result = length;
        if (middleHigh) {
            middleHigh->cachedForwardLength = length;
            middleHigh->flags |= 0x8000;
        }
    } else {
        result = real_41800000;
    }
    return result;
}
}   // namespace ns_Actor_CalculateCachedForwardLength

// @f4 0x140db0e90
namespace ns_Actor_PrecalculateCachedValues {
// Actor_PrecalculateCachedValues: Actor::PrecalculateCachedValues  // src: PDB 1.10.155

void Actor_CalculateCachedRadius(void* actor);
void Actor_CalculateCachedWidth(void* actor);
void Actor_CalculateCachedLength(void* actor);
void Actor_CalculateCachedForwardLength(void* actor);
void Actor_CalculateCachedEyeLevel(void* actor);
void Actor_CalculateCachedDPS(void* actor);

struct CachedValuesVTable
{
    unsigned char pad0[0x788];
    void (*inCombatantFaction)(void* actor);
    unsigned char pad1[0x160];
    void (*ownerIsUndead)(void* actor);
    void (*ownerIsNPC)(void* actor);
};

void Actor_PrecalculateCachedValues(void* actor)
{
    Actor_CalculateCachedRadius(actor);
    Actor_CalculateCachedWidth(actor);
    Actor_CalculateCachedLength(actor);
    Actor_CalculateCachedForwardLength(actor);
    Actor_CalculateCachedDPS(actor);
    Actor_CalculateCachedEyeLevel(actor);

    CachedValuesVTable* vtable = *(CachedValuesVTable**)actor;
    vtable->ownerIsNPC(actor);
    vtable = *(CachedValuesVTable**)actor;
    vtable->ownerIsUndead(actor);
    vtable = *(CachedValuesVTable**)actor;
    vtable->inCombatantFaction(actor);
}
}   // namespace ns_Actor_PrecalculateCachedValues

// @f4 0x140db0f00
namespace ns_Actor_SetAllowWarpOnFailureInDialogue {
extern "C" void* IMovementSetWarp_TypeString;

extern "C" void Actor_SetAllowWarpOnFailureInDialogue(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* inner = *reinterpret_cast<void**>(p + 0x318);
    void** vt = *reinterpret_cast<void***>(inner);
    void* result = reinterpret_cast<void* (*)(void*, void*)>(vt[3])(inner, &IMovementSetWarp_TypeString);
    if (result != nullptr) {
        void** rvt = *reinterpret_cast<void***>(result);
        reinterpret_cast<void (*)(void*, uint8_t)>(rvt[5])(result, flag);
    }
}
}   // namespace ns_Actor_SetAllowWarpOnFailureInDialogue

// @f4 0x140db0f40
namespace ns_Actor_MessageMapInitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_295;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void Actor_MessageMapInitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_295)
        BSTSingletonSDMBase_pinstanceS_295 = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_Actor_MessageMapInitSDM

// @f4 0x140db0f70
namespace ns_Actor_MessageMapKillSDM {
struct MessageHandlerNodePool;
struct MovementMessageHandlerList
{
    const void* dispatch;
    std::aligned_storage<0x218, 8>::type listState;
    std::aligned_storage<8, 8>::type nodePool;
};

extern MovementMessageHandlerList* BSTSingletonSDMBase_pinstanceS_295;
extern const char BSTFreeList_vftable;
void BSTScatterTableBase_dtor_Actor(MessageHandlerNodePool* pool);

void Actor_MessageMapKillSDM()
{
    MovementMessageHandlerList* list = BSTSingletonSDMBase_pinstanceS_295;
    if (list)
    {
        MessageHandlerNodePool* pool = reinterpret_cast<MessageHandlerNodePool*>(&list->nodePool);
        BSTSingletonSDMBase_pinstanceS_295 = 0;
        BSTScatterTableBase_dtor_Actor(pool);
        list->dispatch = &BSTFreeList_vftable;
        BSTSingletonSDMBase_pinstanceS_295 = 0;
    }
}
}   // namespace ns_Actor_MessageMapKillSDM

// @f4 0x140db14b0
namespace ns_Actor_OnMovementBlocked {
// src: PC_PDB_2019 0x140db14b0
struct MovementState {
    uint8_t unknown_00[0xdf];
    uint8_t blocked;
};
struct Actor {
    uint8_t unknown_00[0x300];
    MovementState* state;
};
extern void Actor_InitiateMovementBlockedPackage(Actor* self);

int Actor_OnMovementBlocked(Actor* self)
{
    MovementState* state = self->state;
    if (state != 0) {
        int f = state->blocked;
        if (f == 0) Actor_InitiateMovementBlockedPackage(self);
        return (f == 0) ? (f | 1) : 1;
    }
    return 1;
}
}   // namespace ns_Actor_OnMovementBlocked

// @f4 0x140db14e0
namespace ns_Actor_OnPlayIdle {
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
  BSStringPool::Entry* pData;
  BSFixedString& operator=(const BSFixedString&);
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;

class ActorState;
struct ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();


class TESIdleForm : public TESForm {
public:
    char idleData[0x30];
    BSFixedString AnimEventName;
};
class MagicTarget { public: virtual ~MagicTarget(); void* pPostUpdateDispelList; unsigned char ucFlags; };
class MovementCorrection {
public:
    int eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime, fCorrectionEndTime, fCorrectionStartRotateTime, fCorrectionEndRotateTime, fTotalTime;
};
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult(unsigned idleID, bool played);
};
class MovementMessagePlayIdle {
public:
    char messageHeader[0x10];
    MovementCorrection Correction;
    BSFixedString DynamicAnimationFilename;
    IMovementPlayIdleResult* spRequester;
    unsigned IdleFormID;
};
class IMovementMotionDrivenControl {
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetCorrection(const MovementCorrection&);
    virtual void slot2();
    virtual void Start();
    virtual bool IsActive() const;
};
class IMovementSelectIdle {
public:
    virtual ~IMovementSelectIdle();
    virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual void IdleFailed();
};
class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void slot1();
    virtual void slot2();
    virtual void* QueryInterface(const BSFixedString&);
    char movementComponents[0x120];
};
class MovementControllerNPC : public MovementControllerAI, public IMovementMotionDrivenControl {};
extern BSFixedString IMovementSetTweener_TypeString, IMovementSelectIdle_TypeString;
class BGSSaveLoadGame {
public:
    char state[0x360];
    unsigned flags;
    bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
extern BGSSaveLoadGame* pSaveLoadGame_2;
class AIProcess {
public:
    char processData[0xdf];
    unsigned char ucProcessLevel;
};
class ActorState {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual unsigned DoGetSitSleepState() const;
    unsigned movementFlags;
    unsigned int lowerState : 18;
    unsigned int nInteractingState : 2;
};
class Actor;
extern void AIProcess_SetSitSleepState(AIProcess*, Actor*, int);
extern TESForm* TESForm_GetFormByNumericID(unsigned);
extern bool BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_BSFixedString(Actor&, TESActionData&, const BSFixedString&);
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    char actorData[0x300-0x138];
    AIProcess* pCurrentProcess;
    char actorMovement[0x10];
    MovementControllerNPC* spMovementController;
    BSContainer::ForEachResult OnPlayIdle(const MovementMessagePlayIdle& arPlayIdleMessage) throw();
};

// src: PC_PDB_2019 0x140db14e0
BSContainer::ForEachResult Actor::OnPlayIdle(const MovementMessagePlayIdle& arPlayIdleMessage) throw() {
    BGSDefaultObjectManager& defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[53], 0, ActionInput::Data(0.0f));
    TESForm* form = TESForm_GetFormByNumericID(arPlayIdleMessage.IdleFormID);
    if (form && form->cFormType == 0x51) {
        TESIdleForm* idle = static_cast<TESIdleForm*>(form);
        actionData.pAnimObjIdle = idle;
        actionData.AnimEvent = idle->AnimEventName;
    }
    if (pCurrentProcess && nInteractingState == 2 && !pCurrentProcess->ucProcessLevel && !pSaveLoadGame_2->TestFlag(1)) {
        AIProcess_SetSitSleepState(pCurrentProcess, this, DoGetSitSleepState() == 3 ? 4 : 8);
    }
    bool played = BGSAnimationSystemUtils_RunActionOnActor_Actor_TESActionData_BSFixedString(*this, actionData, arPlayIdleMessage.DynamicAnimationFilename);
    IMovementMotionDrivenControl* motion = spMovementController ?
        static_cast<IMovementMotionDrivenControl*>(spMovementController->QueryInterface(IMovementSetTweener_TypeString)) : 0;
    if (played && motion) {
        motion->SetCorrection(arPlayIdleMessage.Correction);
        if (!spMovementController->IsActive()) motion->Start();
    }
    if (arPlayIdleMessage.spRequester)
        arPlayIdleMessage.spRequester->OnPlayIdleResult(arPlayIdleMessage.IdleFormID, played);
    IMovementSelectIdle* select = spMovementController ?
        static_cast<IMovementSelectIdle*>(spMovementController->QueryInterface(IMovementSelectIdle_TypeString)) : 0;
    if (!played && select) select->IdleFailed();
    return BSContainer::Continue;
}
}   // namespace ns_Actor_OnPlayIdle

// @f4 0x140db1d90
namespace ns_Actor_OnUpdateRequestImmediate {
void BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_OnUpdateRequestImmediate(char* arg0)
{
    BSTEventSource_MovementMessageUpdateRequestImmediate_Notify((arg0 + 0x170));
    return 1;
}
}   // namespace ns_Actor_OnUpdateRequestImmediate

// @f4 0x140db1f10
namespace ns_Actor_OnPathFailed {
extern "C" void* IMovementSetWarp_TypeString;
extern "C" void* BSTSingletonSDMBase_pinstanceS_285;
extern "C" void BSPathEventManager_TriggerEvents(void* a, void* b, void* c);

struct Cls {
    uint8_t unk00[0x318];
    void* ptr318;
};

struct Arg {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

extern "C" uint32_t Actor_OnPathFailed(Cls* self, Arg* arg)
{
    void* obj = self->ptr318;
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn18)(void*, void*);
    void* result = reinterpret_cast<Fn18>(vtbl[3])(obj, &IMovementSetWarp_TypeString);
    if (result != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(result);
        typedef void (__fastcall *Fn8)(void*, void*, void*);
        reinterpret_cast<Fn8>(vtbl2[1])(result, &arg->ptr10, &arg->ptr18);
    }
    BSPathEventManager_TriggerEvents(BSTSingletonSDMBase_pinstanceS_285, arg->ptr10, nullptr);
    return 1;
}
}   // namespace ns_Actor_OnPathFailed

// @f4 0x140db2280
namespace ns_Actor_OnSetStaticPath {
void MovementControllerNPC_SetStaticPathingState(char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_OnSetStaticPath(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x318));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg1 + 0x10));
        MovementControllerNPC_SetStaticPathingState(value1, value2);
    }
    return 1;
}
}   // namespace ns_Actor_OnSetStaticPath

// @f4 0x140db22b0
namespace ns_Actor_OnJump {
void Actor_Jump(void*, float, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_OnJump(void* arg0, char* arg1, void* arg2, void* arg3)
{
    float value1 = *reinterpret_cast<float*>((arg1 + 0x18));
    Actor_Jump(arg0, value1, arg2, arg3);
    return 1;
}
}   // namespace ns_Actor_OnJump

// @f4 0x140db22d0
namespace ns_Actor_OnApproachDoor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual float vf14(Object*);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};


int AIProcess_GetFadeState(void*, float);
void AIProcess_FadeOut(void*, void*, int, int);
void AIProcess_SetApproachingAutoTeleportDoor(void*, unsigned char);

int Actor_OnApproachDoor(Object3* apArg1, Object* apArg2)
{
    void* value2 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        Object2* value = apArg2->m10;
        _InterlockedIncrement((long*)&apArg2->m10->m8);
        if (value != 0)
        {
            if (apArg1->m300 != 0)
            {
                if (value->vf14(apArg2) > 0.0f && (AIProcess_GetFadeState(apArg1->m300, 0.0f)) == 0)
                {
                    AIProcess_FadeOut(apArg1->m300, apArg1, 0, 0);
                    AIProcess_SetApproachingAutoTeleportDoor(apArg1->m300, 1);
                }
            }
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->vf0(1);
            }
        }
        value2 = value;
    }
    return 1;
}
}   // namespace ns_Actor_OnApproachDoor

// @f4 0x140db2370
namespace ns_Actor_OnWarpActorMultiple {
// Processes one element and returns 1 to continue.  src: reasoned name
extern "C" int Actor_OnWarpActor(void* aSelf, void* aElement);

// One element of the container.  src: reasoned name
struct Element
{
    char m_auData[0x50];
};

// The element container.  src: reasoned name
struct ElementContainer
{
    char pad000[0x10];
    Element* m_pElements;    // 0x10
    char pad018[0x08];
    unsigned int m_uCount;   // 0x20
};

// Processes the container's elements until one reports it is done.
// src: reasoned name
void Actor_OnWarpActorMultiple(void* self, ElementContainer* container)
{
    int result = 1;
    for (unsigned int i = 0; i < container->m_uCount; ++i)
    {
        if (result != 1)
            break;
        result = Actor_OnWarpActor(self, &container->m_pElements[i]);
    }
}
}   // namespace ns_Actor_OnWarpActorMultiple

// @f4 0x140db23d0
namespace ns_Actor_OnPathCleared {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class MovementMessagePathCleared;
class Actor;

bool HasOptionalByteAt10Offset57F(const unsigned char* const* process);

class AIProcess {
public:
    enum FADE_STATE { kFadedOut = 2 };
    enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0 };

    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processType); }
    FADE_STATE GetFadeState() const;
    bool ShouldRestoreFadeOnPathCleared() const
    {
        return HasOptionalByteAt10Offset57F(reinterpret_cast<const unsigned char* const*>(this));
    }
    void ForceFadeToNormal(Actor* actor);

private:
    char beforeProcessType[0xdf];
    uint8_t processType;
};

class Actor {
public:
    BSContainer::ForEachResult OnPathCleared(const MovementMessagePathCleared& message);

private:
    AIProcess::PROCESS_TYPE GetCurrentProcessType() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessType() : AIProcess::kInvalidProcess;
    }

    char beforeCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140db23d0
BSContainer::ForEachResult Actor::OnPathCleared(const MovementMessagePathCleared&)
{
    if (GetCurrentProcessType() == AIProcess::kHighProcess &&
        pCurrentProcess->GetFadeState() == AIProcess::kFadedOut && pCurrentProcess->ShouldRestoreFadeOnPathCleared()) {
        pCurrentProcess->ForceFadeToNormal(this);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Actor_OnPathCleared

// @f4 0x140db2430
namespace ns_Actor_OnCombatPathMovementMessage {
// Reasoned: hands the object to the visitor (virtual at 0x38) and continues.
class Actor_OnCombatPathMovementMessage_Visitor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void Visit(void* object); // 0x38
};

int32_t Actor_OnCombatPathMovementMessage(void* object, Actor_OnCombatPathMovementMessage_Visitor* visitor)
{
    visitor->Visit(object);
    return 1;
}
}   // namespace ns_Actor_OnCombatPathMovementMessage

// @f4 0x140db2460
namespace ns_Actor_ProcessMessage {
extern void* BSTSingletonSDMBase_pinstanceS_295;
void ActorMovementMessageMap_16_ProcessMessage(void*, void*, void*);

void Actor_ProcessMessage(void* apArg1, void* apArg2)
{
    ActorMovementMessageMap_16_ProcessMessage(BSTSingletonSDMBase_pinstanceS_295, apArg1, apArg2);
}
}   // namespace ns_Actor_ProcessMessage

// @f4 0x140db2770
namespace ns_Actor_IsReadyForAttach {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Arg1
{
	unsigned int u0;
};

unsigned char AIProcess_AreInitialSubGraphsLoaded(unsigned __int64, Object*, unsigned int);

unsigned char Actor_IsReadyForAttach(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = AIProcess_AreInitialSubGraphsLoaded(v0, apThis, apArg1->u0);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_Actor_IsReadyForAttach

// @f4 0x140db47e0
namespace ns_Actor_DoReparentWeapon {
class TESObjectWEAP;      // src: PC_PDB_2019 0x140db47e0
class BipedAnim;          // src: reasoned
struct BSTSmartPointerIntrusiveRefCount;  // src: reasoned

// src: reasoned
template <class T, class R>
class BSTSmartPointer {
public:
    T* pObject;
};

// src: PC_PDB_2019 0x140db47e0
class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// src: PC_PDB_2019 0x140db47e0
class Actor {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void VSlot110();
    virtual void VSlot111();
    virtual void VSlot112();
    virtual void VSlot113();
    virtual void VSlot114();
    virtual void VSlot115();
    virtual void VSlot116();
    virtual void VSlot117();
    virtual void VSlot118();
    virtual void VSlot119();
    virtual void VSlot120();
    virtual void VSlot121();
    virtual void VSlot122();
    virtual void VSlot123();
    virtual void VSlot124();
    virtual void VSlot125();
    virtual void VSlot126();
    virtual void VSlot127();
    virtual void VSlot128();
    virtual void VSlot129();
    virtual void VSlot130();
    virtual void VSlot131();
    virtual void VSlot132();
    virtual void VSlot133();
    virtual void VSlot134();
    virtual void VSlot135();
    virtual void VSlot136();
    virtual void VSlot137();
    virtual void VSlot138();
    virtual void VSlot139();
    virtual void VSlot140();
    virtual void VSlot141();
    virtual void VSlot142();
    virtual void VSlot143();
    virtual void VSlot144();
    virtual void VSlot145();
    virtual void VSlot146();
    virtual void VSlot147();
    virtual void VSlot148();
    virtual void VSlot149();
    virtual void VSlot150();
    virtual void VSlot151();
    virtual void VSlot152();
    virtual void VSlot153();
    virtual void VSlot154();
    virtual void VSlot155();
    virtual void VSlot156();
    virtual void VSlot157();
    virtual void VSlot158();
    virtual void VSlot159();
    virtual void VSlot160();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& VSlot161(int32_t aIndex);
protected:
    virtual void DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn);
    void ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn,
                              const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
};

// src: PC_PDB_2019 0x140db47e0
void Actor::DoReparentWeapon(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn) {
    ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, VSlot161(0));
}
}   // namespace ns_Actor_DoReparentWeapon

// @f4 0x140db4840
namespace ns_Actor_DoReset3D {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual Object6* vf162();
    uint8_t pad8[0x2f8];
    Object8* m300;
};

struct Object2
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual Object3* vf161(unsigned char);
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    int m0;
};

struct Object8
{
    uint8_t pad0[0xdf];
    unsigned char mdf;
};

extern Object2* pPlayer_2;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* TESObjectREFR_pPlayerRefr;
void BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void*, void*);
void BipedAnim_dtor(void*);
void BipedAnim_RemoveAllParts(void*);
void* TESObjectREFR_Get3D_void(Object*, unsigned char, int, int);
void AIProcess_Update3dModel(void*, Object*, int);
void AIProcess_SetActorHeight(void*, float);
void AIProcess_Set3DUpdateFlag(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void Actor_DoReset3D(Object* apArg1, unsigned char apArg2, int apArg3, int apArg4)
{
    Object3* result2;
    Object3* result4;
    Object6* result7;
    Object5* value7;
    Object7* value10;
    void* value13;
    if (apArg1->m300 != 0)
    {
        if (TESObjectREFR_Get3D_void(apArg1, apArg2, apArg3, apArg4) != 0)
        {
            if (apArg2 != 0)
            {
                if ((void*)apArg1 == TESObjectREFR_pPlayerRefr)
                {
                    result2 = pPlayer_2->vf161(0);
                    Object4* tmp = result2->m0;
                    if (tmp != 0)
                    {
                        _InterlockedIncrement((long*)&tmp->m0);
                        if (tmp != 0)
                        {
                            BipedAnim_RemoveAllParts(tmp);
                        }
                    }
                    result4 = pPlayer_2->vf161(1);
                    BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&tmp, result4);
                    if (tmp == 0)
                    {
                        goto L_11a;
                    }
                    value7 = (Object5*)tmp;
                    BipedAnim_RemoveAllParts(tmp);
                    if (_InterlockedDecrement((long*)&value7->m0) != 0)
                    {
                        goto L_11a;
                    }
                    value13 = tmp;
                }
                else
                {
                    result7 = apArg1->vf162();
                    if (result7->m0 == 0)
                    {
                        goto L_11a;
                    }
                    value10 = result7->m0;
                    _InterlockedIncrement((long*)&value10->m0);
                    if (value10 == 0)
                    {
                        goto L_11a;
                    }
                    BipedAnim_RemoveAllParts(value10);
                    if (_InterlockedDecrement((long*)&value10->m0) != 0)
                    {
                        goto L_11a;
                    }
                    value13 = value10;
                }
                BipedAnim_dtor(value13);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value13, 0);
            }
            L_11a: ;
            AIProcess_Set3DUpdateFlag(apArg1->m300, (apArg3 | 0x17) & ~apArg4);
            AIProcess_Update3dModel(apArg1->m300, apArg1, 0);
            if (apArg1->m300->mdf == 0)
            {
                AIProcess_SetActorHeight(apArg1->m300, 0.0f);
            }
        }
    }
}
}   // namespace ns_Actor_DoReset3D

// @f4 0x140db4e50
namespace ns_Actor_IsInvisible {
extern const float real_42c80000;

struct Data
{
    uint8_t unk000[0x108];
    void*   key; // 0x108
};

// An embedded evaluator: slot 1 returns a value for a key.
struct Evaluator
{
    virtual void  unk00();
    virtual float Evaluate(void* key); // slot 1
};

struct Object;
Data* BSTSingletonImplicit_ActorValue_QInstance(Object* object);

struct Object
{
    bool Actor_IsInvisible();

    uint8_t             unk000[0x58];
    Evaluator evaluator; // 0x58
    uint8_t             unk060[0xc0];
    uint8_t             flags;     // 0x120
};

bool Object::Actor_IsInvisible()
{
    if (flags & 2)
    {
        Data* data = BSTSingletonImplicit_ActorValue_QInstance(this);
        if (evaluator.Evaluate(data->key) >= real_42c80000)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Actor_IsInvisible

// @f4 0x140db4ea0
namespace ns_Actor_GetCurrentAmmo {
// Which hand or slot an item is equipped in.  src: modding community (Buffout 4 PDB)
struct BGSEquipIndex {
    uint32_t index;
};

class TESAmmo;
class BGSAimModel;

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    // AIProcess::SetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    void AIProcess_SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);
    // AIProcess::GetCurrentAmmoCount  // src: modding community (Buffout 4 PDB)
    uint32_t AIProcess_GetCurrentAmmoCount(BGSEquipIndex equipIndex);
    // AIProcess::GetAimModel  // src: modding community (Buffout 4 PDB)
    BGSAimModel* AIProcess_GetAimModel(BGSEquipIndex equipIndex);
    // AIProcess::GetCurrentAmmo  // src: modding community (Buffout 4 PDB)
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex);
};

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex);

    uint8_t pad000[0x300];
    AIProcess* currentProcess;  // src: modding community
};

// The ammo for one equip slot (none without AI).  src: modding community (Buffout 4 PDB)
TESAmmo* Actor::GetCurrentAmmo(BGSEquipIndex equipIndex)
{
    if (currentProcess) {
        return currentProcess->GetCurrentAmmo(equipIndex);
    }
    return 0;
}
}   // namespace ns_Actor_GetCurrentAmmo

// @f4 0x140db4ed0
namespace ns_Actor_IsHorse {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0x660];
    void* m_pField660;    // +0x660
};

// Looks the world object up.  src: traced callee
extern "C" Target* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void Actor_IsHorse(Self* self)
{
    Target* pTarget = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(self);

    SubObject* pSub = &self->m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pField660, 0);
}
}   // namespace ns_Actor_IsHorse

// @f4 0x140db4f00
namespace ns_Actor_QSupportsMountDirectControl {
struct FlagData {
    char pad[0x1d8];
    uint32_t flags;
};

struct FlagOwner {
    char pad[0x418];
    FlagData* data;
};

// src: reasoned name (tests flag bit 3 of the owner's data)
bool Actor_QSupportsMountDirectControl(FlagOwner* owner)
{
    bool result = false;
    FlagData* data = owner->data;
    if (data) {
        result = ((data->flags >> 3) & 1) != 0;
    }
    return result;
}
}   // namespace ns_Actor_QSupportsMountDirectControl

// @f4 0x140db4f20
namespace ns_Actor_QMountCanEnterCombat {
// src: PDB 1.10.155
struct BGSKeyword;

// src: PDB 1.10.155
struct TESRace {
    uint8_t pad[0x1D8];
    uint32_t uiFlags2; // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct IKeywordFormBase {
    virtual void Unk00();
    virtual bool HasKeyword(BGSKeyword* keyword, void* unk); // vfunc at +8
};

// src: PDB 1.10.155
struct Actor {
    uint8_t pad0[0x50];
    IKeywordFormBase keywordFormBase; // 0x50
    uint8_t pad58[0x418 - 0x58];
    TESRace* pRace; // 0x418
};

// src: PDB 1.10.155
extern "C" BGSKeyword* InteractionUtils_GetPassengerMountKeyword();

// Actor::QMountCanEnterCombat  // src: PDB 1.10.155
bool Actor_QMountCanEnterCombat(Actor* actor) {
    BGSKeyword* passengerMountKeyword = InteractionUtils_GetPassengerMountKeyword();
    if (actor->keywordFormBase.HasKeyword(passengerMountKeyword, 0)) {
        return true;
    }

    TESRace* race = actor->pRace;
    if (race != 0) {
        uint8_t flag = (uint8_t)((race->uiFlags2 >> 4) & 1);
        return flag ? true : false;
    }

    return false;
}
}   // namespace ns_Actor_QMountCanEnterCombat

// @f4 0x140db4f80
namespace ns_Actor_IsOnFlyingMount {
struct RefCountSub {
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;
};

bool Actor_GetMount(void* object, void** out);

bool Actor_IsOnFlyingMount(void* object)
{
    void* found = 0;
    bool ok = Actor_GetMount(object, &found);

    bool result;
    if (ok) {
        uint32_t value = (*(uint32_t*)((char*)found + 0x130) >> 14) & 7;
        if (value == 0 || value == 5) {
            result = false;
        } else {
            result = true;
        }
    } else {
        result = false;
    }

    if (found) {
        RefCountSub* rc = (RefCountSub*)((char*)found + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3FF) == 0) {
            rc->Destroy();
        }
    }

    return result;
}
}   // namespace ns_Actor_IsOnFlyingMount

// @f4 0x140db4ff0
namespace ns_Actor_IsBeingRiddenBy {
class Actor;
class ExtraInteraction;

template <class T, class Handle>
class BSPointerHandle;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	Handle handle;
};

class HandleManager;

extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* apObject);
};

struct IsRiddenByFunctor
{
	BSPointerHandle<Actor>* phactor;
	bool* pbreturn;
};

struct InteractionArray
{
	void* data;
	uint32_t capacity;
	uint32_t size;
};

void BSTArray_ForEach_lambda_8fcb0e5b(InteractionArray* apArray, IsRiddenByFunctor& aFunctor);

class ExtraInteraction
{
public:
	const void* const* vtable;
	void* pNext;
	uint64_t unk10;
	InteractionArray Interactions;
};

extern BSSpinLock ExtraInteraction_Lock;

class TESObjectREFR
{
public:
	ExtraInteraction* GetInteractionExtra() const;

	template <class F>
	void ForEachInteraction(F aFunctor) const
	{
		ExtraInteraction* pextra = GetInteractionExtra();
		if (pextra)
		{
			ExtraInteraction_Lock.Lock();
			BSTArray_ForEach_lambda_8fcb0e5b(&pextra->Interactions, aFunctor);
			ExtraInteraction_Lock.Unlock();
		}
	}

	const void* const* vtable;
	void* pSourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	uint8_t pad1B;
	uint32_t pad1C;
	const void* const* handleVtable;
	uint32_t uiRefCount;
};

class Actor : public TESObjectREFR
{
public:
	bool IsBeingRidden() const;
	bool IsBeingRiddenBy(Actor* apActor) const;

	uint32_t GetActorStateFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x134); }
	BSPointerHandle<Actor> GetHandle()
	{
		if ((uiRefCount & 0x3FF) == 0)
			return BSUntypedPointerHandle_21_5_hNull;
		return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
	}

	bool IsMounted() const { return (GetActorStateFlags() & 0xC0000) == 0x80000; }
};

// src: PC_PDB_2019 0x140db4ff0
bool Actor::IsBeingRiddenBy(Actor* apActor) const
{
	bool breturn = false;
	if (IsBeingRidden() && apActor && apActor->IsMounted())
	{
		BSPointerHandle<Actor> hactor = apActor->GetHandle();
		IsRiddenByFunctor functor = { &hactor, &breturn };
		ForEachInteraction(functor);
	}
	return breturn;
}
}   // namespace ns_Actor_IsBeingRiddenBy

// @f4 0x140db5e40
namespace ns_Actor_MoveMountToMarker {
struct Arg1;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	char padc0[0x8];
	float fc8;
	char padcc[0x4];
	Memberd0_Arg1 kd0;
};

unsigned __int64 TESObjectREFR_GetWorldSpace(Arg1*);
void Actor_WarpTo(unsigned __int64, void*, float, float, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char);
void Actor_InitiateDoNothingPackage(unsigned __int64);

void Actor_MoveMountToMarker(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->ub8;
	unsigned __int64 r0 = TESObjectREFR_GetWorldSpace(apArg1);
	Actor_WarpTo(auiArg0, &apArg1->kd0, apArg1->fc8, 0.0f, v0, r0, 1, 0, 0);
	Actor_InitiateDoNothingPackage(auiArg0);
}
}   // namespace ns_Actor_MoveMountToMarker

// @f4 0x140db5ec0
namespace ns_Actor_PlaceMountAtClosestMountMarker {
// addr: 0x140db5ec0
// src: reasoned; PC_PDB_2019 0x140db5ec0 (Actor::PlaceMountAtClosestMountMarker, local plocmarker)

struct BSHandleRefObject {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRefObject;
    void ReleaseRef() throw() {
        BSHandleRefObject* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct BSLocation {
    char pad00[0x7c];
    uint32_t hRef;
};

struct NiPointer {
    TESObjectREFR* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->ReleaseRef(); }
};

struct Actor_140db5ec0 {
    bool Actor_PlaceMountAtClosestMountMarker(void* apMount);
};

BSLocation* TESObjectREFR_GetCurrentLocation(void* self) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* h, TESObjectREFR** out) throw();
void Actor_MoveMountToMarker(void* mount, TESObjectREFR* marker) throw();

bool Actor_140db5ec0::Actor_PlaceMountAtClosestMountMarker(void* apMount) {
    bool result = false;
    if (apMount) {
        BSLocation* loc = TESObjectREFR_GetCurrentLocation(this);
        if (loc) {
            uint32_t h = loc->hRef;
            TESObjectREFR* plocmarker = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&h, &plocmarker);
            NiPointer ref;
            ref.m_pObject = plocmarker;
            if (ref.m_pObject) {
                Actor_MoveMountToMarker(apMount, ref.m_pObject);
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_PlaceMountAtClosestMountMarker

// @f4 0x140db5f60
namespace ns_Actor_UpdateExtraArrows3D {
// Finds the reference's extra data of type 0x98 (ExtraDataList at +0x100, looked up under its lock by
// BaseExtraList_GetExtraData) and, when present, passes the flag on to it (ExtraAttachedArrows3D_Update). Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock140db5f60
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock140db5f60* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock140db5f60* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock140db5f60
{
    BSAutoWriteLock140db5f60(BSReadWriteLock140db5f60* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoWriteLock140db5f60()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock140db5f60* lock;
};

struct BSExtraData
{
    void ExtraAttachedArrows3D_Update(bool flag);
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList140db5f60
{
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList140db5f60
{
    BSExtraData* GetByType(uint8_t type)
    {
        BSAutoWriteLock140db5f60 locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    BaseExtraList140db5f60 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock140db5f60 lock;       // 20
};

struct Reference
{
    void Actor_UpdateExtraArrows3D(bool flag);

    char unk000[0x100];
    ExtraDataList140db5f60* extraList;   // 100
};

void Reference::Actor_UpdateExtraArrows3D(bool flag)
{
    BSExtraData* extra = extraList->GetByType(0x98);
    if (extra)
        extra->ExtraAttachedArrows3D_Update(flag);
}
}   // namespace ns_Actor_UpdateExtraArrows3D

// @f4 0x140db6020
namespace ns_Actor_IsUndead {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsUndead();
};

// src: PC_PDB_2019 0x140db6020
bool Actor::IsUndead()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(26)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsUndead = 0x8f0 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsUndead](this);
    } else {
        result = cache->Value(2);
    }
    return result;
}
}   // namespace ns_Actor_IsUndead

// @f4 0x140db6060
namespace ns_Actor_IsNPC {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsNPC();
};

// src: PC_PDB_2019 0x140db6060
bool Actor::IsNPC()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(25)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateOwnerIsNPC = 0x8f8 / sizeof(ConditionQuery);
        result = vtable[calculateOwnerIsNPC](this);
    } else {
        result = cache->Value(1);
    }
    return result;
}
}   // namespace ns_Actor_IsNPC

// @f4 0x140db60a0
namespace ns_Actor_CalculateCachedOwnerIsUndead {
// src: PC_PDB_2019 0x140db60a0

struct TESForm {
    char pad[0x1a];
    uint8_t formType;
};

struct BGSDefaultObjectManager {
    char pad[0x668];
    TESForm* undeadKeyword;
};

struct KeywordHolder {
    virtual void Slot0();
    virtual bool HasKeyword(TESForm* keyword, void* context);
};

struct AIProcessFlags {
    uint32_t pad[10];
    uint32_t flags28;
    uint32_t flags2c;
};

struct AIProcess {
    char pad[0x58];
    AIProcessFlags* flags;
    AIProcessFlags* GetFlags() { return flags; }
};

extern "C" BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Actor {
    virtual void Slot0();
    char pad08[0x48];
    KeywordHolder keywords;
    char pad58[0x300 - 0x58];
    AIProcess* pCurrentProcess;

    virtual bool CalculateCachedOwnerIsUndead() const;
};

bool Actor::CalculateCachedOwnerIsUndead() const
{
    TESForm* kw = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().undeadKeyword;
    bool undead = kw && kw->formType == 4 && const_cast<KeywordHolder&>(keywords).HasKeyword(kw, 0);
    AIProcessFlags* flags = pCurrentProcess ? pCurrentProcess->GetFlags() : 0;
    if (flags) {
        if (undead) flags->flags28 |= 4; else flags->flags28 &= ~4u;
        flags->flags2c |= 0x4000000;
    }
    return undead;
}
}   // namespace ns_Actor_CalculateCachedOwnerIsUndead

// @f4 0x140db6120
namespace ns_Actor_CalculateCachedOwnerIsNPC {
// The form's type code sits at +0x1A; 4 is a keyword.
struct Form
{
	void* unk00;
	void* unk08;
	uint32_t unk10;
	uint32_t unk14;
	uint16_t unk18;
	uint8_t formType;
};

// The interface a reference carries at +0x50.
struct KeywordHolder
{
	virtual ~KeywordHolder();
	virtual bool HasKeyword(Form* a_keyword, unsigned int a_data);
};

// The scene node whose flag words are changed.
struct SceneNode
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	uint32_t flags28;
	uint32_t flags2C;
};

// What a reference holds once its 3D is loaded.
struct LoadedData
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	SceneNode* node;

	SceneNode* Get3D() const
	{
		return node;
	}
};

// The settings object whose keyword at +0x670 is tested.
struct Settings
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	void* unk220;
	void* unk228;
	void* unk230;
	void* unk238;
	void* unk240;
	void* unk248;
	void* unk250;
	void* unk258;
	void* unk260;
	void* unk268;
	void* unk270;
	void* unk278;
	void* unk280;
	void* unk288;
	void* unk290;
	void* unk298;
	void* unk2A0;
	void* unk2A8;
	void* unk2B0;
	void* unk2B8;
	void* unk2C0;
	void* unk2C8;
	void* unk2D0;
	void* unk2D8;
	void* unk2E0;
	void* unk2E8;
	void* unk2F0;
	void* unk2F8;
	void* unk300;
	void* unk308;
	void* unk310;
	void* unk318;
	void* unk320;
	void* unk328;
	void* unk330;
	void* unk338;
	void* unk340;
	void* unk348;
	void* unk350;
	void* unk358;
	void* unk360;
	void* unk368;
	void* unk370;
	void* unk378;
	void* unk380;
	void* unk388;
	void* unk390;
	void* unk398;
	void* unk3A0;
	void* unk3A8;
	void* unk3B0;
	void* unk3B8;
	void* unk3C0;
	void* unk3C8;
	void* unk3D0;
	void* unk3D8;
	void* unk3E0;
	void* unk3E8;
	void* unk3F0;
	void* unk3F8;
	void* unk400;
	void* unk408;
	void* unk410;
	void* unk418;
	void* unk420;
	void* unk428;
	void* unk430;
	void* unk438;
	void* unk440;
	void* unk448;
	void* unk450;
	void* unk458;
	void* unk460;
	void* unk468;
	void* unk470;
	void* unk478;
	void* unk480;
	void* unk488;
	void* unk490;
	void* unk498;
	void* unk4A0;
	void* unk4A8;
	void* unk4B0;
	void* unk4B8;
	void* unk4C0;
	void* unk4C8;
	void* unk4D0;
	void* unk4D8;
	void* unk4E0;
	void* unk4E8;
	void* unk4F0;
	void* unk4F8;
	void* unk500;
	void* unk508;
	void* unk510;
	void* unk518;
	void* unk520;
	void* unk528;
	void* unk530;
	void* unk538;
	void* unk540;
	void* unk548;
	void* unk550;
	void* unk558;
	void* unk560;
	void* unk568;
	void* unk570;
	void* unk578;
	void* unk580;
	void* unk588;
	void* unk590;
	void* unk598;
	void* unk5A0;
	void* unk5A8;
	void* unk5B0;
	void* unk5B8;
	void* unk5C0;
	void* unk5C8;
	void* unk5D0;
	void* unk5D8;
	void* unk5E0;
	void* unk5E8;
	void* unk5F0;
	void* unk5F8;
	void* unk600;
	void* unk608;
	void* unk610;
	void* unk618;
	void* unk620;
	void* unk628;
	void* unk630;
	void* unk638;
	void* unk640;
	void* unk648;
	void* unk650;
	void* unk658;
	void* unk660;
	void* unk668;
	Form* keyword;
};

Settings* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct Reference
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	KeywordHolder keywords;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;
	void* unk140;
	void* unk148;
	void* unk150;
	void* unk158;
	void* unk160;
	void* unk168;
	void* unk170;
	void* unk178;
	void* unk180;
	void* unk188;
	void* unk190;
	void* unk198;
	void* unk1A0;
	void* unk1A8;
	void* unk1B0;
	void* unk1B8;
	void* unk1C0;
	void* unk1C8;
	void* unk1D0;
	void* unk1D8;
	void* unk1E0;
	void* unk1E8;
	void* unk1F0;
	void* unk1F8;
	void* unk200;
	void* unk208;
	void* unk210;
	void* unk218;
	void* unk220;
	void* unk228;
	void* unk230;
	void* unk238;
	void* unk240;
	void* unk248;
	void* unk250;
	void* unk258;
	void* unk260;
	void* unk268;
	void* unk270;
	void* unk278;
	void* unk280;
	void* unk288;
	void* unk290;
	void* unk298;
	void* unk2A0;
	void* unk2A8;
	void* unk2B0;
	void* unk2B8;
	void* unk2C0;
	void* unk2C8;
	void* unk2D0;
	void* unk2D8;
	void* unk2E0;
	void* unk2E8;
	void* unk2F0;
	void* unk2F8;
	LoadedData* loadedData;

	bool Actor_CalculateCachedOwnerIsNPC();
};

// Shows or hides the reference's node (bit 1 of its first flag word) according to whether the reference carries the
// keyword the settings name, marks the node's second flag word, and returns whether it carries it.
bool Reference::Actor_CalculateCachedOwnerIsNPC()
{
	Form* keyword = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->keyword;
	bool hasKeyword = keyword && keyword->formType == 4 && keywords.HasKeyword(keyword, 0);
	SceneNode* node = loadedData ? loadedData->Get3D() : 0;
	if (node)
	{
		if (hasKeyword)
			node->flags28 |= 2;
		else
			node->flags28 &= ~2;
		node->flags2C |= 0x2000000;
	}
	return hasKeyword;
}
}   // namespace ns_Actor_CalculateCachedOwnerIsNPC

// @f4 0x140db61a0
namespace ns_Actor_CanUseMount {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Inner
{
    bool BaseExtraList_HasExtra(uint8_t id) throw();
};

struct Data
{
    char pad00[8];
    Inner inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock lock;   // 0x20
};

class Owner
{
public:
    bool Actor_CanUseMount();

    bool IsFlagged() const { return (flags >> 1) & 1; }

    char pad00[0x100];
    Data* data;             // 0x100
    char pad108[0x43C - 0x108];
    uint32_t flags;                   // 0x43C
};

bool Owner::Actor_CanUseMount()
{
    if (!IsFlagged())
    {
        Data* d = data;
        bool found;
        {
            BSAutoWriteLock guard(&d->lock);
            found = d->inner.BaseExtraList_HasExtra(0xA9);
        }
        if (!found)
            return true;
    }
    return false;
}
}   // namespace ns_Actor_CanUseMount

// @f4 0x140db6210
namespace ns_Actor_CalculateGuard {
class TESFaction;
class BGSDefaultObjectManager { public: char pad[0x58]; void* pGuardObject; };
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class Actor {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0a();
    virtual void VSlot0b();
    virtual void VSlot0c();
    virtual void VSlot0d();
    virtual void VSlot0e();
    virtual void VSlot0f();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1a();
    virtual void VSlot1b();
    virtual void VSlot1c();
    virtual void VSlot1d();
    virtual void VSlot1e();
    virtual void VSlot1f();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2a();
    virtual void VSlot2b();
    virtual void VSlot2c();
    virtual void VSlot2d();
    virtual void VSlot2e();
    virtual void VSlot2f();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot3a();
    virtual void VSlot3b();
    virtual void VSlot3c();
    virtual void VSlot3d();
    virtual void VSlot3e();
    virtual void VSlot3f();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot4a();
    virtual void VSlot4b();
    virtual void VSlot4c();
    virtual void VSlot4d();
    virtual void VSlot4e();
    virtual void VSlot4f();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot5a();
    virtual void VSlot5b();
    virtual void VSlot5c();
    virtual void VSlot5d();
    virtual void VSlot5e();
    virtual void VSlot5f();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot6a();
    virtual void VSlot6b();
    virtual void VSlot6c();
    virtual void VSlot6d();
    virtual void VSlot6e();
    virtual void VSlot6f();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual void VSlot76();
    virtual void VSlot77();
    virtual void VSlot78();
    virtual void VSlot79();
    virtual void VSlot7a();
    virtual void VSlot7b();
    virtual void VSlot7c();
    virtual void VSlot7d();
    virtual void VSlot7e();
    virtual void VSlot7f();
    virtual void VSlot80();
    virtual void VSlot81();
    virtual void VSlot82();
    virtual void VSlot83();
    virtual void VSlot84();
    virtual void VSlot85();
    virtual void VSlot86();
    virtual void VSlot87();
    virtual void VSlot88();
    virtual void VSlot89();
    virtual void VSlot8a();
    virtual void VSlot8b();
    virtual void VSlot8c();
    virtual void VSlot8d();
    virtual void VSlot8e();
    virtual void VSlot8f();
    virtual void VSlot90();
    virtual void VSlot91();
    virtual void VSlot92();
    virtual void VSlot93();
    virtual void VSlot94();
    virtual void VSlot95();
    virtual void VSlot96();
    virtual void VSlot97();
    virtual void VSlot98();
    virtual void VSlot99();
    virtual void VSlot9a();
    virtual void VSlot9b();
    virtual void VSlot9c();
    virtual void VSlot9d();
    virtual void VSlot9e();
    virtual void VSlot9f();
    virtual void VSlota0();
    virtual void VSlota1();
    virtual void VSlota2();
    virtual void VSlota3();
    virtual void VSlota4();
    virtual void VSlota5();
    virtual void VSlota6();
    virtual void VSlota7();
    virtual void VSlota8();
    virtual void VSlota9();
    virtual void VSlotaa();
    virtual void VSlotab();
    virtual void VSlotac();
    virtual void VSlotad();
    virtual void VSlotae();
    virtual void VSlotaf();
    virtual void VSlotb0();
    virtual void VSlotb1();
    virtual void VSlotb2();
    virtual void VSlotb3();
    virtual void VSlotb4();
    virtual void VSlotb5();
    virtual void VSlotb6();
    virtual void VSlotb7();
    virtual void VSlotb8();
    virtual void VSlotb9();
    virtual void VSlotba();
    virtual void VSlotbb();
    virtual void VSlotbc();
    virtual void VSlotbd();
    virtual void VSlotbe();
    virtual void VSlotbf();
    virtual void VSlotc0();
    virtual void VSlotc1();
    virtual void VSlotc2();
    virtual void VSlotc3();
    virtual void VSlotc4();
    virtual void VSlotc5();
    virtual void VSlotc6();
    virtual void VSlotc7();
    virtual void VSlotc8();
    virtual void VSlotc9();
    virtual void VSlotca();
    virtual void VSlotcb();
    virtual void VSlotcc();
    virtual void VSlotcd();
    virtual void VSlotce();
    virtual void VSlotcf();
    virtual void VSlotd0();
    virtual void VSlotd1();
    virtual void VSlotd2();
    virtual void VSlotd3();
    virtual void VSlotd4();
    virtual void VSlotd5();
    virtual void VSlotd6();
    virtual void VSlotd7();
    virtual void VSlotd8();
    virtual void VSlotd9();
    virtual void VSlotda();
    virtual void VSlotdb();
    virtual void VSlotdc();
    virtual void VSlotdd();
    virtual void VSlotde();
    virtual void VSlotdf();
    virtual void VSlote0();
    virtual void VSlote1();
    virtual void VSlote2();
    virtual void VSlote3();
    virtual void VSlote4();
    virtual void VSlote5();
    virtual void VSlote6();
    virtual void VSlote7();
    virtual void VSlote8();
    virtual void VSlote9();
    virtual void VSlotea();
    virtual void VSloteb();
    virtual void VSlotec();
    virtual void VSloted();
    virtual void VSlotee();
    virtual void VSlotef();
    virtual void VSlotf0();
    virtual void VSlotf1();
    virtual void VSlotf2();
    virtual void VSlotf3();
    virtual void VSlotf4();
    virtual void VSlotf5();
    virtual void VSlotf6();
    virtual void VSlotf7();
    virtual void VSlotf8();
    virtual void VSlotf9();
    virtual void VSlotfa();
    virtual void VSlotfb();
    virtual void VSlotfc();
    virtual void VSlotfd();
    virtual void VSlotfe();
    virtual void VSlotff();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual bool VSlotGuard(void* apObject);   // vtable +0x850
    char pad[0x2d0 - 8];
    uint32_t m_uFlags;
    TESFaction* GetCrimeTrackingFaction() const;
    void CalculateGuard();
};

// src: PC_PDB_2019 0x140db6210
void Actor::CalculateGuard() {
    TESFaction* faction = GetCrimeTrackingFaction();
    BGSDefaultObjectManager& mgr = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    if (mgr.pGuardObject && VSlotGuard(mgr.pGuardObject) && faction) {
        m_uFlags |= 0x40000000;
    }
}
}   // namespace ns_Actor_CalculateGuard

// @f4 0x140db6270
namespace ns_Actor_CalculateMount {
// The checked interface's vtable; the check is the second slot.
// src: reasoned name
struct CheckVtable {
    void* pad00;                                            // +0x00
    bool (*check)(void* self, void* value, uint32_t flags);  // +0x08
};

// The checker subobject embedded at +0x50.  src: reasoned name
struct Checker {
    CheckVtable* vtable;  // +0x00 (object-relative)
};

// The object that provides the value.  src: reasoned name
struct ValueSource {
    char pad00[0xb88];  // +0x000
    void* value;        // +0xb88
};

// The object being checked.  src: reasoned name
struct CheckedObject {
    char pad00[0x50];   // +0x000
    Checker checker;    // +0x050
    char pad58[0x3e4];  // +0x058
    uint32_t flags43c;  // +0x43c
};

// Returns the process-wide value source.  src: reasoned name
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// Returns the process-wide fallback value.  src: reasoned name
extern "C" void* InteractionUtils_GetPassengerMountKeyword();

// Updates the "checking" flag from the two checks.  src: reasoned name
void RefreshCheckedState(CheckedObject* self)
{
    ValueSource* source = (ValueSource*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    Checker* checker = &self->checker;

    bool checked = checker->vtable->check(checker, source->value, 0);
    if (!checked) {
        void* fallback = InteractionUtils_GetPassengerMountKeyword();
        checked = checker->vtable->check(checker, fallback, 0);
    }

    if (checked) {
        self->flags43c |= 2;
        return;
    }

    self->flags43c &= ~2U;
}
}   // namespace ns_Actor_CalculateMount

// @f4 0x140db6790
namespace ns_Actor_NotifyActorLoaded {
class Object;
struct Type;

class Object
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0x2f8];
	unsigned __int64 u300;
};

struct Type
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type* pSaveLoadGame_2;
void AIProcess_UpdateDetection_Actor_Actor(unsigned __int64, Object*, unsigned __int64);

void Actor_NotifyActorLoaded(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->u300)
	{
	unsigned __int64 r0 = apThis->V140();
	if (r0)
	{
	if (!((unsigned char)(pSaveLoadGame_2->u360 >> 1) & 1))
	{
	AIProcess_UpdateDetection_Actor_Actor(apThis->u300, apThis, auiArg1);
	}
	}
	}
}
}   // namespace ns_Actor_NotifyActorLoaded

// @f4 0x140db67f0
namespace ns_Actor_InitValues {
void TESNPC_InitValues(char*, uint32_t);
void Actor_ClearCachedActorValues(char*, uint32_t);
void Actor_ClearBaseSkillsAndAttributes(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Actor_InitValues(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
    TESNPC_InitValues(value1, 0);
    Actor_ClearCachedActorValues(arg0, 0);
    Actor_ClearBaseSkillsAndAttributes(arg0);
}
}   // namespace ns_Actor_InitValues

// @f4 0x140db6ba0
namespace ns_Actor_SwitchRace {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object3
{
    void* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(Object3*);
};

struct Object6
{
    uint8_t pad0[0xd10];
    Object3* md10;
};

struct Object
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual void vf254();
    virtual void vf255();
    virtual void vf256();
    uint8_t pad8[0xd8];
    Object2* me0;
    uint8_t pade8[0x218];
    Object5* m300;
    uint8_t pad308[0x110];
    Object3* m418;
    uint8_t pad420[0x68];
    unsigned char m488;
};

struct Object2
{
    uint8_t pad0[0x1b0];
    Object4 m1b0;
    Object3* m1b8;
    uint8_t pad1c0[0xa8];
    Object3* m268;
};

struct Object5
{
    void* m0;
};

extern "C"
{
    extern void* pPlayer_2;
    extern void* TESObjectREFR_pPlayerRefr;
    void Actor_UnloadRaceData(Object*);
    void Actor_CastPermanentMagic(Object*, bool, bool);
    void Actor_UpdateMagic(Object*, float);
    void Actor_DispelPermanentMagic(Object*, bool, bool, bool, bool, bool);
    void ActorState_Revert(void*, void*);
    void AIProcess_Set3DUpdateFlag(Object5*, int);
    void Actor_ResetDerivedActorValues(Object*);
    void Actor_InitValues(Object*);
    void Actor_StopInteractingQuick(Object*, bool, bool, bool);
    unsigned char AIProcess_GetKillQueued(void*);
}

void Actor_SwitchRace(Object* apThis, Object3* apRace, bool abTemporary, bool abCastPermanentMagic)
{
    if (apRace != apThis->m418)
    {
        if (apThis->vf192(0) == 0)
        {
            if (!(apThis->m300 != 0 && AIProcess_GetKillQueued(apThis->m300) != 0))
            {
                if (apThis->m418 != 0)
                {
                    Actor_DispelPermanentMagic(apThis, 0, 1, 0, 0, 0);
                }
                Object2* pRaceData = apThis->me0;
                apThis->m488 |= 1;
                if (pRaceData->m1b0.vf7(apRace) != 0)
                {
                    AIProcess_Set3DUpdateFlag(apThis->m300, 0x24);
                    ActorState_Revert((uint8_t*)apThis + 0x128, 0);
                    if (apThis == (Object*)TESObjectREFR_pPlayerRefr)
                    {
                        if (apRace == ((Object6*)pPlayer_2)->md10)
                        {
                            Actor_UnloadRaceData(apThis);
                        }
                    }
                    else if (apRace == pRaceData->m268)
                    {
                        Actor_UnloadRaceData(apThis);
                    }
                    Actor_StopInteractingQuick(apThis, 1, 1, 1);
                    apThis->vf256();
                }
                apThis->m418 = pRaceData->m1b8;
                if (apThis->m418 != 0)
                {
                    Actor_ResetDerivedActorValues(apThis);
                }
                if (abTemporary == 0)
                {
                    Actor_InitValues(apThis);
                }
                if (apThis->m418 != 0 && abCastPermanentMagic != 0)
                {
                    Actor_CastPermanentMagic(apThis, 0, 0);
                }
                Actor_UpdateMagic(apThis, 0.0f);
            }
        }
    }
}
}   // namespace ns_Actor_SwitchRace

// @f4 0x140db6d20
namespace ns_Actor_SetHasChargenSkeleton {
extern "C" void AIProcess_Set3DUpdateFlag(void* self, int32_t id);

extern "C" void Actor_SetHasChargenSkeleton(void* self, uint8_t enable, uint8_t notify)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(base + 0x440);
    uint8_t current = static_cast<uint8_t>((flags >> 5) & 1);
    if (enable == current) {
        return;
    }
    if (enable != 0) {
        flags |= 0x20U;
    } else {
        flags &= 0xFFFFFFDFU;
    }
    *reinterpret_cast<uint32_t*>(base + 0x440) = flags;
    if (notify == 0) {
        return;
    }
    void* target = *reinterpret_cast<void**>(base + 0x300);
    if (target == nullptr) {
        return;
    }
    AIProcess_Set3DUpdateFlag(target, 0x37);
}
}   // namespace ns_Actor_SetHasChargenSkeleton

// @f4 0x140db6d70
namespace ns_Actor_IsAimModifierActive {
// The animation graph interface.  src: modding community (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder {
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
    virtual bool GetGraphVariableBool(uint32_t variable, bool& value);
};

class GraphActor {
public:
    bool Actor_IsAimModifierActive();

    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder graph;
};

// Whether both graph variables 0x1f and 0x20 are set.
bool GraphActor::Actor_IsAimModifierActive() {
    bool first = false;
    bool second = true;
    graph.GetGraphVariableBool(0x1f, first);
    graph.GetGraphVariableBool(0x20, second);
    return first && second;
}
}   // namespace ns_Actor_IsAimModifierActive

// @f4 0x140db71e0
namespace ns_Actor_GetAimVector {
// src: PC_PDB_2019 0x140db71e0
// Actor::GetAimVector: the direction the actor aims in, from the player's look angles, the animation graph's aim
// angles (turned into world space by the actor's orientation), or the actor's own pitch and heading.

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class NiMatrix3
{
public:
    float entry[3][4];
};

// Row vector times matrix.
inline NiPoint3 operator*(const NiPoint3& pt, const NiMatrix3& mat)
{
    NiPoint3 result;
    result.x = pt.x * mat.entry[0][0] + pt.y * mat.entry[1][0] + pt.z * mat.entry[2][0];
    result.y = pt.x * mat.entry[0][1] + pt.y * mat.entry[1][1] + pt.z * mat.entry[2][1];
    result.z = pt.x * mat.entry[0][2] + pt.y * mat.entry[1][2] + pt.z * mat.entry[2][2];
    return result;
}

class CombatUtilities
{
public:
    static NiPoint3& CalculateHeadingVector(float afPitch, float afHeading, NiPoint3& arVector);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual bool GetGraphVariableImplFloat(unsigned int auiVariable, float& arValue) const;
};

enum
{
    AnimationGraphVariable_AimPitch = 0x16,
    AnimationGraphVariable_AimHeading = 0x17
};

class TESObjectREFR
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float GetAimPitch() const;

    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;

    void* formFields[8];                                  // +0x08
    IAnimationGraphManagerHolder animationGraphHolder;    // +0x48
};

class Actor : public TESObjectREFR
{
public:
    float GetLooking() const;
    void GetAimVector(NiPoint3& arAimVector) const;
};

class PlayerControls
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool IsFreeLooking();
};

// The player character, and the object that knows whether the player's view is detached from the aim.
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerControls* pPlayer_2;

void Actor::GetAimVector(NiPoint3& arAimVector) const
{
    float faimLooking = 0.0f;
    float faimHeading = 0.0f;
    if (this == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsFreeLooking())
    {
        faimLooking = 0.0f;
        faimHeading = GetLooking();
    }
    else if (animationGraphHolder.GetGraphVariableImplFloat(AnimationGraphVariable_AimPitch, faimLooking) &&
             animationGraphHolder.GetGraphVariableImplFloat(AnimationGraphVariable_AimHeading, faimHeading))
    {
        faimLooking = -faimLooking;
        faimHeading = -faimHeading;
    }
    else
    {
        CombatUtilities::CalculateHeadingVector(GetAimPitch(), GetLooking(), arAimVector);
        return;
    }

    CombatUtilities::CalculateHeadingVector(faimLooking, faimHeading, arAimVector);
    NiMatrix3 actorOrientation;
    arAimVector = arAimVector * GetOrientation(actorOrientation);
}
}   // namespace ns_Actor_GetAimVector

// @f4 0x140db7530
namespace ns_Actor_GetActualAimHeading {
struct SubObject_140db7530;

struct ResultObject_140db7530
{
    uint8_t unk00[0x70];
    uint8_t unk70[8];
};

struct Object_140db7530
{
    virtual void unk000(); virtual void unk008(); virtual void unk010(); virtual void unk018();
    virtual void unk020(); virtual void unk028(); virtual void unk030(); virtual void unk038();
    virtual void unk040(); virtual void unk048(); virtual void unk050(); virtual void unk058();
    virtual void unk060(); virtual void unk068(); virtual void unk070(); virtual void unk078();
    virtual void unk080(); virtual void unk088(); virtual void unk090(); virtual void unk098();
    virtual void unk0a0(); virtual void unk0a8(); virtual void unk0b0(); virtual void unk0b8();
    virtual void unk0c0(); virtual void unk0c8(); virtual void unk0d0(); virtual void unk0d8();
    virtual void unk0e0(); virtual void unk0e8(); virtual void unk0f0(); virtual void unk0f8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2a0(); virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8();
    virtual void unk2c0(); virtual void unk2c8(); virtual void unk2d0(); virtual void unk2d8();
    virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0(); virtual void unk2f8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8();
    virtual void unk3e0(); virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void unk460(); virtual void unk468(); virtual void unk470(); virtual void unk478();
    virtual void unk480(); virtual void unk488(); virtual void unk490(); virtual void unk498();
    virtual void unk4a0(); virtual void unk4a8(); virtual void unk4b0(); virtual void unk4b8();
    virtual void unk4c0(); virtual void unk4c8(); virtual void unk4d0(); virtual void unk4d8();
    virtual void unk4e0(); virtual void unk4e8(); virtual void unk4f0(); virtual void unk4f8();
    virtual void unk500(); virtual void unk508();
    virtual void* unk510();

    uint8_t unk08[0x2f8];
    SubObject_140db7530* subObject;
};

void Actor_GetRangedWeaponEquipIndex(Object_140db7530* object, uint32_t* index);
ResultObject_140db7530* AIProcess_GetWeaponBone(SubObject_140db7530* sub, Object_140db7530* object, void* context, uint32_t index);
void NiMatrix3_ToEulerAnglesZXY(void* target, float* out, float* inOutA, float* inOutB);
float Actor_GetAimHeading(Object_140db7530* object);

float Actor_GetActualAimHeading(Object_140db7530* object)
{
    float out48 = 0.0f;
    float out40 = 0.0f;
    uint32_t index;

    Actor_GetRangedWeaponEquipIndex(object, &index);
    if (index == UINT32_MAX)
        goto fail;

    SubObject_140db7530* sub = object->subObject;
    void* context = object->unk510();
    ResultObject_140db7530* result = AIProcess_GetWeaponBone(sub, object, context, index);
    if (!result)
        goto fail;

    NiMatrix3_ToEulerAnglesZXY(&result->unk70, &out48, &out40, &out40);
    return out48;

fail:
    return Actor_GetAimHeading(object);
}
}   // namespace ns_Actor_GetActualAimHeading

// @f4 0x140db75d0
namespace ns_Actor_GetActualAimLooking {
// src: PDB 1.10.155
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount {};
class Actor;
struct AIProcess;
class BGSEquipIndex;
class NiNode;

template <class T, class U>
class BSTSmartPointer
{
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float&, float&, float&) const;
};

class NiNode
{
public:
    char pad[0x70];
    NiMatrix3 rotation;
};

class BGSEquipIndex
{
public:
    int m_index;
    BGSEquipIndex() : m_index(0) {}
};

class Actor
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* GetBiped() const;

    char pad[0x300 - 8];
    AIProcess* m_aiProcess;

    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    float GetAimLooking() const;
    float GetActualAimLooking() const;
};

struct AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor&, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>&, BGSEquipIndex);
};

float Actor::GetActualAimLooking() const
{
    float angle1 = 0.0f;
    float angle0 = 0.0f;
    BGSEquipIndex equipIndex = GetRangedWeaponEquipIndex();
    if (equipIndex.m_index != -1)
    {
        AIProcess* aiProcess = m_aiProcess;
        BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* biped = GetBiped();
        NiNode* bone = aiProcess->GetWeaponBone(*this, *biped, equipIndex);
        if (bone)
        {
            bone->rotation.ToEulerAnglesZXY(angle0, angle1, angle0);
            return angle1;
        }
    }
    return GetAimLooking();
}
}   // namespace ns_Actor_GetActualAimLooking

// @f4 0x140db7670
namespace ns_Actor_SetMaximumAimHeadingAngles {
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
};

extern char FixedStrings_strAimHeadingMaxLeft[];
extern char FixedStrings_strAimHeadingMaxRight[];
void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_float(void*, void*, float);

void Actor_SetMaximumAimHeadingAngles(Object* apThis, float afArg1, float afArg2)
{
	IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_float(&apThis->k48, FixedStrings_strAimHeadingMaxLeft, afArg1);
	IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_float(&apThis->k48, FixedStrings_strAimHeadingMaxRight, afArg2);
}
}   // namespace ns_Actor_SetMaximumAimHeadingAngles

// @f4 0x140db76c0
namespace ns_Actor_GetMaximumAimHeadingAngles {
// Degrees to radians.
extern const float DEG_TO_RAD_Actor;

// Graph variable indices the head tracking code reads.
enum
{
	GRAPH_VAR_HEADING_MAX_LEFT = 0x1D,
	GRAPH_VAR_HEADING_MAX_RIGHT = 0x1E,
	GRAPH_VAR_IS_WANTING_LEFT = 0x1F,
	GRAPH_VAR_IS_WANTING_RIGHT = 0x20
};

// The animation graph holder an object reference embeds: only the graph
// variable accessors this function can reach are declared, in the order the
// interface declares them.
class IAnimationGraphManagerHolder
{
public:
	virtual ~IAnimationGraphManagerHolder();
	virtual bool NotifyAnimationGraphImpl(const void* apEventName);
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl(const bool abState);
	virtual bool GetAnimationGraphManagerImpl(void* apAnimGraphManager) const;
	virtual bool SetAnimationGraphManagerImpl(const void* apAnimGraphManager);
	virtual bool PopulateGraphNodesToTarget(void* apNodesToAnimate) const;
	virtual bool ConstructAnimationGraph(void* apAnimGraph);
	virtual bool InitializeAnimationGraphVariables(const void* apAnimGraph) const;
	virtual bool SetupAnimEventSinks(const void* apAnimGraph);
	virtual void DoFailedToLoadGraph() const;
	virtual bool CreateAnimationChannels(void* apChannels);
	virtual void PostCreateAnimationGraphManager(void* apAnimGraphManager);
	virtual void PostChangeAnimationManager(const void* apNewAnimGraphManager, const void* apOldAnimGraphManager);
	virtual bool ShouldUpdateAnimation();
	virtual unsigned int GetGraphVariableCacheSize() const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, int& aiValue) const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, bool& abValue) const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, float& arfValue) const;
};

class TESObjectREFR
{
private:
	char m_pad008[0x48 - 0x08];

public:
	virtual ~TESObjectREFR();

	IAnimationGraphManagerHolder unk048;
};

class Actor : public TESObjectREFR
{
public:
	// Reads the largest left and right aim heading angles the animation graph
	// allows, converted from degrees to radians.
	// src: PC_PDB_2019 0x140db76c0
	bool GetMaximumAimHeadingAngles(float& arfHeadingMaxLeft, float& arfHeadingMaxRight) const;
};

bool Actor::GetMaximumAimHeadingAngles(float& arfHeadingMaxLeft, float& arfHeadingMaxRight) const
{
	bool bWantsLeft = false;
	bool bWantsRight = true;

	unk048.GetGraphVariableImpl(GRAPH_VAR_IS_WANTING_LEFT, bWantsLeft);
	unk048.GetGraphVariableImpl(GRAPH_VAR_IS_WANTING_RIGHT, bWantsRight);

	bool bResult = false;
	if (bWantsLeft && bWantsRight
		&& unk048.GetGraphVariableImpl(GRAPH_VAR_HEADING_MAX_LEFT, arfHeadingMaxLeft)
		&& unk048.GetGraphVariableImpl(GRAPH_VAR_HEADING_MAX_RIGHT, arfHeadingMaxRight))
	{
		const float fDegreesToRadians = DEG_TO_RAD_Actor;
		arfHeadingMaxLeft *= fDegreesToRadians;
		arfHeadingMaxRight *= fDegreesToRadians;
		bResult = true;
	}
	else
	{
		arfHeadingMaxRight = 0.0f;
		arfHeadingMaxLeft = 0.0f;
	}

	return bResult;
}
}   // namespace ns_Actor_GetMaximumAimHeadingAngles

// @f4 0x140db77a0
namespace ns_Actor_GetMaximumAimLookingAngles {
// src: PC_PDB_2019 0x140db77a0 (Game/AI/Actor.cpp)
// Actor::GetMaximumAimLookingAngles: when the animation graph allows aim looking, reads the maximum down/up looking
// angles (degrees) from the graph and converts them to radians; otherwise zeroes both and returns false.

extern const float DEG_1_Actor;          // DEG_1 (one degree in radians)
extern BSFixedString FixedStrings_strAimLookingMaxDown;        // graph variable: maximum looking angle down
extern BSFixedString FixedStrings_strAimLookingMaxUp;        // graph variable: maximum looking angle up

// src: PC_PDB_2019 (BSHandleRefObject: NiRefObject with the handle count in the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    volatile long m_uiRefCount;  // 08
};

// src: RTTI (BSTEventSink<Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent;

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slots 17 and 19 read cached bool / named float graph variables)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(uint32_t auiIndex, bool& arbValue) const;          // 17
    virtual void Unk18();
    virtual bool GetGraphVariableFloat(const BSFixedString& arName, float& arfValue) const;   // 19
};

// src: PC_PDB_2019 (TESObjectREFR, the bases up to the animation graph holder at +0x48)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool GetMaximumAimLookingAngles(float& arfLookingMaxDown, float& arfLookingMaxUp) const;
};

// src: PC_PDB_2019 0x140db77a0
bool Actor::GetMaximumAimLookingAngles(float& arfLookingMaxDown, float& arfLookingMaxUp) const
{
    bool bAimLookingAllowed = false;
    bool bAimLookingActive = true;
    GetGraphVariableCacheBool(31, bAimLookingAllowed);
    GetGraphVariableCacheBool(32, bAimLookingActive);
    bool bResult = false;
    if (bAimLookingAllowed && bAimLookingActive
        && GetGraphVariableFloat(FixedStrings_strAimLookingMaxDown, arfLookingMaxDown)
        && GetGraphVariableFloat(FixedStrings_strAimLookingMaxUp, arfLookingMaxUp))
    {
        const float fDegToRad = DEG_1_Actor;
        arfLookingMaxDown *= fDegToRad;
        arfLookingMaxUp *= fDegToRad;
        bResult = true;
    }
    else
    {
        arfLookingMaxDown = arfLookingMaxUp = 0.0f;
    }
    return bResult;
}
}   // namespace ns_Actor_GetMaximumAimLookingAngles

// @f4 0x140db7880
namespace ns_Actor_GetMaximumAimAngles {
class BSFixedString;
extern const BSFixedString FixedStrings_strAimLookingMaxDown;  // AimPitchMaxDown
extern const BSFixedString FixedStrings_strAimLookingMaxUp;  // AimPitchMaxUp
extern const float DEG_TO_RAD_Actor;  // Degrees to radians

class IAnimationGraphManagerHolder {
public:
    enum CachedVariable : unsigned {
        kAimYawMaxLeft = 0x1D,
        kAimYawMaxRight,
        kAimActive,
        kAimLimitsEnabled
    };

    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual bool GetGraphVariable(CachedVariable variable, int& value) const;
    virtual bool GetGraphVariable(CachedVariable variable, bool& value) const;
    virtual bool GetGraphVariable(CachedVariable variable, float& value) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& variable, float& value) const;
};

class TESObjectREFRPrimaryBases {
protected:
    uint8_t layout[0x40];
public:
    virtual ~TESObjectREFRPrimaryBases();
};

class TESObjectREFR : public TESObjectREFRPrimaryBases, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
public:
    bool GetMaximumAimAngles(float& yawLeft, float& yawRight, float& pitchDown, float& pitchUp) const;
};

// src: PC_PDB_2019 0x140db7880
bool Actor::GetMaximumAimAngles(float& yawLeft, float& yawRight, float& pitchDown, float& pitchUp) const {
    bool aimActive = false;
    bool limitsEnabled = true;
    GetGraphVariable(kAimActive, aimActive);
    GetGraphVariable(kAimLimitsEnabled, limitsEnabled);
    bool valid = false;
    if (aimActive && limitsEnabled && GetGraphVariable(kAimYawMaxLeft, yawLeft) &&
        GetGraphVariable(kAimYawMaxRight, yawRight) && GetGraphVariableImpl(FixedStrings_strAimLookingMaxDown, pitchDown) &&
        GetGraphVariableImpl(FixedStrings_strAimLookingMaxUp, pitchUp)) {
        const float degreesToRadians = DEG_TO_RAD_Actor;
        yawLeft = degreesToRadians * yawLeft;
        yawRight = degreesToRadians * yawRight;
        pitchDown = degreesToRadians * pitchDown;
        pitchUp = degreesToRadians * pitchUp;
        valid = true;
    } else {
        yawLeft = yawRight = pitchDown = pitchUp = 0.0f;
    }
    return valid;
}
}   // namespace ns_Actor_GetMaximumAimAngles

// @f4 0x140db79c0
namespace ns_Actor_GetFreezeGraphLocomotionChannel {
extern "C" {
    bool AIProcess_GetFreezeGraphLocomotionChannel(void* param_rcx);
}

bool Actor_GetFreezeGraphLocomotionChannel(void* param_rcx)
{

    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (AIProcess_GetFreezeGraphLocomotionChannel(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_GetFreezeGraphLocomotionChannel

// @f4 0x140db79f0
namespace ns_Actor_FreezeGraphLocomotionChannel {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void AIProcess_FreezeGraphLocomotionChannel(Part* part);

// Passes the part on when there is one.
void Actor_FreezeGraphLocomotionChannel(Owner* owner)
{
    if (owner->part)
        AIProcess_FreezeGraphLocomotionChannel(owner->part);
}
}   // namespace ns_Actor_FreezeGraphLocomotionChannel

// @f4 0x140db7a10
namespace ns_Actor_GetFreezeGraphLocomotionEvents {
extern "C" {
    bool AIProcess_GetFreezeGraphLocomotionEvents(void* param_rcx);
}

bool Actor_GetFreezeGraphLocomotionEvents(void* param_rcx)
{

    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (AIProcess_GetFreezeGraphLocomotionEvents(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Actor_GetFreezeGraphLocomotionEvents

// @f4 0x140db7a60
namespace ns_Actor_ResetTweenerReferenceFrame {
extern "C" void* IMovementSetTweener_TypeString;

struct VTable_140db7a60 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void Actor_ResetTweenerReferenceFrame(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x318);
    if (obj == nullptr) {
        return;
    }
    VTable_140db7a60* vt = *reinterpret_cast<VTable_140db7a60**>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vt->unk18)(obj, &IMovementSetTweener_TypeString);
    if (result == nullptr) {
        return;
    }
    VTable_140db7a60* rvt = *reinterpret_cast<VTable_140db7a60**>(result);
    reinterpret_cast<void (*)(void*)>(rvt->unk10)(result);
}
}   // namespace ns_Actor_ResetTweenerReferenceFrame

// @f4 0x140db7aa0
namespace ns_Actor_InitTweeningCorrection {
// src: PC_PDB_2019 0x140db7aa0

struct RefObj {
    virtual ~RefObj() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Release() {}
};

struct MovementControllerNPC {
    virtual ~MovementControllerNPC() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual RefObj* QueryTarget(const void* typeId);
    long refCount;
};

extern char IMovementSetTweener_TypeString;

template <class T>
struct SmartPtr {
    T* ptr;
    SmartPtr(const SmartPtr& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr) _InterlockedIncrement(&rhs.ptr->refCount);
    }
};

class Actor {
public:
    char pad_0000[0x318];
    SmartPtr<MovementControllerNPC> spMovementController;
    void InitTweeningCorrection();
};

void Actor::InitTweeningCorrection() {
    SmartPtr<MovementControllerNPC> controller(spMovementController);
    if (controller.ptr) {
        RefObj* r = controller.ptr->QueryTarget(&IMovementSetTweener_TypeString);
        if (r) r->Release();
        if (_InterlockedDecrement(&controller.ptr->refCount) == 0) delete controller.ptr;
    }
}
}   // namespace ns_Actor_InitTweeningCorrection

// @f4 0x140db7b00
namespace ns_Actor_IsTweenerActive {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x318];
    Object2* m318;
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3(void*);
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual uint8_t vf5();
};

extern unsigned char IMovementQueryTweener_TypeString[];

uint8_t Actor_IsTweenerActive(Object* apArg1)
{
    uint8_t value8 = 0;
    if (apArg1->m318 != 0)
    {
        Object2* value = apArg1->m318;
        _InterlockedIncrement((long*)&value->m8);
        if (value != 0)
        {
            Object3* result = value->vf3(IMovementQueryTweener_TypeString);
            if (result != 0)
            {
                value8 = result->vf5();
            }
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace ns_Actor_IsTweenerActive

// @f4 0x140db7b70
namespace ns_Actor_GetTweenerTimeRemaining {
struct Object2;
struct Object3;

struct Actor
{
    uint8_t pad318[0x318];
    Object2* spMovementController; // +0x318
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3(void*);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual float vf6();
};

extern unsigned char IMovementQueryTweener_TypeString[];

float Actor_GetTweenerTimeRemaining(Actor* apActor)
{
    float result = 0.0f;
    if (apActor->spMovementController != 0)
    {
        Object2* value = apActor->spMovementController;
        _InterlockedIncrement((long*)&value->m8);
        if (value != 0)
        {
            Object3* obj3 = value->vf3(IMovementQueryTweener_TypeString);
            if (obj3 != 0)
            {
                result = obj3->vf6();
            }
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->vf0(1);
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetTweenerTimeRemaining

// @f4 0x140db7d90
namespace ns_Actor_ReDressIfNeeded {
extern "C" void AIProcess_Set3DUpdateFlag(void* object, uint32_t mode);

// The settings object hung off +0x300.
// src: reasoned name
struct DoorSettings {
    char pad0[0xdf];
    uint8_t level;  // +0xdf
};

// The owner of the settings object.
// src: reasoned name
struct DoorOwner {
    char pad0[0x300];
    DoorSettings* settings;  // +0x300
};

// Chooses the door mode when the settings allow it.
// src: reasoned name
void SetDoorMode(DoorOwner* self, bool open)
{
    DoorSettings* settings = self->settings;
    if (settings != NULL && settings->level <= 1) {
        uint32_t mode = open ? 0x241 : 0x41;
        AIProcess_Set3DUpdateFlag(settings, mode);
    }
}
}   // namespace ns_Actor_ReDressIfNeeded

// @f4 0x140db7fa0
namespace ns_Actor_ComputeCurrentMovementType {
char* Actor_GetMovementType();
uint8_t TESRace_GetMovementTypeDataForMovementType(char*, char*, char*);
void Actor_ModifyMovementTypeBasedOnCurrentState(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_ComputeCurrentMovementType(char* arg0, char* arg1)
{
    char* result1 = Actor_GetMovementType();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x418));
        if (value2 != 0) {
            uint8_t result3 = TESRace_GetMovementTypeDataForMovementType(value2, result1, arg1);
            if (result3 != 0) {
                Actor_ModifyMovementTypeBasedOnCurrentState(arg0, arg1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_Actor_ComputeCurrentMovementType

// @f4 0x140db8000
namespace ns_Actor_ComputeCurrentMaxSpeeds {
extern float real_3dcccccd;

struct BSFixedString {
    void* data;
};

struct Params {
    BSFixedString text;
    uint8_t data[0x70];
    float minValue;
    float maxValue;
};

struct Self {
    uint8_t unk000[0x418];
    void* source;
};

void BSFixedString_ctor_void(BSFixedString* text);
void* Actor_GetMovementType(Self* self);
bool TESRace_GetMovementTypeDataForMovementType(void* source, void* ptr, Params* params);
void Actor_ModifyMovementTypeBasedOnCurrentState(Self* self, Params* params);
void BSFixedString_dtor(BSFixedString* text);
void memcpy_2(void* dst, const void* src, unsigned long long n);

// src: PC_PDB_2019 0x140db8000
bool Actor_ComputeCurrentMaxSpeeds(Self* self, void* out)
{
    Params params;
    BSFixedString_ctor_void(&params.text);
    uint32_t* words = (uint32_t*)params.data;
    for (int i = 0; i < 0x1c; ++i)
        words[i] = 0;
    params.minValue = 0.0f;
    params.maxValue = real_3dcccccd;

    bool result;
    void* ptr = Actor_GetMovementType(self);
    if (ptr != 0 && self->source != 0 && TESRace_GetMovementTypeDataForMovementType(self->source, ptr, &params)) {
        Actor_ModifyMovementTypeBasedOnCurrentState(self, &params);
        result = true;
        memcpy_2(out, params.data, 0x70);
    } else {
        result = false;
    }
    BSFixedString_dtor(&params.text);
    return result;
}
}   // namespace ns_Actor_ComputeCurrentMaxSpeeds

// @f4 0x140db8230
namespace ns_Actor_SetFlyState {
// Sets the 3-bit state kept in bits 14-16 of the flags at +0x130 and runs the
// enter/leave side effects for the change.

struct StateNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t flags;              // +0x10
};

struct StateRace
{
    uint64_t unk00[59];
    uint32_t flags;              // +0x1d8
};

struct StatePoint
{
    float x;
    float y;
    float z;
};

struct StateSource
{
    virtual void Unk00();
    virtual bool Contains(void* key, uint32_t mode);
};

struct StateTarget
{
    uint64_t unk00[102];
    uint32_t unk330;
    float    value;              // +0x334
};

struct StateBase
{
    virtual void Unk00();
    uint32_t lowFlags : 14;      // +0x08
    uint32_t state : 3;
    uint32_t highFlags : 15;
    uint32_t unk0c;

    uint32_t GetState() const { return state; }
    void SetState(uint32_t value) { state = value; }
    bool IsActive() const
    {
        uint32_t s = GetState();
        return s != 0 && s != 5;
    }
};

class StateFront
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33();
    virtual bool CanRevive();    // +0x110

    uint64_t    unk08[9];
    StateSource source;          // +0x50
    uint64_t    unk58[12];
    StateNode*  node;            // +0xb8
    uint64_t    unkc0;
    float       height;          // +0xc8
    uint32_t    unkcc;
    uint64_t    unkd0[11];
};

class StateActor : public StateFront, public StateBase
{
public:
    bool Actor_SetFlyState(uint32_t state);

    uint64_t    unk138[57];
    void*       process;         // +0x300
    uint64_t    unk308[34];
    StateRace*  race;            // +0x418
};

void  Actor_SetFlying(StateActor* actor, bool active);
void* TESObjectREFR_GetWorldSpace(StateActor* actor);
void  TESWorldSpace_RemoveFromSky(void* owner, StateActor* actor);
void  TESWorldSpace_AddToSky(void* owner, StateActor* actor);
void  TESObjectREFR_ForEachInteraction_lambda_b23d0e6b(StateActor* actor, void** owner);
void  TESObjectREFR_ForEachInteraction_lambda_f2f103e8(StateActor* actor, void** owner);
StateTarget* AIProcess_GetCharController(void* process);
void  TESObjectREFR_SetAngleOnReference(StateActor* actor, StatePoint* point);
void  Actor_StartDeferredKill(StateActor* actor, bool flag);
void  Actor_EndDeferredKill(StateActor* actor, bool flag);
void* InteractionUtils_GetCutNavmeshWhenLandedKeyword();
void  NavMeshObstacleManager_AddObstacleForReference(void* manager, StateActor* actor);
void  NavMeshObstacleManager_RemoveObstacleForReference(void* manager, StateActor* actor);
void  TESForm_SetObstacle(StateActor* actor, bool flag);
extern void* BSTSingletonSDMBase_pinstanceS_41;

bool StateActor::Actor_SetFlyState(uint32_t newState)
{
    uint32_t old = GetState();
    if (newState != old) {
        SetState(newState);
        Actor_SetFlying(this, IsActive());

        void* owner = TESObjectREFR_GetWorldSpace(this);
        if (owner) {
            StateNode* n = node;
            bool marked = n ? (bool)((n->flags >> 13) & 1) : false;
            if (state == 0) {
                if (marked) {
                    TESWorldSpace_RemoveFromSky(owner, this);
                    TESObjectREFR_ForEachInteraction_lambda_b23d0e6b(this, &owner);
                }
            } else if (!marked) {
                TESWorldSpace_AddToSky(owner, this);
                TESObjectREFR_ForEachInteraction_lambda_f2f103e8(this, &owner);
            }
        }

        if (state == 1 && process) {
            StateTarget* target = AIProcess_GetCharController(process);
            if (target) {
                StatePoint point;
                point.x = target->value;
                point.y = 0.0f;
                point.z = height;
                TESObjectREFR_SetAngleOnReference(this, &point);
            }
        }

        if (race && (bool)((race->flags >> 13) & 1)) {
            bool wasSet = old != 0;
            bool isSet = newState != 0;
            if (isSet && !wasSet)
                Actor_StartDeferredKill(this, false);
            else if (!isSet && wasSet && old != 4)
                Actor_EndDeferredKill(this, false);
        }

        if (newState == 0 && source.Contains(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)) {
            NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_41, this);
            TESForm_SetObstacle(this, true);
        } else if (old == 0 && source.Contains(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0) && CanRevive()) {
            NavMeshObstacleManager_RemoveObstacleForReference(BSTSingletonSDMBase_pinstanceS_41, this);
            TESForm_SetObstacle(this, false);
        }
    }
    return true;
}
}   // namespace ns_Actor_SetFlyState

// @f4 0x140db8440
namespace ns_Actor_SetWantSprinting {
extern "C" {
    extern uint8_t FixedStrings_strWantSprint;
    extern void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(void* rcx, void* rdx, uint32_t r8, uint64_t r9);
}

extern "C" void Actor_SetWantSprinting(void* rcx, uint8_t rdx_in, uint32_t r8_in, uint64_t r9_in) {
    uint32_t r8_val = static_cast<uint32_t>(rdx_in);
    void* rdx_target = (void*)&FixedStrings_strWantSprint;
    void* rcx_target = (void*)((uint8_t*)rcx + 0x48);

    IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(rcx_target, rdx_target, r8_val, r9_in);
}
}   // namespace ns_Actor_SetWantSprinting

// @f4 0x140db8460
namespace ns_Actor_GetWantSprinting {
class SubObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(int count, int* result);
};

struct MainObject
{
    uint8_t unknown000[0x48];
    SubObject unknown048;
};

bool Actor_GetWantSprinting(MainObject* object)
{
    int result = 0;
    object->unknown048.unknown090(14, &result);
    return result > 0;
}
}   // namespace ns_Actor_GetWantSprinting

// @f4 0x140db84a0
namespace ns_Actor_SetWantCasting {
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();
    uint64_t data;
};

extern BSFixedString strbWantCastLeft;
extern BSFixedString strbWantCastRight;
extern BSFixedString strbWantCastVoice;
extern uint32_t S37_Actor;
extern "C" void atexit_Actor_SetWantCasting_strbWantCastLeft();
extern "C" void atexit_Actor_SetWantCasting_strbWantCastRight();
extern "C" void atexit_Actor_SetWantCasting_strbWantCastVoice();
extern "C" int atexit(void (*func)()) throw();
extern void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(void* target, BSFixedString* name, unsigned int value) throw();

class Actor
{
public:
    bool SetWantCasting(unsigned int aeHand, bool abTF) throw();
    uint8_t state[0x48];
};

// src: PC_PDB_2019 0x140db84a0
bool Actor::SetWantCasting(unsigned int aeHand, bool abTF) throw()
{
    unsigned int hand = 1u << aeHand;
    hand &= 7u;
    if (hand <= 0)
        return true;

    uint32_t flags = S37_Actor;
    if ((flags & 1u) == 0)
    {
        S37_Actor = flags | 1u;
        new (&strbWantCastLeft) BSFixedString("bWantCastLeft");
        atexit(atexit_Actor_SetWantCasting_strbWantCastLeft);
        flags = S37_Actor;
    }
    if ((flags & 2u) == 0)
    {
        S37_Actor = flags | 2u;
        new (&strbWantCastRight) BSFixedString("bWantCastRight");
        atexit(atexit_Actor_SetWantCasting_strbWantCastRight);
        flags = S37_Actor;
    }
    if ((flags & 4u) == 0)
    {
        S37_Actor = flags | 4u;
        new (&strbWantCastVoice) BSFixedString("bWantCastVoice");
        atexit(atexit_Actor_SetWantCasting_strbWantCastVoice);
    }

    void* base = (uint8_t*)this + 0x48;
    unsigned int value = (unsigned int)abTF;
    if (hand == 1)
        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(base, &strbWantCastLeft, value);
    else if (hand == 2)
        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(base, &strbWantCastRight, value);
    else
        IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_bool(base, &strbWantCastVoice, value);
    return true;
}
}   // namespace ns_Actor_SetWantCasting

// @f4 0x140db86a0
namespace ns_Actor_GetBlocking {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0xC and
// returns the bool it writes back, false if it writes nothing).
bool Actor_GetBlocking(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0xC, &result);
    return result;
}
}   // namespace ns_Actor_GetBlocking

// @f4 0x140db86e0
namespace ns_Actor_GetMoving {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class BSFixedString;
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

class MovementControllerAI : public IMovementControllerRegisterInterface {};
class MovementControllerNPC : public MovementControllerAI {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer
{
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};

class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual float GetTranslationSpeed() const = 0;
};

// The static initializer constructs this key from "IMovementQueryDeltas".
extern "C" BSFixedString IMovementQueryDeltas_TypeString;

class Actor
{
public:
    bool GetMoving() const;
private:
    const IMovementQueryDeltas* MovementDeltas() const
    {
        typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ControllerPtr;
        MovementControllerNPC* controller = FieldAt<ControllerPtr>(this, 0x318).get();
        return controller ? static_cast<IMovementQueryDeltas*>(controller->GetInterface(IMovementQueryDeltas_TypeString)) : 0;
    }
};

// src: PC_PDB_2019 0x140db86e0
bool Actor::GetMoving() const
{
    bool moving = false;
    const IMovementQueryDeltas* deltas = MovementDeltas();
    if (deltas)
        moving = deltas->GetTranslationSpeed() >= 5.0f;
    return moving;
}
}   // namespace ns_Actor_GetMoving

// @f4 0x140db8730
namespace ns_Actor_GetTurning {
struct StandInAnimDriver {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual void* GetDriver(const void* key);   // vtable +0x18
};
struct StandInMovement {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual struct StandInTurnState* GetState();   // vtable +0x18
};
struct StandInTurnState { char pad[8]; float turn; };
struct StandInActorHolder {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual StandInMovement* GetMovement(const void* key);   // vtable +0x18
};
struct StandInActor { char pad[0x318]; StandInActorHolder* pHolder; };

extern char IMovementQueryDeltas_TypeString;
extern float fSmallAngleSpeedS_Actor;

// src: PC_PDB_2019 0x140db8730
bool Actor_GetTurning(const StandInActor* self) {
    bool result = false;
    StandInActorHolder* holder = self->pHolder;
    if (holder) {
        StandInMovement* m = holder->GetMovement(&IMovementQueryDeltas_TypeString);
        if (m) {
            float t = m->GetState()->turn;
            float a = (t < 0.0f) ? -t : t;
            result = a >= fSmallAngleSpeedS_Actor;
        }
    }
    return result;
}
}   // namespace ns_Actor_GetTurning

// @f4 0x140db8790
namespace ns_Actor_GetHadTimeToFindPathErrors {
extern "C" void* IMovementQueryStaticAvoider_TypeString;

struct Cls {
    uint8_t unk00[0x318];
    void* ptr318;
};

extern "C" bool Actor_GetHadTimeToFindPathErrors(Cls* self)
{
    void* p = self->ptr318;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn0)(void*, void*);
        void* r = reinterpret_cast<Fn0>(vt[3])(p, &IMovementQueryStaticAvoider_TypeString);
        if (r != nullptr) {
            void** vt2 = *reinterpret_cast<void***>(r);
            typedef bool (__fastcall *Fn1)(void*);
            if (reinterpret_cast<Fn1>(vt2[3])(r)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_GetHadTimeToFindPathErrors

// @f4 0x140db87e0
namespace ns_Actor_GetGraphSprinting {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0xB and
// returns the bool it writes back, false if it writes nothing).
bool Actor_GetGraphSprinting(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0xB, &result);
    return result;
}
}   // namespace ns_Actor_GetGraphSprinting

// @f4 0x140db8820
namespace ns_Actor_GetDesiredSpeed {
uint8_t Actor_IsOnMount();
float AIProcess_GetDesiredSpeed(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float Actor_GetDesiredSpeed(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        uint8_t result2 = Actor_IsOnMount();
        if (result2 == 0) {
            char* value3 = *reinterpret_cast<char**>((arg0 + 0x300));
            return AIProcess_GetDesiredSpeed(value3);
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetDesiredSpeed

// @f4 0x140db8860
namespace ns_Actor_GetDirection {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetDirection(void)  // src: modding community (Buffout 4 PDB)
    float GetDirection();
};

// src: RTTI
class Actor {
public:
    float GetDirection();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetDirection()
{
    if (aIProcess) {
        return aIProcess->GetDirection();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetDirection

// @f4 0x140db8880
namespace ns_Actor_GetPitch {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetPitch (reasoned: same member as its siblings)  // src: modding community (Buffout 4 PDB)
    float GetPitch();
};

// src: RTTI
class Actor {
public:
    float GetPitch();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetPitch()
{
    if (aIProcess) {
        return aIProcess->GetPitch();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetPitch

// @f4 0x140db88a0
namespace ns_Actor_GetRoll {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetRoll(void)  // src: modding community (Buffout 4 PDB)
    float GetRoll();
};

// src: RTTI
class Actor {
public:
    float GetRoll();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetRoll()
{
    if (aIProcess) {
        return aIProcess->GetRoll();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetRoll

// @f4 0x140db88c0
namespace ns_Actor_GetPitchSpeed {
// class key unknown (no RTTI)
class AIProcess {
public:
    // AIProcess::GetPitchRotationSpeed(void)  // src: modding community (Buffout 4 PDB)
    float GetPitchRotationSpeed();
};

// src: RTTI
class Actor {
public:
    float GetPitchSpeed();

    uint8_t pad000[0x300];
    AIProcess* aIProcess;
};

// Forwards to the aIProcess when there is one.  src: modding community (Buffout 4 PDB)
float Actor::GetPitchSpeed()
{
    if (aIProcess) {
        return aIProcess->GetPitchRotationSpeed();
    }
    return 0.0f;
}
}   // namespace ns_Actor_GetPitchSpeed

// @f4 0x140db88e0
namespace ns_Actor_GetLookAt {
struct Part;
bool AIProcess_GetLookAt(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool Actor_GetLookAt();
};

// Hands the part on when there is one.
bool Owner::Actor_GetLookAt()
{
    if (part)
        return AIProcess_GetLookAt(part);
    return false;
}
}   // namespace ns_Actor_GetLookAt

// @f4 0x140db8900
namespace ns_Actor_GetLookAtLocation {
struct Actor_GetLookAtLocation_Process;
void* AIProcess_GetLookAtLocation(Actor_GetLookAtLocation_Process* process);

extern uint8_t NiPoint3_ZERO_2[]; // the default

// Reasoned: AIProcess_GetLookAtLocation of the actor's process (0x300), or the default without one.
struct Actor_GetLookAtLocation_Actor
{
    void* Actor_GetLookAtLocation() const;

    uint8_t           unk000[0x300];
    Actor_GetLookAtLocation_Process* process; // 0x300
};

void* Actor_GetLookAtLocation_Actor::Actor_GetLookAtLocation() const
{
    if (process)
        return AIProcess_GetLookAtLocation(process);
    return NiPoint3_ZERO_2;
}
}   // namespace ns_Actor_GetLookAtLocation

// @f4 0x140db8920
namespace ns_Actor_GetProcessLevel {
extern "C" uint32_t Actor_GetProcessLevel(void* rcx)
{
    uint64_t* ptr_ptr = (uint64_t*)((uint8_t*)rcx + 0x300);
    uint64_t rax = *ptr_ptr;

    if (rax != 0)
    {
        uint8_t* target = (uint8_t*)rax + 0xdf;
        return (uint32_t)*target;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace ns_Actor_GetProcessLevel

// @f4 0x140db8da0
namespace ns_Actor_ClearTweenerData {
extern "C" void* IMovementSetTweener_TypeString;

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void Actor_ClearTweenerData(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x318);
    if (obj == nullptr) {
        return;
    }
    VTable* vt = *reinterpret_cast<VTable**>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vt->unk18)(obj, &IMovementSetTweener_TypeString);
    if (result == nullptr) {
        return;
    }
    VTable* rvt = *reinterpret_cast<VTable**>(result);
    reinterpret_cast<void (*)(void*)>(rvt->unk10)(result);
}
}   // namespace ns_Actor_ClearTweenerData

// @f4 0x140db8de0
namespace ns_Actor_IsMirrored {
// src: reasoned name (asks the object embedded at offset 0x48, through its virtual slot 17, for item 0x22 and
// returns the bool it writes back, false if it writes nothing).
bool Actor_IsMirrored(void* object)
{
    void* member = static_cast<char*>(object) + 0x48;
    bool result = 0;
    typedef void (*Fn)(void*, uint32_t, bool*);
    (*reinterpret_cast<Fn**>(member))[17](member, 0x22, &result);
    return result;
}
}   // namespace ns_Actor_IsMirrored

// @f4 0x140db8e20
namespace ns_Actor_SetStance {
struct Object;

struct Object
{
	char pad00[0x134];
	unsigned int u134;
};

void Actor_SetStance(Object* apThis, unsigned int auiArg1)
{
	apThis->u134 = apThis->u134 & 0xffffc7ff;
	apThis->u134 = apThis->u134 | (((unsigned int)auiArg1 & 7) << 0xb);
}
}   // namespace ns_Actor_SetStance

// @f4 0x140db8e40
namespace ns_Actor_GetFullStance {
// Actor::GetFullStance: the actor's stance with its modifier (sighted or not) and, while the actor is in cover, whether
// the stance is mirrored, which the animation graph's boolean variable 0x22 answers.
// src: PC_PDB_2019 0x140db8e40

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
};

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE_MODIFIER
{
    STANCE_MODIFIER_NONE = 0,
    STANCE_MODIFIER_SIGHTED = 1,
    STANCE_MODIFIER_COUNT = 2
};

// src: PDB 1.10.155 (enumerators)
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

// src: PDB 1.10.155 (members, the constructor and its parameters)
class ActorStance
{
public:
    ActorStance(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier, bool abMirrored)
        : ucStance(static_cast<unsigned char>(aeStance)),
          ucStanceModifier(static_cast<unsigned char>(aeModifier)),
          bMirrored(abMirrored)
    {
    }

    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155 (the virtual slots up to GetGraphVariableImpl for a boolean, and GetGraphVariable); the slots the
// function does not use are named by their offsets
class IAnimationGraphManagerHolder
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual bool GetGraphVariableImpl(unsigned int aiVariableID, bool& abValue) const;

    bool GetGraphVariable(unsigned int aiVariableID, bool& abValue) const
    {
        return GetGraphVariableImpl(aiVariableID, abValue);
    }
};

// The bases of TESObjectREFR in front of its animation graph holder (the PDB lists TESForm, BSHandleRefObject and
// three event sinks there, 0x48 bytes in all) as one gap; the name is ours.
class TESObjectREFRLeadingBases
{
public:
    virtual void unknown000();
    unsigned char unknown008[0x40];
};

// src: PDB 1.10.155 (the base order and the offsets); the bases after the holder are a gap
class TESObjectREFR : public TESObjectREFRLeadingBases, public IAnimationGraphManagerHolder
{
public:
    unsigned char unknown050[0xC0];
};

class MagicTarget
{
public:
    virtual void unknown000();
    unsigned char unknown008[0x10];
};

class IMovementState
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (the bit fields of the second word, GetStance, GetStanceModifier and QGunSighted); the bodies are
// ours, written from the game's code
class ActorState : public IMovementState
{
public:
    unsigned int unknown008;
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

    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }
    bool QGunSighted() const { return nGunState == GUN_STATE_SIGHTED || nGunState == GUN_STATE_FIRING_SIGHTED; }
    ACTOR_STANCE_MODIFIER GetStanceModifier() const { return static_cast<ACTOR_STANCE_MODIFIER>(QGunSighted()); }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    ActorStance GetFullStance() const;
};

ActorStance Actor::GetFullStance() const
{
    ACTOR_STANCE eStance = GetStance();
    ACTOR_STANCE_MODIFIER eModifier = GetStanceModifier();
    bool bMirrored;
    if (eStance >= STANCE_COVER_VERY_LOW && eStance <= STANCE_COVER_HIGH)
    {
        // 0x22 is the animation graph variable's number as the game passes it
        bool bValue = false;
        GetGraphVariable(0x22, bValue);
        bMirrored = bValue;
    }
    else
    {
        bMirrored = false;
    }
    return ActorStance(eStance, eModifier, bMirrored);
}
}   // namespace ns_Actor_GetFullStance

// @f4 0x140dba000
namespace ns_Actor_GetWeight {
void TESNPC_GetWeight(void*, void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls TESNPC_GetWeight).
void Actor_GetWeight(void* p0, void* p1)
{
    TESNPC_GetWeight(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0xE0), p0, p1);
}
}   // namespace ns_Actor_GetWeight

// @f4 0x140dba020
namespace ns_Actor_ProcessScriptedEquip {
// Adds an item to an actor's inventory unless it is already there; an item
// that is already present and equipped is unequipped instead. The add is
// announced, and for the player without silent mode a notification with the
// item name is shown.

class BSString
{
public:
    char*    data;
    uint16_t size;
    uint16_t capacity;
};

int FormatBSString(BSString* out, const char* fmt, ...);

class MemoryManager;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESForm
{
    void*    vtable;
    uint8_t  pad08[0x12];
    uint8_t  formType;
};

struct ResourceScope
{
    bool permitLoading;
    bool permitMutation;
};

struct ReadLock;
struct InventoryEntries;
struct FindItemFunctor;

struct Inventory
{
    uint8_t          pad00[0x58];
    uint8_t          entries[0x20];
    uint8_t          lock[0x08];

    void ForEachItem(FindItemFunctor* functor);
};


struct FindItemFunctor
{
    TESForm** item;
    bool*     found;
    bool*     equipped;
    uint16_t* count;
};

struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct ItemHandle
{
    void*       owner;
    RefCounted* extra;
};

class Actor
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void UnequipItem(TESForm* item, bool silent);

    uint8_t    pad08[0xf0];
    Inventory* inventory;
};

struct ItemNotifier;
struct Interface;

extern Actor*        TESObjectREFR_pPlayerRefr;
extern ItemNotifier* BSTSingletonSDMBase_pinstanceS_71;
extern Interface*    pPlayer_2;
extern const char*   sEquipItemOnPlayer_uValue_str;
extern char          string_2[];

void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ResourceScope* scope, bool permitLoading, bool permitMutation);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ResourceScope* scope);
void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(void* entries, FindItemFunctor* functor);
void TESObjectREFR_AddInventoryItem(Actor* actor, TESForm* item, void** extraList, uint32_t count,
                   void* owner, void* reserved, void* extra);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ItemHandle* handle, TESForm* item, void* extraList);
void ActorEquipManager_EquipObject(ItemNotifier* notifier, Actor* actor, ItemHandle* handle, void* container,
                   uint32_t count, void* extraList, bool announce, bool silent, bool showMessage,
                   bool fromContainer, bool silent2);
const char* TESFullName_GetFullName_TESForm(TESForm* item);
void SendHUDMessage_ShowHUDMessage(const char* text, const char* sound, bool showAlways, bool queue);
void PlayerCharacter_UpdatePlayer3d(Interface* ui);

struct ReadGuard
{
    ReadLock* lock;
    void Enter(ReadLock* readLock) { lock = readLock; BSReadWriteLock_LockForRead(lock); }
    void Leave() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

inline void Inventory::ForEachItem(FindItemFunctor* functor)
{
    ReadGuard guard;
    guard.Enter(reinterpret_cast<ReadLock*>(lock));
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(entries, functor);
    guard.Leave();
}

void Actor_ProcessScriptedEquip(Actor* actor, TESForm* item, bool silent, bool quiet)
{
    ResourceScope scope;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scope, actor == TESObjectREFR_pPlayerRefr && quiet, false);

    bool add = true;
    uint32_t count = 1;
    if (actor->inventory)
    {
        bool found = false;
        bool equipped = false;
        uint16_t heldCount = 0;
        FindItemFunctor functor = { &item, &found, &equipped, &heldCount };
        actor->inventory->ForEachItem(&functor);
        if (found)
        {
            if (equipped)
            {
                actor->UnequipItem(item, silent);
                add = false;
            }
            if (item->formType == 0x2c)
                count = heldCount;
        }
        else
        {
            void* extraList = 0;
            TESObjectREFR_AddInventoryItem(actor, item, &extraList, count, 0, 0, 0);
        }
    }

    if (add)
    {
        ItemHandle handle;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&handle, item, 0);
        ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_71, actor, &handle, 0, count, 0, true, silent, !quiet, false, silent);
        RefCounted* extra = handle.extra;
        if (extra && _InterlockedDecrement(&extra->refCount) == 0)
            extra->Destroy(1);

        if (actor == TESObjectREFR_pPlayerRefr && !quiet)
        {
            BSString text;
            text.data = 0;
            text.size = 0;
            text.capacity = 0;
            FormatBSString(&text, "%s %s", TESFullName_GetFullName_TESForm(item), sEquipItemOnPlayer_uValue_str);
            char* data = text.data;
            SendHUDMessage_ShowHUDMessage(data ? data : string_2, 0, true, true);
            PlayerCharacter_UpdatePlayer3d(pPlayer_2);
            if (data)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
            }
        }
    }

    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scope);
}
}   // namespace ns_Actor_ProcessScriptedEquip

// @f4 0x140dba630
namespace ns_Actor_FindMissedPackages {
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct ScrapArrayFunctor {
  const void *const *vtable;
  void *allocator;
};

class BSScrapArrayAllocator {
public:
  void *allocator;
  void *data;
  uint32_t capacity;
};

template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  __forceinline T *Data() const { return static_cast<T *>(this->data); }
  __forceinline BSTArrayIterator<T> begin() {
    return this->size == 0 ? 0 : Data();
  }
  __forceinline BSTArrayIterator<T> end() {
    return this->size == 0 ? 0 : Data() + this->size;
  }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

enum DAYS_OF_THE_WEEK {
  Sunday,
  Monday,
  Tuesday,
  Wednesday,
  Thursday,
  Friday,
  Saturday
};
struct PackageDating {
  int iHour, iDay, iMonth, iYear;
};
struct PACK_SCHED_DATA {
  char eMonth, eDayOfWeek, cDate, cHour, cMin;
  int iDuration;
};
class PackageSchedule {
public:
  PACK_SCHED_DATA PSData;
  float GetPackageStartTime();
};
class TESObjectREFR;
class TESPackage {
public:
  char formData[32];
  struct PackageData {
    unsigned iPackFlags;
    char settings[12];
  } PackData;
  void *pPackData;
  void *pPackLoc;
  void *pPackTarg;
  void *pIdleCollection;
  PackageSchedule packSched;
  bool hasFlag(unsigned bit) const {
    return ((PackData.iPackFlags >> bit) & 1) != 0;
  }
  void RebuildProcedureTypeIfNecessary(TESObjectREFR *);
};
extern unsigned short Date_GetDaysInMonth(int);
class Actor {
protected:
  void FindMissedPackages(BSScrapArray<TESPackage *> &,
                          BSScrapArray<TESPackage *> &, PackageDating,
                          const PackageDating &, DAYS_OF_THE_WEEK,
                          TESObjectREFR *) const;
};

// src: PC_PDB_2019 0x140dba630
void Actor::FindMissedPackages(BSScrapArray<TESPackage *> &arInput,
                               BSScrapArray<TESPackage *> &arReturn,
                               PackageDating aStartDate,
                               const PackageDating &arEndDate,
                               DAYS_OF_THE_WEEK aeDay,
                               TESObjectREFR *apLinkedRef) const {
  bool counted = false;
  unsigned count = 0;
  bool complete = false;
  while (!complete) {
    if (aStartDate.iDay == arEndDate.iDay &&
        aStartDate.iMonth == arEndDate.iMonth &&
        aStartDate.iYear == arEndDate.iYear)
      aStartDate.iHour = arEndDate.iHour;
    else
      aStartDate.iHour = 24;
    for (auto it = arInput.begin(), end = arInput.end(); it != end; ++it) {
      TESPackage *package = *it;
      if (!package->hasFlag(2))
        continue;
      if (!counted)
        ++count;
      PackageSchedule *schedule = &package->packSched;
      if (!schedule ||
          (schedule->PSData.eMonth &&
           schedule->PSData.eMonth > aStartDate.iMonth) ||
          (schedule->PSData.cDate &&
           schedule->PSData.cDate > aStartDate.iDay) ||
          (schedule->PSData.eDayOfWeek != -1 &&
           schedule->PSData.eDayOfWeek > aeDay) ||
          (schedule->PSData.cHour != -1 &&
           schedule->GetPackageStartTime() > aStartDate.iHour))
        continue;
      unsigned found = ~0u;
      for (unsigned i = 0; i < arReturn.size && found == ~0u; ++i) {
        if (arReturn.Data()[i] == package)
          found = i;
      }
      if (found != ~0u)
        continue;
      package->RebuildProcedureTypeIfNecessary(apLinkedRef);
      unsigned capacity = arReturn.capacity;
      ScrapArrayFunctor functor;
      functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
      functor.allocator = &arReturn;
      unsigned index = arReturn.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          capacity, sizeof(TESPackage *));
      functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (index != ~0u)
        new (&arReturn.Data()[index]) TESPackage *(package);
    }
    counted = true;
    complete = arReturn.size == count;
    ++aStartDate.iDay;
    if (aStartDate.iDay > Date_GetDaysInMonth(aStartDate.iMonth)) {
      ++aStartDate.iMonth;
      aStartDate.iDay = 0;
      if (aStartDate.iMonth >= 13) {
        ++aStartDate.iYear;
        aStartDate.iMonth = 1;
      }
    }
    aStartDate.iHour = 0;
    if (complete || !(aStartDate.iDay < arEndDate.iDay ||
                      aStartDate.iMonth < arEndDate.iMonth ||
                      aStartDate.iYear < arEndDate.iYear ||
                      (aStartDate.iDay <= arEndDate.iDay &&
                       aStartDate.iMonth <= arEndDate.iMonth &&
                       aStartDate.iYear <= arEndDate.iYear &&
                       aStartDate.iHour != arEndDate.iHour)))
      break;
  }
}
}   // namespace ns_Actor_FindMissedPackages

// @f4 0x140dba8b0
namespace ns_Actor_HasKeywordHelper {
extern "C" void* ExtraDataList_GetInstanceData(void* self);
extern "C" bool TESObjectREFR_HasKeywordHelper(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[0x100];
    void* unk100;
    uint8_t unk108[0x310];
    void* unk418;
};

extern "C" bool Actor_HasKeywordHelper(Cls* self, void* a, void* b)
{
    void* rdi = b;
    if (b == nullptr) {
        rdi = ExtraDataList_GetInstanceData(self->unk100);
    }
    bool result = TESObjectREFR_HasKeywordHelper(self, a, rdi);
    if (a != nullptr && !result) {
        void* p = self->unk418;
        if (p != nullptr) {
            void* obj = reinterpret_cast<uint8_t*>(p) + 0x80;
            void** vtbl = *reinterpret_cast<void***>(obj);
            bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(obj, a, rdi);
            if (r) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_HasKeywordHelper

// @f4 0x140dba950
namespace ns_Actor_DeletePerks {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void Perks_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void Actor_DeletePerks(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[132]);
    if (ptr != nullptr) {
        Perks_dtor(ptr);
        HeapFree(ptr);
        self[132] = nullptr;
        return;
    }
    self[132] = nullptr;
}
}   // namespace ns_Actor_DeletePerks

// @f4 0x140dbb370
namespace ns_Actor_CanSpeak {
struct Cls_140dbb370 {
    uint8_t unk00[0x130];
    uint32_t unk130;
    uint8_t unk134[0x2d0 - 0x134];
    uint32_t unk2d0;
    uint8_t unk2d4[0x43c - 0x2d4];
    uint32_t unk43c;
};

extern "C" void Actor_CanSpeak(Cls_140dbb370* self)
{
    uint32_t eax = self->unk2d0;
    uint8_t dil = 1;
    if ((dil & static_cast<uint8_t>(eax >> 0x1f)) != 0) {
        goto skip;
    }
    {
        void** vtbl = *reinterpret_cast<void***>(self);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(self, 0);
        if (!r) {
            goto cont;
        }
    }
skip:
    dil = 0;
cont:
    {
        uint32_t eax2 = self->unk130;
        uint32_t ecx = (eax2 >> 0x15) & 0xf;
        if (ecx != 0) {
            uint32_t edi = dil;
            if (ecx != 7) {
                edi = 0;
            }
            dil = static_cast<uint8_t>(edi);
        }
        if ((eax2 & 0x1e0000U) != 0x60000U && dil != 0) {
            self->unk43c |= 0x2000U;
            return;
        }
        self->unk43c &= 0xffffdfffU;
    }
}
}   // namespace ns_Actor_CanSpeak

// @f4 0x140dbb4e0
namespace ns_Actor_PostCreateAnimationGraphManager {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class ActorPackageRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer, released by hand)
struct ActorPackagePointer {
    ActorPackageRefCounted* object;
};

// src: RTTI (.?AVActor@@); slot 292 gives the value the lookup uses
class ActorPackageActorView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();
    virtual void v257();
    virtual void v258();
    virtual void v259();
    virtual void v260();
    virtual void v261();
    virtual void v262();
    virtual void v263();
    virtual void v264();
    virtual void v265();
    virtual void v266();
    virtual void v267();
    virtual void v268();
    virtual void v269();
    virtual void v270();
    virtual void v271();
    virtual void v272();
    virtual void v273();
    virtual void v274();
    virtual void v275();
    virtual void v276();
    virtual void v277();
    virtual void v278();
    virtual void v279();
    virtual void v280();
    virtual void v281();
    virtual void v282();
    virtual void v283();
    virtual void v284();
    virtual void v285();
    virtual void v286();
    virtual void v287();
    virtual void v288();
    virtual void v289();
    virtual void v290();
    virtual void v291();
    virtual void* v292();
};

// src: RTTI (Actor's base at +0x48); fields from this function
struct ActorPackageSinkView {
    uint8_t unk000[0x2b8];
    void* unk2B8;   // 2B8
};

class ActorPackageManager;
extern ActorPackageManager* BSTSingletonSDMBase_pinstanceS_294;                                                         // the manager asked
bool BSTObjectDictionary_getObjectDefinition_Actor(ActorPackageManager* manager, void* value, ActorPackagePointer* result) throw();  // the lookup
void AIProcess_SetAnimationEventResponse(void* target, ActorPackagePointer* result) throw();                             // hands the result on

// src: RTTI (slot 12 of Actor's vtable for its base at +0x48); the function's name is not known. When the argument is
// set and +0x2B8 exists, looks up the actor's slot-292 value with BSTSingletonSDMBase_pinstanceS_294 and hands the result to +0x2B8.
void Actor_PostCreateAnimationGraphManager(ActorPackageSinkView* sink, void** argument)
{
    if (*argument && sink->unk2B8) {
        ActorPackageActorView* actor = reinterpret_cast<ActorPackageActorView*>(reinterpret_cast<char*>(sink) - 0x48);
        ActorPackageManager* manager = BSTSingletonSDMBase_pinstanceS_294;
        ActorPackagePointer result;
        result.object = 0;
        if (BSTObjectDictionary_getObjectDefinition_Actor(manager, actor->v292(), &result)) {
            AIProcess_SetAnimationEventResponse(sink->unk2B8, &result);
        }
        ActorPackageRefCounted* released = result.object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_Actor_PostCreateAnimationGraphManager

// @f4 0x140dbb910
namespace ns_Actor_SetupAnimEventSinks {
// Actor::SetupAnimEventSinks: registers the actor's event sinks with a newly attached animation graph.

// src: PC_PDB_2019 (class name)
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 (class name)
struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 (class name)
struct BSMovementDataChangedEvent;
// src: PC_PDB_2019 (class name)
struct BSSubGraphActivationUpdate;
// src: PC_PDB_2019 (class name)
class BSTransformDeltaEvent;
// src: PC_PDB_2019 (class name)
struct BGSInventoryListEvent {
    struct Event;
};

// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,  // src: reasoned name
    BSEventNotifyControl_Stop       // src: reasoned name
};

template <class Event>
class BSTEventSink;

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: PC_PDB_2019 (class name)
class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSTEventSource<BSAnimationGraphEvent> animationGraphEventSource;            // src: reasoned name
    BSTEventSource<BSMovementDataChangedEvent> movementDataChangedEventSource;  // src: reasoned name
    BSTEventSource<BSSubGraphActivationUpdate> subGraphActivationUpdateSource;  // src: reasoned name
    BSTEventSource<BSTransformDeltaEvent> transformDeltaEventSource;            // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* ptr;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph) = 0;
};

// src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (class name)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
};

// src: PC_PDB_2019 (class name)
class MagicTarget {
public:
    virtual ~MagicTarget();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class ActorState {
public:
    virtual ~ActorState();

    uint64_t unk08;
};

// The sink that receives animation graph events for all actors.  src: reasoned name
extern BSTEventSink<BSAnimationGraphEvent>* BSTSingletonSDMBase_pinstanceS_287;

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate> {
protected:
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph);
};

// src: PC_PDB_2019 0x140dbb910
bool Actor::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph>& animGraph)
{
    if (animGraph.ptr) {
        animGraph.ptr->animationGraphEventSource.RegisterSink(BSTSingletonSDMBase_pinstanceS_287);
        animGraph.ptr->movementDataChangedEventSource.RegisterSink(this);
        animGraph.ptr->subGraphActivationUpdateSource.RegisterSink(this);
        animGraph.ptr->transformDeltaEventSource.RegisterSink(this);
        return true;
    }
    return false;
}
}   // namespace ns_Actor_SetupAnimEventSinks

// @f4 0x140dbd0e0
namespace ns_Actor_UpdateCombatControllerSettings {
void Actor_CheckInCombat(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_UpdateCombatControllerSettings(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[254](arg0);
    if (result2 != 0) {
        Actor_CheckInCombat(arg0);
    }
}
}   // namespace ns_Actor_UpdateCombatControllerSettings

// @f4 0x140dbd110
namespace ns_Actor_UpdateFadeSettings {
// src: RTTI (Actor). Virtual slot 295: marks the given target (flag 0x40000 at +0x300) unless the data from
// virtual slot 140 exists and has its bit 39 (+0x108) clear, in which case the mark is removed. Real names unknown.

struct SlotData
{
    bool IsBit39Set() const { return (bits >> 39) & 1; }

    char unk000[0x108];
    uint64_t bits;   // 108
};

struct Target
{
    void SetMarked(bool marked)
    {
        if (marked)
            flags |= 0x40000;
        else
            flags &= ~0x40000u;
    }

    char unk000[0x300];
    uint32_t flags;   // 300
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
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
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual SlotData* GetSlotData();   // slot 140
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual void Unk266();
    virtual void Unk267();
    virtual void Unk268();
    virtual void Unk269();
    virtual void Unk270();
    virtual void Unk271();
    virtual void Unk272();
    virtual void Unk273();
    virtual void Unk274();
    virtual void Unk275();
    virtual void Unk276();
    virtual void Unk277();
    virtual void Unk278();
    virtual void Unk279();
    virtual void Unk280();
    virtual void Unk281();
    virtual void Unk282();
    virtual void Unk283();
    virtual void Unk284();
    virtual void Unk285();
    virtual void Unk286();
    virtual void Unk287();
    virtual void Unk288();
    virtual void Unk289();
    virtual void Unk290();
    virtual void Unk291();
    virtual void Unk292();
    virtual void Unk293();
    virtual void Unk294();
    virtual void UpdateTargetMark(Target* target);   // slot 295
};

void Actor::UpdateTargetMark(Target* target)
{
    if (target) {
        SlotData* data = GetSlotData();
        bool marked = true;
        if (data)
            marked = data->IsBit39Set();
        target->SetMarked(marked);
    }
}
}   // namespace ns_Actor_UpdateFadeSettings

// @f4 0x140dbd1f0
namespace ns_Actor_ComputeMovementType {
class BGSMovementType;

namespace Movement {
struct TypeData;
}

class TESRace {
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* apMovementType, Movement::TypeData& arMovementTypeData) const;
};

class Actor {
protected:
    bool ComputeMovementType(const BGSMovementType* apBaseType, Movement::TypeData& arRetMovementTypeData) const;
    void ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& arMovementTypeData) const;

public:
    uint8_t pad000[0x418];
    TESRace* pRace;   // +0x418
};

// Fills the movement type data the race gives for the base type, adjusted for the actor's current state.
// src: PC_PDB_2019 0x140dbd1f0
bool Actor::ComputeMovementType(const BGSMovementType* apBaseType, Movement::TypeData& arRetMovementTypeData) const {
    bool bResult = false;
    if (pRace && apBaseType) {
        bResult = pRace->GetMovementTypeDataForMovementType(apBaseType, arRetMovementTypeData);
        if (bResult) {
            ModifyMovementTypeBasedOnCurrentState(arRetMovementTypeData);
        }
    }
    return bResult;
}
}   // namespace ns_Actor_ComputeMovementType

// @f4 0x140dbd260
namespace ns_Actor_ComputeMotionFeedbackSpeedAndDirection {
extern bool bFeedbackToGraphFromCharacterControllerS_uValue_str;

extern bool AIProcess_ComputeMotionFeedbackSpeedAndDirection(void* object);

struct Object
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

bool Actor_ComputeMotionFeedbackSpeedAndDirection(Object* object)
{
    void* field = object->unknown300;
    if (field == nullptr)
        return false;
    if (bFeedbackToGraphFromCharacterControllerS_uValue_str)
        return AIProcess_ComputeMotionFeedbackSpeedAndDirection(field);
    return false;
}
}   // namespace ns_Actor_ComputeMotionFeedbackSpeedAndDirection

// @f4 0x140dbd290
namespace ns_Actor_UpdateFeedbackGraphSpeedAndDirection {
void AIProcess_SetDesiredSpeed(char*, float);
void AIProcess_SetDirection(char*, float);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_UpdateFeedbackGraphSpeedAndDirection(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    bool value2 = value1 != 0;
    if (value2 != 0) {
        float value3 = *reinterpret_cast<float*>(arg1);
        AIProcess_SetDesiredSpeed(value1, value3);
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x300));
        float value6 = *reinterpret_cast<float*>((arg1 + 0x4));
        AIProcess_SetDirection(value5, value6);
    }
    return value2;
}
}   // namespace ns_Actor_UpdateFeedbackGraphSpeedAndDirection

// @f4 0x140dbd490
namespace ns_Actor_ProcessEvent_Actor {
class Actor;

int Actor_ProcessEvent_Actor(const Actor*)
{
    return 0;
}
}   // namespace ns_Actor_ProcessEvent_Actor

// @f4 0x140dbd6c0
namespace ns_Actor_ProcessEvent_Actor_2 {
uint64_t AIProcess_QueueUpdateMovmentTypeCache(uint64_t, uint8_t);

uint32_t Actor_ProcessEvent_Actor_2(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1c8);
    if (value1 == 0) {
        return 0;
    }
    AIProcess_QueueUpdateMovmentTypeCache(value1, 1);
    return 0;
}
}   // namespace ns_Actor_ProcessEvent_Actor_2

// @f4 0x140dbd6f0
namespace ns_Actor_ProcessEvent_Actor_3 {
void TESObjectREFR_ProcessEvent_TESObjectREFR();

void Actor_ProcessEvent_Actor_3(void)
{
    TESObjectREFR_ProcessEvent_TESObjectREFR();
    return;
}
}   // namespace ns_Actor_ProcessEvent_Actor_3

// @f4 0x140dbd700
namespace ns_Actor_ProcessEvent_Actor_4 {
void AIProcess_DeactivateSubGraphIdleManagerRoot(char*, char*, char*);
void AIProcess_ActivateSubGraphIdleManagerRoot(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_ProcessEvent_Actor_4(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1B8));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg1 + 0x8));
        if (value2 != 0) {
            AIProcess_ActivateSubGraphIdleManagerRoot(value1, (arg0 - 0x148), arg1);
            return 0;
        }
        AIProcess_DeactivateSubGraphIdleManagerRoot(value1, (arg0 - 0x148), arg1);
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_ProcessEvent_Actor_4

// @f4 0x140dbe7b0
namespace ns_Actor_ProcessEvent_Actor_7 {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

class bhkCharacterController {
public:
  char state[0x178];
  float fVelocityTime;
};
class AIProcess {
public:
  bhkCharacterController *GetCharController() throw();
};
class IAnimationGraphManagerHolder {
public:
  void *vtable;
  bool SetGraphVariable(const BSFixedString &arVariable, float afValue) throw();
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class bhkCharacterStateChangeEvent {
public:
  unsigned eFrom;
  unsigned eTo;
};
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x48 - 8];
  IAnimationGraphManagerHolder animGraphHolder;
  char refData[0x160 - 0x50];
};
extern BSFixedString FixedStrings_strVelocityZ;
extern float fHk2BSScaleSC_Actor;

class Actor : public TESObjectREFR,
              public BSTEventSink<bhkCharacterStateChangeEvent> {
public:
  char actorData[0x300 - 0x168];
  AIProcess *pCurrentProcess;
  bhkCharacterController *GetCharController() const {
    return pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
  }

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const bhkCharacterStateChangeEvent &arEventC,
               BSTEventSource<bhkCharacterStateChangeEvent> *);
};

// src: PC_PDB_2019 0x140dbe7b0
BSEventNotifyControl
Actor::ProcessEvent(const bhkCharacterStateChangeEvent &arEventC,
                    BSTEventSource<bhkCharacterStateChangeEvent> *) {
  if (arEventC.eTo == 0 &&
      (arEventC.eFrom == 1 || arEventC.eFrom == 2 || arEventC.eFrom == 6)) {
    bhkCharacterController *controller = GetCharController();
    if (controller)
      animGraphHolder.SetGraphVariable(
          FixedStrings_strVelocityZ, fHk2BSScaleSC_Actor * controller->fVelocityTime);
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[46], 0,
                             ActionInput::Data(0));
    actionData.DoIt();
  } else if ((arEventC.eFrom == 0 || arEventC.eFrom == 6) && arEventC.eTo == 2) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData actionData(ActionInput::Normal, this, defaults.objects[45], 0,
                             ActionInput::Data(0));
    actionData.DoIt();
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_Actor_ProcessEvent_Actor_7

// @f4 0x140dbe9a0
namespace ns_Actor_ReparentWeaponHelper {
class NiAVObject_x {
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount_pad;
};

class NiRefObj {
public:
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T> struct NiPtr {
    T* p;
    NiPtr(T* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }
    ~NiPtr() { T* o = p; if (o && AtomicDecrement(&o->refCount) == 0) o->DeleteThis(); }
};

class NiNode : public NiRefObj {
public:
    virtual void s2();  virtual void s3();  virtual void s4();  virtual void s5();
    virtual void s6();  virtual void s7();  virtual void s8();  virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13();
    virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25();
    virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
    virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37();
    virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45();
    virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49();
    virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57();
    virtual void s58(); virtual void s59(); virtual void s60(); virtual void s61();
    virtual void s62();
    virtual void DetachChildAt(unsigned int i);
    char pad[0x128 - 0x10];
    NiRefObj** children;
    char pad2[0x132 - 0x130];
    unsigned short childCount;
};

class BipedAnim;
template <class T, class P> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer { public: T* pPtr; };

class BGSEquipIndex { public: unsigned int uiIndex; };
class TESObjectWEAP { public: char pad[0x2cf]; unsigned char weaponType; };
class Actor;
class AIProcess {
public:
    NiNode* GetWeaponBone(const Actor& a, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& b, BGSEquipIndex i);
};

extern "C" void DeferredDeleter_Add_NiPointer_NiAVObject(NiPtr<NiRefObj>* p);

class Actor {
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
    void ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped);
};

// src: PC_PDB_2019 0x140dbe9a0
void Actor::ReparentWeaponHelper(const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& arspBiped)
{
    if (apWeapon && arspBiped.pPtr && pCurrentProcess && apWeapon->weaponType == 7 && !abWeaponDrawn) {
        NiNode* node = pCurrentProcess->GetWeaponBone(*this, arspBiped, aEquipIndex);
        if (node) {
            for (unsigned int i = 0; i < node->childCount; ++i) {
                NiRefObj* child = node->children[i];
                if (child) {
                    { NiPtr<NiRefObj> hold(child);
                    DeferredDeleter_Add_NiPointer_NiAVObject(&hold); }
                    node->DetachChildAt(i);
                }
            }
        }
    }
}
}   // namespace ns_Actor_ReparentWeaponHelper

// @f4 0x140dc1280
namespace ns_Actor_WornArmorChanged {
extern "C" void TESNPC_InitWornObject(void* self, void* a, void* b);

struct Actor_WornArmorChanged_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

extern "C" void Actor_WornArmorChanged(Actor_WornArmorChanged_Struct* self, void** param)
{
    if (*param != nullptr) {
        void* vtable = *reinterpret_cast<void**>(self);
        typedef void* (*VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x510))(self);
        if (*reinterpret_cast<void**>(result) != nullptr) {
            TESNPC_InitWornObject(reinterpret_cast<void*>(self->unkE0), result, param);
        }
    }
}
}   // namespace ns_Actor_WornArmorChanged

// @f4 0x140dc12d0
namespace ns_Actor_SendContainerChangedEvent {
uint64_t TESObjectREFR_SendContainerChangedEvent_TESObjectREFR_TESObjectREFR_TESBoundObject_int_u_int_u_short(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint16_t);
uint64_t CombatController_SetInventoryDirty(uint64_t, uint8_t);

uint64_t Actor_SendContainerChangedEvent(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    const uint64_t callResult1 = TESObjectREFR_SendContainerChangedEvent_TESObjectREFR_TESObjectREFR_TESBoundObject_int_u_int_u_short(arg1, arg2, arg3, arg4, static_cast<uint32_t>(arg5), static_cast<uint32_t>(arg6), static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg7))));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x328);
    if (value2 == 0) {
        return callResult1;
    }
    return CombatController_SetInventoryDirty(value2, 1);
}
}   // namespace ns_Actor_SendContainerChangedEvent

// @f4 0x140dc1320
namespace ns_Actor_GetUpdateTimeSinceLastUpdate {
enum CALENDAR_MONTH {};

class Calendar {
public:
    CALENDAR_MONTH GetMonth() const;
    unsigned int GetYear() const;
    float GetTimeScale() const;
};

// Calendar singleton and the calendar/process accessors without a bound name yet
extern Calendar* BSTSingletonSDMBase_pinstanceS_34;
float Calendar_GetHour(const Calendar* calendar);   // hour of day
char Calendar_GetDay(const Calendar* calendar);    // day of month

class AIProcess {
public:
    int GetProcessedDay() const;
    int GetProcessedMonth() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float fHourLastProcessed;  // +0x48
};

int AIProcess_GetProcessedYear(const AIProcess* process);  // processed year

class Actor {
public:
    float GetUpdateTimeSinceLastUpdate();

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    AIProcess* pCurrentProcess;  // +0x300
};

// src: PC_PDB_2019 0x140dc1320
float Actor::GetUpdateTimeSinceLastUpdate()
{
    float lastHour = pCurrentProcess ? pCurrentProcess->fHourLastProcessed : -1.0f;
    float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_34);
    int processedDay = pCurrentProcess ? pCurrentProcess->GetProcessedDay() : -1;
    int processedMonth = pCurrentProcess ? pCurrentProcess->GetProcessedMonth() : -1;
    int processedYear = pCurrentProcess ? AIProcess_GetProcessedYear(pCurrentProcess) : -1;
    int day = Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_34);
    int month = BSTSingletonSDMBase_pinstanceS_34->GetMonth();
    float elapsed = 0.0f;
    if (BSTSingletonSDMBase_pinstanceS_34->GetYear() == (unsigned int)processedYear && month == processedMonth) {
        elapsed = hour;
        if (processedDay != day)
            elapsed += 24.0f;
        elapsed -= lastHour;
    }
    return elapsed * 100.0f * 60.0f / BSTSingletonSDMBase_pinstanceS_34->GetTimeScale();
}
}   // namespace ns_Actor_GetUpdateTimeSinceLastUpdate

// @f4 0x140dc2180
namespace ns_Actor_GetBestDefaultHeadTrackTarget {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void deleteThis();
  long refs;
  void releaseHandle() {
    long remaining = _InterlockedDecrement(&refs);
    if (!(remaining & 1023))
      deleteThis();
  }
};
struct Actor {
  char form[0x20];
  BSHandleRefObject handle;
  void retain() { _InterlockedIncrement(&handle.refs); }
  void release() { handle.releaseHandle(); }
};
struct ActorPtr {
  Actor *ptr;
  void assign(Actor *const &other) {
    Actor *old = ptr;
    if (old != other) {
      if (other)
        other->retain();
      ptr = other;
      if (old)
        old->release();
    }
  }
};
struct ActorHandle {
  unsigned id;
  void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorPtr *);
};
struct ProcessLists {
  char processState[0x40];
  ActorHandle *handles;
  size_t capacity;
  unsigned count;
};
struct TargetQuery;
struct TargetVisitor {
  TargetQuery *query;
  float *score;
  ActorPtr *best;
  unsigned lambda_f5c7c855_operator_call(unsigned, unsigned *);
};
struct TargetEntry {
  unsigned key, value;
  TargetEntry *next;
};
struct TargetIterator {
  static bool empty(TargetEntry *it, TargetEntry *end) {
    return it < end && !it->next;
  }
};
struct ReadLock {
  unsigned owner, count;
};
void BSReadWriteLock_LockForRead(ReadLock *);
void BSReadWriteLock_UnlockRead(ReadLock *);
struct ReadGuard {
  ReadLock *held;
  ReadGuard(ReadLock &l) : held(&l) { BSReadWriteLock_LockForRead(held); }
  void release() {
    if (held) {
      BSReadWriteLock_UnlockRead(held);
      held = 0;
    }
  }
};
struct EntryMap {
  char flags[12];
  unsigned capacity;
  char allocator[0x18];
  TargetEntry *entries;
};
struct TargetTable {
  ReadLock lock;
  EntryMap map;
};
struct TargetManager {
  char state[0x230];
  TargetTable table;
};
extern Actor *pPlayer_2;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_15;
extern TargetManager *pLoadedReferenceCollection;
struct TargetQuery {
  bool Actor_CanHeadTrack(Actor *, bool);
  float Actor_ComputeTargetDesirability(Actor *);
  void Actor_GetBestDefaultHeadTrackTarget(ActorPtr &result);
};
void TargetQuery::Actor_GetBestDefaultHeadTrackTarget(ActorPtr &result) {
  float score = -1.0f;
  ActorPtr best = {0};
  if (pPlayer_2 && Actor_CanHeadTrack(pPlayer_2, true)) {
    float weight = Actor_ComputeTargetDesirability(pPlayer_2);
    if (weight > score) {
      score = weight;
      Actor *player = pPlayer_2;
      best.assign(player);
    }
  }
  for (unsigned i = 0; i < BSTSingletonSDMBase_pinstanceS_15->count; ++i) {
    ActorHandle &id = BSTSingletonSDMBase_pinstanceS_15->handles[i];
    ActorPtr actor = {0};
    id.BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&actor);
    Actor *resolved = actor.ptr;
    if (resolved) {
      if (Actor_CanHeadTrack(resolved, true)) {
        float weight = Actor_ComputeTargetDesirability(resolved);
        if (weight > score) {
          score = weight;
          Actor *old = best.ptr;
          if (old != resolved) {
            resolved->retain();
            resolved = actor.ptr;
            best.ptr = resolved;
            if (old) {
              old->release();
              resolved = actor.ptr;
            }
          }
        }
      }
      resolved->release();
    }
  }
  TargetVisitor visit = {this, &score, &best};
  TargetTable *table = &pLoadedReferenceCollection->table;
  ReadGuard guard(table->lock);
  EntryMap &map = table->map;
  TargetEntry *it = 0, *limit = 0;
  if (map.entries) {
    it = map.entries;
    limit = it + map.capacity;
    while (TargetIterator::empty(it, limit))
      ++it;
  }
  TargetEntry *end = map.entries ? map.entries + map.capacity : 0;
  unsigned action = 1;
  while (it != end && action == 1) {
    unsigned key = it->key;
    unsigned value = it->value;
    action = visit.lambda_f5c7c855_operator_call(key, &value);
    do {
      ++it;
    } while (it < limit && !it->next);
  }
  guard.release();
  if (best.ptr) {
    Actor *selected = best.ptr;
    result.assign(selected);
  }
  if (best.ptr)
    best.ptr->release();
}
}   // namespace ns_Actor_GetBestDefaultHeadTrackTarget

// @f4 0x140dc2420
namespace ns_Actor_GetMaxHeadTrackDistance {
// src: PC_PDB_2019 0x140dc2420
// Actor::GetMaxHeadTrackDistance() const

extern "C" {
    extern void* const KeywordActorTypeDogDO_SC_pForm;
    extern float fAIMaxHeadTrackDistanceFar_uValue_str;
    extern float fAIMaxLargeCreatureHeadTrackDistance_uValue_str;
    extern float fAIMaxHeadTrackDistance_uValue_str;
}

class TBO_InstanceData;

struct ExtraDataList
{
    TBO_InstanceData* GetInstanceData() const;
};

struct HeadTrackerVtbl
{
    char pad[8];
    bool (*Check)(const void* obj, void* data, TBO_InstanceData* instance);
};

struct HeadTracker
{
    HeadTrackerVtbl* vtbl;
};

struct ActorData
{
    char pad[0x1ac];
    int type;
};

struct Actor
{
    char pad0[0x50];
    HeadTracker headTracker;          // 0x50
    char pad1[0xa8];
    ExtraDataList* extraDataList;     // 0x100
    char pad2[0x310];
    ActorData* actorData;             // 0x418

protected:
    float GetMaxHeadTrackDistance() const;
};

float Actor::GetMaxHeadTrackDistance() const
{
    void* data = KeywordActorTypeDogDO_SC_pForm;
    if (data)
    {
        TBO_InstanceData* instance = extraDataList->GetInstanceData();
        const HeadTracker* tracker = &headTracker;
        if (tracker->vtbl->Check(tracker, data, instance))
            return fAIMaxHeadTrackDistanceFar_uValue_str;
    }
    if (actorData->type == 3)
        return fAIMaxLargeCreatureHeadTrackDistance_uValue_str;
    return fAIMaxHeadTrackDistance_uValue_str;
}
}   // namespace ns_Actor_GetMaxHeadTrackDistance

// @f4 0x140dc24e0
namespace ns_Actor_CreateActorMover {
struct Object;
class Type1_308;

struct Object
{
	char pad00[0x308];
	Type1_308* p308;
};

class Type1_308
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 ActorMover_ctor(unsigned __int64, Object*);

void Actor_CreateActorMover(Object* apThis)
{
	Type1_308* v0 = apThis->p308;
	if (v0)
	{
	v0->V0(1);
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = ActorMover_ctor(r2, apThis);
	apThis->p308 = (Type1_308*)r3;
	return;
	}
	apThis->p308 = 0;
}
}   // namespace ns_Actor_CreateActorMover

// @f4 0x140dc2570
namespace ns_Actor_DestroyActorMover {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DestroyActorMover(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x308));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        *reinterpret_cast<char**>((arg0 + 0x308)) = 0;
    }
}
}   // namespace ns_Actor_DestroyActorMover

// @f4 0x140dc2850
namespace ns_Actor_ShouldRespondToActorCollision {
class MovementMessageActorCollision;
class Actor;
class TESObjectREFR;
class TESRace;
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::ObjectType> {};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetFollowTarget();
    unsigned char GetProcessLevel() const { return ucProcessLevel; }
    char cPad000[0xdf];
    unsigned char ucProcessLevel;   // 0xdf
};

class TESRace
{
public:
    char cPad000[0x1ac];
    int iUnknown1AC;                // 0x1ac
};

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

class Actor
{
public:
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision&,
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >&) const;
    bool IsRunning() const;
    bool GetGhost() const;
    bool GetMoving() const;
    char cPad008[0x2f8];
    AIProcess* pCurrentProcess;     // 0x300
    char cPad308[0x110];
    TESRace* pRace;                 // 0x418
};

extern const BSPointerHandle<TESObjectREFR> hPlayer_2;
extern "C" void AIProcess_EndBumpTimer(AIProcess*);

typedef void* (__fastcall* PFN_VirtPtr)(const void*);
typedef bool  (__fastcall* PFN_VirtBool)(const void*);

// src: PC_PDB_2019 0x140dc2850
bool Actor::ShouldRespondToActorCollision(const MovementMessageActorCollision&,
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspOtherActor) const
{
    if (!pCurrentProcess)
        goto fail;
    {
        unsigned int uiLevel = pCurrentProcess->ucProcessLevel;
        if (uiLevel == 0 && uiLevel < 1u)
            ;
        else
            goto fail;
    }
    if (((PFN_VirtPtr)(*(void***)this)[0x2e0 / 8])(this))
        goto fail;
    if (IsRunning())
        goto fail;
    if (GetGhost())
        goto fail;
    if (((PFN_VirtBool)(*(void***)this)[0x7f0 / 8])(this))
        goto fail;
    if (!aspOtherActor.m_pObject)
        goto fail;
    if (!(pCurrentProcess->GetFollowTarget() == hPlayer_2
        || !pRace || pRace->iUnknown1AC < 2
        || ((PFN_VirtPtr)(*(void***)this)[0x488 / 8])(this) == PowerArmor::GetPowerArmorRace()))
        goto fail;
    {
        const char* pState = (const char*)aspOtherActor.m_pObject + 0x128;
        if (((PFN_VirtBool)(*(void***)pState)[0xf8 / 8])(pState))
            return true;
        if (!GetMoving())
            return true;
        goto retfalse;
    }
fail:
    AIProcess_EndBumpTimer(pCurrentProcess);
retfalse:
    return false;
}
}   // namespace ns_Actor_ShouldRespondToActorCollision

// @f4 0x140dc2980
namespace ns_Actor_DoSetSitSleepState {
// src: PC_PDB_2019 0x140dc2980
// Actor::DoSetSitSleepState(SIT_SLEEP_STATE aeState)

enum SIT_SLEEP_STATE {
    SIT_SLEEP_STATE_0 = 0,
    SIT_SLEEP_STATE_1 = 1,
    SIT_SLEEP_STATE_2 = 2,
    SIT_SLEEP_STATE_3 = 3,
    SIT_SLEEP_STATE_4 = 4,
    SIT_SLEEP_STATE_5 = 5,
    SIT_SLEEP_STATE_6 = 6,
    SIT_SLEEP_STATE_7 = 7,
    SIT_SLEEP_STATE_8 = 8,
};

class Actor;

class AIProcess {
public:
    void SetStartedFurnitureAnimation() const;
    void SetEyeTrackingState(bool abState, Actor* apActor);
};

// The vtable of the complete object at this - 0x128. The predicate lives at a
// fixed byte offset in that table, not at a low virtual slot.
typedef bool (*IsEyeFn)(void* apObject, int aiArg);
struct RefrVTable {
    char pad[0x600];
    IsEyeFn isEyeTarget;
};
struct RefrBase {
    RefrVTable* vtbl;
};

class Actor {
protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);

public:
    unsigned int m_formState;     // +0x08
    unsigned int m_sitSleepFlags; // +0x0c

private:
    char m_pad10[0x1a8 - 0x10];

public:
    unsigned int m_aiFlags;       // +0x1a8

private:
    char m_pad1ac[0x1d8 - 0x1ac];

public:
    AIProcess* m_pAIProcess;      // +0x1d8

private:
    char m_pad1e0[0x314 - 0x1e0];

public:
    unsigned int m_extraFlags;    // +0x314
};

extern "C" {
    extern char lambda_1472f570_operator_call_helper[];
    extern void* const pSaveLoadGame_2;
}

bool Actor::DoSetSitSleepState(SIT_SLEEP_STATE aeState)
{
    bool result = true;
    switch (aeState) {
    case SIT_SLEEP_STATE_0:
        m_extraFlags |= 0x400000;
        m_sitSleepFlags &= ~0xc0000u;
        break;
    case SIT_SLEEP_STATE_1:
    case SIT_SLEEP_STATE_2:
        {
            AIProcess* pProcess = m_pAIProcess;
            if (pProcess && aeState == SIT_SLEEP_STATE_2)
                pProcess->SetStartedFurnitureAnimation();
        }
        m_sitSleepFlags &= ~0x80000u;
        m_sitSleepFlags |= 0x40000u;
        break;
    case SIT_SLEEP_STATE_3:
    case SIT_SLEEP_STATE_7:
        m_sitSleepFlags &= ~0x40000u;
        m_sitSleepFlags |= 0x80000u;
        break;
    case SIT_SLEEP_STATE_4:
    case SIT_SLEEP_STATE_8:
        m_sitSleepFlags |= 0xc0000u;
        break;
    case SIT_SLEEP_STATE_5:
    case SIT_SLEEP_STATE_6:
        m_sitSleepFlags &= ~0x80000u;
        m_sitSleepFlags |= 0x40000u;
        break;
    default:
        result = false;
        break;
    }

    if ((m_formState & 0x1e0000) != 0x60000) {
        bool bTracks = ((m_aiFlags >> 1) & 1) != 0;
        if (bTracks) {
            RefrBase* pBase = (RefrBase*)((char*)this - 0x128);
            if (!pBase->vtbl->isEyeTarget(pBase, 0)) {
                AIProcess* pProcess = m_pAIProcess;
                if (pProcess) {
                    unsigned int uiState = *(unsigned int*)((char*)pSaveLoadGame_2 + 0x360);
                    pProcess->SetEyeTrackingState(((uiState >> 1) & 1) == 0, (Actor*)pBase);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_DoSetSitSleepState

// @f4 0x140dc2ac0
namespace ns_Actor_DoGetSitSleepState {
// DoGetSitSleepState: Actor's sit/sleep state from the interaction state bits and the current process furniture.

class BGSLocation;
class TESForm;
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_WANT_TO_STAND = 4,
    SIT_SLEEP_STATE_WANT_TO_SLEEP = 5,
    SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_STATE_IS_SLEEPING = 7,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 8
};

class AIProcess
{
public:
    bool GetIsFurnitureForSleeping(bool abOccupied) const;
};

unsigned int* AIProcess_GetOccupiedFurniture(const AIProcess* apProcess, unsigned int* apHandle);
bool HasOptionalByteAt8Offset4B7(const unsigned char* const* apData);

// ActorState.h layout, with the protected sit/sleep virtual this override needs
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
protected:
    virtual bool DoGetSprinting() const;
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
protected:
    virtual void SetReloadingImpl(bool abReloading);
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

// Actor.h layout up to the current process
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    __declspec(align(4)) unsigned char m_uFlags[0x4];
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc2ac0
SIT_SLEEP_STATE Actor::DoGetSitSleepState() const
{
    SIT_SLEEP_STATE eState = SIT_SLEEP_STATE_NORMAL;
    bool bSleep = false;
    bool bWaiting = false;
    if (nInteractingState != 0 && pCurrentProcess) {
        unsigned int hFurniture;
        bSleep = pCurrentProcess->GetIsFurnitureForSleeping(*AIProcess_GetOccupiedFurniture(pCurrentProcess, &hFurniture) != 0);
        // Q14: cast only to pass the parameter type the shared map gives this helper.
        bWaiting = HasOptionalByteAt8Offset4B7(reinterpret_cast<const unsigned char* const*>(pCurrentProcess));
    }
    // Q14: outer zero test kept on purpose (game tests 0 before the case ladder); same logic, shapes code only.
    if (nInteractingState != 0) {
    switch (static_cast<int>(nInteractingState)) {
    case 1:
        if (bSleep)
            eState = bWaiting ? SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM : SIT_SLEEP_STATE_WANT_TO_SLEEP;
        else
            eState = bWaiting ? SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM : SIT_SLEEP_STATE_WANT_TO_SIT;
        break;
    case 2:
        eState = bSleep ? SIT_SLEEP_STATE_IS_SLEEPING : SIT_SLEEP_STATE_IS_SITTING;
        break;
    case 3:
        eState = bSleep ? SIT_SLEEP_STATE_WANT_TO_WAKE : SIT_SLEEP_STATE_WANT_TO_STAND;
        break;
    }
    }
    return eState;
}
}   // namespace ns_Actor_DoGetSitSleepState

// @f4 0x140dc2bc0
namespace ns_Actor_DoGetRotationSpeed {
// Actor_DoGetRotationSpeed: Actor, virtual function slot 8: fills a_angles with the default angles, then,
// when the actor has a movement controller, with its current x, y and z angles.

struct AngleTriple
{
    float x;
    float y;
    float z;
};

extern AngleTriple NiPoint3_ZERO_2;

struct ActorMovement
{
    float AIProcess_GetPitchRotationSpeed();
    float AIProcess_GetRollRotationSpeed();
    float AIProcess_GetHeadingRotationSpeed();
};

class AngleActor
{
public:
    void Actor_DoGetRotationSpeed(AngleTriple* a_angles);

    unsigned char pad000[0x1d8];
    ActorMovement* movement;
};

void AngleActor::Actor_DoGetRotationSpeed(AngleTriple* a_angles)
{
    a_angles->x = NiPoint3_ZERO_2.x;
    a_angles->y = NiPoint3_ZERO_2.y;
    a_angles->z = NiPoint3_ZERO_2.z;
    if (movement) {
        a_angles->x = movement->AIProcess_GetPitchRotationSpeed();
        a_angles->y = movement->AIProcess_GetRollRotationSpeed();
        a_angles->z = movement->AIProcess_GetHeadingRotationSpeed();
    }
}
}   // namespace ns_Actor_DoGetRotationSpeed

// @f4 0x140dc3010
namespace ns_Actor_SetInIronSightsImpl {
struct Event { char pad[8]; };
extern Event FixedStrings_strSyncSightedState;
struct ActorMain { void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(Event*, unsigned int); };
struct ActorSub {
    void ActorState_SetGunState(unsigned int, unsigned char);
    bool Actor_SetInIronSightsImpl(unsigned char value);
};
bool ActorSub::Actor_SetInIronSightsImpl(unsigned char value) {
    ActorState_SetGunState(6, value);
    ((ActorMain*)((char*)this - 0xe0))->IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&FixedStrings_strSyncSightedState, value != 0);
    return true;
}
}   // namespace ns_Actor_SetInIronSightsImpl

// @f4 0x140dc3060
namespace ns_Actor_DoGetNumericID {
// Actor, virtual function slot 1 of the base subobject at Actor + 0x114.
// The incoming pointer sits 0x114 bytes inside the Actor; the value read is
// the first dword of the Actor itself.
int32_t Actor_DoGetNumericID(void* subobject)
{
    return *reinterpret_cast<int32_t*>(static_cast<char*>(subobject) - 0x114);
}
}   // namespace ns_Actor_DoGetNumericID

// @f4 0x140dc3070
namespace ns_Actor_DoGetPathingLocation {
extern uint64_t BSTSingletonSDMBase_pinstanceS_3;
uint64_t Pathing_MakePathingLocation_Actor(uint64_t, uint64_t, uint64_t);
void BSPathingLocation_operator_assign(uint64_t, uint64_t);
void BSPathingLocation_dtor(uint64_t);

void Actor_DoGetPathingLocation(int64_t argument1,uint64_t argument2)

{
  uint64_t value1;
  uint8_t value2 [48];

  value1 = Pathing_MakePathingLocation_Actor((uint64_t)(BSTSingletonSDMBase_pinstanceS_3),(uint64_t)(value2),(uint64_t)(argument1 + -0x128));
  BSPathingLocation_operator_assign((uint64_t)(argument2),(uint64_t)(value1));
  BSPathingLocation_dtor((uint64_t)(value2));
  return;
}
}   // namespace ns_Actor_DoGetPathingLocation

// @f4 0x140dc30c0
namespace ns_Actor_DoGetLocation {
// src: REASONED copies the observed fields in order.
void CopyDwordMinus58To0AndMinus54To4AndMinus50To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[-22];
    dest[1] = src[-21];
    dest[2] = src[-20];
}
}   // namespace ns_Actor_DoGetLocation

// @f4 0x140dc3110
namespace ns_Actor_DoGetMovementRotation {
struct ActorProcess;

struct Point3
{
    float x;
    float y;
    float z;
};

struct Actor
{
    uint8_t referenceState[0x1d8];
    ActorProcess* process;
};

extern const Point3 NiPoint3_ZERO_2;
const Point3* AIProcess_GetMovementRotation(ActorProcess*);

void Actor_DoGetMovementRotation(const Actor* actor, Point3& position)
{
    ActorProcess* process = actor->process;
    position = process ? *AIProcess_GetMovementRotation(process) : NiPoint3_ZERO_2;
}
}   // namespace ns_Actor_DoGetMovementRotation

// @f4 0x140dc3160
namespace ns_Actor_DoGetMovementSpeed {
bool Actor_IsOnMount(void* self);
float AIProcess_GetDesiredSpeed(void* object);

struct ComponentHost {
    char unk000[0x1d8];
    void* extra;
};

struct ComponentView {
    char unk000[0x300];
    void* object;
};

float Actor_DoGetMovementSpeed(ComponentHost* host)
{
    ComponentView* view = (ComponentView*)((char*)host - 0x128);
    if (host->extra != 0 && !Actor_IsOnMount(view)) {
        return AIProcess_GetDesiredSpeed(view->object);
    }
    return 0.0f;
}
}   // namespace ns_Actor_DoGetMovementSpeed

// @f4 0x140dc31b0
namespace ns_Actor_DoGetAnimationSpeed {
extern "C" __m128 AIProcess_GetAnimationSpeed(void* self);

extern "C" __m128 Actor_DoGetAnimationSpeed(void* self)
{
    void* ptr = *(void**)((uint8_t*)self + 0x1d8);

    if (ptr != nullptr)
    {
        return AIProcess_GetAnimationSpeed(ptr);
    }

    return _mm_setzero_ps();
}
}   // namespace ns_Actor_DoGetAnimationSpeed

// @f4 0x140dc32c0
namespace ns_Actor_DoGetCurrentMaxSpeeds {
namespace Movement
{
    // src: PC_PDB_2019
    struct MaxSpeeds
    {
        void ModifyTranslationSpeeds(float multiplier);

        // src: reasoned from the translation and rotation speed modifiers
        void ModifySpeeds(float multiplier)
        {
            for (size_t row = 0; row < 7; ++row) {
                for (size_t direction = 0; direction < 4; ++direction) {
                    Speeds[row][direction] *= multiplier;
                }
            }
        }

        float Speeds[7][4];
    };
}

// src: PC_PDB_2019
class AIProcess
{
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& maxSpeeds) const;
};

// src: PC_PDB_2019
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

private:
    // The Actor layout gives the extent of this base subobject.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    // The Actor layout gives the extent of this base subobject.
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019
class ActorState
{
protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const = 0;

private:
    uint64_t : 64;
};

// src: PC_PDB_2019
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019
class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

// src: PC_PDB_2019
template <class Event>
class BSTEventSource
{
    // src: reasoned from the allocator and count in the event arrays
    struct SinkArray
    {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase count;
    };

    BSSpinLock lock;  // src: reasoned from the event dispatcher layout
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

class TESForm;
class BGSLocation;

// src: PC_PDB_2019
class Actor :
    public TESObjectREFR,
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
    bool IsMobile() const;
    bool CanMove() const;
    bool ComputeCurrentMaxSpeeds(Movement::MaxSpeeds& maxSpeeds) const;

protected:
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const;

private:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc32c0
bool Actor::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arRetMaxSpeeds) const
{
    bool haveSpeeds = false;
    const AIProcess* process = pCurrentProcess;
    if (process && process->GetCachedMovementSpeeds(arRetMaxSpeeds)) {
        haveSpeeds = true;
    } else {
        haveSpeeds = ComputeCurrentMaxSpeeds(arRetMaxSpeeds);
    }

    if (!IsMobile()) {
        arRetMaxSpeeds.ModifySpeeds(0.0f);
    } else if (!CanMove()) {
        arRetMaxSpeeds.ModifyTranslationSpeeds(0.0f);
    }
    return haveSpeeds;
}
}   // namespace ns_Actor_DoGetCurrentMaxSpeeds

// @f4 0x140dc33b0
namespace ns_Actor_DoGetMovementHeight {
class ActorPrimaryBase {
public:
    virtual ~ActorPrimaryBase();
    char pad[0x120];
};

class ActorMovementStateBase {
public:
    virtual ~ActorMovementStateBase();
protected:
    virtual float DoGetMovementHeight() const;
};

class Actor : public ActorPrimaryBase, public ActorMovementStateBase {
public:
    float GetHeight() const;
protected:
    virtual float DoGetMovementHeight() const;
};

// src: PC_PDB_2019 0x140dc33b0
float Actor::DoGetMovementHeight() const {
    return GetHeight();
}
}   // namespace ns_Actor_DoGetMovementHeight

// @f4 0x140dc33d0
namespace ns_Actor_DoGetMovementPitch {
char* AIProcess_GetCharController(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float Actor_DoGetMovementPitch(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1D8));
    if (value1 != 0) {
        char* result2 = AIProcess_GetCharController(value1);
        if (result2 != 0) {
            float value3 = *reinterpret_cast<float*>((result2 + 0x334));
            return value3;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace ns_Actor_DoGetMovementPitch

// @f4 0x140dc3410
namespace ns_Actor_DoGetLookingLocation {
extern "C" void Actor_DoGetLookingLocation(void* self, void* out)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* o = reinterpret_cast<uint8_t*>(out);
    *reinterpret_cast<uint32_t*>(o) = *reinterpret_cast<uint32_t*>(p - 0x58);
    *reinterpret_cast<uint32_t*>(o + 4) = *reinterpret_cast<uint32_t*>(p - 0x54);
    *reinterpret_cast<uint32_t*>(o + 8) = *reinterpret_cast<uint32_t*>(p - 0x50);
    void** vtable = *reinterpret_cast<void***>(p);
    typedef float (*FUN_VTABLE_FUNC)(void*);
    float result = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x80 / 8])(p);
    *reinterpret_cast<float*>(o + 8) = result + *reinterpret_cast<float*>(o + 8);
}
}   // namespace ns_Actor_DoGetLookingLocation

// @f4 0x140dc3530
namespace ns_Actor_DoGetPathingRadius {
struct Actor;
struct ActorData;
struct ActorComponent;

struct ActorData {
    uint8_t pad0[0x4];
    float radius; // +0x4
    uint8_t pad8[0x24];
    uint32_t flags; // +0x2c
};

struct ActorComponent {
    void* vtbl; // +0x0
    uint8_t pad8[0x50];
    ActorData* owner; // +0x58

    ActorData* QOwner() const;
};

inline ActorData* ActorComponent::QOwner() const
{
    return owner;
}

struct ActorRef {
    uint8_t pad0[0x1d8];
    ActorComponent* component; // +0x1d8
};

const float real_3f000000 = 0.5f;
const float real_40a00000 = 5.0f;

float Actor_CalculateCachedWidth(const Actor* apActor);

float Actor_DoGetPathingRadius(const ActorRef* self)
{
    const Actor* actor = (const Actor*)((const uint8_t*)self - 0x128);
    ActorData* data = self->component ? self->component->QOwner() : NULL;
    float radius;
    if (data != nullptr && ((uint8_t)~(data->flags >> 1) & 1) == 0)
        radius = data->radius;
    else
        radius = Actor_CalculateCachedWidth(actor);
    return radius * real_3f000000 + real_40a00000;
}
}   // namespace ns_Actor_DoGetPathingRadius

// @f4 0x140dc3590
namespace ns_Actor_DoMakeDefaultMovementParameters {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MovementParameters_vftable[];
extern float DefaultMovementParametersS_MaxRotationSpeedMult_x_Actor;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_y_Actor;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_z_Actor;
extern float DefaultMovementParametersS_fMaxSpeed_Actor;
extern float DefaultMovementParametersS_fAcceleration_Actor;
extern float DefaultMovementParametersS_fDeceleration_Actor;
extern float DefaultMovementParametersS_fAngleAcceleration_Actor;

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);

struct SmartPtrBase
{
    virtual void Release(int);
    long refCount;
};

struct MovementParameters
{
    void* vtable;
    long refCount;
    uint8_t padc[0x4];
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
};

struct SmartPtr
{
    MovementParameters* ptr;
};

class Actor
{
public:
    bool DoMakeDefaultMovementParameters(SmartPtr& a);
};

bool Actor::DoMakeDefaultMovementParameters(SmartPtr& a)
{
    float f6 = DefaultMovementParametersS_MaxRotationSpeedMult_x_Actor;
    float f7 = DefaultMovementParametersS_MaxRotationSpeedMult_y_Actor;
    float f8 = DefaultMovementParametersS_MaxRotationSpeedMult_z_Actor;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    MovementParameters* p = (MovementParameters*)mem;
    if (p != 0)
    {
        float f3 = DefaultMovementParametersS_fAngleAcceleration_Actor;
        float f2 = DefaultMovementParametersS_fDeceleration_Actor;
        float f1 = DefaultMovementParametersS_fAcceleration_Actor;
        void* vt = MovementParameters_vftable;
        float f0 = DefaultMovementParametersS_fMaxSpeed_Actor;
        p->refCount = 0;
        (&p->vtable)[0] = vt;
        p->f10 = f6;
        p->f14 = f7;
        p->f18 = f8;
        (&p->f1c)[0] = f0;
        (&p->f20)[0] = f1;
        (&p->f24)[0] = f2;
        (&p->f28)[0] = f3;
    }
    MovementParameters* old = a.ptr;
    if (p != old)
    {
        if (p != 0)
        {
            _InterlockedIncrement(&p->refCount);
        }
        a.ptr = p;
        if (old != 0)
        {
            if (_InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
            {
                ((SmartPtrBase*)old)->Release(1);
            }
        }
    }
    return true;
}
}   // namespace ns_Actor_DoMakeDefaultMovementParameters

// @f4 0x140dc36a0
namespace ns_Actor_DoGetDefaultMovementParameters {
extern char DefaultMovementParametersS_Actor;

class BGSProcedureRangeExecState
{
public:
    const void* Actor_DoGetDefaultMovementParameters() const;
};

const void* BGSProcedureRangeExecState::Actor_DoGetDefaultMovementParameters() const
{
    return &DefaultMovementParametersS_Actor;
}
}   // namespace ns_Actor_DoGetDefaultMovementParameters

// @f4 0x140dc36b0
namespace ns_Actor_DoGetMovementRadius {
class ActorState;
class MagicTarget;
class Object;

class ActorState {
public:
    uint8_t pad0[0x2c];
    uint8_t flags; // +0x2c
};

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    float value; // +0x0
    uint8_t pad4[0x28];
    uint8_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

extern "C" float Actor_CalculateCachedRadius(ActorState* state);

float Actor_DoGetMovementRadius(Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj) {
        uint8_t flag = (uint8_t)~obj->flags;
        if ((flag & 1) == 0) {
            return obj->value;
        }
    }
    return Actor_CalculateCachedRadius(state);
}
}   // namespace ns_Actor_DoGetMovementRadius

// @f4 0x140dc36f0
namespace ns_Actor_DoGetMovementWidth {
class Object;
class ActorState;

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    uint8_t pad0[0x4];
    float value; // +0x4
    uint8_t padc[0x24];
    uint32_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

float Actor_CalculateCachedWidth(ActorState* state);

float Actor_DoGetMovementWidth(Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj != 0 && (static_cast<uint8_t>(~(obj->flags >> 1)) & 1) == 0) {
        return obj->value;
    }
    return Actor_CalculateCachedWidth(state);
}
}   // namespace ns_Actor_DoGetMovementWidth

// @f4 0x140dc3730
namespace ns_Actor_DoGetMovementLength {
class Object;
class ActorState;

class MagicTarget {
public:
    uint8_t pad0[0x58];
    Object* obj; // +0x58

    Object* QObject() const;
};

inline Object* MagicTarget::QObject() const
{
    return obj;
}

class Object {
public:
    uint8_t pad0[0x8];
    float value; // +0x8
    uint8_t padc[0x20];
    uint32_t flags; // +0x2c
};

class Actor {
public:
    uint8_t pad0[0x1d8];
    MagicTarget* target; // +0x1d8
};

float Actor_CalculateCachedLength(ActorState* state);

float Actor_DoGetMovementLength(Actor* actor)
{
    ActorState* state = (ActorState*)((uint8_t*)actor - 0x128);
    MagicTarget* target = actor->target;
    Object* obj = target ? target->QObject() : NULL;
    if (obj != 0 && (static_cast<uint8_t>(~(obj->flags >> 2)) & 1) == 0) {
        return obj->value;
    }
    return Actor_CalculateCachedLength(state);
}
}   // namespace ns_Actor_DoGetMovementLength

// @f4 0x140dc3770
namespace ns_Actor_DoGetFlightAngleGain {
// src: PC_PDB_2019 0x140dc3770
// Actor::DoGetFlightAngleGain (virtual slot 20 of the ActorState base at +0x128)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace Movement
{
    // named namespace-scope const (not a bare literal): the ctor store goes through a register copy
    static const float DEFAULT_FLIGHT_ANGLE_GAIN = 0.1f;
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }
        float Speeds[7][4];
    };

    struct TypeData
    {
        TypeData() : floatHeight(0.0f), flightAngleGain(DEFAULT_FLIGHT_ANGLE_GAIN) {}
        BSFixedString typeName;   // 0x00
        MaxSpeeds defaultData;    // 0x08
        float floatHeight;        // 0x78
        float flightAngleGain;    // 0x7c
    };
}

class AIProcess;
class BGSMovementType;
class TESRace;
class Actor;

extern "C" bool AIProcess_GetCachedMovementType(const AIProcess* apProcess, Movement::TypeData& arData);
extern "C" const BGSMovementType* Actor_GetMovementType(const Actor* apActor);
extern "C" bool TESRace_GetMovementTypeDataForMovementType(const TESRace* apRace, const BGSMovementType* apType, Movement::TypeData& arData);
extern "C" void Actor_ModifyMovementTypeBasedOnCurrentState(const Actor* apActor, Movement::TypeData& arData);

class ActorState
{
public:
    char pad0[0x1d8];
    AIProcess* pCurrentProcess;   // Actor+0x300
    char pad1[0x2f0 - 0x1e0];
    TESRace* pRace;               // Actor+0x418
};

float Actor_DoGetFlightAngleGain(const ActorState* apThis)
{
    float fGain = Movement::DEFAULT_FLIGHT_ANGLE_GAIN;
    Movement::TypeData movementType;
    const Actor* pActor = (const Actor*)((const char*)apThis - 0x128);
    if (apThis->pCurrentProcess && AIProcess_GetCachedMovementType(apThis->pCurrentProcess, movementType))
    {
        fGain = movementType.flightAngleGain;
    }
    else
    {
        const BGSMovementType* pType = Actor_GetMovementType(pActor);
        if (pType && apThis->pRace && TESRace_GetMovementTypeDataForMovementType(apThis->pRace, pType, movementType))
        {
            Actor_ModifyMovementTypeBasedOnCurrentState(pActor, movementType);
            fGain = movementType.flightAngleGain;
        }
    }
    return fGain;
}
}   // namespace ns_Actor_DoGetFlightAngleGain

// @f4 0x140dc3850
namespace ns_Actor_DoGetCharacterState {
char* AIProcess_GetCharController(char*);
uint32_t hknpCharacterContext_getState(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t Actor_DoGetCharacterState(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x1D8));
    if (value1 != 0) {
        char* result2 = AIProcess_GetCharController(value1);
        if (result2 != 0) {
            return hknpCharacterContext_getState((result2 + 0x2A0));
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_Actor_DoGetCharacterState

// @f4 0x140dc3890
namespace ns_Actor_DoGetUseVelocityObstacles {
extern bool bUseVelocityObstaclesSC_uValue_str;

struct Actor_DoGetUseVelocityObstacles_Data
{
    uint8_t unk00[0x1d8];
    uint8_t flag : 1; // 0x1d8
    uint8_t unkHigh : 7;
};

// Reasoned: when enabled, whether the data (0x2f0) has flag bit 0 (0x1d8) set.
struct Actor_DoGetUseVelocityObstacles_Object
{
    bool Actor_DoGetUseVelocityObstacles() const;

    uint8_t             unk00[0x2f0];
    Actor_DoGetUseVelocityObstacles_Data* data; // 0x2f0
};

bool Actor_DoGetUseVelocityObstacles_Object::Actor_DoGetUseVelocityObstacles() const
{
    bool result = bUseVelocityObstaclesSC_uValue_str;
    if (result && data)
        result = data->flag;
    return result;
}
}   // namespace ns_Actor_DoGetUseVelocityObstacles

// @f4 0x140dc38c0
namespace ns_Actor_DoGetCollisionFilter {
struct ProcessData;

struct HighProcess {
    uint32_t* bhkNPCollisionObject_GetCollisionFilterInfo(uint32_t* handle);
};

HighProcess* AIProcess_GetCharController(ProcessData* data);

struct ActorProcess {
    uint32_t Actor_DoGetCollisionFilter();

    uint8_t unk00[0x1d8];
    ProcessData* data;
};

// Handle of the process target, or 0.
uint32_t ActorProcess::Actor_DoGetCollisionFilter() {
    uint32_t handle;
    const uint32_t* result;
    HighProcess* process;
    if (data && (process = AIProcess_GetCharController(data)) != 0) {
        result = process->bhkNPCollisionObject_GetCollisionFilterInfo(&handle);
    } else {
        result = &handle;
        handle = 0;
    }
    return *result;
}
}   // namespace ns_Actor_DoGetCollisionFilter

// @f4 0x140dc3910
namespace ns_Actor_DoCanRotate {
struct IMovementQueryInterface {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bool IsRotationBlocked() const;
};

struct MovementControllerNPC {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementQueryInterface* QueryInterface(const void* pID) const;
};

extern const char IMovementMotionDrivenControl_TypeString;

class Actor {
protected:
    virtual bool DoCanRotate() const;

public:
    unsigned int uiFlags1;
    char pad1[0x1a8 - 0x0c];
    unsigned int m_uFlags;
    char pad2[0x1f0 - 0x1a8 - 4];
    MovementControllerNPC* spMovementController;

    bool IsFlag4Set() const { return ((m_uFlags >> 4) & 1) != 0; }
};

// src: PC_PDB_2019 0x140dc3910
bool Actor::DoCanRotate() const
{
    IMovementQueryInterface* pIface;
    unsigned int blocked =
        (IsFlag4Set() || (((uiFlags1 >> 21) & 0xf) != 0 && ((uiFlags1 >> 21) & 0xf) != 7)) &&
        (!spMovementController ||
         !(pIface = spMovementController->QueryInterface(&IMovementMotionDrivenControl_TypeString)) ||
         pIface->IsRotationBlocked());

    return (blocked & 0xff) == 0;
}
}   // namespace ns_Actor_DoCanRotate

// @f4 0x140dc3990
namespace ns_Actor_DoUpdatePathingRequest {
struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
};

struct Request {
    char pad0[8];
    PathingLocation location;           // 0x10
    float value;                        // 0x40
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

void BSPathingLocation_ctor_void(PathingLocation*);
void BSPathingLocation_dtor(PathingLocation*);
void BSPathingLocation_operator_assign(PathingLocation*, const PathingLocation&);

class Actor {
public:
    virtual void v0();
    virtual void v1();
    virtual void GetLocation(PathingLocation* out);
    bool Actor_DoUpdatePathingRequest(Request** request);
};

float IMovementState_GetMovementHeading(Actor* actor);

bool Actor::Actor_DoUpdatePathingRequest(Request** request)
{
    PathingLocation loc;
    BSPathingLocation_ctor_void(&loc);
    GetLocation(&loc);
    Request* r = *request;
    uint8_t status = r->location.status;
    BSPathingLocation_operator_assign(&r->location, loc);
    r->location.status = status;
    r = *request;
    PathingLocation* l = &r->location;
    r->value = IMovementState_GetMovementHeading(this);
    l->status &= 0xfd;
    l->status |= 1;
    bool result = (*request)->v7();
    BSPathingLocation_dtor(&loc);
    return result;
}
}   // namespace ns_Actor_DoUpdatePathingRequest

// @f4 0x140dc3a30
namespace ns_Actor_DoGetFaceTargetSource {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (NiMatrix3, reduced)
class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& arZAngle, float& arXAngle, float& arYAngle) const throw();

    float entry[3][4];
};

// src: PC_PDB_2019 (NiTransform)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 00
    NiPoint3 m_Translate;    // 30
    float m_fScale;          // 3c
};

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    char pad08[0x70 - 0x08];
    NiTransform m_kWorld;    // 70
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    NiAVObject* GetFaceTargetSourceNode() const throw();
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    NiPoint3 Angle;          // 00
    char pad0c[4];
    NiPoint3 Location;       // 10
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    char pad08[0xc0 - 0x08];
    OBJ_REFR data;           // c0
    char pade0[0x110 - 0xe0];
};

// src: PC_PDB_2019 (MagicTarget, reduced)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    char pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (ActorState, reduced): the movement-state interface of an actor
class ActorState
{
public:
    virtual ~ActorState();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const = 0;   // 26
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void Actor_DoGetLookingLocation(NiPoint3& arLocation) const throw();                               // 30

    unsigned int moveMode : 14;   // 08
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int pad08 : 11;
    unsigned int flags0C;         // 0c
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
protected:
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const;

public:
    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;   // 300
};

// src: PC_PDB_2019 0x140dc3a30
void Actor::DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3& arOrientation) const
{
    NiAVObject* pNode = 0;
    if (pCurrentProcess)
        pNode = pCurrentProcess->GetFaceTargetSourceNode();
    if (pNode)
    {
        arLocation = pNode->m_kWorld.m_Translate;
        if (flyState == 0 || flyState == 5)
            arOrientation = data.Angle;
        else
            pNode->m_kWorld.m_Rotate.ToEulerAnglesZXY(arOrientation.z, arOrientation.x, arOrientation.y);
    }
    else
    {
        Actor_DoGetLookingLocation(arLocation);
        arOrientation = data.Angle;
    }
}
}   // namespace ns_Actor_DoGetFaceTargetSource

// @f4 0x140dc3af0
namespace ns_Actor_DoGetFaceTargetAllowRoll {
struct TargetStruct
{
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" bool Actor_DoGetFaceTargetAllowRoll(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}
}   // namespace ns_Actor_DoGetFaceTargetAllowRoll

// @f4 0x140dc3bf0
namespace ns_Actor_DoGetMaxAngles {
extern float DEG_90_Actor;
extern float DEG_360_Actor;
extern float DEG_TO_RAD_Actor;
extern float fPlayerFlyingMountMaxPitch_uValue_str;
extern float fPlayerFlyingMountMaxRoll_uValue_str;

struct Actor;

extern Actor* pPlayer_2;

uint8_t Actor_IsBeingRiddenBy(Actor*, Actor*);

void Actor_DoGetMaxAngles(Actor* a, float* out)
{
    float* __restrict rbx = out;
    float xmm0 = DEG_90_Actor;
    void* rax = *(void**)((uint8_t*)a + 752);
    out[0] = xmm0;
    out[1] = xmm0;
    xmm0 = DEG_360_Actor;
    out[2] = xmm0;
    if (rax) {
        float xmm1 = DEG_TO_RAD_Actor;
        xmm0 = xmm1;
        xmm0 *= *(float*)((uint8_t*)rax + 0x270);
        out[0] = xmm0;
        xmm1 *= *(float*)((uint8_t*)rax + 0x274);
        out[1] = xmm1;
    }
    uint32_t eax = *(uint32_t*)((uint8_t*)a + 8);
    eax = (eax >> 14) & 7;
    if (eax != 0 && 5 != eax) {
        Actor* rcx = (Actor*)((uint8_t*)a - 0x128);
        if (Actor_IsBeingRiddenBy(rcx, pPlayer_2)) {
            xmm0 = fPlayerFlyingMountMaxPitch_uValue_str;
            xmm0 *= DEG_TO_RAD_Actor;
            rbx[0] = xmm0;
            xmm0 = fPlayerFlyingMountMaxRoll_uValue_str;
            xmm0 *= DEG_TO_RAD_Actor;
            rbx[1] = xmm0;
        }
    }
}
}   // namespace ns_Actor_DoGetMaxAngles

// @f4 0x140dc3cb0
namespace ns_Actor_DoIsHovering {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Actor_DoIsHovering(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    uint32_t value2 = value1 & 0x1c000;
    bool value3 = value2 == 0xC000;
    return value3;
}
}   // namespace ns_Actor_DoIsHovering

// @f4 0x140dc3e90
namespace ns_Actor_IntegrateFactionArrays {
class BSExtraData;
class ExtraDataList;

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);
void FactionUtil_IntegrateFactionArrays(void* dest, void* source, void* extra) throw();
void FactionUtil_CopyFactionArray(void* dest, void* source) throw();

class FactionHolder
{
public:
    char pad00[0xb8];
    char block[0x28];                 // 0xb8
};

class FactionOwner
{
public:
    // src: reasoned name
    void Actor_IntegrateFactionArrays(void* dest);

    char pad00[0xe0];
    FactionHolder* holder;            // 0xe0
    char pade8[0x18];
    ExtraDataList* extraList;         // 0x100
};

void FactionOwner::Actor_IntegrateFactionArrays(void* dest)
{
    char* block = holder->block;
    ExtraDataList* list = extraList;
    char* extra = (char*)GetFactionChangesExtraData(list);
    if (extra)
        FactionUtil_IntegrateFactionArrays(dest, block, extra + 0x20);
    else
        FactionUtil_CopyFactionArray(dest, block);
}
}   // namespace ns_Actor_IntegrateFactionArrays

// @f4 0x140dc3ef0
namespace ns_Actor_GetSpeedBaseFromMoveMode {
// The sub-object the value is applied to.  src: reasoned name
struct ValueTarget {
    char pad00[0x128];
};

// The object that owns the sub-object.  src: reasoned name
struct ValueOwner {
    char pad00[0x128];
    ValueTarget target;  // +0x128
};

// Produces the current value.  src: reasoned name
extern "C" float Actor_GetNormalizedSpeedFromMoveMode(ValueOwner* self);

// Applies the value to the sub-object.  src: reasoned name
extern "C" void IMovementState_DenormalizeSpeed(ValueTarget* target, float value);

// Recomputes the owner's value and applies it.  src: reasoned name
void Actor_GetSpeedBaseFromMoveMode(ValueOwner* self)
{
    float value = Actor_GetNormalizedSpeedFromMoveMode(self);

    IMovementState_DenormalizeSpeed(&self->target, value);
}
}   // namespace ns_Actor_GetSpeedBaseFromMoveMode

// @f4 0x140dc4040
namespace ns_Actor_FindHorsetoRide {
void ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor(char*, void*);
extern char* BSTSingletonSDMBase_pinstanceS_15;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* Actor_FindHorsetoRide(char* arg0, uint8_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = arg0;
    char* value1 = BSTSingletonSDMBase_pinstanceS_15;
    out1.f10 = arg1;
    out1.f8 = 0x0;
    ProcessLists_ForHighProcessArray_FindHorsetoRideFunctor(value1, &out1);
    char* value3 = out1.f8;
    return value3;
}
}   // namespace ns_Actor_FindHorsetoRide

// @f4 0x140dc4080
namespace ns_Actor_GetAnimationGraphManagerImpl {
struct Part;
bool AIProcess_GetAnimationGraphManager(Part* part);

// An object with an optional part at +0x2b8.  src: reasoned name
struct Owner {
    char unknown000[0x2b8];
    Part* part;

    bool Actor_GetAnimationGraphManagerImpl();
};

// Hands the part on when there is one.
bool Owner::Actor_GetAnimationGraphManagerImpl()
{
    if (part)
        return AIProcess_GetAnimationGraphManager(part);
    return false;
}
}   // namespace ns_Actor_GetAnimationGraphManagerImpl

// @f4 0x140dc4200
namespace ns_Actor_NotifyAnimationGraphImpl {
void IAnimationGraphManagerHolder_NotifyAnimationGraphImpl();

void Actor_NotifyAnimationGraphImpl(void)
{
    IAnimationGraphManagerHolder_NotifyAnimationGraphImpl();
    return;
}
}   // namespace ns_Actor_NotifyAnimationGraphImpl

// @f4 0x140dc4210
namespace ns_Actor_GetGraphVariableCacheSize {
// mov eax, dword ptr [rip -> uiAnimationVariableCacheSizeS_uValue_str]. // src: reasoned name

extern "C" { extern int uiAnimationVariableCacheSizeS_uValue_str; }

int Actor_GetGraphVariableCacheSize(void)
{
    return uiAnimationVariableCacheSizeS_uValue_str;
}
}   // namespace ns_Actor_GetGraphVariableCacheSize

// @f4 0x140dc4220
namespace ns_Actor_GetGraphVariableImpl_BSFixedString_bool {
struct ActorProcess;
struct ProcessData;

ProcessData* AIProcess_GetVariableCache(ActorProcess* process);
bool BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_bool(ProcessData* data, void* first, void* second);

// The parts of Actor this function needs.
struct Actor
{
    uint8_t pad000[0x2b8];
    ActorProcess* currentProcess;  // 0x2b8

    bool GetGraphVariableImpl(void* first, void* second);
};

// Forwards the query to the actor's process data, failing when there is none.
bool Actor::GetGraphVariableImpl(void* first, void* second)
{
    if (currentProcess)
    {
        ProcessData* data = AIProcess_GetVariableCache(currentProcess);
        if (data && BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_bool(data, first, second))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_BSFixedString_bool

// @f4 0x140dc4280
namespace ns_Actor_GetGraphVariableImpl_BSFixedString_int {
struct ProcessState;
struct ProcessData;
struct QueryInput;
struct QueryResult;

struct Actor
{
    char actorState[0x2b8];
    ProcessState* process;

    bool GetGraphVariableImpl(const QueryInput* input, QueryResult* result);
};

ProcessData* AIProcess_GetVariableCache(ProcessState* process);
bool BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_int(ProcessData* data, const QueryInput* input, QueryResult* result);

bool Actor::GetGraphVariableImpl(const QueryInput* input, QueryResult* result)
{
    if (process)
    {
        ProcessData* data = AIProcess_GetVariableCache(process);
        if (data && BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_int(data, input, result))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_BSFixedString_int

// @f4 0x140dc42e0
namespace ns_Actor_GetGraphVariableImpl_BSFixedString_float {
// src: PDB 1.10.155

struct AIProcess;
class BSAnimationGraphVariableCache;
class BSFixedString;

extern BSAnimationGraphVariableCache* AIProcess_GetVariableCache(AIProcess* process);
extern bool BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_float(BSAnimationGraphVariableCache* cache, const BSFixedString* variable, float* outValue);

class Actor
{
public:
	char pad[0x2B8];
	AIProcess* pCurrentProcess; // 0x2B8

	// src: PDB 1.10.155
	bool GetGraphVariableImpl(const BSFixedString* arVariable, float* arfOut);
};

bool Actor::GetGraphVariableImpl(const BSFixedString* arVariable, float* arfOut)
{
	AIProcess* process = pCurrentProcess;
	if (process != nullptr)
	{
		BSAnimationGraphVariableCache* variableCache = AIProcess_GetVariableCache(process);
		if (variableCache != nullptr && BSAnimationGraphVariableCache_GetGraphVariable_BSFixedString_float(variableCache, arVariable, arfOut))
		{
			return true;
		}
	}
	return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_BSFixedString_float

// @f4 0x140dc4340
namespace ns_Actor_GetGraphVariableImpl_u_int_float {
// The actor's manager object and the target the call is forwarded to.
struct Object;

// The part of the actor this function reads.  src: RTTI (Actor, virtual slot 16)
struct Actor
{
    unsigned char pad00[0x2b8];
    Object* manager;   // 0x2b8
};

extern "C" Object* AIProcess_GetVariableCache(Object* manager);
extern "C" bool BSAnimationGraphVariableCache_GetGraphVariable_u_int_float(Object* target, uint32_t value, void* argument);

// Forwards the call through the actor's manager.
extern "C" bool Actor_GetGraphVariableImpl_u_int_float(Actor* self, uint32_t value, void* argument)
{
    Object* manager = self->manager;
    Object* target = manager != 0 ? AIProcess_GetVariableCache(manager) : 0;
    return manager != 0 && target != 0 && BSAnimationGraphVariableCache_GetGraphVariable_u_int_float(target, value, argument);
}
}   // namespace ns_Actor_GetGraphVariableImpl_u_int_float

// @f4 0x140dc43a0
namespace ns_Actor_GetGraphVariableImpl_u_int_bool {
extern "C" void* AIProcess_GetVariableCache(void* self);
extern "C" bool BSAnimationGraphVariableCache_GetGraphVariable_u_int_bool(void* self, uint32_t a, void* b);

struct Cls {
    uint8_t unk00[0x2b8];
    void* ptr2b8;
};

extern "C" bool Actor_GetGraphVariableImpl_u_int_bool(Cls* self, uint32_t a, void* b)
{
    void* p = self->ptr2b8;
    if (p != nullptr) {
        void* q = AIProcess_GetVariableCache(p);
        if (q != nullptr) {
            if (BSAnimationGraphVariableCache_GetGraphVariable_u_int_bool(q, a, b)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_u_int_bool

// @f4 0x140dc4400
namespace ns_Actor_GetGraphVariableImpl_u_int_int {
void* AIProcess_GetVariableCache(void* process);

// src: reasoned
struct Data
{
    bool BSAnimationGraphVariableCache_GetGraphVariable_u_int_int(uint32_t id, void* argument);
};

// src: RTTI
class Actor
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual bool GetGraphVariableImpl(uint32_t id, void* argument); // slot 18

    uint8_t unk008[0x2B0];
    void*   process; // 0x2B8
};

// Virtual slot 18: forwards the query to the actor's process data, if any.
bool Actor::GetGraphVariableImpl(uint32_t id, void* argument)
{
    if (process)
    {
        Data* data = static_cast<Data*>(AIProcess_GetVariableCache(process));
        if (data && data->BSAnimationGraphVariableCache_GetGraphVariable_u_int_int(id, argument))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetGraphVariableImpl_u_int_int

// @f4 0x140dc4460
namespace ns_Actor_PreUpdateAnimationGraphManager {
void AnimationFileManagerSingleton_UpdateForManager(char*);
void BSBehaviorGraphSwapSingleton_UpdateForManager(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_89;
extern char* BSTSingletonSDMBase_pinstanceS_100;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_PreUpdateAnimationGraphManager(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = BSTSingletonSDMBase_pinstanceS_89;
        if (value2 != 0) {
            AnimationFileManagerSingleton_UpdateForManager(value2);
        }
        char* value4 = BSTSingletonSDMBase_pinstanceS_100;
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>(arg1);
            BSBehaviorGraphSwapSingleton_UpdateForManager(value4, value5);
        }
        return;
    }
}
}   // namespace ns_Actor_PreUpdateAnimationGraphManager

// @f4 0x140dc44b0
namespace ns_Actor_PreLoadAnimationGraphManager {
struct Task;
struct TaskDispatcher;

extern TaskDispatcher* BSTSingletonSDMBase_pinstanceS_100;

void BSBehaviorGraphSwapSingleton_UpdateForManager(TaskDispatcher* dispatcher, Task* task);

void Actor_PreLoadAnimationGraphManager(void* context, Task* const& task)
{
    if (!task)
        return;
    TaskDispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_100;
    if (dispatcher)
        BSBehaviorGraphSwapSingleton_UpdateForManager(dispatcher, task);
}
}   // namespace ns_Actor_PreLoadAnimationGraphManager

// @f4 0x140dc44d0
namespace ns_Actor_PostLoadAnimationGraphManager {
struct EventManager;
struct EventObject;

extern EventManager* BSTSingletonSDMBase_pinstanceS_89;

void AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager(EventManager* manager, EventObject* object);

struct ActorEventHook
{
    void Actor_PostLoadAnimationGraphManager(EventObject** object);
};

// Forwards the object to the event manager when both exist.
void ActorEventHook::Actor_PostLoadAnimationGraphManager(EventObject** object)
{
    EventObject* current = *object;
    if (current && BSTSingletonSDMBase_pinstanceS_89)
        AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager(BSTSingletonSDMBase_pinstanceS_89, current);
}
}   // namespace ns_Actor_PostLoadAnimationGraphManager

// @f4 0x140dc44f0
namespace ns_Actor_DoPostAnimationChannelUpdate {
void AIProcess_RunQueuedAnimationActionAndAdjustments(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Actor_DoPostAnimationChannelUpdate(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x198));
    if (value1 != 0) {
        AIProcess_RunQueuedAnimationActionAndAdjustments(value1, (arg0 - 0x168));
    }
}
}   // namespace ns_Actor_DoPostAnimationChannelUpdate

// @f4 0x140dc47e0
namespace ns_Actor_ShouldSaveAnimationOnUnloading {
class Actor;

bool Actor_ShouldSaveAnimationOnUnloading(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_ShouldSaveAnimationOnUnloading

// @f4 0x140dc47f0
namespace ns_Actor_ShouldSaveAnimationOnSaving {
class AIProcess
{
public:
    char pad[0xdf];
    uint8_t flag;
};

class Actor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual bool ShouldSaveAnimationOnSaving() const;

    char pad[0x10a - 8];
    uint8_t eModelState;
    char pad2[0x300 - 0x10b];
    AIProcess* pCurrentProcess;
    uint32_t Value() const { return pCurrentProcess ? pCurrentProcess->flag : 1; }
};

// src: PC_PDB_2019 0x140dc47f0
//@@BODY
bool Actor::ShouldSaveAnimationOnSaving() const
{
    return eModelState == 2 && Value() == 0;
}
}   // namespace ns_Actor_ShouldSaveAnimationOnSaving

// @f4 0x140dc4820
namespace ns_Actor_ShouldPerformRevert {
struct Local10;

struct Local10
{
	char pad00[0x8];
};

extern unsigned __int64 tes_2;
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
unsigned char TES_IsHandleInQueuedRefArray(unsigned __int64, unsigned __int64);
unsigned char Actor_ShouldBeRagdolled(unsigned __int64);

unsigned char Actor_ShouldPerformRevert(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned __int64 r0 = TESObjectREFR_GetHandle(auiArg0, &kLocal10);
	unsigned char r1 = TES_IsHandleInQueuedRefArray(tes_2, r0);
	if (!(unsigned char)r1)
	{
	unsigned char r2 = Actor_ShouldBeRagdolled(auiArg0);
	if (!(unsigned char)r2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_ShouldPerformRevert

// @f4 0x140dc4870
namespace ns_Actor_GetBehaviorRootNameOverrides {
struct Object;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char AIProcess_GetSubGraphIdleManagerRoots(unsigned __int64, unsigned int, unsigned __int64);

unsigned char Actor_GetBehaviorRootNameOverrides(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = AIProcess_GetSubGraphIdleManagerRoots(v0, 0, auiArg1);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Actor_GetBehaviorRootNameOverrides

// @f4 0x140dc48b0
namespace ns_Actor_GetBehaviorRootNameReplacement {
void BSReadWriteLock_LockForRead(void* lock) throw();   // BSSpinLock::Lock (the lock's out-of-line acquire)
void BSReadWriteLock_UnlockRead(void* lock) throw();   // BSSpinLock::Unlock (the lock's out-of-line release)

// src: modding community (BSAutoLock: holds the lock for its scope)
struct ActorExtraAutoLock {
    void* lock;

    explicit ActorExtraAutoLock(void* l) throw() : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ActorExtraAutoLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

// src: modding community (ExtraDataList: its data at +8, its lock at +0x20)
struct ActorExtraDataList {
    uint8_t unk00[8];
    uint8_t data[0x18];   // 08
    uint8_t lock[8];      // 20
};

// src: reasoned layout from this function: the extra data of type 0xBB (its target at +0x20)
struct ActorExtraEntry {
    uint8_t unk00[0x20];
    void* target;   // 20
};

// src: RTTI (.?AVActor@@); fields from this function
struct ActorExtraView {
    uint8_t unk000[0x100];
    ActorExtraDataList* extra;   // 100
};

ActorExtraEntry* BaseExtraList_GetExtraData(void* data, uint8_t type) throw();                     // finds the extra data of that type
uint32_t Actor_GetAnimationSex(ActorExtraView* actor) throw();                                // a value for the actor
void TESNPC_GetRootBehaviorGraphName_TESRace_SEX_BSFixedString_bool(void* target, uint32_t value, void* argument, void* extra) throw(); // hands it to the target

// src: RTTI (slot 150 of Actor's vtable); the function's name is not known. Finds the actor's extra data of type
// 0xBB under its lock and, when it has a target, hands the actor's value and the argument to it.
bool Actor_GetBehaviorRootNameReplacement(ActorExtraView* actor, void* argument)
{
    ActorExtraEntry* entry;
    {
        ActorExtraDataList* extra = actor->extra;
        ActorExtraAutoLock locker(extra->lock);
        entry = BaseExtraList_GetExtraData(extra->data, 0xbb);
    }
    if (entry && entry->target) {
        TESNPC_GetRootBehaviorGraphName_TESRace_SEX_BSFixedString_bool(entry->target, Actor_GetAnimationSex(actor), argument, 0);
        return true;
    }
    return false;
}
}   // namespace ns_Actor_GetBehaviorRootNameReplacement

// @f4 0x140dc4940
namespace ns_Actor_GetBehaviorRootData {
struct Actor;
bool TESObjectREFR_GetBehaviorRootData(Actor *actor);
bool AIProcess_GetSubGraphRootData(void *process, unsigned char action, void *result, bool flag);

bool Actor_GetBehaviorRootData(Actor *actor, unsigned char action, void *result)
{
    if (TESObjectREFR_GetBehaviorRootData(actor)) {
        void *process = *reinterpret_cast<void **>(reinterpret_cast<char *>(actor) + 0x300);
        if (process && AIProcess_GetSubGraphRootData(process, action, result, false))
            return true;
    }
    return false;
}
}   // namespace ns_Actor_GetBehaviorRootData

// @f4 0x140dc49b0
namespace ns_Actor_ValidateNewPath {
// Does nothing (an empty override or callback).
void Actor_ValidateNewPath()
{
}
}   // namespace ns_Actor_ValidateNewPath

// @f4 0x140dc6010
namespace ns_ActorKill_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6010 {
public:
    BSTEventSource_140dc6010() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S27_Actor;
extern BSTEventSource_140dc6010 evtSource_Actor_2;
void atexit_ActorKill_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6010* GetEventSource()
{
    if (!(S27_Actor & 1)) {
        S27_Actor |= 1;
        evtSource_Actor_2.BSTEventSource_140dc6010::BSTEventSource_140dc6010();
        atexit_atonexit(atexit_ActorKill_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_2;
}
}   // namespace ns_ActorKill_QEventSource

// @f4 0x140dc60b0
namespace ns_ActorKill_NotifyOfKill {
char* ActorKill_QEventSource();
void BSTEventSource_ActorKill_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorKill_NotifyOfKill(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    char* result1 = ActorKill_QEventSource();
    BSTEventSource_ActorKill_Event_Notify(result1, &out1);
}
}   // namespace ns_ActorKill_NotifyOfKill

// @f4 0x140dc60e0
namespace ns_DisarmedEvent_QEventSource {
// One sink list of an event source: the heap block of the array plus its element count.
// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct DisarmedSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// The event source that every DisarmedEvent register/notify path shares.
// BSTEventSource<DisarmedEvent::Event>.  src: PDB 1.10.155
// The lock fields are aliased so the count can be touched as the volatile word the real
// BSSpinLock has (src: PDB 1.10.155: volatile uiLockCount) and the pair read back whole.
struct DisarmedEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    DisarmedSinkArray pSinksA;               // 0x08
    DisarmedSinkArray pPendingRegistersA;    // 0x20
    DisarmedSinkArray pPendingUnregistersA;  // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

// BSTArrayBase::BSTArrayBase and BSTArrayHeapAllocator::BSTArrayHeapAllocator are not declared in
// BSTArray.h yet; call them by placeholder as free functions taking the object pointer.
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* a);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a);

// The runtime's atexit and the dynamic atexit destructor of the event source below.
int atexit_atonexit(void (*fn)(void));
void atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource(void);

extern DisarmedEventSource evtSource_Actor_3;   // the shared event source
extern unsigned S28_Actor;              // one-shot init guard for it

// DisarmedEvent::`anonymous namespace'::QEventSource: hands out the shared DisarmedEvent event source,
// constructing it on first use.  src: PDB 1.10.155
DisarmedEventSource* DisarmedEvent_QEventSource()
{
    if (S28_Actor & 1)
        return &evtSource_Actor_3;
    S28_Actor |= 1;
    evtSource_Actor_3.mLock.owningThread = 0;
    evtSource_Actor_3.mLockCount = 0;
    (void)evtSource_Actor_3.mLockPair;
    BSTArrayHeapAllocator_ctor(&evtSource_Actor_3.pSinksA);
    BSTArrayBase_ctor(&evtSource_Actor_3.pSinksA);
    BSTArrayHeapAllocator_ctor(&evtSource_Actor_3.pPendingRegistersA);
    BSTArrayBase_ctor(&evtSource_Actor_3.pPendingRegistersA);
    BSTArrayHeapAllocator_ctor(&evtSource_Actor_3.pPendingUnregistersA);
    BSTArrayBase_ctor(&evtSource_Actor_3.pPendingUnregistersA);
    evtSource_Actor_3.cNotifying = 0;
    atexit_atonexit(&atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource);
    return &evtSource_Actor_3;
}
}   // namespace ns_DisarmedEvent_QEventSource

// @f4 0x140dc6180
namespace ns_DisarmedEvent_NotifyOfDisarmedEvent {
char* DisarmedEvent_QEventSource();
void BSTEventSource_DisarmedEvent_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DisarmedEvent_NotifyOfDisarmedEvent(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (arg0 != 0) {
        if (arg1 != 0) {
            out1.f0 = arg0;
            out1.f8 = arg1;
            char* result1 = DisarmedEvent_QEventSource();
            BSTEventSource_DisarmedEvent_Event_Notify(result1, &out1);
        }
    }
}
}   // namespace ns_DisarmedEvent_NotifyOfDisarmedEvent

// @f4 0x140dc61c0
namespace ns_FactionRankChange_QEventSource {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

struct WorkArray
{
    ArrayStorage storage;
    ArrayCount count;
};

struct WorkLock
{
    struct OwnerState
    {
        uint32_t owner;
        uint32_t depth;
    };

    union
    {
        volatile OwnerState state;
        volatile uint64_t status;
    };

    void Reset()
    {
        state.owner = 0;
        state.depth = 0;
        (void)status;
    }
};

struct WorkQueues
{
    WorkLock lock;
    WorkArray pending;
    WorkArray active;
    WorkArray completed;
    bool processing;
};

extern WorkQueues evtSource_Actor_4;
extern uint32_t S29_Actor;

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);
void atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*cleanup)());

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.count);
}

WorkQueues* FactionRankChange_QEventSource()
{
    if (!(S29_Actor & 1))
    {
        S29_Actor |= 1;
        evtSource_Actor_4.lock.Reset();
        InitializeArray(evtSource_Actor_4.pending);
        InitializeArray(evtSource_Actor_4.active);
        InitializeArray(evtSource_Actor_4.completed);
        evtSource_Actor_4.processing = false;
        atexit_atonexit(atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_4;
}
}   // namespace ns_FactionRankChange_QEventSource

// @f4 0x140dc6260
namespace ns_FactionRankChange_NotifyOfFactionRankChange {
char* FactionRankChange_QEventSource();
void BSTEventSource_FactionRankChange_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FactionRankChange_NotifyOfFactionRankChange(char* arg0, char* arg1, uint8_t arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    out1.f10 = arg2;
    char* result1 = FactionRankChange_QEventSource();
    BSTEventSource_FactionRankChange_Event_Notify(result1, &out1);
}
}   // namespace ns_FactionRankChange_NotifyOfFactionRankChange

// @f4 0x140dc6290
namespace ns_AssaultCrime_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6290 {
public:
    BSTEventSource_140dc6290() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S30_Actor;
extern BSTEventSource_140dc6290 evtSource_Actor_5;
void atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6290* GetEventSource()
{
    if (!(S30_Actor & 1)) {
        S30_Actor |= 1;
        evtSource_Actor_5.BSTEventSource_140dc6290::BSTEventSource_140dc6290();
        atexit_atonexit(atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_5;
}
}   // namespace ns_AssaultCrime_QEventSource

// @f4 0x140dc6330
namespace ns_AssaultCrime_NotifyOfAssaultCrime {
// An empty tag object.
struct Tag {
};
// Get the target.
void* AssaultCrime_QEventSource();
void BSTEventSource_AssaultCrime_Event_Notify(void* target, const Tag& tag);

void AssaultCrime_NotifyOfAssaultCrime()
{
    BSTEventSource_AssaultCrime_Event_Notify(AssaultCrime_QEventSource(), Tag());
}
}   // namespace ns_AssaultCrime_NotifyOfAssaultCrime

// @f4 0x140dc6360
namespace ns_MurderCrime_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6360 {
public:
    BSTEventSource_140dc6360() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S31_Actor;
extern BSTEventSource_140dc6360 evtSource_Actor_6;
void atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6360* GetEventSource()
{
    if (!(S31_Actor & 1)) {
        S31_Actor |= 1;
        evtSource_Actor_6.BSTEventSource_140dc6360::BSTEventSource_140dc6360();
        atexit_atonexit(atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_6;
}
}   // namespace ns_MurderCrime_QEventSource

// @f4 0x140dc6400
namespace ns_MurderCrime_NotifyOfMurderCrime {
// An empty tag object.
struct Tag {
};
// Get the target.
void* MurderCrime_QEventSource();
void BSTEventSource_MurderCrime_Event_Notify(void* target, const Tag& tag);

void MurderCrime_NotifyOfMurderCrime()
{
    BSTEventSource_MurderCrime_Event_Notify(MurderCrime_QEventSource(), Tag());
}
}   // namespace ns_MurderCrime_NotifyOfMurderCrime

// @f4 0x140dc6430
namespace ns_GrandTheftHorse_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc6430 {
public:
    BSTEventSource_140dc6430() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S32_Actor;
extern BSTEventSource_140dc6430 evtSource_Actor_7;
void atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc6430* GetEventSource()
{
    if (!(S32_Actor & 1)) {
        S32_Actor |= 1;
        evtSource_Actor_7.BSTEventSource_140dc6430::BSTEventSource_140dc6430();
        atexit_atonexit(atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor_7;
}
}   // namespace ns_GrandTheftHorse_QEventSource

// @f4 0x140dc64d0
namespace ns_GrandTheftHorse_NotifyOfHorseTheft {
// An empty tag object.
struct Tag {
};
// Get the target.
void* GrandTheftHorse_QEventSource();
void BSTEventSource_GrandTheftHorse_Event_Notify(void* target, const Tag& tag);

void GrandTheftHorse_NotifyOfHorseTheft()
{
    BSTEventSource_GrandTheftHorse_Event_Notify(GrandTheftHorse_QEventSource(), Tag());
}
}   // namespace ns_GrandTheftHorse_NotifyOfHorseTheft

// @f4 0x140dc6520
namespace ns_lambda_8f1e6343_operator_call {
extern void* TaskQueueInterface_pInstance;

struct Source {
    uint8_t pad[0x1c8];
    void* special;
};

struct Alt {
    uint8_t pad[0x30];
    void* value;
};

struct Event {
    Source* source;
    Alt* alt;
    uint8_t pad[8];
    uint32_t id;
};

struct Pair {
    uint32_t kind;
    uint32_t id;
};

struct Handler {
    void* owner;
    void** list;
};

void TaskQueueInterface_QueueReparentWeapon(void* table, void* owner, void* src, uint32_t id, bool flag);
void AIProcess_NotifyInventoryEvent(void* list, Pair* p);
void ActorSounds_PlayWeaponIdleSound(void* owner, uint32_t id, void* value);

int lambda_8f1e6343_operator_call(Handler* self, Event* ev)
{
    if (ev->source)
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, self->owner, ev->source, ev->id, true);
    Pair p;
    p.kind = 1;
    p.id = ev->id;
    AIProcess_NotifyInventoryEvent(*self->list, &p);
    void* v;
    if (ev->alt)
        v = ev->alt->value;
    else
        v = ev->source->special;
    if (v)
        ActorSounds_PlayWeaponIdleSound(self->owner, ev->id, v);
    return 1;
}
}   // namespace ns_lambda_8f1e6343_operator_call

// @f4 0x140dc65d0
namespace ns_lambda_5f10216f_operator_call {
struct Manager;
struct Target;
struct Queue;

extern Manager* TaskQueueInterface_pInstance;

struct Handler {
    void* owner;
    Queue** queue;
};

struct Event {
    void* source;
    uint8_t unk08[0x10];
    uint32_t id;
    uint8_t unk1C[0x4];
    Target* target;
};

struct Message {
    uint32_t type;
    uint32_t id;
};

void TaskQueueInterface_QueueReparentWeapon(Manager* manager, void* owner, void* source, uint32_t id, bool flag);
void AIProcess_NotifyInventoryEvent(Queue* queue, Message* message);
void EquippedWeaponData_ReleaseSounds(Target* target, uint32_t flags);

// Forwards the event to the manager when it has a source, queues a type-2 message and updates the target.
uint32_t lambda_5f10216f_operator_call(Handler* handler, Event* event)
{
    if (event->source)
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, handler->owner, event->source, event->id, false);
    Message message;
    message.type = 2;
    message.id = event->id;
    AIProcess_NotifyInventoryEvent(*handler->queue, &message);
    EquippedWeaponData_ReleaseSounds(event->target, 0);
    return 1;
}
}   // namespace ns_lambda_5f10216f_operator_call

// @f4 0x140dc6660
namespace ns_lambda_2bf67c7c_operator_call {
struct lambda_2bf67c7c_operator_call_Inner;
struct lambda_2bf67c7c_operator_call_Target
{
    uint8_t unk00[0x20];
    lambda_2bf67c7c_operator_call_Inner* inner; // 0x20
};
void EquippedWeaponData_ReleaseSounds(lambda_2bf67c7c_operator_call_Inner* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct lambda_2bf67c7c_operator_call_Functor
{
    int32_t lambda_2bf67c7c_operator_call(lambda_2bf67c7c_operator_call_Target* target);

    const uint8_t* value; // 0x00
};

int32_t lambda_2bf67c7c_operator_call_Functor::lambda_2bf67c7c_operator_call(lambda_2bf67c7c_operator_call_Target* target)
{
    EquippedWeaponData_ReleaseSounds(target->inner, *value);
    return 1;
}
}   // namespace ns_lambda_2bf67c7c_operator_call

// @f4 0x140dc6690
namespace ns_lambda_27e767d5_operator_call {
void EquippedWeaponData_StopLoopingFireSounds(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_27e767d5_operator_call(void* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x20));
    EquippedWeaponData_StopLoopingFireSounds(value1);
    return 1;
}
}   // namespace ns_lambda_27e767d5_operator_call

// @f4 0x140dc66b0
namespace ns_lambda_27e767d5_helper_func_cdecl {
void EquippedWeaponData_StopLoopingFireSounds(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_27e767d5_helper_func_cdecl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    EquippedWeaponData_StopLoopingFireSounds(value1);
    return 1;
}
}   // namespace ns_lambda_27e767d5_helper_func_cdecl

// @f4 0x140dc66e0
namespace ns_CalcVelocityMult {
float AiFormulas_GetWaterKnockdownMult(uint32_t);

extern float fWaterKnockdownVelocity_uValue_str;

float CalcVelocityMult(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1ac);
        const float callResult221 = AiFormulas_GetWaterKnockdownMult(value91);
        const float value271 = fWaterKnockdownVelocity_uValue_str;
        return (value271 * callResult221);
    } else {
        const float callResult221 = AiFormulas_GetWaterKnockdownMult(1);
        const float value271 = fWaterKnockdownVelocity_uValue_str;
        return (value271 * callResult221);
    }
}
}   // namespace ns_CalcVelocityMult

// @f4 0x140dc6720
namespace ns_lambda_777d0212_operator_call {
struct ActionReceiver;
struct CommandDescriptor;

struct ActionArguments {
    unsigned char argumentState[0x20];
    ActionReceiver* receiver;
};

void EquippedWeaponData_ReleaseSounds(ActionReceiver* receiver, bool immediate);

int lambda_777d0212_operator_call(const CommandDescriptor*, const ActionArguments& arguments)
{
    EquippedWeaponData_ReleaseSounds(arguments.receiver, true);
    return 1;
}
}   // namespace ns_lambda_777d0212_operator_call

// @f4 0x140dc6740
namespace ns_lambda_777d0212_helper_func_cdecl {
extern "C" {
    void EquippedWeaponData_ReleaseSounds(void* param_rcx, uint8_t param_rdx);
}

int32_t lambda_777d0212_helper_func_cdecl(void* param_rcx)
{
    struct ParamRCX {
        uint8_t unk00[0x20];
        void* field_0x20;
    };

    ParamRCX* self = (ParamRCX*)param_rcx;
    void* param_rcx_deref = self->field_0x20;

    EquippedWeaponData_ReleaseSounds(param_rcx_deref, 1);

    return 1;
}
}   // namespace ns_lambda_777d0212_helper_func_cdecl

// @f4 0x140dc6770
namespace ns_AddLevItemToActor {
// src: PC_PDB_2019 0x140dc6770
// bool `anonymous namespace'::AddLevItemToActor(TESLevItem* apItem, Actor& arActor): rolls the leveled item list at
// the actor's level and adds every resulting bound object to the actor's inventory, with its extra data.

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, int32_t* state);                                    // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);    // MemoryManager::Allocate
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);                        // MemoryManager::Deallocate

inline void* MemoryManagerAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void MemoryManagerFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class ExtraDataList {
public:
    long refCount;  // 00
    uint8_t unknown04[0x24];
};

ExtraDataList* ExtraDataList_ctor(ExtraDataList* list);  // ExtraDataList::ExtraDataList
void ExtraDataList_dtor(ExtraDataList* list);            // ExtraDataList::~ExtraDataList

class ExtraListPointer {
public:
    ExtraListPointer() : list(0) {}

    ExtraListPointer(const ExtraListPointer& other) : list(other.list) {
        if (list) {
            _InterlockedIncrement(&list->refCount);
        }
    }

    void Release() {
        if (list && _InterlockedExchangeAdd(&list->refCount, -1) - 1 == 0) {
            ExtraDataList_dtor(list);
            MemoryManagerFree(list);
        }
    }

    ExtraDataList* list;
};

class TESBoundObject;

struct TESFormVtbl {
    void* unknownSlots[46];
    bool (*IsBoundObject)(TESBoundObject* form);  // 170
};

class TESBoundObject {
public:
    TESFormVtbl* vtable;  // 00
};

class ContainerItemExtra {
public:
    uint8_t data[0x20];
};

bool ContainerItemExtra_IsDefault(const ContainerItemExtra* extra);                                                 // ContainerItemExtra::IsDefault
void ContainerItemExtra_AddToExtraDataList(const ContainerItemExtra* extra, ExtraListPointer list, TESBoundObject* object);  // ContainerItemExtra::AddToExtraDataList
void ContainerItemExtra_dtor(ContainerItemExtra* extra);                                                       // ContainerItemExtra::~ContainerItemExtra

class BSScrapArrayAllocator {
public:
    void* scrapHeap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

void BSTArrayBase_ctor(BSTArrayBase* base);                                                                  // BSTArrayBase::BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);  // InitialReserve
void BSTArrayBase_dtor(BSTArrayBase* base);                                                                  // BSTArrayBase::~BSTArrayBase
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);                                                    // BSScrapArrayAllocator::Deallocate

struct INSTANCE_FILTER;

struct ExtraScrapArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    void Destroy() {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct CALCED_OBJECT {
    TESBoundObject* pForm;             // 00
    uint8_t unknown08[0x8];
    uint32_t iCount;                   // 10
    uint32_t unknown14;
    ContainerItemExtra itemExtra;      // 18
    ExtraScrapArray extraArray;        // 38
};

struct CalcedObjectArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    CalcedObjectArray() {
        allocator.scrapHeap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, 16, sizeof(CALCED_OBJECT));
    }

    void Destroy() {
        CALCED_OBJECT* items = static_cast<CALCED_OBJECT*>(allocator.data);
        if (items) {
            uint32_t size = base.size;
            for (uint32_t index = 0; index < size; ++index) {
                items->extraArray.Destroy();
                ContainerItemExtra_dtor(&items->itemExtra);
                ++items;
            }
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    CALCED_OBJECT& operator[](uint32_t index) { CALCED_OBJECT* items = static_cast<CALCED_OBJECT*>(allocator.data); return items[index]; }
};

class TESActorBaseData {
};

uint16_t TESActorBaseData_GetLevel(const TESActorBaseData* data);  // TESActorBaseData::GetLevel

class TESNPC {
public:
    uint8_t unknown00[0x68];
    TESActorBaseData actorData;  // 68
};

class TESLeveledList {
};

void TESLeveledList_CalculateCurrentFormList(TESLeveledList* list, uint16_t level, uint16_t count, CalcedObjectArray& results, int allBelowForce,
    bool useChanceNone, INSTANCE_FILTER* filter, void* instanceData);  // TESLeveledList::CalculateCurrentFormList

class TESLevItem {
public:
    uint8_t unknown00[0x68];
    TESLeveledList leveledList;  // 68
};

class Actor;

struct ActorVtbl {
    void* unknownSlots[122];
    void (*AddObjectToContainer)(Actor* actor, TESBoundObject* object, ExtraListPointer extraList, int count, void* fromRef, int reason);  // 3d0
};

class Actor {
public:
    ActorVtbl* vtable;            // 000
    uint8_t unknown008[0xd8];
    TESNPC* baseForm;             // 0e0
};

bool AddLevItemToActor_TESLevItem_Actor(TESLevItem* apItem, Actor& arActor) {
    bool added = false;
    if (apItem) {
        CalcedObjectArray calcobjA;
        TESLeveledList_CalculateCurrentFormList(&apItem->leveledList, TESActorBaseData_GetLevel(&arActor.baseForm->actorData), 1, calcobjA, 0, true, 0, 0);
        for (uint32_t index = 0; index < calcobjA.base.size; ++index) {
            TESBoundObject* form = calcobjA[index].pForm;
            if (form && form->vtable->IsBoundObject(form)) {
                TESBoundObject* object = calcobjA[index].pForm;
                if (object) {
                    added = true;
                    ExtraListPointer extraList;
                    if (!ContainerItemExtra_IsDefault(&calcobjA[index].itemExtra)) {
                        void* memory = MemoryManagerAllocate(sizeof(ExtraDataList));
                        if (memory) {
                            ExtraDataList* list = ExtraDataList_ctor(static_cast<ExtraDataList*>(memory));
                            if (list) {
                                _InterlockedIncrement(&list->refCount);
                                extraList.list = list;
                            }
                        }
                        ContainerItemExtra_AddToExtraDataList(&calcobjA[index].itemExtra, extraList, calcobjA[index].pForm);
                        arActor.vtable->AddObjectToContainer(&arActor, object, extraList, calcobjA[index].iCount, 0, 0);
                        extraList.Release();
                    } else {
                        arActor.vtable->AddObjectToContainer(&arActor, object, ExtraListPointer(), calcobjA[index].iCount, 0, 0);
                    }
                }
            }
        }
        calcobjA.Destroy();
    }
    return added;
}
}   // namespace ns_AddLevItemToActor

// @f4 0x140dc6a50
namespace ns_lambda_45bbf941_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const void* pData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }
};

template <class T>
class BSTSmartPointer
{
public:
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace Movement
{
    // Walk and run speeds for each direction; only passed on by reference here.
    struct MaxSpeeds
    {
        float fSpeeds[7][2];
    };
}

namespace MovementUtils
{
    bool CanStrafe(const Movement::MaxSpeeds& arSpeeds);
}

// The part of a form every form type starts with.
class TESForm
{
public:
    void* pVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t cPad;
    uint32_t uiPad;
};

class BGSMovementType : public TESForm
{
public:
    static BGSMovementType* GetMovementTypeFromID(const BSFixedString& arID);

    BSFixedString MovementTypeID;
    Movement::MaxSpeeds MaxSpeeds;
};

// The per-project data an animation graph shares with others built from the same project.
struct AnimationProjectData
{
    uint64_t qwProjectState[30]; // not read here
    BSTArray<BSFixedString> MovementTypeIDs;
};

class BShkbAnimationGraph
{
public:
    const BSFixedString& GetGraphTypeImpl() const;

    const BSTArray<BSFixedString>* QMovementTypeIDs() const
    {
        return pProjectData ? &pProjectData->MovementTypeIDs : 0;
    }

    uint64_t qwGraphState[110]; // not read here
    AnimationProjectData* pProjectData;
};

// The project name of the graph that drives movement.
extern BSFixedString BShkbAnimationGraph_GraphTypeName;

// Stops at the first movement type that allows strafing.
struct MovementTypeCanStrafeFunctor
{
    MovementTypeCanStrafeFunctor(bool& arbCanStrafe) : rbCanStrafe(arbCanStrafe) {}

    BSContainer::ForEachResult operator()(const BSFixedString& arID) const
    {
        const BGSMovementType* pMovementType = BGSMovementType::GetMovementTypeFromID(arID);
        rbCanStrafe = pMovementType && MovementUtils::CanStrafe(pMovementType->MaxSpeeds);
        return rbCanStrafe ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbCanStrafe;
};

// Visits an actor's animation graphs until one of the main graph's movement types allows strafing.
struct CanStrafeGraphVisitor
{
    bool& bCanStrafe;

    BSContainer::ForEachResult lambda_45bbf941_operator_call(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const;
};

// src: PC_PDB_2019 0x140dc6a50
BSContainer::ForEachResult CanStrafeGraphVisitor::lambda_45bbf941_operator_call(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
{
    if (arspGraph && arspGraph->GetGraphTypeImpl() == BShkbAnimationGraph_GraphTypeName)
    {
        const BSTArray<BSFixedString>* pMovementTypeIDs = arspGraph->QMovementTypeIDs();
        if (pMovementTypeIDs)
        {
            MovementTypeCanStrafeFunctor kFunctor(bCanStrafe);
            for (const BSFixedString& rID : *pMovementTypeIDs)
            {
                if (kFunctor(rID) != BSContainer::kContinue)
                {
                    break;
                }
            }
        }
    }
    return bCanStrafe ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_lambda_45bbf941_operator_call

// @f4 0x140dc6b40
namespace ns_lambda_83310ab6_operator_call {
// lambda_83310ab6_operator_call: records whether the current movement type allows strafing.

extern void* BGSMovementType_GetMovementTypeFromID(const void* id);
extern bool MovementUtils_CanStrafe(const void* speeds);

int lambda_83310ab6_operator_call(uint8_t** flagOut, const void* id)
{
    void* movement = BGSMovementType_GetMovementTypeFromID(id);
    int result = 0;
    **flagOut = (uint8_t)((movement != nullptr && MovementUtils_CanStrafe((const char*)movement + 0x28)) ? 1 : 0);
    result = (**flagOut == 0);
    return result;
}
}   // namespace ns_lambda_83310ab6_operator_call

// @f4 0x140dc6bb0
namespace ns_lambda_8fcb0e5b_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object4* m0;
};

struct Object2
{
    Object3* m0;
    Object5* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void* unk0(int, int, void*);
    int m8;
    uint8_t padc[0x4];
    int m10;
};

struct Object5
{
    unsigned char m0;
};

int lambda_8fcb0e5b_operator_call(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0->m10 == apArg1->m0->m0)
    {
        int value3 = apArg1->m0->m0;
        apArg1->m8->m0 = 1;
        Object4* value = apArg2->m0;
        if (value != 0)
        {
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->unk0(1, value3, apArg1);
            }
        }
        return 0;
    }
    if (apArg2->m0 != 0)
    {
        Object4* value5 = apArg2->m0;
        int value7 = apArg1->m0->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m8) == 0)
        {
            value5->unk0(1, value7, apArg1);
        }
    }
    return 1;
}
}   // namespace ns_lambda_8fcb0e5b_operator_call

// @f4 0x140dc6f60
namespace ns_lambda_5ce2c1dc_operator_call {
extern "C" {
    void Actor_RemoveTorch(void* param_rcx, uint32_t param_edx);
}

struct TargetStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

int32_t lambda_5ce2c1dc_operator_call(TargetStruct* self, TargetStruct* param_rdx)
{
    uint32_t val = param_rdx->unk18;
    void* target = *(void**)((uint8_t*)self);
    Actor_RemoveTorch(target, val);
    return 1;
}
}   // namespace ns_lambda_5ce2c1dc_operator_call

// @f4 0x140dc6f90
namespace ns_lambda_67fe10fa_operator_call {
void TaskQueueInterface_QueueAttachTorch(char*, char*, char*, uint32_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_67fe10fa_operator_call(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    char* value4 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueAttachTorch(value4, value3, value2, value1);
    return 1;
}
}   // namespace ns_lambda_67fe10fa_operator_call

// @f4 0x140dc6fc0
namespace ns_lambda_9f862c18_operator_call {
extern float appTimer_fDelta;
void AimModel_Update(void*, float);

int lambda_9f862c18_operator_call(void* apArg1, void* apArg2)
{
    AimModel_Update(apArg2, appTimer_fDelta);
    return 1;
}
}   // namespace ns_lambda_9f862c18_operator_call

// @f4 0x140dc6ff0
namespace ns_lambda_9f862c18_helper_func_cdecl {
extern float appTimer_fDelta;
void AimModel_Update(void*, float);

int lambda_9f862c18_helper_func_cdecl(void* apArg1)
{
    AimModel_Update(apArg1, appTimer_fDelta);
    return 1;
}
}   // namespace ns_lambda_9f862c18_helper_func_cdecl

// @f4 0x140dc7050
namespace ns_lambda_c0ccfbcf_operator_call {
char* ExtraDataList_GetInstanceData(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c0ccfbcf_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x18));
    char* value3 = *reinterpret_cast<char**>((value1 + 0x8));
    char* result4 = ExtraDataList_GetInstanceData(value2);
    if (value3 == result4) {
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<char**>(value6) = arg1;
        return 0;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint32_t*>(value5) += 1;
    return 1;
}
}   // namespace ns_lambda_c0ccfbcf_operator_call

// @f4 0x140dc70f0
namespace ns_lambda_7ec0060f_operator_call {
void MagicItem_Preload(void*, void*);

int lambda_7ec0060f_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        MagicItem_Preload(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_lambda_7ec0060f_operator_call

// @f4 0x140dc7120
namespace ns_lambda_7ec0060f_helper_func_cdecl {
void MagicItem_Preload(void*);

int lambda_7ec0060f_helper_func_cdecl(void* apArg1)
{
    if (apArg1 != 0)
    {
        MagicItem_Preload(apArg1);
    }
    return 1;
}
}   // namespace ns_lambda_7ec0060f_helper_func_cdecl

// @f4 0x140dc7150
namespace ns_lambda_56ca07aa_operator_call {
void MagicItem_Preload(void*, void*);

int lambda_56ca07aa_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        MagicItem_Preload(apArg2, apArg2);
    }
    return 1;
}
}   // namespace ns_lambda_56ca07aa_operator_call

// @f4 0x140dc7180
namespace ns_lambda_56ca07aa_helper_func_cdecl {
void MagicItem_Preload(void*);

int lambda_56ca07aa_helper_func_cdecl(void* apArg1)
{
    if (apArg1 != 0)
    {
        MagicItem_Preload(apArg1);
    }
    return 1;
}
}   // namespace ns_lambda_56ca07aa_helper_func_cdecl

// @f4 0x140dc71b0
namespace ns_lambda_971a580d_operator_call {
void MagicItem_Unload(void*, unsigned char);

int lambda_971a580d_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        MagicItem_Unload(apArg2, 1);
    }
    return 1;
}
}   // namespace ns_lambda_971a580d_operator_call

// @f4 0x140dc71e0
namespace ns_lambda_971a580d_helper_func_cdecl {
void MagicItem_Unload(void*, unsigned char);

int lambda_971a580d_helper_func_cdecl(void* apArg1)
{
    if (apArg1 != 0)
    {
        MagicItem_Unload(apArg1, 1);
    }
    return 1;
}
}   // namespace ns_lambda_971a580d_helper_func_cdecl

// @f4 0x140dc7230
namespace ns_lambda_3c1d99f4_operator_call {
extern "C" void Actor_AdjustArrowsInQuiver(void* self, void* a, uint32_t b, uint32_t c);

struct Cls {
    void* vtable;
    void* unk08;
};

struct Cls_arg {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[0x4];
    void* unk20;
};

extern "C" uint32_t lambda_3c1d99f4_operator_call(Cls* self, Cls_arg* arg)
{
    void* vtable = *reinterpret_cast<void**>(self->vtable);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0xe0);
    void* other = arg->unk20;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x10) == target) {
        void* obj = self->unk08;
        uint32_t count = arg->unk18;
        void* vf = *reinterpret_cast<void**>(obj);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vf) + 0x510))(obj);
        Actor_AdjustArrowsInQuiver(self->unk08, result, count, 0);
    }
    return 1;
}
}   // namespace ns_lambda_3c1d99f4_operator_call

// @f4 0x140dc72b0
namespace ns_lambda_a33f43eb_operator_call {
struct SharedObject
{
    virtual void DeleteThis(int32_t flags);
    volatile long references;
};

struct ObjectHandle
{
    void* object;
    SharedObject* shared;
};

struct TargetData
{
    uint8_t unk00[0x68];
    void* anchor;
};

struct TargetSource
{
    uint8_t unk00[0x200];
    void* anchor;
};

struct TargetContext
{
    TargetSource* source;
    TargetData* data;
    uint64_t extra;
};

struct Handler
{
    void** owner;
    void* unk08;

    int32_t lambda_a33f43eb_operator_call(TargetContext* context);
};

extern void* BSTSingletonSDMBase_pinstanceS_71;

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ObjectHandle* handle, void* object, void* unused);
void ActorEquipManager_EquipObject(void* manager, void* target, ObjectHandle* handle, void* unused, int32_t mode, uint64_t extra,
    bool flagA, bool flagB, bool flagC, bool flagD, bool flagE);

int32_t Handler::lambda_a33f43eb_operator_call(TargetContext* context)
{
    void* anchor = context->data ? context->data->anchor : context->source->anchor;
    void* expected = *owner;
    if (anchor == expected)
    {
        ObjectHandle handle;
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&handle, expected, 0);
        ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_71, unk08, &handle, 0, 1, context->extra, false, false, true, false, false);
        SharedObject* shared = handle.shared;
        if (shared && !_InterlockedDecrement(&shared->references))
            shared->DeleteThis(1);
    }
    return 1;
}
}   // namespace ns_lambda_a33f43eb_operator_call

// @f4 0x140dc76e0
namespace ns_lambda_aaae007d_operator_call {
struct Arg1;
struct Type1_0;
struct Localm18;
struct Object;
class Type4_8;

struct Arg1
{
	Type1_0* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Type1_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Localm18
{
	char pad00[0x8];
	Type4_8* p8;
};

struct Object
{
	unsigned __int64 u0;
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_71;
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, Type1_0*, unsigned int);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, void*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int lambda_aaae007d_operator_call(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	Type1_0* v0 = apArg1->p0;
	unsigned char v1 = apArg1->p0->u1a;
	if ((unsigned char)v1 == 0x22 || (unsigned char)v1 == 0x1d)
	{
	BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&kLocalm18, v0, 0);
	ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_71, apThis->u0, &kLocalm18, 1, apArg1->u10, 0xffffffff, 0, 0, 1, 0, 0);
	Type4_8* v2 = kLocalm18.p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	}
	return 1;
}
}   // namespace ns_lambda_aaae007d_operator_call

// @f4 0x140dc77b0
namespace ns_lambda_765c7404_operator_call {
struct Object;
struct Arg1;
struct Type2_20;
struct Type3_0;
struct Type4_8;
class Type5_10;

struct Object
{
	Type3_0* p0;
	Type4_8* p8;
	Type5_10* p10;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Type4_8
{
	unsigned int u0;
};

class Type5_10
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual unsigned __int64 V162(Arg1*, unsigned __int64, unsigned int);
};

void Actor_AdjustArrowsInQuiver(Type5_10*, unsigned __int64, unsigned int, unsigned int);

unsigned int lambda_765c7404_operator_call(Object* apThis, Arg1* apArg1)
{
	Type2_20* v0 = apArg1->p20;
	unsigned __int64 v1 = apThis->p0->u0;
	if (v0->u10 == v1)
	{
	unsigned int v2 = v0->u18 < apThis->p8->u0 ? v0->u18 : apThis->p8->u0;
	v0->u18 = v2;
	apThis->p8->u0 = apThis->p8->u0 - v2;
	unsigned int v3 = apArg1->u18;
	unsigned __int64 r0 = apThis->p10->V162(apArg1, v1, v2);
	Actor_AdjustArrowsInQuiver(apThis->p10, r0, v3, 0);
	}
	return 1;
}
}   // namespace ns_lambda_765c7404_operator_call

// @f4 0x140dc7830
namespace ns_lambda_74ec4ce6_operator_call {
extern "C" {
    void EquippedWeaponData_ReleaseSounds(void* param_rcx, uint32_t param_edx);
}

int32_t lambda_74ec4ce6_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_ptr = *(void**)((uint8_t*)param_rdx + 0x20);
    EquippedWeaponData_ReleaseSounds(param_rcx_ptr, 0);
    return 1;
}
}   // namespace ns_lambda_74ec4ce6_operator_call

// @f4 0x140dc7850
namespace ns_lambda_74ec4ce6_helper_func_cdecl {
void EquippedWeaponData_ReleaseSounds(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_74ec4ce6_helper_func_cdecl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    EquippedWeaponData_ReleaseSounds(value1, 0);
    return 1;
}
}   // namespace ns_lambda_74ec4ce6_helper_func_cdecl

// @f4 0x140dc7890
namespace ns_lambda_c1df2447_operator_call {
struct ActorHandle
{
    uint32_t value;
};

struct ReferencedActor
{
    unsigned char formState[0x28];
    uint32_t handleAndReferenceCount;
};

struct ActorReference
{
    ReferencedActor* actor;
};

struct ActorTracker;

struct TrackedActor
{
    unsigned char actorState[0x300];
    ActorTracker* tracker;
};

extern TrackedActor* TESObjectREFR_pPlayerRefr;
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

ActorHandle* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(ActorHandle* destination, ReferencedActor* actor);
void AIProcess_AddActorToDeadBodyArray(ActorTracker* tracker, const ActorHandle* actor);

uint32_t lambda_c1df2447_operator_call(const ActorReference* reference, TrackedActor* target)
{
    if (target != TESObjectREFR_pPlayerRefr && target->tracker)
    {
        ReferencedActor* actor = reference->actor;
        ActorHandle handle;
        if (actor && !(actor->handleAndReferenceCount & 0x3ff))
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, actor);

        AIProcess_AddActorToDeadBodyArray(target->tracker, &handle);
    }
    return 1;
}
}   // namespace ns_lambda_c1df2447_operator_call

// @f4 0x140dc7900
namespace ns_lambda_4e2f16ef_operator_call {
// The object the first lookup resolves.  src: reasoned name
struct LookupSource;

// The node the second lookup resolves; the kind byte is at +0x44.
// src: reasoned name
struct LookupNode {
    char pad00[0x44];
    uint8_t m_ucType;   // +0x44
};

// The object whose position is looked up: the float pair at +0xd0.
// src: reasoned name
struct PositionOwner {
    char pad00[0xd0];
    float m_fX;   // +0xd0
    float m_fY;   // +0xd4
};

// Resolves the lookup source for the object.  src: reasoned name
extern "C" LookupSource* TESObjectREFR_GetWorldSpace(void* pObject);

// Looks the position up in the source's grid.  src: reasoned name
extern "C" LookupNode* TESWorldSpace_GetCellFromWorldCoord(LookupSource* pSource, float* pPosition);

// Reports whether the object's grid node is of kind 8.  src: reasoned name
bool lambda_4e2f16ef_operator_call(void* unused, PositionOwner* pObject)
{
    if (pObject == NULL)
        goto fail;

    LookupSource* pSource = TESObjectREFR_GetWorldSpace(pObject);
    if (pSource == NULL)
        goto fail;

    LookupNode* pNode = TESWorldSpace_GetCellFromWorldCoord(pSource, &pObject->m_fX);
    if (pNode == NULL)
        goto fail;

    if (pNode->m_ucType != 8)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace ns_lambda_4e2f16ef_operator_call

// @f4 0x140dc7950
namespace ns_lambda_4e2f16ef_helper_func_cdecl {
// Record returned by the spatial lookup; only the byte at +0x44 is inspected.
// src: reasoned (staging file, no RTTI available)
struct GridRecord {
    uint8_t unknown_00[0x44];
    uint8_t kind;      // +0x44, compared against 8
};

// Lookup source returned by TESObjectREFR_GetWorldSpace.
struct LookupSource;

// Owner of the position tested by the lookup; the position sits at +0xD0.
// src: reasoned (staging file, no RTTI available)
struct LookupOwner {
    uint8_t unknown_00[0xD0];
    float   positionX;   // +0xD0
    float   positionY;   // +0xD4
};

LookupSource* TESObjectREFR_GetWorldSpace(LookupOwner* owner);
GridRecord* TESWorldSpace_GetCellFromWorldCoord(LookupSource* source, float* position);

bool lambda_4e2f16ef_helper_func_cdecl(LookupOwner* self)
{
    if (self != 0) {
        LookupSource* source = TESObjectREFR_GetWorldSpace(self);
        if (source != 0) {
            GridRecord* record = TESWorldSpace_GetCellFromWorldCoord(source, &self->positionX);
            if (record != 0 && record->kind == 8)
                return true;
        }
    }
    return false;
}
}   // namespace ns_lambda_4e2f16ef_helper_func_cdecl

// @f4 0x140dc79c0
namespace ns_lambda_0b4ea719_operator_call {
// Reference-counted base: deleted through the virtual destructor when the count drops to zero.
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

// Reference-counted base whose low 10 count bits are the reference count, the rest handle bits.
class BSHandleRefObject : public NiRefObject {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// Owning pointer to a reference.
class ObjectRefPtr {
public:
    ObjectRefPtr() : ref(0) {}
    ObjectRefPtr(const ObjectRefPtr& other) : ref(other.ref) { Acquire(other.ref); }
    ~ObjectRefPtr()
    {
        if (ref) {
            BSHandleRefObject* handle = ref;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0) {
                handle->DeleteThis();
            }
        }
    }

    void Acquire(TESObjectREFR* acquired)
    {
        if (acquired) {
            _InterlockedIncrement(&acquired->refCount);
        }
        ref = acquired;
    }

    TESObjectREFR* ref;
};

// Owning pointer to a reference-counted object.
class NiRefObjectPtr {
public:
    NiRefObjectPtr(const NiRefObjectPtr& other);
    ~NiRefObjectPtr()
    {
        NiRefObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            delete released;
        }
    }

    NiRefObject* object;
};

// Owner of the slot the looked-up reference is stored into.
struct RefSlotOwner {
    void* source;
};

bool RefrInteraction_GetActor(NiRefObject* object, ObjectRefPtr* ref) throw();
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(void* source) throw();

// src: reasoned name; looks up the reference for the object and stores it into the owner's slot.
int RefSlotOwner_StoreReference(RefSlotOwner* owner, NiRefObjectPtr object) throw()
{
    ObjectRefPtr ref;
    if (object.object) {
        if (RefrInteraction_GetActor(object.object, &ref)) {
            new (BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(owner->source)) ObjectRefPtr(ref);
        }
    }
    return 1;
}
}   // namespace ns_lambda_0b4ea719_operator_call

// @f4 0x140dc7a90
namespace ns_lambda_32101041_operator_call {
struct ActorProcess;
struct LookupSource;
struct LocationData;

// Result of the lookup; its kind byte selects the follow-up.
struct LookupResult
{
    uint8_t headerData[0x44];
    uint8_t kind;  // 0x44
};

// Actor fields used here.
struct BehaviorActor
{
    uint8_t headerData[0xd0];
    LocationData* location;  // 0xd0
    uint8_t actorData[0x228];
    ActorProcess* process;  // 0x300
};

LookupSource* TESObjectREFR_GetWorldSpace(BehaviorActor* actor);
LookupResult* TESWorldSpace_GetCellFromWorldCoord(LookupSource* source, LocationData** location);
void AIProcess_KnockExplosion(ActorProcess* process, BehaviorActor* actor, LocationData** location, float delay);
void Actor_StopInteractingQuick(BehaviorActor* actor, bool first, bool second, bool third);
void Actor_Kill(BehaviorActor* actor, bool first, float delay, bool second, bool third);

// Moves the actor on when its lookup yields a kind-8 result, otherwise resets it; always reports handled.
int lambda_32101041_operator_call(void* context, BehaviorActor** actorRef)
{
    if (!(*actorRef)->process)
        return 1;

    BehaviorActor* actor = *actorRef;
    if (actor)
    {
        LookupSource* source = TESObjectREFR_GetWorldSpace(actor);
        if (source)
        {
            LookupResult* result = TESWorldSpace_GetCellFromWorldCoord(source, &actor->location);
            if (result && result->kind == 8)
            {
                BehaviorActor* current = *actorRef;
                AIProcess_KnockExplosion(current->process, current, &current->location, 0.0f);
                return 1;
            }
        }
    }

    Actor_StopInteractingQuick(*actorRef, true, true, true);
    Actor_Kill(*actorRef, false, 0.0f, true, false);
    return 1;
}
}   // namespace ns_lambda_32101041_operator_call

// @f4 0x140dc7b50
namespace ns_lambda_71c87d0d_operator_call {
extern unsigned char g_vectorfConstants_2_m128_f32_0[];

void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int lambda_71c87d0d_operator_call(void*, void* object)
{
    bhkNPCollisionObject_SetVelocity(object, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    return 0;
}
}   // namespace ns_lambda_71c87d0d_operator_call

// @f4 0x140dc7b80
namespace ns_lambda_71c87d0d_helper_func_cdecl {
extern unsigned char g_vectorfConstants_2_m128_f32_0[];
void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int lambda_71c87d0d_helper_func_cdecl(void* apArg1)
{
    bhkNPCollisionObject_SetVelocity(apArg1, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);
    return 0;
}
}   // namespace ns_lambda_71c87d0d_helper_func_cdecl

// @f4 0x140dc7bd0
namespace ns_lambda_af75cfe1_operator_call {
void BGSBodyPart_RemoveOnCrippleArtObject(void* target, void* value);

bool lambda_af75cfe1_operator_call(void** source, void* target)
{
    BGSBodyPart_RemoveOnCrippleArtObject(target, *source);
    return true;
}
}   // namespace ns_lambda_af75cfe1_operator_call

// @f4 0x140dc7e70
namespace ns_lambda_419dc0a2_operator_call {
class Actor;
class AIProcess;
class BGSEquipSlot;
class BipedAnim;
class CombatController;
class TESForm;
class TESObjectCELL;
struct ActorVTable;

class BipedAnim
{
public:
    ~BipedAnim() throw();
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;   // 0x0
};

struct BipedAnimSmartPtr
{
    BipedAnim* pPtr;
};

struct NiMatrix3
{
    float entries[3][3];
    char alignment[12];
};

struct NiTransform
{
    NiMatrix3 rotation;
    NiPoint3 translation;
    float translationPad;
    float scale;
    char alignmentEnd[12];
};

class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* AsNiNode();
    virtual void* AsSwitchNode();
    virtual void* AsGeometry();
    virtual void* AsBSFadeNode();

    char sceneData[0x60];
    NiTransform world;
    char boundsData[0x48];
    uint64_t flags;
};

template <class T>
struct NiPointer
{
    T* object;
};

class NiNode : public NiAVObject
{
public:
    char nodeData[0x18];
    struct
    {
        NiPointer<NiAVObject>* data;
        unsigned short growBy;
        unsigned short size;
    } children;
};

class IntrusiveSharedObject
{
};

class IntrusiveObjectPtr
{
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* object) throw();

    IntrusiveSharedObject* pObject;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int refCount;
    unsigned int pad;
    char instanceData[0x100];
    unsigned int uiFlags;   // 0x110
};

struct InstanceDataPtr
{
    TBO_InstanceData* object;
};

class BGSObjectInstance
{
public:
    TESForm* object;
    InstanceDataPtr instanceData;
};

struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    char pad[0xC];
};

struct EquippedWeapon : EquippedItem
{
};

class TESObjectWEAP
{
public:
    char weaponBase[0x2A8];
    unsigned int uiFlags;
    char weaponData[0x23];
    unsigned char weaponType;   // 0x2cf
};

struct BSPointerHandle
{
    unsigned int index;
};

class TESObjectREFR
{
public:
    ActorVTable* vtable;
    char formData[0x18];
    BSHandleRefObject handleRefObject;
    char referenceData[0x90];
    NiPoint3 angle;
    float anglePad;
    NiPoint3 location;
    float locationPad;
    TESForm* baseObject;
};

struct ActorVTable
{
    char formVirtuals[0x460];
    NiAVObject* (*Get3D)(Actor*);
    char referenceVirtuals[0xA0];
    BipedAnimSmartPtr* (*GetBiped)(Actor*, bool);
    char actorVirtuals[0xF0];
    bool (*IsDead)(Actor*, bool);
    char inventoryVirtuals[0x150];
    const BSPointerHandle* (*DropObject)(Actor*, BSPointerHandle*, const BGSObjectInstance*,
        TESObjectCELL*, int, const NiPoint3*, const NiPoint3*);
};

class Actor : public TESObjectREFR
{
public:
    char stateBase[0x48];
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned stateFlags : 11;
    unsigned reanimating : 1;
    unsigned weaponState : 3;
    unsigned restState : 28;
    char actorData[0x1C8];
    AIProcess* currentProcess;
    char processData[0x20];
    CombatController* combatController;
};

struct lambda_419dc0a2f9a4f59d321a950f7c517a09
{
    Actor* actor;
    IntrusiveObjectPtr* model;
    bool* dying;

    int operator()(const EquippedWeapon& equipped) const;
};

extern "C" {
extern TESObjectREFR* pPlayer_2;

TESObjectWEAP* AIProcess_GetLastBoundWeapon(AIProcess*);
bool TESObjectREFR_CanUnequipObject(Actor*, const BGSObjectInstance*, const BGSEquipSlot*);
bool Actor_IsStartingAttack(Actor*, unsigned int);
NiNode* AIProcess_GetWeaponBone(AIProcess*, Actor*, const BipedAnimSmartPtr&, unsigned int);
void NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3*, float*, float*, float*);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle*, TESObjectREFR**);
void TESObjectREFR_SetOwner(TESObjectREFR*, TESForm*);
void TESObjectREFR_SetDroppedItemData(Actor*, TESObjectREFR*);
void TESObjectREFR_DropAddOn3DReplacement(TESObjectREFR*, NiAVObject*);
void AIProcess_ClearEquippedItem(AIProcess*, Actor*, TESForm*, const BGSEquipSlot*);
void CombatController_Disarmed(CombatController*, Actor*);
}

// src: PC_PDB_2019 0x140dc7e70
int lambda_419dc0a2f9a4f59d321a950f7c517a09::operator()(const EquippedWeapon& equipped) const
{
    const lambda_419dc0a2f9a4f59d321a950f7c517a09* self = this;
    const EquippedWeapon& equippedWeapon = equipped;

    Actor* owner = self->actor;
    AIProcess* process = owner->currentProcess;
    TESObjectWEAP* lastBoundWeapon = AIProcess_GetLastBoundWeapon(process);
    unsigned char boundFlag;
    if (equippedWeapon.item.instanceData.object)
        boundFlag = (unsigned char)((equippedWeapon.item.instanceData.object->uiFlags >> 17) & 1);
    else
        boundFlag = (unsigned char)((reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->uiFlags >> 17) & 1);
    if (boundFlag)
        return 1;

    unsigned char weaponFlag = (unsigned char)(reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->uiFlags >> 19);
    if ((weaponFlag & 1) != 0)
        return 1;

    if ((int)self->actor->weaponState < 3)
        return 1;

    if (!TESObjectREFR_CanUnequipObject(self->actor, &equippedWeapon.item, equippedWeapon.equipSlot))
        return 1;

    if (lastBoundWeapon == reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object))
        return 1;

    if ((unsigned char)(reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->weaponType - 10) <= 1
        && !Actor_IsStartingAttack(self->actor, equippedWeapon.equipIndex))
        return 1;

    {
        BipedAnimSmartPtr spBipedAnim;
        BipedAnimSmartPtr* bipedAnimRef = self->actor->vtable->GetBiped(self->actor, false);
        spBipedAnim.pPtr = bipedAnimRef->pPtr;
        if (bipedAnimRef->pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&bipedAnimRef->pPtr->refCount));

        struct WeaponBone { NiNode* bone; };
        WeaponBone weaponBone = { AIProcess_GetWeaponBone(self->actor->currentProcess, self->actor, spBipedAnim, equippedWeapon.equipIndex) };
        if (weaponBone.bone)
        {
            NiPoint3 point;
            point.x = weaponBone.bone->world.translation.x;
            point.y = weaponBone.bone->world.translation.y;
            point.z = weaponBone.bone->world.translation.z;

            NiAVObject* weaponChild = weaponBone.bone->children.size <= 0 ? nullptr : weaponBone.bone->children.data[0].object;
            *self->model = reinterpret_cast<IntrusiveSharedObject*>(weaponChild);

            NiPoint3 rotate;
            NiMatrix3_ToEulerAnglesXYZ(&weaponBone.bone->world.rotation, &rotate.x, &rotate.y, &rotate.z);

            BSPointerHandle droppedHandle;
            const BSPointerHandle* handle = self->actor->vtable->DropObject(
                self->actor, &droppedHandle, &equippedWeapon.item, nullptr, 1, &point, &rotate);

            TESObjectREFR* droppedRef = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &droppedRef);
            TESObjectREFR* droppedObject = droppedRef;
            if (droppedObject)
            {
                if (*self->dying)
                    TESObjectREFR_SetOwner(droppedObject, pPlayer_2->baseObject);

                TESObjectREFR_SetDroppedItemData(self->actor, droppedObject);
                TESObjectREFR_DropAddOn3DReplacement(droppedObject, reinterpret_cast<NiAVObject*>(self->model->pObject));
                AIProcess_ClearEquippedItem(self->actor->currentProcess, self->actor, equippedWeapon.item.object, equippedWeapon.equipSlot);
                droppedObject->handleRefObject.DecRefCount();
            }
        }

        if (self->actor->combatController)
            CombatController_Disarmed(self->actor->combatController, nullptr);

        BipedAnim* bipedAnim = spBipedAnim.pPtr;
        if (bipedAnim && _InterlockedDecrement(reinterpret_cast<long*>(&bipedAnim->refCount)) == 0)
            delete bipedAnim;
    }

    return 1;
}
}   // namespace ns_lambda_419dc0a2_operator_call

// @f4 0x140dc81e0
namespace ns_lambda_f5c7c855_operator_call {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
struct TESForm {
    void* vtable;
    uint64_t formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t changeFlags;
    uint8_t formType;
    uint8_t loadOrder;
    uint32_t formState;
};
class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;
};
template<class T> struct NiPointer {
    T* object;
    NiPointer() : object(0) {}
};
struct Actor : TESObjectREFR {
    bool CanHeadTrack(const TESObjectREFR&, bool);
    float ComputeTargetDesirability(TESObjectREFR*);
};
struct TargetSelection {
    Actor* actor;
    float* bestDesirability;
    NiPointer<TESObjectREFR>* bestTarget;
};
extern float real_40000000;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140dc81e0
uint32_t lambda_f5c7c855_operator_call(TargetSelection* selection, void*, void* handle) {
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, reference);
    TESObjectREFR* target = reference.object;
    if (target) {
        if (selection->actor->CanHeadTrack(*target, false)) {
            float desirability = selection->actor->ComputeTargetDesirability(target);
            Actor* targetActor = target->formType == 0x41 ? static_cast<Actor*>(target) : 0;
            if (!targetActor) desirability *= real_40000000;
            if (desirability > *selection->bestDesirability) {
                *selection->bestDesirability = desirability;
                NiPointer<TESObjectREFR>* destination = selection->bestTarget;
                TESObjectREFR* previous = destination->object;
                if (previous != target) {
                    target->handleRef.IncRef();
                    target = reference.object;
                    destination->object = target;
                    if (previous) {
                        previous->handleRef.DecRef();
                        target = reference.object;
                    }
                }
            }
        }
        target->handleRef.DecRef();
    }
    return 1;
}
}   // namespace ns_lambda_f5c7c855_operator_call

// @f4 0x140dc8410
namespace ns_SubscribeControllerToWorld {
typedef unsigned char (*Callback)(void);
typedef void (*Callback2)(__int64);
extern unsigned char g_vectorfConstants_2_m128_f32_0[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);
__int64 bhkNPCollisionObject_GetWorld(__int64);
void bhkNPCollisionObject_SetLinearVelocity(__int64, __int64);
void bhkNPCollisionObject_SetAngularVelocity(__int64, __int64);
unsigned char bhkCharacterController_IsRBController(__int64);

void SubscribeControllerToWorld(__int64 obj)
{
    __int64 value;
    unsigned int value2;
    __int64 value3;
    if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x230))() == 0) {
        value = bhkNPCollisionObject_GetWorld(obj);
        value2 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            if (value == 0) goto done;
            hknpBSWorld_markForWrite(value);
            goto done;
        }
        value = 0;
        value2 = (unsigned int)value + 2;
        done:
        ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x238))(obj);
        if (bhkCharacterController_IsRBController(obj) != 0) {
            bhkNPCollisionObject_SetLinearVelocity(obj, (__int64)g_vectorfConstants_2_m128_f32_0);
            bhkNPCollisionObject_SetAngularVelocity(obj, (__int64)g_vectorfConstants_2_m128_f32_0);
        }
        if (value != 0) {
            value3 = value;
            if (value2 == 0) {
                hknpBSWorld_unmarkForRead(value3);
                return;
            }
            hknpBSWorld_unmarkForWrite(value3);
        }
    }
}
}   // namespace ns_SubscribeControllerToWorld

// @f4 0x140dc84f0
namespace ns_UnsubscribeControllerFromWorld {
extern unsigned tls_index;                        // _tls_index
extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics lock state

extern "C" void* bhkNPCollisionObject_GetWorld(void* apController);    // bhkNPCollisionObject::GetWorld
extern "C" void hknpBSWorld_markForWrite(void* apWorld);          // hknpBSWorld::markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(void* apWorld);          // hknpBSWorld::unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(void* apWorld);          // hknpBSWorld::unmarkForRead

// The character-controller vtable up to the physics-step subscription hooks.  // src: PDB 1.10.155
struct bhkCharacterController
{
    virtual void dtrNiRefObject() = 0;                 // 00
    virtual void deleteThis() = 0;                     // 01
    virtual void getRTTI() = 0;                        // 02
    virtual void isNode() = 0;                         // 03
    virtual void isNode2() = 0;                        // 04
    virtual void isSwitchNode() = 0;                   // 05
    virtual void isFadeNode() = 0;                     // 06
    virtual void isMultiBoundNode() = 0;               // 07
    virtual void isGeometry() = 0;                     // 08
    virtual void isTriStrips() = 0;                    // 09
    virtual void isTriShape() = 0;                     // 0a
    virtual void isDynamicTriShape() = 0;              // 0b
    virtual void isSegmentedTriShape() = 0;            // 0c
    virtual void isSubIndexTriShape() = 0;             // 0d
    virtual void isNiGeometry() = 0;                   // 0e
    virtual void isNiTriBasedGeom() = 0;               // 0f
    virtual void isNiTriShape() = 0;                   // 10
    virtual void isParticlesGeom() = 0;                // 11
    virtual void isParticleSystem() = 0;               // 12
    virtual void isLinesGeom() = 0;                    // 13
    virtual void isLight() = 0;                        // 14
    virtual void isBhkNiCollisionObject() = 0;         // 15
    virtual void isBhkBlendCollisionObject() = 0;      // 16
    virtual void isBhkRigidBody() = 0;                 // 17
    virtual void isBhkLimitedHingeConstraint() = 0;    // 18
    virtual void isbhkNPCollisionObject() = 0;         // 19
    virtual void createClone() = 0;                    // 1a
    virtual void loadBinary() = 0;                     // 1b
    virtual void linkObject() = 0;                     // 1c
    virtual void registerStreamables() = 0;            // 1d
    virtual void saveBinary() = 0;                     // 1e
    virtual void isEqual() = 0;                        // 1f
    virtual void processClone() = 0;                   // 20
    virtual void postLinkObject() = 0;                 // 21
    virtual void streamCanSkip() = 0;                  // 22
    virtual void getStreamableRTTI() = 0;              // 23
    virtual void getBlockAllocationSize() = 0;         // 24
    virtual void getGroup() = 0;                       // 25
    virtual void setGroup() = 0;                       // 26
    virtual void isNiControllerManager() = 0;          // 27
    virtual void setSceneGraphObject() = 0;            // 28
    virtual void updateWorldData() = 0;                // 29
    virtual void initialize() = 0;                     // 2a
    virtual void convert() = 0;                        // 2b
    virtual void lockMotionImpl() = 0;                 // 2c
    virtual void createInstance() = 0;                 // 2d
    virtual void addToWorld() = 0;                     // 2e
    virtual void removeFromWorld() = 0;                // 2f
    virtual void setCollisionFilterInfo() = 0;         // 30
    virtual void getKeepDistanceImpl() = 0;            // 31
    virtual void initPhysicsSystemImpl() = 0;          // 32
    virtual void getPositionImpl() = 0;                // 33
    virtual void setPositionImpl() = 0;                // 34
    virtual void getPredictedPositionImpl() = 0;       // 35
    virtual void clearPreviousStepCachedDataImpl() = 0;// 36
    virtual void getTransformImpl() = 0;               // 37
    virtual void setTransformImpl() = 0;               // 38
    virtual void getLinearVelocityImpl() = 0;          // 39
    virtual void setLinearVelocityImpl() = 0;          // 3a
    virtual void checkPenetrationImpl() = 0;           // 3b
    virtual void integrateStepImpl() = 0;              // 3c
    virtual void finishMoveImpl() = 0;                 // 3d
    virtual void checkSupportImpl() = 0;               // 3e
    virtual void setWorldImpl() = 0;                   // 3f
    virtual void getWorldImpl() = 0;                   // 40
    virtual void getBodyIdImpl() = 0;                  // 41
    virtual void getBodyImpl() = 0;                    // 42
    virtual void setShapeImpl() = 0;                   // 43
    virtual void getVDBAlpha() = 0;                    // 44
    virtual void getCurrentCollisionsImpl() = 0;       // 45
    virtual bool hasPhysicsStepSubscriptionsImpl() = 0;// 46 (0x230)
    virtual void addPhysicsStepSubscriptionsImpl() = 0;// 47
    virtual void removePhysicsStepSubscriptionsImpl()= 0;// 48 (0x240)
};

// `anonymous namespace'::UnsubscribeControllerFromWorld: unsubscribes a character controller from the
// physics world's step subscriptions.  // src: PDB 1.10.155
void UnsubscribeControllerFromWorld_bhkCharacterController(bhkCharacterController* apController)
{
    if (!apController->hasPhysicsStepSubscriptionsImpl())
        return;

    void* world = bhkNPCollisionObject_GetWorld(apController);
    int unlockMode = 1;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        if (world != nullptr)
            hknpBSWorld_markForWrite(world);
    }
    else
    {
        world = nullptr;
        unlockMode = 2;
    }

    apController->removePhysicsStepSubscriptionsImpl();

    if (world != nullptr)
    {
        if (unlockMode == 0)
        {
            hknpBSWorld_unmarkForRead(world);
            return;
        }
        hknpBSWorld_unmarkForWrite(world);
    }
}
}   // namespace ns_UnsubscribeControllerFromWorld

// @f4 0x140dc8e80
namespace ns_lambda_f6b56162_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_f6b56162_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(value1);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[19](value1);
    char* value4 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value4) = result3;
    char* value5 = *reinterpret_cast<char**>(arg0);
    uint8_t value6 = *reinterpret_cast<uint8_t*>(value5);
    bool value7 = value6 == 0;
    return value7;
}
}   // namespace ns_lambda_f6b56162_operator_call

// @f4 0x140dc8fe0
namespace ns_lambda_f19ded63_operator_call {
class Actor;
class TESObjectWEAP;
class BGSEquipIndex { public: uint32_t value; };
class TaskQueueInterface
{
public:
  void QueueReparentWeapon(Actor *,const TESObjectWEAP *,BGSEquipIndex,bool);
};

extern TaskQueueInterface *TaskQueueInterface_pInstance;

uint64_t lambda_f19ded63_operator_call(uint64_t *argument1,int64_t *argument2)
{
  if (*argument2 != 0) {
    BGSEquipIndex index = { (uint32_t)((int)argument2[3]) };
    TaskQueueInterface_pInstance->QueueReparentWeapon((Actor *)*argument1,(const TESObjectWEAP *)*argument2,index,*(bool *)argument1[1]);
  }
  return 1;
}
}   // namespace ns_lambda_f19ded63_operator_call

// @f4 0x140dca3e0
namespace ns_lambda_bc9255b1_operator_call {
class Actor;
class ActorValueInfo;
class BGSObjectInstance;
class HitData;

// src: PC_PDB_2019 0x140dc9790
class BGSBodyPart {
public:
    // Only the fields used by the limb predicate are mapped here.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    const ActorValueInfo* actorValue;
    uint64_t : 64;
    uint32_t : 32;
    uint8_t flags;
    uint8_t limb;
};

// src: PC_PDB_2019 0x1402adb60
namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    kTorso = 0
};
}

// src: Paged arena for the limbs already queued for dismemberment.
class LimbArena {
    typedef BGSBodyPartDefs::LIMB_ENUM Limb;

    struct Page {
        Limb limbs[32];
        Page* next;
    };

public:
    struct Iterator {
        Limb* limb;
        Page* page;

        explicit Iterator(Limb* end) : limb(end), page(nullptr) {}
        Iterator(Page* owner, Limb* first) : limb(owner ? first : nullptr), page(owner) {}

    };

    Iterator Begin() const
    {
        return first == last ? End() : Iterator(head, first);
    }

    Iterator End() const
    {
        return Iterator(EndPosition());
    }

    Limb* EndPosition() const
    {
        return EndLimb(tail, last);
    }

private:
    static Limb* EndLimb(Page* page, Limb* limb)
    {
        if (page && limb >= page->limbs + 32) {
            Page* next = page->next;
            if (next)
                limb = next->limbs;
        }
        return limb;
    }

    uint64_t : 64;
    Page* head;
    uint64_t : 64;
    Page* tail;
    uint64_t : 64;
    Limb* last;
    Limb* first;
};

class LimbResultHandler;

// src: PC_PDB_2019 0x140dca3e0
struct lambda_bc9255b12e996b8e22f39a5cd82a7c46 {
    const LimbArena& queuedLimbs;
    const bool& headOnly;
    bool& dismember;
    bool& explode;
    const bool& allowExplosion;
    Actor* actor;
    const HitData& hitData;
    const BGSObjectInstance& weapon;
    const bool& forceDismember;
    const LimbResultHandler& handleResult;

    bool operator()(const BGSBodyPart& arBodyPart) const;
};

void CheckLimbExplodeOrDismember(Actor* actor, const BGSBodyPart* bodyPart, const HitData& hitData,
                                const BGSObjectInstance& weapon, bool forceDismember, bool& explode,
                                bool& dismember); // src: PC_PDB_2019 0x140dc9790
void lambda_7773402c_operator_call(const LimbResultHandler& handler, const BGSBodyPart& bodyPart, bool explode,
                   bool dismember, bool allowExplosion, bool forceDismember);

// src: PC_PDB_2019 0x140dca3e0
bool lambda_bc9255b12e996b8e22f39a5cd82a7c46::operator()(const BGSBodyPart& arBodyPart) const
{
    if (!arBodyPart.limb || !arBodyPart.actorValue)
        return true;

    const BGSBodyPartDefs::LIMB_ENUM limb = static_cast<BGSBodyPartDefs::LIMB_ENUM>(arBodyPart.limb);
    const LimbArena& arena = queuedLimbs;
    const auto& begin = arena.Begin();
    auto* part = begin.limb;
    auto* page = begin.page;
    const auto* end = arena.EndPosition();
    bool alreadyQueued;
    for (;;) {
        if (part == end) {
            alreadyQueued = false;
            break;
        }
        if (*part == limb) {
            alreadyQueued = true;
            break;
        }
        ++part;
        if (part >= page->limbs + 32) {
            page = page->next;
            if (page)
                part = page->limbs;
        }
    }

    const uint8_t kIsHead = 0x10; // src: Head restriction on additional limb processing.
    const bool canProcess = !headOnly || (arBodyPart.flags & kIsHead) != 0;
    if (!alreadyQueued && canProcess) {
        dismember = alreadyQueued;
        explode = allowExplosion;
        CheckLimbExplodeOrDismember(actor, &arBodyPart, hitData, weapon,
                                    forceDismember, explode, dismember);
        lambda_7773402c_operator_call(handleResult, arBodyPart, explode, dismember,
                      allowExplosion, forceDismember);
    }
    return true;
}
}   // namespace ns_lambda_bc9255b1_operator_call

// @f4 0x140dca8b0
namespace ns_lambda_dd887424_operator_call {
char* BSClothUtils_CreateClothFor3d(char*, uint32_t, char*, char*);
void BSClothExtraData_SetWorld(char*, char*);
char* BSSkin_Instance_MakeClone(char*, char*);
void BSGeometry_SetSkinInstance(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_dd887424_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* result3 = BSClothUtils_CreateClothFor3d(arg1, 0, (value1 + 0x70), value2);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        if (value4 != 0) {
            char* value5 = *reinterpret_cast<char**>((value4 + 0x148));
            BSClothExtraData_SetWorld(result3, value5);
            char* value7 = *reinterpret_cast<char**>((arg0 + 0x20));
            *reinterpret_cast<uint8_t*>(value7) = 1;
        }
    }
    char* value10 = *reinterpret_cast<char**>((arg1 + 0x140));
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>((arg0 + 0x18));
        char* result12 = BSSkin_Instance_MakeClone(value10, value11);
        BSGeometry_SetSkinInstance(arg1, result12);
    }
    return 0;
}
}   // namespace ns_lambda_dd887424_operator_call

// @f4 0x140dca930
namespace ns_lambda_770c739d_operator_call {
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
void NiObjectNET_RemoveExtraData(void*, void*);

int lambda_770c739d_operator_call(void* apArg1, void* apArg2)
{
    NiObjectNET_RemoveExtraData(apArg2, BSDismember_BSShaderDismembermentExtraData_sTag);
    return 0;
}
}   // namespace ns_lambda_770c739d_operator_call

// @f4 0x140dca950
namespace ns_lambda_770c739d_helper_func_cdecl {
extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];
void NiObjectNET_RemoveExtraData(void*, void*);

int lambda_770c739d_helper_func_cdecl(void* apArg1)
{
    NiObjectNET_RemoveExtraData(apArg1, BSDismember_BSShaderDismembermentExtraData_sTag);
    return 0;
}
}   // namespace ns_lambda_770c739d_helper_func_cdecl

// @f4 0x140dca980
namespace ns_UpdateFightReaction {
extern int TESReactionForm_GetFactionCombatRelation(void* object, void* data);

// src: reasoned name; resolves the lookup value for a selector, falling back to the selector itself.
// The lookup operates on the field at offset 0x30 of the object.
int ResolveSelectorValue(unsigned int selector, void* object, void* data)
{
    int value = TESReactionForm_GetFactionCombatRelation(&((unsigned char*)object)[0x30], data);
    switch (selector) {
    case 0: return value;
    case 1:
        if (value != 0) return value;
        break;
    case 3:
        if (value == 2) return value;
        break;
    }
    return selector;
}
}   // namespace ns_UpdateFightReaction

// @f4 0x140dcac70
namespace ns_GetVATSPickFilter {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern uint32_t eFXColliderLayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_53;
bool bhkCollisionFilter_FindLayerByName(void* table, const BSFixedString& name, uint32_t* out) throw();

uint64_t GetVATSPickFilter()
{
    if (eFXColliderLayer_2 == 0x40) {
        void* table = BSTSingletonSDMBase_pinstanceS_53;
        bool missing = !bhkCollisionFilter_FindLayerByName(table, BSFixedString("L_FXCOLLIDER"), &eFXColliderLayer_2);
        uint32_t bit = eFXColliderLayer_2;
        if (missing)
            bit = 0;
        eFXColliderLayer_2 = bit;
    }
    return (1ull << eFXColliderLayer_2) | 0x1027413631full;
}
}   // namespace ns_GetVATSPickFilter

// @f4 0x140dcad00
namespace ns_IsCriminalValid {
// The object's virtual table; slot 192 is at +0x600.  src: reasoned name
struct ObjectVtbl {
    void* m_pad000[192];
    bool (*Check)(void* pSelf, bool bFlag);   // +0x600
};

// The object reached through the owner.  src: reasoned name
struct CheckedObject {
    ObjectVtbl* m_pVTable;   // +0x00
    uint8_t m_pad008[8];
    uint32_t m_uField10;     // +0x10
};

// The owner holding the object pointer.  src: reasoned name
struct OwnerObject {
    CheckedObject* m_pField00;   // +0x00
};

// Tests whether the object may be used.  src: reasoned name
bool IsCriminalValid(OwnerObject* self)
{
    CheckedObject* pObject = self->m_pField00;
    if (!pObject)
        goto accepted;

    {
        uint32_t uFlags = pObject->m_uField10;
        uint8_t bit11 = (uint8_t)(uFlags >> 11) & 1;
        uint8_t bit5 = (uint8_t)(uFlags >> 5) & 1;

        if (bit11 || bit5 || pObject->m_pVTable->Check(pObject, true))
            return false;
    }

accepted:
    return true;
}
}   // namespace ns_IsCriminalValid

// @f4 0x140dcad60
namespace ns_lambda_95afeccb_operator_call {
extern "C" {
    void Actor_GetFireNode(void* param_rcx, uint32_t param_edx);
}

struct TargetStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

int32_t lambda_95afeccb_operator_call(TargetStruct* self, TargetStruct* param_rdx)
{
    uint32_t val = param_rdx->unk18;
    void* target = *(void**)((uint8_t*)self);
    Actor_GetFireNode(target, val);
    return 1;
}
}   // namespace ns_lambda_95afeccb_operator_call

// @f4 0x140dcad90
namespace ns_lambda_5e633b69_operator_call {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_5e633b69_operator_call(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0x58)))[1]((value1 + 0x58));
    return 1;
}
}   // namespace ns_lambda_5e633b69_operator_call

// @f4 0x140dcadd0
namespace ns_lambda_d9bb3bad_operator_call {
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void* object, void** source);

int lambda_d9bb3bad_operator_call(void** pointer, void* source)
{
    if (source != NULL)
    {
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*pointer, &source);
    }
    return 1;
}
}   // namespace ns_lambda_d9bb3bad_operator_call

// @f4 0x140dcae00
namespace ns_lambda_df9493e8_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_df9493e8_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[20](value1);
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[5](value4, 0);
    }
    return 1;
}
}   // namespace ns_lambda_df9493e8_operator_call

// @f4 0x140dcae40
namespace ns_lambda_df9493e8_helper_func_cdecl {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_df9493e8_helper_func_cdecl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[20](value1);
        char* value4 = *reinterpret_cast<char**>(arg0);
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[5](value4, 0);
    }
    return 1;
}
}   // namespace ns_lambda_df9493e8_helper_func_cdecl

// @f4 0x140dcaea0
namespace ns_lambda_b5b5fd7d_operator_call {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
extern unsigned char BSClothExtraData_ExtraDataStr;
extern void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* input);
extern void* bhkNPCollisionObject_GetWorld(void* node);
extern void hknpBSWorld_markForWrite(void* object);
extern void hknpBSWorld_unmarkForRead(void* object);
extern void hknpBSWorld_unmarkForWrite(void* object);
extern void bhkNPCollisionObject_ReleaseSystemInstance(void* node);
extern void* NiObjectNET_GetExtraData(void* input, void* type);
extern void BSClothExtraData_SetWorld(void* object, unsigned int flags);

struct OwnershipHandle
{
    void* object;
    unsigned int mode;

};

// src: reasoned name; replaces an ownership handle from an input node and marks the node processed.
int ReplaceOwnershipHandleFromInput(OwnershipHandle** destination, void* input)
{
    void* node = bhkNPCollisionObject_GetbhkNPCollisionObject(input);
    if (node) {
        void* replacement = bhkNPCollisionObject_GetWorld(node);
        unsigned int mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (replacement)
                hknpBSWorld_markForWrite(replacement);
        } else {
            replacement = 0;
            mode = 2;
        }
        OwnershipHandle* handle = *destination;
        if (handle->object != replacement) {
            if (handle->object) {
                if (!handle->mode)
                    hknpBSWorld_unmarkForRead(handle->object);
                else
                    hknpBSWorld_unmarkForWrite(handle->object);
                handle->object = 0;
                handle->mode = 2;
            }
            handle->object = replacement;
            handle->mode = mode;
        } else if (replacement) {
            if (!mode)
                hknpBSWorld_unmarkForRead(replacement);
            else
                hknpBSWorld_unmarkForWrite(replacement);
        }
        bhkNPCollisionObject_ReleaseSystemInstance(node);
        *reinterpret_cast<unsigned short*>(static_cast<char*>(node) + 0x18) |= 0x80;
    }
    void* specialized = NiObjectNET_GetExtraData(input, &BSClothExtraData_ExtraDataStr);
    if (specialized)
        BSClothExtraData_SetWorld(specialized, 0);
    return 0;
}
}   // namespace ns_lambda_b5b5fd7d_operator_call

// @f4 0x140dcafc0
namespace ns_lambda_7144bcd0_operator_call {
extern unsigned char BSClothExtraData_ExtraDataStr[];

void* NiObjectNET_GetExtraData(void*, void*);
void BSClothExtraData_ReleaseInstances(void*);

int lambda_7144bcd0_operator_call(void*, void* object)
{
    void* result = NiObjectNET_GetExtraData(object, BSClothExtraData_ExtraDataStr);
    if (result != 0) {
        BSClothExtraData_ReleaseInstances(result);
    }
    return 0;
}
}   // namespace ns_lambda_7144bcd0_operator_call

// @f4 0x140dcaff0
namespace ns_lambda_7144bcd0_helper_func_cdecl {
char* NiObjectNET_GetExtraData(char*, char*);
void BSClothExtraData_ReleaseInstances(char*);
extern char BSClothExtraData_ExtraDataStr[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_7144bcd0_helper_func_cdecl(char* arg0)
{
    char* result1 = NiObjectNET_GetExtraData(arg0, BSClothExtraData_ExtraDataStr);
    if (result1 != 0) {
        BSClothExtraData_ReleaseInstances(result1);
    }
    return 0;
}
}   // namespace ns_lambda_7144bcd0_helper_func_cdecl

// @f4 0x140dcb040
namespace ns_lambda_ff58aef5_operator_call {
char* NiObjectNET_GetExtraData(char*, char*);
void BSClothExtraData_SetWorld(char*, char*);
extern char BSClothExtraData_ExtraDataStr[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ff58aef5_operator_call(char* arg0, char* arg1)
{
    char* result1 = NiObjectNET_GetExtraData(arg1, BSClothExtraData_ExtraDataStr);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        BSClothExtraData_SetWorld(result1, value2);
    }
    return 0;
}
}   // namespace ns_lambda_ff58aef5_operator_call

// @f4 0x140dcb0a0
namespace ns_lambda_c16cb036_operator_call {
// A 32-bit filter word: the low half is kept, the high half is the group.
struct FilterInfo {
    FilterInfo();

    uint32_t low : 16;
    uint32_t group : 16;
};

class FilterTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void SetOwner(void* owner);
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void SetFilterInfo(FilterInfo info);

    FilterInfo bhkNPCollisionObject_GetCollisionFilterInfo();
};

// Gives targets an owner and a filter group.
struct GroupAssigner {
    uint32_t lambda_c16cb036_operator_call(FilterTarget* target);

    void* owner;
    uint32_t group;
};

// Sets the target's owner and replaces the group half of its filter word. Always returns 0.
uint32_t GroupAssigner::lambda_c16cb036_operator_call(FilterTarget* target)
{
    target->SetOwner(owner);
    FilterInfo info = target->bhkNPCollisionObject_GetCollisionFilterInfo();
    info.group = group;
    target->SetFilterInfo(info);
    return 0;
}
}   // namespace ns_lambda_c16cb036_operator_call

// @f4 0x140dcb110
namespace ns_lambda_4f954974_operator_call {
char* bhkNPCollisionObject_GetCollisionFilterInfo(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_4f954974_operator_call(char* arg0, char* arg1)
{
    uint64_t out1;
    char* result1 = bhkNPCollisionObject_GetCollisionFilterInfo(arg1, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>(result1);
    uint32_t value3 = value2 & 0x1f00;
    if (value3 != 0x1400) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*, char*, uint32_t)>(arg1))[46](arg1, value5, value3);
    }
    return 0;
}
}   // namespace ns_lambda_4f954974_operator_call

// @f4 0x140dcb190
namespace ns_lambda_bfcd35c4_operator_call {
// Collision filter produced by GetCollisionFilterInfo.
struct CollisionFilter
{
    unsigned int uiFilter;
};

// bhkNPCollisionObject: the vtable pointer at offset 0, the ref count at
// offset 8, and AddToWorld in vtable slot 0x170. // src: PDB 1.10.155
struct NPCollisionObject
{
    virtual void unused00() {}
    virtual void unused01() {}
    virtual void unused02() {}
    virtual void unused03() {}
    virtual void unused04() {}
    virtual void unused05() {}
    virtual void unused06() {}
    virtual void unused07() {}
    virtual void unused08() {}
    virtual void unused09() {}
    virtual void unused10() {}
    virtual void unused11() {}
    virtual void unused12() {}
    virtual void unused13() {}
    virtual void unused14() {}
    virtual void unused15() {}
    virtual void unused16() {}
    virtual void unused17() {}
    virtual void unused18() {}
    virtual void unused19() {}
    virtual void unused20() {}
    virtual void unused21() {}
    virtual void unused22() {}
    virtual void unused23() {}
    virtual void unused24() {}
    virtual void unused25() {}
    virtual void unused26() {}
    virtual void unused27() {}
    virtual void unused28() {}
    virtual void unused29() {}
    virtual void unused30() {}
    virtual void unused31() {}
    virtual void unused32() {}
    virtual void unused33() {}
    virtual void unused34() {}
    virtual void unused35() {}
    virtual void unused36() {}
    virtual void unused37() {}
    virtual void unused38() {}
    virtual void unused39() {}
    virtual void unused40() {}
    virtual void unused41() {}
    virtual void unused42() {}
    virtual void unused43() {}
    virtual void unused44() {}
    virtual void unused45() {}
    virtual void AddToWorld(NPCollisionObject* world) {}

    unsigned int m_uiRefCount;
};

// bhkNPCollisionObject::GetCollisionFilterInfo // src: PDB 1.10.155
void bhkNPCollisionObject_GetCollisionFilterInfo(NPCollisionObject* obj, CollisionFilter* filter);

// <lambda_bfcd35c467fbc8b3af041e9c5ec6b2e2>::operator() // src: PDB 1.10.155
__int64 lambda_bfcd35c4_operator_call(NPCollisionObject* apOther, NPCollisionObject* apVisited)
{
    CollisionFilter filter;
    bhkNPCollisionObject_GetCollisionFilterInfo(apVisited, &filter);

    unsigned int bits = filter.uiFilter;
    if ((((unsigned char)(bits >> 14)) & 1u) == 0 &&
        ((unsigned char)apOther->m_uiRefCount == 0 || (bits & 0x1F00u) != 0x1400u))
    {
        apVisited->AddToWorld(*(NPCollisionObject**)apOther);
    }
    return 0;
}
}   // namespace ns_lambda_bfcd35c4_operator_call

// @f4 0x140dcb530
namespace ns_lambda_4a732a31_operator_call {
struct SourceInfo;

struct SubObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0(void* arg);
};

struct Target {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(void* arg);
    virtual void unk170(void* arg);
    virtual void unk178();
    virtual void unk180(uint32_t value);

    uint64_t padding08;
    SubObject* subObject;
    uint16_t flags;
};

struct Object {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    void* unk10;
    void* unk18;
};
SourceInfo* bhkNPCollisionObject_GetCollisionFilterInfo(void*,uint32_t*);
void bhkNPCollisionObject_SetLinearVelocity(Target* target, void* arg);

int lambda_4a732a31_operator_call(Object* config, Target* target)
{
    target->unk168(config->unk00);
    target->flags |= 0x40;

    target->subObject->unk1a0(config->unk18);

    uint32_t value;
    bhkNPCollisionObject_GetCollisionFilterInfo((void*)target, &value);
    value = (value & 0xff80) | (config->unk08 << 16) | 0x20;
    target->unk180(value);

    target->unk170(config->unk00);

    if (config->unk0c != 0)
        bhkNPCollisionObject_SetLinearVelocity(target, config->unk10);

    return 0;
}
}   // namespace ns_lambda_4a732a31_operator_call

// @f4 0x140dcb5f0
namespace ns_lambda_c3bf1d01_operator_call {
void TESObjectREFR_InitModHavok(char*, char*, char*, uint32_t);
void BipedAnim_InitHavok(char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool lambda_c3bf1d01_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x10));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value3 = *reinterpret_cast<char**>((arg2 + 0x30));
        char* value4 = *reinterpret_cast<char**>(value2);
        TESObjectREFR_InitModHavok(value4, value3, value1, 0);
    }
    char* value6 = *reinterpret_cast<char**>((arg2 + 0x30));
    uint32_t value7 = *reinterpret_cast<uint32_t*>(arg1);
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
    BipedAnim_InitHavok(value8, value7, value6);
    return true;
}
}   // namespace ns_lambda_c3bf1d01_operator_call

// @f4 0x140dcb650
namespace ns_lambda_9a100de1_operator_call {
struct RefCounted
{
    virtual void unknown000(int);
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    long refCount;
};

struct Holder
{
    RefCounted* object;
};

int lambda_9a100de1_operator_call(void* source, Holder* holder)
{
    RefCounted* object = holder->object;
    object->unknown028();
    object = holder->object;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->unknown000(1);
    return 1;
}
}   // namespace ns_lambda_9a100de1_operator_call

// @f4 0x140dcb690
namespace ns_lambda_9a100de1_helper_func_cdecl {
typedef uint64_t code_t(...);

static __forceinline void Help_1(int64_t *& saved)
{
    auto t1 = *(code_t **)(*saved + 0x28);
    (*(t1))(saved);
    long count0 = _InterlockedDecrement((long *)(saved + 1));
    if (!count0)
    {
      (**(code_t **)*saved)(saved, 1);
    }
}

uint64_t lambda_9a100de1_helper_func_cdecl(int64_t *a1)
{

  {

    {


      int64_t *saved;
      int64_t *first;
      uint64_t *second;
      first = (int64_t *)*a1;
      saved = (int64_t *)*a1;
      if (first != (int64_t *)0x0)
      {
        _InterlockedIncrement((long *)(first + 1));
      }
      {
          int64_t *& saved_in1 = saved;
          auto t1 = *(code_t **)(*saved_in1 + 0x28);
          (*(t1))(saved_in1);
          if (!(_InterlockedDecrement((long *)(saved_in1 + 1))))
          {
            (**(code_t **)*saved_in1)(saved_in1, 1);
          }
      }

      second = (uint64_t *)*a1;
      if (second != (uint64_t *)0x0)
      {
        int *secondCountAddr;
        secondCountAddr = (int *)(second + 1);
        if (_InterlockedDecrement((long *)secondCountAddr) == 0)
        {
          (**(code_t **)*second)(second, 1);
        }
      }
    }
  }
  return 1u;
}
}   // namespace ns_lambda_9a100de1_helper_func_cdecl

// @f4 0x140dcb760
namespace ns_lambda_547add61_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object4* m10;
    Object6* m18;
    void* m20;
    void* m28;
    void* m30;
};

struct Object2
{
    int m0;
};

struct Object3
{
    int m0;
};

struct Object4
{
    int m0;
};

struct Object5
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48(int, int);
    uint8_t pad8[0x8];
    Object7* m10;
    unsigned short m18;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
{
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52(void*);
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object8
{
    int m0;
};

void* hknpBodyManager_setBodyName(void*, int, void*);
void* BSFixedString_QString(void*);
void bhkNPCollisionObject_SetMotionType(void*, int);
Object8* bhkNPCollisionObject_GetBodyId(void*, void*);
void bhkNPCollisionObject_SetLinearVelocity(void*, void*);
void bhkNPCollisionObject_GetCollisionFilterInfo(void*, void*);
bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void*);

int lambda_547add61_operator_call(Object* apArg1, Object5* apArg2)
{
    int filter;
    int bodyId;
    bhkNPCollisionObject_SetMotionType(apArg2, apArg1->m0->m0);
    bhkNPCollisionObject_GetCollisionFilterInfo(apArg2, &filter);
    Object3* value3 = apArg1->m8;
    int value4 = value3->m0;
    value4 ^= filter;
    value4 &= 0x7f;
    filter ^= value4;
    (&filter)[0] = filter;
    Object4* value7 = apArg1->m10;
    int value8 = value7->m0;
    if (value8 != 0)
    {
        value8 <<= 0x10;
        filter = (uint16_t)filter | value8;
        (&filter)[0] = filter;
    }
    apArg2->vf48(filter, value4);
    if (apArg1->m18->m0 != 0)
    {
        if (!bhkNPCollisionObject_IsBodyStaticOrKeyframed(apArg2))
        {
            apArg2->m18 |= 0x40;
            apArg2->m10->vf52(apArg1->m20);
            bhkNPCollisionObject_SetLinearVelocity(apArg2, apArg1->m28);
        }
    }
    void* result7 = BSFixedString_QString(&apArg2->m10->m10);
    Object8* result8 = (Object8*)(bhkNPCollisionObject_GetBodyId(apArg2, &bodyId));
    hknpBodyManager_setBodyName(apArg1->m30, result8->m0, result7);
    return 0;
}
}   // namespace ns_lambda_547add61_operator_call

// @f4 0x140dcb850
namespace ns_IsBow {
extern "C" {
extern const char* bowName;
extern uint32_t S87_Actor;
extern char string_137;
extern char atexit_anonymous_namespace_IsBow_bowName;
}

struct Object2 {
    uint64_t unk00;
    uint64_t unk08;
    const char* name;
};

struct Object {
    uint8_t unk000[0x128];
    Object2** entries;
    uint16_t unk130;
    uint16_t count;
};

extern "C" void BSFixedString_ctor_char(void* object, const char* text);
extern "C" void atexit_atonexit(void* registry);

extern "C" bool IsBow(Object* object)
{
    bool found = false;
    if (object) {
        uint32_t flags = S87_Actor;
        uint32_t index = 0;
        uint32_t mask = index + 1;
        while (!found) {
            if (index >= object->count)
                break;
            Object2* entry = object->entries[index];
            if (entry) {
                if ((flags & mask) == 0) {
                    flags |= mask;
                    S87_Actor = flags;
                    BSFixedString_ctor_char(&bowName, (const char*)&string_137);
                    atexit_atonexit(&atexit_anonymous_namespace_IsBow_bowName);
                    flags = S87_Actor;
                }
                if (entry->name == bowName)
                    found = true;
            }
            ++index;
        }
    }
    return found;
}
}   // namespace ns_IsBow

// @f4 0x140dccb90
namespace ns_lambda_b23d0e6b_operator_call {
extern "C" void RefrInteraction_GetActor(void* self, void** out);
extern "C" void TESWorldSpace_RemoveFromSky(void* self, void* ptr);
extern "C" void* pPlayer_2;

struct Cls {
    void* unk00;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" int lambda_b23d0e6b_operator_call(Cls* self, Ref** handle)
{
    void* local = nullptr;
    void* obj = *reinterpret_cast<void**>(handle);
    if (obj != nullptr) {
        RefrInteraction_GetActor(obj, &local);
        void* p = local;
        if (p != nullptr) {
            if (p != pPlayer_2) {
                void* v = *reinterpret_cast<void**>(self->unk00);
                TESWorldSpace_RemoveFromSky(v, p);
                p = local;
            }
            if (p != nullptr) {
                Ref* r = reinterpret_cast<Ref*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long prev = _InterlockedExchangeAdd(&r->refCount, -1);
                if ((prev - 1) & 0x3FF) {
                } else {
                    void** vt = *reinterpret_cast<void***>(r);
                    reinterpret_cast<void(*)(void*)>(vt[1])(r);
                }
            }
        }
    }
    Ref* h = *handle;
    if (h != nullptr) {
        if (_InterlockedDecrement(&h->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(h);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(h, 1);
        }
    }
    return 1;
}
}   // namespace ns_lambda_b23d0e6b_operator_call

// @f4 0x140dccc50
namespace ns_lambda_f2f103e8_operator_call {
extern "C" void RefrInteraction_GetActor(void* self, void** out);
extern "C" void TESWorldSpace_AddToSky(void* self, void* ptr);
extern "C" void* pPlayer_2;

struct Cls {
    void* unk00;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" int lambda_f2f103e8_operator_call(Cls* self, Ref** handle)
{
    void* local = nullptr;
    void* obj = *reinterpret_cast<void**>(handle);
    if (obj != nullptr) {
        RefrInteraction_GetActor(obj, &local);
        void* p = local;
        if (p != nullptr) {
            if (p != pPlayer_2) {
                void* v = *reinterpret_cast<void**>(self->unk00);
                TESWorldSpace_AddToSky(v, p);
                p = local;
            }
            if (p != nullptr) {
                Ref* r = reinterpret_cast<Ref*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long prev = _InterlockedExchangeAdd(&r->refCount, -1);
                if ((prev - 1) & 0x3FF) {
                } else {
                    void** vt = *reinterpret_cast<void***>(r);
                    reinterpret_cast<void(*)(void*)>(vt[1])(r);
                }
            }
        }
    }
    Ref* h = *handle;
    if (h != nullptr) {
        if (_InterlockedDecrement(&h->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(h);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(h, 1);
        }
    }
    return 1;
}
}   // namespace ns_lambda_f2f103e8_operator_call

// @f4 0x140dccd10
namespace ns_lambda_866ea7a0_operator_call {
// The global state the scale is checked against.  src: reasoned name
struct DccState
{
    char pad0[0x40];
    int m_iField40;        // +0x40
    char pad44[0x90 - 0x44];
    void* m_pField90;      // +0x90
};

// The object the update is applied to.  src: reasoned name
struct DccTarget
{
    void* m_pField0;  // +0x00
};

// The global state pointer.  src: reasoned name
extern "C" DccState* BSTSingletonSDMBase_pinstanceS_57;

// The default scale.  src: data in the executable
extern "C" float appTimer_fDelta;

// Returns the state's scale factor for the object.  src: reasoned name
extern "C" float VATS_GetUpdateMult(DccState* aState, void* aObject);

// Applies the scale to the destination.  src: reasoned name
extern "C" void MuzzleFlash_Update(void* aDestination, float aScale, void* aObject);

// Applies the object's scale to the destination and reports success.
// src: reasoned name
int lambda_866ea7a0_operator_call(DccTarget* self, void* aDestination)
{
    DccState* state = BSTSingletonSDMBase_pinstanceS_57;
    float scale = appTimer_fDelta;

    if (state->m_iField40 == 1 && self->m_pField0 == state->m_pField90)
        scale *= VATS_GetUpdateMult(state, self->m_pField0);

    MuzzleFlash_Update(aDestination, scale, self->m_pField0);
    return 1;
}
}   // namespace ns_lambda_866ea7a0_operator_call

// @f4 0x140dccda0
namespace ns_lambda_23c36457_operator_call {
void AIProcess_RemoveQueuedItem(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_23c36457_operator_call(char* arg0, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x300));
    char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
    AIProcess_RemoveQueuedItem(value3, value4, arg1);
    return 1;
}
}   // namespace ns_lambda_23c36457_operator_call

// @f4 0x140dccf70
namespace ns_CalculateIntegerDirection {
extern float TWOPI_Actor;
extern float DEG_90_Actor;
extern float DEG_45_Actor;
float fmodf_2(float, float);

unsigned int CalculateIntegerDirection(float afDirection) // src: PDB 1.10.155
{
    float fTwoPi = TWOPI_Actor;
    float fAngle = DEG_45_Actor + afDirection;

    if (fTwoPi >= 0.0f) {
        if (fAngle > fTwoPi) {
            fAngle = fmodf_2(fAngle, fTwoPi);
        }
        else if (!(fAngle >= 0.0f)) {
            fAngle = fmodf_2(fAngle, fTwoPi) + fTwoPi;
        }
    }

    return (unsigned int)(int)(fAngle / DEG_90_Actor);
}
}   // namespace ns_CalculateIntegerDirection

// @f4 0x140dcd0d0
namespace ns_lambda_1f3cc53e_operator_call {
struct EffectItem
{
    uint8_t pad00[0x70];
    int32_t flags;
    uint8_t pad74[0x54];
    float magnitudeOffset;
};

struct EffectController
{
    uint8_t pad00[0x10];
    EffectItem* item;
};

struct EffectCallback
{
    virtual void unk00() throw();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30() throw();
    virtual void unk38();
    virtual float notify(void* first, void* second, void* third);
};

struct ActiveEffect
{
    uint8_t pad00[0x48];
    void* arg48;
    EffectController* controller;
    EffectCallback* callback;
    void* arg60;
    char pad68[0x14];
    float magnitude;
};

struct EffectHolder
{
    ActiveEffect* effect;
};

uint32_t EffectItem_GetDuration(EffectController* controller) throw();
void ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(ActiveEffect* effect, float value, void* actor, void* __restrict modification) throw();
// src: PC_PDB_2019 0x140dcd0d0
int lambda_1f3cc53e_operator_call(void*, EffectHolder* holder)
{
    ActiveEffect* __restrict effect = (&holder->effect)[0];
    EffectController* controller = (&effect->controller)[0];
    EffectItem* item = (&controller->item)[0];
    float offset = (0x600 & (&item->flags)[0]) == 0 ? (&item->magnitudeOffset)[0] : 0.0f;
    int duration = EffectItem_GetDuration(controller);
    effect = (&holder->effect)[0];
    EffectCallback* callback = (&effect->callback)[0];
    void* arg60 = effect->arg60;
    void* arg50 = effect->controller;
    float value = (float)duration + offset;
    void* arg48 = effect->arg48;
    (&effect->magnitude)[0] = value;
    float notified = callback->notify(arg48, arg50, arg60);
    ActiveEffect_ResetMagnitude_MagicTarget_IPostCreationModification(effect, notified, nullptr, nullptr);
    return 1;
}
}   // namespace ns_lambda_1f3cc53e_operator_call

// @f4 0x140dcd1a0
namespace ns_lambda_3c5f421d_operator_call {
class TESForm;

class BGSListForm {
public:
    int GetItemIndex(const TESForm* form) const;
};

struct SubData {
    uint8_t pad00[0xc8];
    BGSListForm* listForm;
};

struct OwnerData {
    uint8_t pad00[0x330];
    SubData* sub;
    __forceinline BGSListForm* GetList() const { return sub->listForm; }
};

struct FindFunctor {
    bool* found;
    OwnerData* owner;
};

extern "C" uint32_t lambda_3c5f421d_operator_call(FindFunctor* self, const TESForm* form) {
    *self->found = form && self->owner->GetList()->GetItemIndex(form) >= 0;
    return *self->found ? 0 : 1;
}
}   // namespace ns_lambda_3c5f421d_operator_call

// @f4 0x140dcd220
namespace ns_lambda_3c472706_operator_call {
struct Object
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Inner;

struct Data
{
    char pad00[0xb1];
    uint8_t flag;               // 0xb1
    char padb2[0xc8 - 0xb2];
    Inner* inner;     // 0xc8
};

struct Owner
{
    char pad00[0x330];
    Data* data;       // 0x330
};

int BGSListForm_GetItemIndex(Inner* inner, Object* object, Data* data);

class Functor
{
public:
    int lambda_3c472706_operator_call(Object* object);

    Owner* owner;     // 0x00
    bool* result;               // 0x08
};

int Functor::lambda_3c472706_operator_call(Object* object)
{
    if (object && object->type == 8)
    {
        Inner* inner = owner->data->inner;
        if (BGSListForm_GetItemIndex(inner, object, owner->data) >= 0)
        {
            *result = owner->data->flag == 0;
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_lambda_3c472706_operator_call

// @f4 0x140dcd370
namespace ns_GetVelocitySqr {
bool bhkNPCollisionObject_GetLinearVelocity(void* object, float* out);

float GetVelocitySqr_bhkNPCollisionObject(void* object)
{
    __declspec(align(16)) float components[4];
    float result = 0.0f;

    if (object != 0)
    {
        if (bhkNPCollisionObject_GetLinearVelocity(object, components))
        {
            __m128 values = _mm_load_ps(components);
            __m128 squared = _mm_mul_ps(values, values);
            __m128 a = _mm_shuffle_ps(squared, squared, 0);
            __m128 b = _mm_shuffle_ps(squared, squared, 0x55);
            __m128 c = _mm_shuffle_ps(squared, squared, 0xaa);
            __m128 sum = _mm_add_ps(a, b);
            sum = _mm_add_ps(sum, c);
            result = _mm_cvtss_f32(sum);
        }
    }

    return result;
}
}   // namespace ns_GetVelocitySqr

// @f4 0x140dcd490
namespace ns_GetLifeStateStopsAwakeSound {
class Object;
struct Arg1;

class Object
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual unsigned char V192(unsigned int);
	char pad08[0x128];
	unsigned int u130;
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};

unsigned char GetLifeStateStopsAwakeSound(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apThis->V192(0);
	if (!(unsigned char)r0)
	{
	unsigned int v0 = apThis->u130 & 0x1e0000;
	if ((v0) != 0x60000 || !apArg1->u18)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_GetLifeStateStopsAwakeSound

// @f4 0x140dcd500
namespace ns_lambda_168a5c8f_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_71;

// src: PDB 1.10.155
struct TBO_InstanceDataVtbl
{
	void (__fastcall *dtr_TBO_InstanceData)(void *pInstance, int flags);
};

// src: PDB 1.10.155
struct TBO_InstanceData
{
	TBO_InstanceDataVtbl *vtable; // +0
	volatile long refCount;       // +8  BSIntrusiveRefCounted
};

// src: PDB 1.10.155  BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>
struct TBO_InstanceDataPtr
{
	TBO_InstanceData *pPtr; // +0
};

// src: PDB 1.10.155
struct BGSObjectInstance
{
	void *pObject;                   // +0
	TBO_InstanceDataPtr spInstanceData; // +8
};

// src: PDB 1.10.155  (TESBoundObject view: only the field used here)
struct TESBoundObjectView
{
	char pad0[0x1a];
	unsigned char cFormType; // +0x1a
};

extern "C" bool TESContainer_ContainerCanHoldForm(TESBoundObjectView *pObj); // TESContainer::ContainerCanHoldForm
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance *pInstance, TESBoundObjectView *pObj, void *pData); // BGSObjectInstance::BGSObjectInstance
extern "C" void ActorEquipManager_EquipObject(void *pManager, void *pActor, BGSObjectInstance *pInstance, int a4,
	unsigned int a5, void *a6, bool a7, bool a8, bool a9, bool a10, bool a11); // ActorEquipManager::EquipObject
extern "C" long _InterlockedDecrement(volatile long *pValue);

// <lambda_168a5c8fba40805c2e3f00e60e57a9cb>::operator()  // src: PDB 1.10.155
__int64 lambda_168a5c8f_operator_call(void **apObj, TESBoundObjectView *a2)
{
	if (a2 != nullptr && TESContainer_ContainerCanHoldForm(a2) && a2->cFormType != 0x2b)
	{
		BGSObjectInstance arObject;
		BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&arObject, a2, nullptr);
		ActorEquipManager_EquipObject((void *)BSTSingletonSDMBase_pinstanceS_71, *apObj, &arObject, 0,
			1u, nullptr, true, false, false, true, false);
		TBO_InstanceData *pPtr = arObject.spInstanceData.pPtr;
		if (pPtr != nullptr)
		{
			long remaining = _InterlockedDecrement(&pPtr->refCount);
			if (remaining == 0)
				pPtr->vtable->dtr_TBO_InstanceData(pPtr, 1);
		}
	}
	return 1;
}
}   // namespace ns_lambda_168a5c8f_operator_call

// @f4 0x140dcd5c0
namespace ns_lambda_ce679d6a_operator_call {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Handle {
    void* key; RefObj* ref;
    ~Handle() throw() { RefObj* r = ref; if (r && _InterlockedDecrement(&r->refs) == 0) r->Delete(1); }
};
struct Entry { void* form; };
int BGSInventoryItem_GetEquippedStackID(Entry*) throw();
void* BGSInventoryItem_GetInstanceData(Entry*, int) throw();
Handle* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Handle*, void*, void*) throw();
void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add(void*, Handle*) throw();
struct Caps {
    void* target;
    int lambda_ce679d6a_operator_call(Entry* e);
};
int Caps::lambda_ce679d6a_operator_call(Entry* e) {
    void* form = e->form;
    void* extra = BGSInventoryItem_GetInstanceData(e, BGSInventoryItem_GetEquippedStackID(e));
    Handle h;
    BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add(target, BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&h, form, extra));
    return 1;
}
}   // namespace ns_lambda_ce679d6a_operator_call

// @f4 0x140dcd690
namespace ns_lambda_e51f1bf8_operator_call {
// The object that holds the reference pointer.  src: reasoned name
struct ReferenceOwner {
    TESObjectREFR* reference;   // +0x00
};

// Resolves the reference's current target into the out slot and returns it.
// src: traced callee
extern "C" void* TESObjectREFR_GetHandle(TESObjectREFR* reference, void** out);

// Applies the record to the form.  src: traced callee
extern "C" void TESNPC_ScaleSkinBones_TESNPC(void* form, void* target, void* source, void* data, uint8_t flag);

// Releases the queued reference handle.  src: traced callee
extern "C" void TaskQueueInterface_QueueClothScaleSkinBones(void* queue, void* source, TESObjectREFR* reference);
extern "C" void* TaskQueueInterface_pInstance;

// Hands the reference's target to its base form and releases the handle.
// src: reasoned name
void lambda_e51f1bf8_operator_call(ReferenceOwner* self, void* source, bool flag, void* data)
{
    TESObjectREFR* reference = self->reference;
    void* form = reference->data.pObjectReference;

    void* target;
    void* resolved = TESObjectREFR_GetHandle(reference, &target);

    TESNPC_ScaleSkinBones_TESNPC(form, resolved, source, data, flag);

    if (source != NULL)
        TaskQueueInterface_QueueClothScaleSkinBones(TaskQueueInterface_pInstance, source, self->reference);
}
}   // namespace ns_lambda_e51f1bf8_operator_call

// @f4 0x140dcd720
namespace ns_lambda_64299df6_operator_call {
struct lambda_64299df6_operator_call_Item {
    char unknown0[0x10];
    char name[8];
};

struct lambda_64299df6_operator_call_Owner {
    void* context;

    int lambda_64299df6_operator_call(lambda_64299df6_operator_call_Item* item);
};

extern char FXPickBoneBaseName[];

const char* BSFixedString_QString(const void* string);
lambda_64299df6_operator_call_Item** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void* context);

// Records the item in the context's slot when its name starts with the global prefix; always returns zero.
int lambda_64299df6_operator_call_Owner::lambda_64299df6_operator_call(lambda_64299df6_operator_call_Item* item)
{
    const char* prefix = BSFixedString_QString(FXPickBoneBaseName);
    const char* compare = BSFixedString_QString(FXPickBoneBaseName);
    const char* text = BSFixedString_QString(item->name);
    if (_strnicmp(text, compare, strlen(prefix)) == 0) {
        lambda_64299df6_operator_call_Item** slot = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(context);
        if (slot) {
            *slot = item;
        }
    }
    return 0;
}
}   // namespace ns_lambda_64299df6_operator_call

// @f4 0x140dcda00
namespace ns_lambda_2a1e788c_operator_call {
// src: PC_PDB_2019 0x140dcda00

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kBreak = 0
    };
}

struct TESBoundObject;

typedef struct {
    TESBoundObject* object;
    void* stackData;

    bool IsEquipped(unsigned int a_index = 0) const;
    unsigned int SumStackCounts() const;
} BGSInventoryItem;

typedef struct {
    TESBoundObject* const& target;
    bool& bFound;
    bool& bEquipped;
    uint16_t& count;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
} ActorInventoryFunctor;

BSContainer::ForEachResult ActorInventoryFunctor::operator()(const BGSInventoryItem& arItem) const
{
    BSContainer::ForEachResult res = BSContainer::kContinue;
    if (arItem.object == target) {
        bFound = true;
        bEquipped = arItem.IsEquipped(0);
        count = (uint16_t)arItem.SumStackCounts();
        res = BSContainer::kBreak;
    }
    return res;
}
}   // namespace ns_lambda_2a1e788c_operator_call

// @f4 0x140dcda80
namespace ns_lambda_8e1bfec2_operator_call {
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
bool lambda_8e1bfec2_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_8e1bfec2_operator_call

// @f4 0x140dcdb00
namespace ns_lambda_59a4aa66_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_59a4aa66_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_59a4aa66_operator_call

// @f4 0x140dcdb80
namespace ns_lambda_3fef8504_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3fef8504_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3fef8504_operator_call

// @f4 0x140dcdc00
namespace ns_lambda_37523073_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_37523073_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_37523073_operator_call

// @f4 0x140dcdc80
namespace ns_lambda_e50f13a3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e50f13a3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e50f13a3_operator_call

// @f4 0x140dcdd10
namespace ns_lambda_f5c3c0d7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f5c3c0d7_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f5c3c0d7_operator_call

// @f4 0x140dcdd30
namespace ns_lambda_f5c3c0d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_f5c3c0d7_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_f5c3c0d7_helper_func_cdecl

// @f4 0x140dcdd80
namespace ns_lambda_68cc3d28_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_68cc3d28_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_68cc3d28_operator_call

// @f4 0x140dcddd0
namespace ns_lambda_68cc3d28_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_68cc3d28_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_68cc3d28_helper_func_cdecl

// @f4 0x140dcde30
namespace ns_lambda_911643c5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_911643c5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_911643c5_operator_call

// @f4 0x140dcde80
namespace ns_lambda_911643c5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_911643c5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_911643c5_helper_func_cdecl

// @f4 0x140dcdee0
namespace ns_lambda_2b39db3c_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_2b39db3c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_2b39db3c_operator_call

// @f4 0x140dcdf00
namespace ns_lambda_2b39db3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_2b39db3c_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_2b39db3c_helper_func_cdecl

// @f4 0x140dcdf30
namespace ns_lambda_cd53a065_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_cd53a065_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_cd53a065_operator_call

// @f4 0x140dcdf50
namespace ns_lambda_cd53a065_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_cd53a065_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, apArg);
	return true;
}
}   // namespace ns_lambda_cd53a065_helper_func_cdecl

// @f4 0x140dce000
namespace ns_lambda_16bf7479_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_16bf7479_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_16bf7479_operator_call

// @f4 0x140dce040
namespace ns_lambda_8c842921_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_8c842921_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_8c842921_operator_call

// @f4 0x140dce0e0
namespace ns_lambda_e166874b_operator_call {
struct StackObj40
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    int8_t pad1c[0x4];
    void* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
    int lambda_e166874b_operator_call(Object* apArg2);
};

struct Object3
{
    void* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
};

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueReparentWeapon(void*, void*, void*, int, unsigned char);
void EquippedWeaponData_ReleaseSounds(void*, int) throw();
void AIProcess_NotifyInventoryEvent(void*, void*);

int Object2::lambda_e166874b_operator_call(Object* apArg2)
{
    StackObj40 tmp;
    Object3* __restrict value2 = this->m0;
    if (apArg2->m0)
    {
        void* value = this->m0;
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, this->m0->m0, apArg2->m0, apArg2->m18, 0);
        value2 = (Object3*)value;
    }
    int value3;
    value3 = apArg2->m18;
    Object4* value4;
    value4 = value2->m8;
    tmp.m0 = 2;
    tmp.m4 = value3;
    AIProcess_NotifyInventoryEvent(value4->m0, &tmp);
    EquippedWeaponData_ReleaseSounds(apArg2->m20, 0);
    return 1;
}
}   // namespace ns_lambda_e166874b_operator_call

// @f4 0x140dce170
namespace ns_lambda_fd48fa0c_operator_call {
// Visitor step: passes the captured byte value to the visited object's +0x20 member; always continues.
// src: reasoned name unknown; kept as the placeholder.

struct VisitedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void EquippedWeaponData_ReleaseSounds(void* target, uint8_t value);

struct Visitor140dce170 {
    uint8_t** value;

    uint32_t lambda_fd48fa0c_operator_call(VisitedObject* object);
};

uint32_t Visitor140dce170::lambda_fd48fa0c_operator_call(VisitedObject* object)
{
    EquippedWeaponData_ReleaseSounds(object->unk20, **value);
    return 1;
}
}   // namespace ns_lambda_fd48fa0c_operator_call

// @f4 0x140dce1b0
namespace ns_lambda_bc7914cb_operator_call {
struct EventTarget;
void EquippedWeaponData_StopLoopingFireSounds(EventTarget* target);

struct EventData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    EventTarget* target;
};

struct EventSink
{
    uint32_t lambda_bc7914cb_operator_call(const EventData* event);
};

// Forwards the event's target and always reports 1 back to the caller.
uint32_t EventSink::lambda_bc7914cb_operator_call(const EventData* event)
{
    EquippedWeaponData_StopLoopingFireSounds(event->target);
    return 1;
}
}   // namespace ns_lambda_bc7914cb_operator_call

// @f4 0x140dce1e0
namespace ns_lambda_04f11981_operator_call {
struct Source
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

void EquippedWeaponData_ReleaseSounds(void* object, uint8_t flag);

int lambda_04f11981_operator_call(void* object, Source* source)
{
    EquippedWeaponData_ReleaseSounds(source->unknown020, 1);
    return 1;
}
}   // namespace ns_lambda_04f11981_operator_call

// @f4 0x140dce250
namespace ns_lambda_800ab743_operator_call {
void Actor_RemoveTorch(char*, uint32_t, uint8_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_800ab743_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value7 = *reinterpret_cast<char**>(value5);
        Actor_RemoveTorch(value7, value6, value3, value2);
    }
    return 1;
}
}   // namespace ns_lambda_800ab743_operator_call

// @f4 0x140dce2b0
namespace ns_lambda_ff10f3e6_operator_call {
void TaskQueueInterface_QueueAttachTorch(char*, char*, char*, uint32_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_ff10f3e6_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value7 = TaskQueueInterface_pInstance;
        char* value8 = *reinterpret_cast<char**>(value5);
        TaskQueueInterface_QueueAttachTorch(value7, value8, value2, value6);
    }
    return 1;
}
}   // namespace ns_lambda_ff10f3e6_operator_call

// @f4 0x140dce300
namespace ns_lambda_377511b3_operator_call {
void AimModel_Update(char*, float);
extern float appTimer_fDelta;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_377511b3_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x20));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
    if (value2 != 0) {
        float value3 = appTimer_fDelta;
        AimModel_Update(value2, value3);
    }
    return 1;
}
}   // namespace ns_lambda_377511b3_operator_call

// @f4 0x140dce350
namespace ns_lambda_ca9b9bcf_operator_call {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

// The actor's inventory-change listener interface (slot 6 takes the signed count).
class ItemCountSink
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void OnItemCount(uint32_t type, TESForm* item, float count);    // 0x30
};

class Owner
{
public:
    char pad00[0x58];
    ItemCountSink sink;       // 0x58
};

extern float real_3f800000;     // 1.0
extern float real_bf800000;     // -1.0

// Visitor over inventory items: reports each type-0x62 entry's count, negated when removing.
struct CountVisitor
{
    int lambda_ca9b9bcf_operator_call(TESForm* item, uint32_t count);

    Owner* owner;     // 0x00
    bool* adding;               // 0x08
};

int CountVisitor::lambda_ca9b9bcf_operator_call(TESForm* item, uint32_t count)
{
    if (item && item->formType == 0x62 && count)
    {
        float sign = *adding ? real_3f800000 : real_bf800000;
        owner->sink.OnItemCount(1, item, (float)count * sign);
    }
    return 1;
}
}   // namespace ns_lambda_ca9b9bcf_operator_call

// @f4 0x140dce3e0
namespace ns_lambda_f97533fe_operator_call {
extern "C" {
    extern float real_3f800000;
    extern float real_bf800000;
}

struct lambda_a2a3701d_operator_call_Inner {
    uint8_t unk00[0x58];
};

struct lambda_a2a3701d_operator_call_Outer {
    lambda_a2a3701d_operator_call_Inner* inner;
    uint8_t* flag;
};

struct lambda_a2a3701d_operator_call_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*lambda_a2a3701d_operator_call_VFunc)(void*, int, lambda_a2a3701d_operator_call_Target*, float);

extern "C" int32_t lambda_f97533fe_operator_call(lambda_a2a3701d_operator_call_Outer* self, lambda_a2a3701d_operator_call_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = real_3f800000;
        } else {
            scale = real_bf800000;
        }
        lambda_a2a3701d_operator_call_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        lambda_a2a3701d_operator_call_VFunc func = reinterpret_cast<lambda_a2a3701d_operator_call_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace ns_lambda_f97533fe_operator_call

// @f4 0x140dce500
namespace ns_lambda_c535e4f1_operator_call {
void BGSInventoryItem_Unequip_UnequipObjectFunctor(void*, void*);

int lambda_c535e4f1_operator_call(void* apArg1, void* apArg2)
{
    BGSInventoryItem_Unequip_UnequipObjectFunctor(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace ns_lambda_c535e4f1_operator_call

// @f4 0x140dce550
namespace ns_lambda_36dd7852_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual unsigned char s48(__int64, __int64, int);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual unsigned char s113();
};
static inline void Help_1()
{
    ;
}

static __forceinline void Help_2(unsigned int& v1044, unsigned int& v1004)
{
    Help_1();
    v1044 = (int)(v1004);
}

__forceinline void Help_3(__int64& v1005, __int64& a0, __int64& v1006, __int64& a1)
{
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
}

static __forceinline bool Cond_1(__int64 v1008)
{
    return v1008 == (__int64)0;
}


int lambda_36dd7852_operator_call(__int64 a0, __int64 a1)
{
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;

    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned char v1017;
    __int64 v1026;
    unsigned char v1032;
    __int64 v1041;
    unsigned int v1044;
    v1004 = (unsigned int)((int)1);
    if ((__int64)(a1) == (__int64)0) goto L140dce5c9;
    Help_3(v1005, a0, v1006, a1);
    unsigned int v1007;
    v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(__int64*)((char*)(v1005)) = (__int64)(v1006);
    v1008 = (__int64)(*(__int64*)((char*)(v1005) + 8));
    if (v1008 == (__int64)0) goto L140dce58b;
    v1007 = (unsigned int)((v1007 < v1004) ? v1004 : v1007);
    *(int*)((char*)(v1008) + 32) = (int)(v1007);
    L140dce58b:;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1010 = (__int64)((*(__int64*)((char*)((__int64)(a0)) + 8)));
    v1011 = (__int64)(*(__int64*)((char*)(v1009)));
    if (v1011 == (__int64)0) goto L140dce5bf;
    (*(__int64*)((char*)(v1011)));
    v1017 = (unsigned char)((vc0*)(v1011))->s48((__int64)((__int64)(a1)), (__int64)(v1005), (int)((int)(v1007)));
    if (v1017 == (unsigned char)0) goto L140dce5bf;
    v1026 = (__int64)(*(__int64*)((char*)(v1009)));
    (*(__int64*)((char*)(v1026)));
    v1032 = (unsigned char)((vc1*)(v1026))->s113();
    if (v1032 == (unsigned char)0) goto L140dce5bf;
    v1041 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)(v1010)) = (__int64)(v1041);
    v1004 = (unsigned int)((unsigned int)0);

    L140dce5bf:;
    L140dce5c9:;
    v1044 = (unsigned int)(v1004);
    return (int)((int)(v1044));
}
}   // namespace ns_lambda_36dd7852_operator_call

// @f4 0x140dce660
namespace ns_lambda_f6a63d52_operator_call {
void Actor_AdjustArrowsInQuiver(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_f6a63d52_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x20));
    char* value3 = *reinterpret_cast<char**>(value1);
    char* value4 = *reinterpret_cast<char**>(value3);
    char* value5 = *reinterpret_cast<char**>((value4 + 0xE0));
    char* value6 = *reinterpret_cast<char**>((value2 + 0x10));
    if (value6 == value5) {
        char* value7 = *reinterpret_cast<char**>((value1 + 0x8));
        uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value9 = *reinterpret_cast<char**>(value7);
        char* result10 = (*reinterpret_cast<char* (***)(char*)>(value7))[162](value7);
        char* value11 = *reinterpret_cast<char**>((value1 + 0x8));
        Actor_AdjustArrowsInQuiver(value11, result10, value8, 0);
    }
    return 1;
}
}   // namespace ns_lambda_f6a63d52_operator_call

// @f4 0x140dce780
namespace ns_lambda_01f7d51f_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call_BGSInventoryItem(void*, void*);
int lambda_01f7d51f_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return TESObjectREFR_IsObjectStackEquippedFunctor_operator_call_BGSInventoryItem(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_01f7d51f_operator_call

// @f4 0x140dce7e0
namespace ns_lambda_89d643fa_operator_call {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_20;
struct Type4_0;
struct Type5_8;
class Type6_10;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	Type4_0* p0;
	Type5_8* p8;
	Type6_10* p10;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Type3_20
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Type4_0
{
	unsigned __int64 u0;
};

struct Type5_8
{
	unsigned int u0;
};

class Type6_10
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
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual unsigned __int64 V162(Arg1*, unsigned int, Type3_20*);
};

void Actor_AdjustArrowsInQuiver(Type6_10*, unsigned __int64, unsigned int, unsigned int);

unsigned int lambda_89d643fa_operator_call(Object* apThis, Arg1* apArg1)
{
	Type3_20* v0 = apArg1->p20;
	Type1_0* v1 = apThis->p0;
	if (v0->u10 == v1->p0->u0)
	{
	unsigned int v2 = v0->u18 < v1->p8->u0 ? v0->u18 : v1->p8->u0;
	v0->u18 = v2;
	v1->p8->u0 = v1->p8->u0 - v2;
	unsigned int v3 = apArg1->u18;
	unsigned __int64 r0 = v1->p10->V162(apArg1, v2, v0);
	Actor_AdjustArrowsInQuiver(v1->p10, r0, v3, 0);
	}
	return 1;
}
}   // namespace ns_lambda_89d643fa_operator_call

// @f4 0x140dce8e0
namespace ns_lambda_db9b5a7e_operator_call {
extern "C" {
    void EquippedWeaponData_ReleaseSounds(void* param_rcx, uint32_t param_edx);
}

int32_t lambda_db9b5a7e_operator_call(void* param_rcx, void* param_rdx)
{
    void* param_rcx_ptr = *(void**)((uint8_t*)param_rdx + 0x20);
    EquippedWeaponData_ReleaseSounds(param_rcx_ptr, 0);
    return 1;
}
}   // namespace ns_lambda_db9b5a7e_operator_call

// @f4 0x140dce970
namespace ns_lambda_346f0c03_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int CalcEquippedWeightFunctor_operator_call(void*, void*);
int lambda_346f0c03_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return CalcEquippedWeightFunctor_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_346f0c03_operator_call

// @f4 0x140dcea50
namespace ns_lambda_dc0542dd_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BGSInventoryItem;

class FindObjRefIDFunctor {
public:
    void* pTargetObject;
    uint32_t uiRefID;
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

struct ContainerObject {
    int32_t iCount;
    void* pObj;
};

struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiCount;
};

class BGSInventoryItem {
public:
    void* pObject;
    InventoryStack* spStackData;

    void Set(uint32_t auiCount, void* apObj) {
        pObject = apObj;
        if (spStackData) {
            if (auiCount < 1) {
                auiCount = 1;
            }
            spStackData->uiCount = auiCount;
        }
    }

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

inline BSContainer::ForEachResult FindObjRefIDFunctor::operator()(const BGSInventoryItem& arItem)
{
    if (arItem.pObject == pTargetObject) {
        if (uiRefID != 0) {
            arItem.ForEachExtraList(*this);
        } else {
            bFound = true;
        }
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

struct FindObjRefIDLambda {
    BGSInventoryItem* pItem;
    FindObjRefIDFunctor* pFunctor;

    BSContainer::ForEachResult lambda_dc0542dd_operator_call(ContainerObject* apContObj) const;
};

BSContainer::ForEachResult FindObjRefIDLambda::lambda_dc0542dd_operator_call(ContainerObject* apContObj) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (apContObj) {
        pItem->Set(static_cast<uint32_t>(apContObj->iCount), apContObj->pObj);
        eResult = (*pFunctor)(*pItem);
    }

    return eResult;
}
}   // namespace ns_lambda_dc0542dd_operator_call

// @f4 0x140dceb10
namespace ns_lambda_3560a192_operator_call {
void TaskQueueInterface_QueueReparentWeapon(char*, char*, char*, uint32_t, uint8_t);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_3560a192_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>((value2 + 0x8));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value5 = *reinterpret_cast<char**>(value2);
        uint8_t value6 = *reinterpret_cast<uint8_t*>(value3);
        char* value7 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueReparentWeapon(value7, value5, value1, value4, value6);
    }
    return 1;
}
}   // namespace ns_lambda_3560a192_operator_call

// @f4 0x140dceb90
namespace ns_lambda_8d7d4a04_operator_call {
// src: reasoned names based on the equipped weapon and actor operations.
struct WeaponClassification
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    unsigned weaponType;
};

struct BGSEquipIndex
{
    unsigned index;
};

struct EquippedWeapon
{
    const void* object;
    const void* instanceData;
    const void* equippedData;
    BGSEquipIndex equipIndex;
    unsigned stackID;
    const WeaponClassification* classification;
};

class Actor;
class BipedAnimPointer;

struct ActorDispatch
{
    enum Slot
    {
        GetCurrentBiped = 162,
        DetachArrow = 237
    };

    typedef void (*Entry)();
    typedef const BipedAnimPointer& (*GetCurrentBipedFn)(const Actor*);
    typedef void (*DetachArrowFn)(Actor*, const BipedAnimPointer&, BGSEquipIndex);

    Entry entries[DetachArrow + 1];
};

class Actor
{
public:
    const ActorDispatch* dispatch;
};

struct VisitEquippedWeapon
{
    bool& hasMeleeWeapon;
    Actor*& actor;

    int operator()(const EquippedWeapon& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140dceb90
int VisitEquippedWeapon::operator()(const EquippedWeapon& arEquippedWeapon) const
{
    bool& hasMeleeWeapon = this->hasMeleeWeapon;
    const unsigned weaponType = arEquippedWeapon.classification->weaponType;
    hasMeleeWeapon = hasMeleeWeapon || weaponType - 1 <= 5;

    if (weaponType != 0)
    {
        const BGSEquipIndex equipIndex = arEquippedWeapon.equipIndex;
        Actor*& equippedActor = actor;
        if (weaponType - 9 <= 2)
        {
            const ActorDispatch& dispatch = *equippedActor->dispatch;
            reinterpret_cast<ActorDispatch::DetachArrowFn>(
                dispatch.entries[ActorDispatch::DetachArrow])(
                    equippedActor,
                    reinterpret_cast<ActorDispatch::GetCurrentBipedFn>(
                        dispatch.entries[ActorDispatch::GetCurrentBiped])(equippedActor),
                    equipIndex);
        }
    }
    return 1;
}
}   // namespace ns_lambda_8d7d4a04_operator_call

// @f4 0x140dcec50
namespace ns_lambda_b991f485_operator_call {
class Actor;
class EquippedItemData;
class TESObjectWEAP;
class TBO_InstanceData;

// src: PC_PDB_2019 0x140d5b120
class BGSEquipIndex
{
public:
    uint32_t value;
};

// src: reasoned layout of an equipped weapon and its instance data
class EquippedItem
{
public:
    const TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;
    EquippedItemData* equippedData;
    BGSEquipIndex equipIndex;
};

// src: PC_PDB_2019 0x140d5b120
class TaskQueueInterface
{
public:
    void QueueReparentWeapon(Actor* actor, const TESObjectWEAP* weapon, BGSEquipIndex equipIndex,
                             bool firstPerson);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: reasoned result of visiting one equipped item
namespace BSContainer
{
enum ForEachResult
{
    kStop,
    kContinue
};
}

class lambda_b991f485a86890ff344c9059e3e9c16e
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

private:
    Actor* const* actor;
};

// src: PC_PDB_2019 0x140dcec50
BSContainer::ForEachResult
lambda_b991f485a86890ff344c9059e3e9c16e::operator()(const EquippedItem& arEquippedItem) const
{
    const TESObjectWEAP* weapon = arEquippedItem.weapon;
    if (weapon)
    {
        struct ReparentRequest
        {
            Actor* actor;
            const TESObjectWEAP* weapon;
            BGSEquipIndex index;
        };
        const ReparentRequest request = { *actor, weapon, arEquippedItem.equipIndex };
        TaskQueueInterface_pInstance->QueueReparentWeapon(request.actor, request.weapon, request.index, false);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_b991f485_operator_call

// @f4 0x140dcecf0
namespace ns_lambda_0024e561_operator_call {
struct Owner;

// src: reasoned name
struct Item {
    char unknown000[0x18];
    uint32_t id;
};

void Actor_GetFireNode(Owner* owner, uint32_t id);

// Hands each item's id to the captured owner; always continues.
int lambda_0024e561_operator_call(Owner*** capture, const Item* item)
{
    Actor_GetFireNode(**capture, item->id);
    return 1;
}
}   // namespace ns_lambda_0024e561_operator_call

// @f4 0x140dced40
namespace ns_lambda_90a2a01d_operator_call {
struct Sub
{
    virtual void Slot0();
    virtual void Slot1();
};

struct Inner
{
    char pad[0x58];
    Sub sub;
};

struct Kind
{
    int type;
};

struct Target
{
    char pad[0x16c];
    uint32_t flags;
    int type;
    inline bool IsBit1() const { return (flags >> 1) & 1; }
};

struct Owner
{
    Kind* kind;
    Inner** target;

    int lambda_90a2a01d_operator_call(Target* obj);
};

int Owner::lambda_90a2a01d_operator_call(Target* obj)
{
    if (obj)
    {
        int t = kind->type;
        if (t == 10 || obj->type == t)
        {
            if (!obj->IsBit1())
                (*target)->sub.Slot1();
        }
    }
    return 1;
}
}   // namespace ns_lambda_90a2a01d_operator_call

// @f4 0x140dceda0
namespace ns_lambda_a0726c5a_operator_call {
struct Context;

// src: reasoned name
struct Object {
    char unknown000[0x18];
    uint32_t kind;
};

struct Pair {
    void* unknown000;
    Object* object;
};

void ActorKnowledge_CalculateFightReaction(Object* object);

// Handles objects of kind 4; always continues.
int lambda_a0726c5a_operator_call(Context* context, const Pair* pair)
{
    Object* object = pair->object;
    if (object->kind == 4)
        ActorKnowledge_CalculateFightReaction(object);
    return 1;
}
}   // namespace ns_lambda_a0726c5a_operator_call

// @f4 0x140dcede0
namespace ns_lambda_f0df1c2c_operator_call {
uint8_t Projectile_Manager_IsProjectileCellAttached(char*);
uint32_t lambda_efdc1428_operator_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_f0df1c2c_operator_call(char* arg0, char* arg1)
{
    uint8_t result1 = Projectile_Manager_IsProjectileCellAttached(arg1);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        return lambda_efdc1428_operator_call(value2, arg1);
    }
    return 1;
}
}   // namespace ns_lambda_f0df1c2c_operator_call

// @f4 0x140dcee40
namespace ns_lambda_299ca26b_operator_call {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ReferenceHolder
{
    TESObjectREFR* reference;
};

struct Source
{
    ReferenceHolder* referenceHolder;
};

struct MuzzleFlash
{
    void Update(float delta, TESObjectREFR* reference);
};

struct FlashHolder
{
    uint8_t unknown000[0x28];
    MuzzleFlash* flash;
};

struct Actor
{
    uint8_t unknown000[0x20];
    FlashHolder* holder;
};

class VATS
{
public:
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044[0x4c];
    TESObjectREFR* target;

    float GetUpdateMult(const TESObjectREFR* reference) const;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_57;
extern const float appTimer_fDelta;

int lambda_299ca26b_operator_call(Source* source, Actor* actor)
{
    FlashHolder* holder = actor->holder;
    MuzzleFlash* flash = holder->flash;
    if (flash != NULL)
    {
        ReferenceHolder* referenceHolder = source->referenceHolder;
        VATS* vats = BSTSingletonSDMBase_pinstanceS_57;
        float delta = appTimer_fDelta;
        if (vats->unknown040 == 1 && referenceHolder->reference == vats->target)
            delta = delta * vats->GetUpdateMult(referenceHolder->reference);
        flash->Update(delta, referenceHolder->reference);
    }
    return 1;
}
}   // namespace ns_lambda_299ca26b_operator_call

// @f4 0x140dcef30
namespace ns_lambda_3d1c463c_operator_call {
uint8_t BGSInventoryItem_IsEquipped_u_int(char*, uint32_t);
uint32_t ActorUtils_ArmorRatingVisitorBase_operator_call(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_3d1c463c_operator_call(char* arg0, char* arg1, uint32_t arg2)
{
    uint8_t result1 = BGSInventoryItem_IsEquipped_u_int(arg1, 0);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        uint32_t value3 = arg2 | 0xffffffff;
        return ActorUtils_ArmorRatingVisitorBase_operator_call(value2, arg1, value3);
    }
    return 1;
}
}   // namespace ns_lambda_3d1c463c_operator_call

// @f4 0x140dcef90
namespace ns_lambda_982407ef_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int GetClothingValueVisitor_operator_call(void*, void*);
int lambda_982407ef_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return GetClothingValueVisitor_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_982407ef_operator_call

// @f4 0x140dceff0
namespace ns_lambda_47a53347_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int lambda_ce679d6a_operator_call(void*, void*);
int lambda_47a53347_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return lambda_ce679d6a_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_47a53347_operator_call

// @f4 0x140dcf0d0
namespace ns_lambda_3b108852_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_3b108852_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_3b108852_operator_call

// @f4 0x140dcf210
namespace ns_lambda_a1711b5a_operator_call {
void EquippedWeaponData_ReleaseSounds(uint64_t, uint64_t);

uint64_t lambda_a1711b5a_operator_call(uint64_t *argument1,int64_t *argument2)

{

  if (*(char *)(*argument2 + 0x1a) == *(char *)*argument1) {

    EquippedWeaponData_ReleaseSounds((uint64_t)(argument2[4]),(uint64_t)(*(uint8_t *)**(uint64_t **)argument1[1]));

  }

  return 1;

}
}   // namespace ns_lambda_a1711b5a_operator_call

// @f4 0x140dcf270
namespace ns_lambda_a8ca9de1_operator_call {
uint64_t EquippedWeaponData_StopLoopingFireSounds(uint64_t, uint64_t, uint64_t);

uint32_t lambda_a8ca9de1_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    EquippedWeaponData_StopLoopingFireSounds(value5, arg2, value2);
    return 1;
}
}   // namespace ns_lambda_a8ca9de1_operator_call

// @f4 0x140dcf2c0
namespace ns_lambda_518907a6_operator_call {
void EquippedWeaponData_ReleaseSounds(uint64_t, uint8_t);

uint64_t lambda_518907a6_operator_call(uint64_t *argument1,int64_t *argument2)

{
  if (*(char *)(*argument2 + 0x1a) == *(char *)*argument1) {
    EquippedWeaponData_ReleaseSounds((uint64_t)(argument2[4]),(uint8_t)(1));
  }
  return 1;
}
}   // namespace ns_lambda_518907a6_operator_call

// @f4 0x140dcf360
namespace ns_lambda_6c638dbb_operator_call {
void AimModel_Update(char*, float);
extern float appTimer_fDelta;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_6c638dbb_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x20));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
    if (value2 != 0) {
        float value3 = appTimer_fDelta;
        AimModel_Update(value2, value3);
    }
    return 1;
}
}   // namespace ns_lambda_6c638dbb_operator_call

// @f4 0x140dcf410
namespace ns_lambda_80a476fc_operator_call {
struct Actor;
struct ItemInstance;
struct EquippedObject;
struct InventoryManager;

struct ActorReference
{
    Actor* actor;
};

extern InventoryManager* BSTSingletonSDMBase_pinstanceS_71;

EquippedObject* BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(ItemInstance* instance, uint32_t slot);
void ActorEquipManager_UnequipObject(InventoryManager* manager, Actor* actor, ItemInstance* instance, uint32_t count,
                  EquippedObject* equipped, int32_t slot, bool silent, bool force,
                  bool playSound, bool defer, void* request);

struct EquipVisitor
{
    ActorReference* target;
    ItemInstance* instance;

    uint32_t lambda_80a476fc_operator_call(uint32_t slot);
};

uint32_t EquipVisitor::lambda_80a476fc_operator_call(uint32_t slot)
{
    EquippedObject* equipped = BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(instance, slot);
    ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_71, target->actor, instance, 1, equipped, -1,
                  false, false, true, false, nullptr);
    return 1;
}
}   // namespace ns_lambda_80a476fc_operator_call

// @f4 0x140dcf4a0
namespace ns_lambda_1bb1f159_operator_call {
void Actor_AdjustArrowsInQuiver(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_1bb1f159_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>((arg1 + 0x20));
        char* value7 = *reinterpret_cast<char**>(value5);
        char* value8 = *reinterpret_cast<char**>(value7);
        char* value9 = *reinterpret_cast<char**>(value8);
        char* value10 = *reinterpret_cast<char**>((value9 + 0xE0));
        char* value11 = *reinterpret_cast<char**>((value6 + 0x10));
        if (value11 == value10) {
            char* value12 = *reinterpret_cast<char**>((value7 + 0x8));
            uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
            char* value14 = *reinterpret_cast<char**>(value12);
            char* result15 = (*reinterpret_cast<char* (***)(char*, char*, uint8_t, char*)>(value12))[162](value12, arg1, value3, value2);
            char* value16 = *reinterpret_cast<char**>((value7 + 0x8));
            Actor_AdjustArrowsInQuiver(value16, result15, value13, 0);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_1bb1f159_operator_call

// @f4 0x140dcf650
namespace ns_lambda_ba68b3c5_operator_call {
// EquippedWeaponData::ReleaseSounds  // src: PDB 1.10.155
void __fastcall EquippedWeaponData_ReleaseSounds(void* pEquippedWeaponData, bool a2);

// Low byte of an object's vtable pointer.  // src: PDB 1.10.155
struct ObjectVtable {
    unsigned char lowByte;
};

// An equipped item keeps its object pointer as its first field.  // src: PDB 1.10.155
struct EquippedItem {
    ObjectVtable* pObject;
};

// Form type of an equipped weapon lives at offset 0x1a.  // src: PDB 1.10.155
struct EquippedWeaponData {
    char pad_00[0x1a];
    unsigned char formType;
};

// Actor.obj lambda operator()  // src: PDB 1.10.155
__int64 __fastcall lambda_ba68b3c5_operator_call(EquippedItem* arEquippedItem, EquippedWeaponData** a2)
{
    EquippedWeaponData* pWeapon = a2[0];
    unsigned char itemFormType = arEquippedItem->pObject->lowByte;

    if (pWeapon->formType == itemFormType) {
        EquippedWeaponData_ReleaseSounds(a2[4], false);
    }
    return 1;
}
}   // namespace ns_lambda_ba68b3c5_operator_call

// @f4 0x140dcf700
namespace ns_lambda_1a763ddd_operator_call {
struct Form
{
    unsigned char stateBeforeType[0x1a];
    uint8_t type;
};

struct BoundForm : Form {};

struct ObjectReference;
struct ProcessManager;
extern ProcessManager* TaskQueueInterface_pInstance;

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x10];
    uint32_t count;
};

struct QueueContext
{
    ObjectReference* reference;
    const bool* immediate;
};

struct FormVisitor
{
    const uint8_t* formType;
    const QueueContext* const* context;
};

void TaskQueueInterface_QueueReparentWeapon(ProcessManager* manager, ObjectReference* reference, BoundForm* form,
                   uint32_t count, bool immediate);

inline void QueueForm(const QueueContext& context, BoundForm* form, const FormEntry& entry)
{
    if (form)
        TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, context.reference, form, entry.count, *context.immediate);
}

uint32_t lambda_1a763ddd_operator_call(const FormVisitor* visitor, const FormEntry& entry)
{
    Form* form = entry.form;
    if (form->type == *visitor->formType)
        QueueForm(**visitor->context, static_cast<BoundForm*>(entry.form), entry);
    return 1;
}
}   // namespace ns_lambda_1a763ddd_operator_call

// @f4 0x140dcf7e0
namespace ns_lambda_db719a40_operator_call {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
struct Type4_8;
struct Type5_0;

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Arg1
{
	Type3_0* p0;
	char pad08[0x10];
	unsigned int u18;
};

struct Type2_0
{
	unsigned char u0;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Type4_8
{
	Type5_0* p0;
};

struct Type5_0
{
	unsigned __int64 u0;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueReparentWeapon(unsigned __int64, unsigned __int64, Type3_0*, unsigned int, unsigned char);

unsigned int lambda_db719a40_operator_call(Object* apThis, Arg1* apArg1)
{
	Type3_0* v0 = apArg1->p0;
	if (apArg1->p0->u1a == (unsigned char)apThis->p0->u0)
	{
	if (v0)
	{
	TaskQueueInterface_QueueReparentWeapon(TaskQueueInterface_pInstance, apThis->p8->p0->u0, v0, apArg1->u18, 0);
	}
	}
	return 1;
}
}   // namespace ns_lambda_db719a40_operator_call

// @f4 0x140dcf850
namespace ns_lambda_5231fff4_operator_call {
void Actor_GetFireNode(char*, uint32_t, uint8_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_5231fff4_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value7 = *reinterpret_cast<char**>(value5);
        char* value8 = *reinterpret_cast<char**>(value7);
        Actor_GetFireNode(value8, value6, value3, value2);
    }
    return 1;
}
}   // namespace ns_lambda_5231fff4_operator_call

// @f4 0x140dcf920
namespace ns_lambda_3b553644_operator_call {
uint64_t AimModel_Update(uint64_t, float, uint64_t);

extern float appTimer_fDelta;

uint32_t lambda_3b553644_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    if (value6 == 0) {
        return 1;
    }
    const float value7 = appTimer_fDelta;
    AimModel_Update(value6, value7, value2);
    return 1;
}
}   // namespace ns_lambda_3b553644_operator_call

// @f4 0x140dcfc80
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel {
struct BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Element {
    uint8_t base[8];
    volatile long refCount;
};

struct BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Pointer {
    BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Pointer(BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Element* element) : object(element)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Element* object;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Pointer* data;
    uint32_t capacity;
};

struct BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Array {
    BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Pointer& operator[](uint32_t index) { return allocator.data[index]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a smart pointer to the scrap-allocated array, taking a reference on the element; returns the new index.
uint32_t BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel(BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Array* array, BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Element* element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_Pointer* slot = &(*array)[index];
        if (slot) {
            slot->object = element;
            if (element) {
                _InterlockedIncrement(&element->refCount);
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel

// @f4 0x140dcfcf0
namespace ns_BSTArray_Add_Actor {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_Actor(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace ns_BSTArray_Add_Actor

// @f4 0x140dcfd60
namespace ns_BSTArray_Add_Actor_2 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_2(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_2

// @f4 0x140dcfdd0
namespace ns_BSTArray_Add_Actor_3 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_3(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_3

// @f4 0x140dcfe40
namespace ns_BSTArray_Add_Actor_4 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_4(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_4

// @f4 0x140dcfeb0
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel

// @f4 0x140dcff20
namespace ns_BSTArray_Add_Actor_5 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_5(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_5

// @f4 0x140dcff90
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel

// @f4 0x140dd0000
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel {
// The intrusive ref-counted base of an animation graph data channel.  // src: PDB 1.10.155
struct AnimationGraphDataChannel
{
    void* pad0;             // +0
    volatile long refCount; // +8  BSIntrusiveRefCounted::m_uiRefCount
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    void* pScrapHeap;
    AnimationGraphDataChannel** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct AnimationGraphChannelScrapArray
{
    BSScrapArrayAllocator allocator; // +0
    BSTArrayBase base;               // +0x18
};

// BSTArray<...>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel(AnimationGraphChannelScrapArray* array, AnimationGraphDataChannel* value)
{
    ScrapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &array->allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocator.uiAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        AnimationGraphDataChannel** dest = &array->allocator.pBuffer[index];
        if (dest != nullptr)
        {
            *dest = value;
            if (value != nullptr)
                _InterlockedIncrement(&value->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel

// @f4 0x140dd0070
namespace ns_BSTArray_Add_Actor_6 {
struct RefCountedObject
{
    const void* dispatch;
    volatile long referenceCount;
};

struct ObjectReference
{
    RefCountedObject* object;

    explicit ObjectReference(RefCountedObject* value) : object(value)
    {
        if (value)
        {
            _InterlockedIncrement(&value->referenceCount);
        }
    }
};

struct ScrapHeap;
struct AllocatorFunctorVTable;

struct ScrapStorage
{
    ScrapHeap* heap;
    ObjectReference* entries;
    uint32_t capacity;
};

struct ScrapArray : ScrapStorage
{
    uint32_t count;
};

struct AllocatorFunctor
{
    const AllocatorFunctorVTable* dispatch;
    ScrapStorage* storage;
};

extern const AllocatorFunctorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, AllocatorFunctor* allocator,
                       uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_Actor_6(ScrapArray* array, RefCountedObject* object)
{
    AllocatorFunctor allocator = { &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity, sizeof(*array->entries));
    if (index != UINT32_MAX)
    {
        new (array->entries + index) ObjectReference(object);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Actor_6

// @f4 0x140dd00e0
namespace ns_BSTArray_Add_Actor_7 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_7(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_7

// @f4 0x140dd0150
namespace ns_BSTArray_Add_Actor_8 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_8(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_8

// @f4 0x140dd01c0
namespace ns_BSTArray_Add_Actor_9 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
};

// One reference-counted engine object.  src: reasoned name
struct ArrayItem {
    const void* dispatch;
    volatile long referenceCount;
};

// An array slot that owns one reference to an engine object.  src: reasoned name
struct ItemPointer {
    ArrayItem* pointer;

    explicit ItemPointer(ArrayItem* entry) : pointer(entry)
    {
        if (entry)
            _InterlockedIncrement(&entry->referenceCount);
    }
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// An array of owning pointers whose storage comes from a scrap heap.  src: reasoned name
class PointerArray : public BSScrapArrayAllocator {
public:
    ItemPointer* items;      // 0x08
    uint32_t capacity;       // 0x10
    uint32_t unk14;          // 0x14
    BSTArrayBase base;       // 0x18
};

uint32_t BSTArray_Add_Actor_9(PointerArray* array, ArrayItem* entry)
{
    const uint32_t available = array->capacity;
    ScrapArrayAllocatorFunctor allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(ItemPointer));
    if (index != UINT32_MAX)
        new (array->items + index) ItemPointer(entry);
    return index;
}
}   // namespace ns_BSTArray_Add_Actor_9

// @f4 0x140dd0230
namespace ns_BSTArray_Add_Actor_10 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_10(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_10

// @f4 0x140dd02a0
namespace ns_BSTArray_Add_Actor_11 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_Actor_11(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_Actor_11

// @f4 0x140dd0310
namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace ns_BSTArray_Add_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel

// @f4 0x140dd0380
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm {
class Primary
{
public:
    virtual void Primary0();
};

class Secondary
{
public:
    virtual void Secondary0();
};

class Object : public Primary, public Secondary
{
};

// src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Secondary** data; // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm(Object* object);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm(Object* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Secondary** slot = data + index;
        if (slot)
            *slot = object;
    }
    return index;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSKeywordForm

// @f4 0x140dd0520
namespace ns_AddUnique_TESPackage_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace ns_AddUnique_TESPackage_BSScrapArrayAllocator

// @f4 0x140dd05d0
namespace ns_AllocateSufficient_SpellItem_BSTSmallArrayHeapAllocator_8 {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];

void AllocateSufficient_SpellItem_BSTSmallArrayHeapAllocator_8(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    if ((value1 + static_cast<uint32_t>(arg2)) <= (value2 & ~(1u << 31))) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable);
    BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), (value2 & ~(1u << 31)), (value1 + static_cast<uint32_t>(arg2)), 8);
    return;
}
}   // namespace ns_AllocateSufficient_SpellItem_BSTSmallArrayHeapAllocator_8

// @f4 0x140dd0810
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Actor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Actor

// @f4 0x140dd0f20
namespace ns_Find_Actor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor

// @f4 0x140dd0f70
namespace ns_Find_Actor_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_2

// @f4 0x140dd0fc0
namespace ns_Find_Actor_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_3

// @f4 0x140dd1010
namespace ns_Find_Actor_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_4

// @f4 0x140dd1060
namespace ns_Find_Actor_5 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_5

// @f4 0x140dd10b0
namespace ns_Find_Actor_6 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_6

// @f4 0x140dd1100
namespace ns_Find_Actor_7 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_7

// @f4 0x140dd1150
namespace ns_Find_Actor_8 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_8

// @f4 0x140dd11a0
namespace ns_Find_Actor_9 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_9(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_9

// @f4 0x140dd11f0
namespace ns_Find_Actor_10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_10

// @f4 0x140dd1240
namespace ns_Find_Actor_11 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_11(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_11

// @f4 0x140dd1290
namespace ns_Find_Actor_12 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_12(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_12

// @f4 0x140dd12e0
namespace ns_Find_Actor_13 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_13(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_13

// @f4 0x140dd1330
namespace ns_Find_Actor_14 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_14(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_14

// @f4 0x140dd1380
namespace ns_Find_Actor_15 {
struct PointerArray {
    void** entries;
    uint32_t allocationSize;
    uint32_t capacity;
    uint32_t size;

    uint32_t Find_Actor_15(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::Find_Actor_15(void* const& value, uint32_t first) const {
    uint32_t foundIndex = uint32_t(-1);
    for (uint32_t index = first; index < size && foundIndex == uint32_t(-1); ++index) {
        if (entries[index] == value)
            foundIndex = index;
    }
    return foundIndex;
}
}   // namespace ns_Find_Actor_15

// @f4 0x140dd13d0
namespace ns_Find_Actor_16 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_16(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_16

// @f4 0x140dd1420
namespace ns_Find_Actor_17 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_17(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_17

// @f4 0x140dd1470
namespace ns_Find_Actor_18 {
// A dynamic array of pointers: the heap allocator owns the block, the base holds the count.
// src: reasoned name (linear element lookup over a BSTArray's block)
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int32_t FindIndex(const void* const& item) const;
};

int32_t PointerArray::FindIndex(const void* const& item) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (index != -1)
            break;
        if (((const void**)data)[i] == item)
            index = (int32_t)i;
    }
    return index;
}
}   // namespace ns_Find_Actor_18

// @f4 0x140dd14c0
namespace ns_Find_Actor_19 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_18(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_19

// @f4 0x140dd1510
namespace ns_Find_Actor_20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_19(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_20

// @f4 0x140dd1560
namespace ns_Find_Actor_21 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_20(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_21

// @f4 0x140dd15b0
namespace ns_Find_Actor_22 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Actor_21(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_22

// @f4 0x140dd1600
namespace ns_Find_Actor_23 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Actor_22(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Actor_23

// @f4 0x140dd1650
namespace ns_Find_Actor_24 {
struct ArrayObject;

struct ObjectArray {
    ArrayObject** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_Actor_23(ArrayObject* const& object);
};

uint32_t ObjectArray::Find_Actor_23(ArrayObject* const& object)
{
    uint32_t found = uint32_t(-1);
    const uint32_t end = count;
    for (uint32_t index = 0; index < end; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_Actor_24

// @f4 0x140dd16a0
namespace ns_Find_Actor_25 {
struct Reference;
struct ReferenceArray
{
    void* allocator;
    Reference** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_Actor_24(const ReferenceArray* array, Reference* const& target, uint32_t index)
{
    const uint32_t count = array->count;
    const uint32_t notFound = UINT32_MAX;
    uint32_t found = notFound;
    for (; index < count && found == notFound; ++index)
    {
        if (array->entries[index] == target)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_Actor_25

// @f4 0x140dd16f0
namespace ns_Find_Actor_26 {
// A BSTArray of 64-bit values: the allocator functor's vtable leads the object,
// followed by the heap allocator (data, capacity) and the element count.
struct SearchArrayHeader {
    void* vtable;
};

struct SearchArray : SearchArrayHeader, BSTArrayHeapAllocator, BSTArrayBase {};

// Finds the first index whose element equals the value, or -1 if absent.
// src: reasoned name (linear search over a BSTArray of qwords).
int Find_Actor_25(SearchArray* array, const uint64_t* value) {
    int found = -1;
    const uint32_t count = array->size;
    for (uint32_t i = 0; i < count && found == -1; ++i) {
        if (static_cast<const uint64_t*>(array->data)[i] == *value) {
            found = static_cast<int>(i);
        }
    }
    return found;
}
}   // namespace ns_Find_Actor_26

// @f4 0x140dd1740
namespace ns_Find_Actor_27 {
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList
{
    uint32_t Find_Actor_26(void* const* item, uint32_t start) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// The index of the item at or after the start, or 0xFFFFFFFF.
uint32_t PointerList::Find_Actor_26(void* const* item, uint32_t start) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = start; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (items[i] == *item)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_Actor_27

// @f4 0x140dd1790
namespace ns_Find_Actor_28 {
struct PointerArray {
    void** entries;
    void* allocator;
    uint32_t count;
};

uint32_t Find_Actor_27(const PointerArray* array, void* const* value, uint32_t start)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t current = start; current < array->count && index == UINT32_MAX; ++current) {
        if (array->entries[current] == *value)
            index = current;
    }
    return index;
}
}   // namespace ns_Find_Actor_28

// @f4 0x140dd17e0
namespace ns_Find_TESPackage_BSScrapArrayAllocator_TESPackage {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESPackage_BSScrapArrayAllocator_TESPackage(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESPackage_BSScrapArrayAllocator_TESPackage

// @f4 0x140dd19e0
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_ForEach_AddPackagesToListFunc {
class BSScrapArrayOfPointers
{
public:
    unsigned int AddUnique(void* const& element);
};

class SourceArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class ScrapArrayHolder
{
public:
    uint8_t unknown000[0x8];
    BSScrapArrayOfPointers* scrapArray;
};

extern "C" uint32_t BSTArray_TESPackage_BSTArrayHeapAllocator_ForEach_AddPackagesToListFunc(SourceArray* source, ScrapArrayHolder* destination)
{
    void** current = source->count == 0 ? 0 : source->items;
    void** end = source->count == 0 ? 0 : source->items + source->count;
    for (; current != end; ++current)
    {
        void* element = *current;
        if (element)
            destination->scrapArray->AddUnique(element);
    }
    return 1;
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_ForEach_AddPackagesToListFunc

// @f4 0x140dd1a50
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_u_int(Element* element, int flags);
extern int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call_BGSInventoryItem(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_u_int(element, 0)) {
        return TESObjectREFR_IsObjectStackEquippedFunctor_operator_call_BGSInventoryItem(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f

// @f4 0x140dd1ae0
namespace ns_BGSInventoryList_ForEach_lambda_01f7d51f {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_01f7d51f(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_01f7d51f(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_01f7d51f(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_01f7d51f

// @f4 0x140dd1b30
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0a6c9c52 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(void* element, void* first, void* second);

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
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0a6c9c52(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_c3b4a79b_lambda_cb57c1df(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0a6c9c52

// @f4 0x140dd1bb0
namespace ns_BSTArray_ForEach_lambda_0b4ea719 {
// BSTArray_ForEach_lambda_0b4ea719: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t lambda_0b4ea719_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_0b4ea719(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return lambda_0b4ea719_operator_call(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0b4ea719

// @f4 0x140dd1c50
namespace ns_ExtraInteraction_ForEach_lambda_0b4ea719 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_lambda_0b4ea719(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach_lambda_0b4ea719(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_0b4ea719(owner->part, argument);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_0b4ea719

// @f4 0x140dd1cc0
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_168a5c8f {
struct TESForm {
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct FormArray {
    TESForm** data;
    uint8_t pad8[0x8];
    uint32_t size;

    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : data; }
    TESForm** end() const { return empty() ? 0 : data + size; }
};

struct Actor;
struct ActorEquipManager;
struct BGSEquipSlot;

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;

extern bool TESContainer_ContainerCanHoldForm(const TESForm* form);
extern BGSObjectInstance* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* instance, TESForm* form, TBO_InstanceData* data);
extern bool ActorEquipManager_EquipObject(ActorEquipManager* manager, Actor* actor, const BGSObjectInstance& instance, uint32_t stackID, uint32_t number, const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow, bool locked);

int BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_168a5c8f(const FormArray* forms, Actor* const* actorPtr) {
    for (TESForm* form : *forms) {
        if (form && TESContainer_ContainerCanHoldForm(form) && form->formType != 0x2b) {
            BGSObjectInstance instance;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&instance, form, 0);
            ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_71, *actorPtr, instance, 0, 1, 0, true, false, false, true, false);
            TBO_InstanceData* data = instance.instanceData;
            if (data && _InterlockedDecrement(&data->refCount) == 0) {
                delete data;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_168a5c8f

// @f4 0x140dd1dc0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_16bf7479 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_16bf7479(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context->receiver, element);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_16bf7479

// @f4 0x140dd1ea0
namespace ns_BSTArray_ForEach_lambda_178051ab {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t LockUtils_FindActorToWarn_operator_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_178051ab(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_178051ab(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->LockUtils_FindActorToWarn_operator_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_178051ab

// @f4 0x140dd1f20
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1a763ddd {
// addr: 0x140dd1f20
// src: PC_PDB_2019 0x140dd1f20
// src: public symbol name, PC_PDB_2019 0x140dd1f20

struct Actor;
struct TESObjectWEAP
{
    uint8_t pad00[0x1a];
    uint8_t ucType;
};

struct BGSEquipIndex
{
    uint32_t uiValue;
};

struct TaskQueueInterface
{
    void TaskQueueInterface_QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeap, BGSEquipIndex aIndex, bool abFlag) throw();
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct EquippedItem
{
    TESObjectWEAP* pObject;
    uint8_t pad08[0x10];
    BGSEquipIndex equipIndex;
    uint8_t pad1c[0xc];
};

struct Context
{
    Actor* pActor;
    bool* pFlag;
};

struct Functor
{
    uint8_t* pType;
    Context** ppContext;
};

struct BSTArray_140dd1f20
{
    EquippedItem* pData;
    uint64_t uiCapacity;
    uint32_t uiSize;
};

uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1a763ddd(BSTArray_140dd1f20* apArray, Functor* apFunctor) throw()
{
    EquippedItem* pCur = apArray->uiSize == 0 ? 0 : apArray->pData;
    EquippedItem* pEnd = apArray->uiSize == 0 ? 0 : apArray->pData + apArray->uiSize;
    for (; pCur != pEnd; ++pCur)
    {
        if (pCur->pObject->ucType == *apFunctor->pType)
        {
            Context* pCtx = *apFunctor->ppContext;
            if (pCur->pObject)
                TaskQueueInterface_pInstance->TaskQueueInterface_QueueReparentWeapon(pCtx->pActor, pCur->pObject, pCur->equipIndex, *pCtx->pFlag);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1a763ddd

// @f4 0x140dd1fc0
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159 {
// src: PC_PDB_2019 0x140dd1fc0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class BipedAnim {};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {};
class BGSEquipIndex { unsigned int index; };
class NiNode {};

struct TESObjectWEAP {
    char pad[0x1a];
    unsigned char type;
};

struct Component {
    char pad[0x10];
    void* match;
};

struct EquippedItem {
    TESObjectWEAP* object;
    char pad1[0x10];
    BGSEquipIndex equipIndex;
    char pad2[0x4];
    Component* component;
};

struct CheckObj {
    char pad[0xe0];
    void* match;
};
struct InnerObj {
    CheckObj* check;
};
struct Holder {
    InnerObj* inner;
    void* actor;
};

struct LambdaFunctor {
    unsigned char const* type;
    Holder** holder;
};

struct ActorVirtBase {
    virtual void vf000() = 0;
    virtual void vf001() = 0;
    virtual void vf002() = 0;
    virtual void vf003() = 0;
    virtual void vf004() = 0;
    virtual void vf005() = 0;
    virtual void vf006() = 0;
    virtual void vf007() = 0;
    virtual void vf008() = 0;
    virtual void vf009() = 0;
    virtual void vf010() = 0;
    virtual void vf011() = 0;
    virtual void vf012() = 0;
    virtual void vf013() = 0;
    virtual void vf014() = 0;
    virtual void vf015() = 0;
    virtual void vf016() = 0;
    virtual void vf017() = 0;
    virtual void vf018() = 0;
    virtual void vf019() = 0;
    virtual void vf020() = 0;
    virtual void vf021() = 0;
    virtual void vf022() = 0;
    virtual void vf023() = 0;
    virtual void vf024() = 0;
    virtual void vf025() = 0;
    virtual void vf026() = 0;
    virtual void vf027() = 0;
    virtual void vf028() = 0;
    virtual void vf029() = 0;
    virtual void vf030() = 0;
    virtual void vf031() = 0;
    virtual void vf032() = 0;
    virtual void vf033() = 0;
    virtual void vf034() = 0;
    virtual void vf035() = 0;
    virtual void vf036() = 0;
    virtual void vf037() = 0;
    virtual void vf038() = 0;
    virtual void vf039() = 0;
    virtual void vf040() = 0;
    virtual void vf041() = 0;
    virtual void vf042() = 0;
    virtual void vf043() = 0;
    virtual void vf044() = 0;
    virtual void vf045() = 0;
    virtual void vf046() = 0;
    virtual void vf047() = 0;
    virtual void vf048() = 0;
    virtual void vf049() = 0;
    virtual void vf050() = 0;
    virtual void vf051() = 0;
    virtual void vf052() = 0;
    virtual void vf053() = 0;
    virtual void vf054() = 0;
    virtual void vf055() = 0;
    virtual void vf056() = 0;
    virtual void vf057() = 0;
    virtual void vf058() = 0;
    virtual void vf059() = 0;
    virtual void vf060() = 0;
    virtual void vf061() = 0;
    virtual void vf062() = 0;
    virtual void vf063() = 0;
    virtual void vf064() = 0;
    virtual void vf065() = 0;
    virtual void vf066() = 0;
    virtual void vf067() = 0;
    virtual void vf068() = 0;
    virtual void vf069() = 0;
    virtual void vf070() = 0;
    virtual void vf071() = 0;
    virtual void vf072() = 0;
    virtual void vf073() = 0;
    virtual void vf074() = 0;
    virtual void vf075() = 0;
    virtual void vf076() = 0;
    virtual void vf077() = 0;
    virtual void vf078() = 0;
    virtual void vf079() = 0;
    virtual void vf080() = 0;
    virtual void vf081() = 0;
    virtual void vf082() = 0;
    virtual void vf083() = 0;
    virtual void vf084() = 0;
    virtual void vf085() = 0;
    virtual void vf086() = 0;
    virtual void vf087() = 0;
    virtual void vf088() = 0;
    virtual void vf089() = 0;
    virtual void vf090() = 0;
    virtual void vf091() = 0;
    virtual void vf092() = 0;
    virtual void vf093() = 0;
    virtual void vf094() = 0;
    virtual void vf095() = 0;
    virtual void vf096() = 0;
    virtual void vf097() = 0;
    virtual void vf098() = 0;
    virtual void vf099() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual void vf128() = 0;
    virtual void vf129() = 0;
    virtual void vf130() = 0;
    virtual void vf131() = 0;
    virtual void vf132() = 0;
    virtual void vf133() = 0;
    virtual void vf134() = 0;
    virtual void vf135() = 0;
    virtual void vf136() = 0;
    virtual void vf137() = 0;
    virtual void vf138() = 0;
    virtual void vf139() = 0;
    virtual void vf140() = 0;
    virtual void vf141() = 0;
    virtual void vf142() = 0;
    virtual void vf143() = 0;
    virtual void vf144() = 0;
    virtual void vf145() = 0;
    virtual void vf146() = 0;
    virtual void vf147() = 0;
    virtual void vf148() = 0;
    virtual void vf149() = 0;
    virtual void vf150() = 0;
    virtual void vf151() = 0;
    virtual void vf152() = 0;
    virtual void vf153() = 0;
    virtual void vf154() = 0;
    virtual void vf155() = 0;
    virtual void vf156() = 0;
    virtual void vf157() = 0;
    virtual void vf158() = 0;
    virtual void vf159() = 0;
    virtual void vf160() = 0;
    virtual void vf161() = 0;
};

class Actor : public ActorVirtBase {
public:
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const* GetBiped() = 0;
    void AdjustArrowsInQuiver(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const&, BGSEquipIndex, NiNode*);
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            Holder* h = *functor.holder;
            if (it->component->match == h->inner->check->match) {
                BGSEquipIndex eqi = it->equipIndex;
                BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const* sp = ((Actor*)h->actor)->GetBiped();
                ((Actor*)h->actor)->AdjustArrowsInQuiver(*sp, eqi, nullptr);
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159

// @f4 0x140dd2080
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1d36bcd4 {
// A 40-byte array entry; its fields are not known yet.
struct Entry {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_1d36bcd4_operator_call(void* context, Entry* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1d36bcd4(Owner* owner, void* context) {
    Entry* last = 0;
    Entry* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_1d36bcd4_operator_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1d36bcd4

// @f4 0x140dd2100
namespace ns_BSTArray_ForEach_lambda_1f3cc53e {
class Actor;
class TESBoundObject;

// src: PC_PDB_2019 (EffectSetting: its flags at 0x70, its taper duration at 0xc8)
class EffectSetting
{
public:
    enum
    {
        FLAG_NO_DURATION = 0x200,
        FLAG_NO_MAGNITUDE_DURATION = 0x400,
    };

    char cData00[0x70];
    unsigned int uiFlags;       // 0x70
    char cData74[0xc8 - 0x74];
    float fTaperDuration;       // 0xc8
};

// src: PC_PDB_2019 (EffectItem: its effect setting at 0x10)
class EffectItem
{
public:
    int GetDuration() const;

    char cData00[0x10];
    EffectSetting* pEffectSetting;   // 0x10
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual float GetMagnitude(Actor* apCaster, EffectItem* apEffect, TESBoundObject* apSource);   // slot 8
};

namespace MagicTarget
{
    struct IPostCreationModification;
}

// src: PC_PDB_2019 (ActiveEffect: caster 0x48, effect 0x50, spell 0x58, source 0x60, duration 0x7c)
class ActiveEffect
{
public:
    template <class T>
    void ResetMagnitude(float afMagnitude, Actor* apTarget, T* apModification);

    char cData00[0x48];
    Actor* pCaster;              // 0x48
    EffectItem* pEffect;         // 0x50
    MagicItem* pSpell;           // 0x58
    TESBoundObject* pSource;     // 0x60
    char cData68[0x7c - 0x68];
    float fDuration;             // 0x7c
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer: the object pointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArray<BSTSmartPointer<ActiveEffect>>: 24 bytes, the items at 0x0 and the count at 0x10),
// walked with an iterator that is null when the array is empty.
template <class T>
class EffectArray
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<lambda_1f3cc53ea4b38d29df39ed90543805d6> from Actor.cpp, with the
// lambda's body inlined: it restarts each active effect with its full duration (plus its taper) and a freshly computed
// magnitude, and always continues. The symbol map has no name for this instance, so it is defined under its address
// with the array as the explicit first argument (the lambda captures nothing).
// src: PC_PDB_2019 0x140dd2100
BSContainer::ForEachResult BSTArray_ForEach_lambda_1f3cc53e(EffectArray<BSTSmartPointer<ActiveEffect> >& arEffects)
{
    for (EffectArray<BSTSmartPointer<ActiveEffect> >::iterator it = arEffects.begin(), itEnd = arEffects.end(); it != itEnd; ++it)
    {
        const EffectSetting* pSetting = (*it).pObject->pEffect->pEffectSetting;
        const float fTaper = !(pSetting->uiFlags & (EffectSetting::FLAG_NO_DURATION | EffectSetting::FLAG_NO_MAGNITUDE_DURATION)) ? pSetting->fTaperDuration : 0.0f;
        const int iDuration = (*it).pObject->pEffect->GetDuration();
        ActiveEffect* __restrict pActiveEffect = (*it).pObject;   // Q14: __restrict lets the spell's vtable load move above the duration store, as in the game
        pActiveEffect->fDuration = static_cast<float>(iDuration) + fTaper;
        const float fMagnitude = pActiveEffect->pSpell->GetMagnitude(pActiveEffect->pCaster, pActiveEffect->pEffect, pActiveEffect->pSource);
        pActiveEffect->ResetMagnitude<MagicTarget::IPostCreationModification>(fMagnitude, 0, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_1f3cc53e

// @f4 0x140dd21c0
namespace ns_ActiveEffectList_ForEach_lambda_1f3cc53e {
struct Listener;
struct ListenerList
{
    Listener** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    uint32_t dispatchFlags;
    uint8_t dispatchDepth;

    void ActiveEffectList_ForEach_lambda_1f3cc53e();
};

void BSTArray_ForEach_lambda_1f3cc53e(ListenerList* listeners);

void ListenerList::ActiveEffectList_ForEach_lambda_1f3cc53e()
{
    ++dispatchDepth;
    BSTArray_ForEach_lambda_1f3cc53e(this);
    --dispatchDepth;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_1f3cc53e

// @f4 0x140dd21e0
namespace ns_BSTArray_ForEach_lambda_21e7ff94 {
// BSTArray_ForEach_lambda_21e7ff94: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t lambda_21e7ff94_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_21e7ff94(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return lambda_21e7ff94_operator_call(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_21e7ff94

// @f4 0x140dd2280
namespace ns_ExtraInteraction_ForEach_lambda_21e7ff94 {
// Acquires the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, uint32_t aUnused);

// The lock the release is done under.  src: reasoned name (layout from BSSpinLock.h)
extern "C" BSSpinLock ExtraInteraction_Lock;

// The object this release works on.  src: reasoned name
struct ReleasedList
{
    char pad0[0x18];
};

// Applies the release to the list at +0x18.  src: reasoned name
void BSTArray_ForEach_lambda_21e7ff94(void* aList, void* aObject);

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Removes one object from the list under the global lock.
// src: reasoned name
void ExtraInteraction_ForEach_lambda_21e7ff94(ReleasedList* self, void* aObject)
{
    BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
    BSTArray_ForEach_lambda_21e7ff94((char*)self + 0x18, aObject);
    Unlock(&ExtraInteraction_Lock);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_21e7ff94

// @f4 0x140dd22f0
namespace ns_BSTArray_ForEach_lambda_23c36457 {
struct Target
{
    char pad[0x20];
    void* field20;
};

struct Context
{
    char pad[0x300];
    void* field300;
};

struct Visitor
{
    Context* context;     // 0x00
    Target* target;       // 0x08
};

void AIProcess_RemoveQueuedItem(void* a, void* b, uint32_t id);

struct IdArray
{
    uint32_t capacityAndFlags;      // 0x00
    char pad04[4];
    union
    {
        uint32_t* heap;             // 0x08
        uint32_t local[1];
    };
    char pad10[8];
    uint32_t size;                  // 0x18

    uint32_t* data() { return (capacityAndFlags & 0x80000000) ? local : heap; }
    uint32_t* begin() { return size == 0 ? 0 : data(); }
    uint32_t* end() { return size == 0 ? 0 : data() + size; }

    int BSTArray_ForEach_lambda_23c36457(Visitor* visitor);
};

int IdArray::BSTArray_ForEach_lambda_23c36457(Visitor* visitor)
{
    uint32_t* it = begin();
    uint32_t* last = end();
    for (; it != last; ++it)
        AIProcess_RemoveQueuedItem(visitor->context->field300, visitor->target->field20, *it);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_23c36457

// @f4 0x140dd2380
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c {
bool HasIndexedStackActivity(const void* stack, uint32_t index);
int BGSInventoryItem_SumStackCounts(void* p);

struct Elem {
    void* key;
    void* extra;
};

struct Ctx {
    void** match;
    bool* found;
    bool* active;
    uint16_t* value;

    int Visit(Elem* e)
    {
        if (e->key == *match) {
            *found = true;
            *active = HasIndexedStackActivity(e, 0);
            *value = (uint16_t)BGSInventoryItem_SumStackCounts(e);
            return 0;
        }
        return 1;
    }
};

struct Array {
    Elem* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(Ctx* ctx);
};

int Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(Ctx* ctx)
{
    Elem* it = begin();
    Elem* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->key == *ctx->match) {
            *ctx->found = true;
            *ctx->active = HasIndexedStackActivity(it, 0);
            *ctx->value = (uint16_t)BGSInventoryItem_SumStackCounts(it);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c

// @f4 0x140dd2440
namespace ns_BGSInventoryList_ForEach_lambda_2a1e788c {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_2a1e788c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_2a1e788c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_2a1e788c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_2a1e788c

// @f4 0x140dd2490
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_31ff2ca6 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2490 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2490 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_31ff2ca6_operator_call(void* context, Entry_140dd2490* entry);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_31ff2ca6(Owner_140dd2490* owner, void* context) {
    Entry_140dd2490* last = 0;
    Entry_140dd2490* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2490*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2490*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_31ff2ca6_operator_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_31ff2ca6

// @f4 0x140dd2510
namespace ns_BSTObjectArena_ForEach_lambda_32101041 {

struct Object
{
    virtual void v000();
    virtual void v008();
    virtual void v010();
    virtual void v018();
    virtual void v020();
    virtual void v028();
    virtual void v030();
    virtual void v038();
    virtual void v040();
    virtual void v048();
    virtual void v050();
    virtual void v058();
    virtual void v060();
    virtual void v068();
    virtual void v070();
    virtual void v078();
    virtual void v080();
    virtual void v088();
    virtual void v090();
    virtual void v098();
    virtual void v0a0();
    virtual void v0a8();
    virtual void v0b0();
    virtual void v0b8();
    virtual void v0c0();
    virtual void v0c8();
    virtual void v0d0();
    virtual void v0d8();
    virtual void v0e0();
    virtual void v0e8();
    virtual void v0f0();
    virtual void v0f8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void* v2e0();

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
    void* field0d0;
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
    void* field300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint32_t unk380;
    uint32_t field384;
};

struct Component;

struct Result
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t field44;
};

struct CounterState
{
    uint32_t field00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t field14;
};

struct Block
{
    Object* entries[32];
    Block* next;
};

struct Container
{
    uint64_t unk00;
    Block* block;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Object** current;
    uint32_t remaining;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* TaskQueueInterface_pInstance;
extern CounterState* BSTSingletonSDMBase_pinstanceS_7;

Component* TESObjectREFR_GetWorldSpace(Object* object);
Result* TESWorldSpace_GetCellFromWorldCoord(Component* component, void** field);
void AIProcess_KnockExplosion(void* target, Object* object, void* field, float value);
void Actor_StopInteractingQuick(Object* object, bool first, bool second, bool third);
bool AIProcess_GetKillQueued(void* target);
void TaskQueueInterface_QueueActorKill(void* context, Object* object, float value, int flags, uint8_t first, uint8_t second);
CounterState* TESObjectREFR_GetHandle(Object* object, uint64_t* local);
void MenuTopicManager_SpeakerShutMenu(CounterState* state, Object* object, void* value, uint8_t flag);

int BSTObjectArena_ForEach_lambda_32101041(Container* self)
{
    Block* block = self->block;
    uint32_t remaining = self->remaining;
    Object** current = self->current;
    Object** blockEnd = (Object **)(&block->next);

    while (remaining != 0)
    {
        Object* object = *current;
        Component* component;
        Result* scanned;
        Object* held;
        Object* retry;
        CounterState* state;
        CounterState* tracker;
        uint64_t local;
        uint32_t expected;
        void* value;
        bool force = true;

        --remaining;

        if ((*current)->field300 == 0)
            goto nextEntry;

        component = object ? TESObjectREFR_GetWorldSpace(object) : 0;
        scanned = component ? TESWorldSpace_GetCellFromWorldCoord(component, &object->field0d0) : 0;
        if (scanned != 0 && scanned->field44 == 8)
        {
            retry = *current;
            AIProcess_KnockExplosion(retry->field300, retry, &retry->field0d0, 0.0f);
            goto nextEntry;
        }

        Actor_StopInteractingQuick(*current, force, force, force);
        held = *current;

        if (held->field300 != 0)
        {
            if (AIProcess_GetKillQueued(held->field300))
                goto nextEntry;
        }

        held->field384 = BSUntypedPointerHandle_21_5_hNull;
        TaskQueueInterface_QueueActorKill(TaskQueueInterface_pInstance, held, 0.0f, 0, 1, 0);

        expected = BSTSingletonSDMBase_pinstanceS_7->field14;
        state = TESObjectREFR_GetHandle(held, &local);
        if (expected != state->field00)
            goto nextEntry;

        tracker = BSTSingletonSDMBase_pinstanceS_7;
        value = held->v2e0();
        MenuTopicManager_SpeakerShutMenu(tracker, held, value, 1);

    nextEntry:
        ++current;
        if (current >= blockEnd)
        {
            block = block->next;
            if (block != 0)
            {
                current = block->entries;
                blockEnd = (Object **)(&block->next);
            }
        }
    }

    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_32101041

// @f4 0x140dd2680
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a {
struct Actor;
struct UpdateController;

struct ActorValueOwner
{
    unsigned char precedingState[0x40];
    uint32_t mode;
    unsigned char actorSelectionState[0x4c];
    Actor* activeActor;
};

struct UpdateKind
{
    uint8_t type;
};

struct UpdateForm
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t formDetails;
    uint8_t type;
};

struct UpdateTarget
{
    unsigned char targetState[0x28];
    UpdateController* controller;
};

struct UpdateEntry
{
    UpdateForm* form;
    unsigned char entryState[0x18];
    UpdateTarget* target;
};

struct ActorReference
{
    Actor* actor;
};

struct ActorContext
{
    ActorReference* reference;
};

struct UpdateRequest
{
    UpdateKind* kind;
    ActorContext** context;
};

extern float appTimer_fDelta;
extern ActorValueOwner* BSTSingletonSDMBase_pinstanceS_57;
float VATS_GetUpdateMult(ActorValueOwner* owner, Actor* actor);
void MuzzleFlash_Update(UpdateController* controller, float delta, Actor* actor);

struct UpdateEntryArray
{
    UpdateEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    UpdateEntry* Iterator(uint32_t index) const
    {
        UpdateEntry* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(const UpdateRequest& request);
};

uint32_t UpdateEntryArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a(const UpdateRequest& request)
{
    UpdateEntry* entry = Iterator(0);
    UpdateEntry* end = Iterator(count);
    for (; entry != end; ++entry)
    {
        if (entry->form->type == request.kind->type)
        {
            UpdateController* controller = entry->target->controller;
            if (controller)
            {
                const ActorReference* reference = (*request.context)->reference;
                float delta = appTimer_fDelta;
                ActorValueOwner* owner = BSTSingletonSDMBase_pinstanceS_57;
                if (owner->mode == 1 && reference->actor == owner->activeActor)
                {
                    delta *= VATS_GetUpdateMult(owner, reference->actor);
                }
                MuzzleFlash_Update(controller, delta, reference->actor);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_333b013a

// @f4 0x140dd2760
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_u_int(Element* element, int flags);
extern int CalcEquippedWeightFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_u_int(element, 0)) {
        return CalcEquippedWeightFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03

// @f4 0x140dd27f0
namespace ns_BGSInventoryList_ForEach_lambda_346f0c03 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_346f0c03(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_346f0c03(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_346f0c03(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_346f0c03

// @f4 0x140dd2840
namespace ns_BSTArray_ForEach_lambda_a0726c5a {
struct ElementPair
{
    uint64_t key;
    void* object;
};

struct ObjectWithType
{
    uint8_t unk00[0x18];
    int32_t type;
};

struct PairArray
{
    ElementPair* data;
    uint8_t unk08[8];
    uint32_t count;
};

void ActorKnowledge_CalculateFightReaction(ObjectWithType* object);

int BSTArray_ForEach_lambda_a0726c5a(PairArray* array)
{
    ElementPair* end = 0;
    ElementPair* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (ElementPair* pair = begin; pair != end; ++pair)
    {
        ObjectWithType* object = (ObjectWithType*)pair->object;
        if (object->type == 4)
            ActorKnowledge_CalculateFightReaction(object);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_a0726c5a

// @f4 0x140dd2890
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Element;

struct Object3
{
    Object5* m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object6
{
    Object7* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object2
{
    Object4* m0; // +0x0
    Object6* m8; // +0x8
};

struct Element
{
    Object5* m0; // +0x0
    uint8_t pad8[0x20];
};

struct Object
{
    void* m0; // +0x0
    unsigned char pad8[0x8];
    uint32_t m10; // +0x10
    bool empty() const { return m10 == 0; }
    Element* begin() const { return empty() ? 0 : (Element*)m0; }
    Element* end() const { return empty() ? 0 : (Element*)m0 + m10; }
    int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852(Object2* apArg2);
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*, void*) throw();

int Object::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852(Object2* __restrict apArg2)
{
    Element* first = begin();
    Element* last = end();
    for (Element* cur = first; cur != last; ++cur)
    {
        if (cur->m0->m1a == apArg2->m0->m0)
        {
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg2->m8->m0->m0, cur);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b108852

// @f4 0x140dd2910
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b553644 {
// addr: 0x140dd2910
// src: RTTI, PC_PDB_2019 0x140dd2910

struct EquippedItemObject {
    char pad[0x1a];
    unsigned char type;
};

struct AimBase {
};

struct AimModel : AimBase {
    void Update(float);
};

struct EquippedItemComponent {
    char pad[0x20];
    AimModel* aimModel;
};

struct EquippedItem {
    EquippedItemObject* object;
    char pad[0x18];
    EquippedItemComponent* component;
};

struct LambdaFunctor {
    unsigned char const* type;
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern "C" float appTimer_fDelta;

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b553644(Array const* self, LambdaFunctor const& functor)
{
    EquippedItem* it = self->size == 0 ? 0 : (EquippedItem*)self->data;
    EquippedItem* last = self->size == 0 ? 0 : (EquippedItem*)self->data + self->size;
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            AimModel* aim = it->component->aimModel;
            if (aim) {
                aim->Update(appTimer_fDelta);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3b553644

// @f4 0x140dd29a0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c {
// addr: 0x140dd29a0
// src: reasoned, PC_PDB_2019 0x140dd29a0
// BSTArray<BGSInventoryItem>::ForEach with the armor rating lambda: hands each inventory item that has an
// indexed stack activity to the armor rating visitor and stops as soon as the visitor does not ask to continue.


enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

class BGSInventoryItem_140dd29a0
{
public:
    void* pObject;      // 0x00
    void* pStackData;   // 0x08
};

bool BGSInventoryItem_IsEquipped_u_int(const void* apItem, uint32_t auiStackIndex);

class ArmorRatingVisitorBase
{
public:
    ForEachResult ActorUtils_ArmorRatingVisitorBase_operator_call(const BGSInventoryItem_140dd29a0& arItem, uint32_t auiStackIndex);
};

struct ArmorRatingFunctor
{
    ArmorRatingVisitorBase* pVisitor;   // 0x00

    ForEachResult operator()(const BGSInventoryItem_140dd29a0& arItem) const
    {
        if (BGSInventoryItem_IsEquipped_u_int(&arItem, 0))
            return pVisitor->ActorUtils_ArmorRatingVisitorBase_operator_call(arItem, 0xFFFFFFFF);
        return kContinue;
    }
};

class InventoryItemArray
{
public:
    BGSInventoryItem_140dd29a0* pData;   // 0x00
    uint32_t uiCapacity;                 // 0x08
    uint32_t uiPad0C;                    // 0x0c
    uint32_t uiSize;                     // 0x10

    const BGSInventoryItem_140dd29a0* begin() const { return uiSize ? pData : 0; }
    const BGSInventoryItem_140dd29a0* end() const { return uiSize ? pData + uiSize : 0; }

    ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(const ArmorRatingFunctor& arFunctor) const;
};

ForEachResult InventoryItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c(const ArmorRatingFunctor& arFunctor) const
{
    const BGSInventoryItem_140dd29a0* pEnd = 0;
    const BGSInventoryItem_140dd29a0* pIter = 0;
    if (uiSize)
    {
        pIter = pData;
        pEnd = pIter + uiSize;
    }
    ForEachResult eResult = kContinue;
    for (; pIter != pEnd; ++pIter)
    {
        eResult = arFunctor(*pIter);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3d1c463c
