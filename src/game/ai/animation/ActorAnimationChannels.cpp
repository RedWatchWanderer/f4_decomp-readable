// Functions of game/ai/animation/ActorAnimationChannels in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include <math.h>
#include "TESForm.h"
#include "Actor.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f62670
namespace ns_ActorAnimationChannels_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorAnimationChannels_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorAnimationChannels_lambda_3917b636_operator_call

// @f4 0x140f626c0
namespace ns_ActorAnimationChannels_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorAnimationChannels_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_4b841932_operator_call

// @f4 0x140f62720
namespace ns_ActorAnimationChannels_lambda_b3f7c57d_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t ActorAnimationChannels_lambda_b3f7c57d_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_b3f7c57d_operator_call

// @f4 0x140f62750
namespace ns_ActorAnimationChannels_lambda_fc91e28d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t ActorAnimationChannels_lambda_fc91e28d_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_fc91e28d_operator_call

// @f4 0x140f627d0
namespace ns_ActorSpeedChannel_Actor_float_ctor {
struct Object
{
	unsigned int u0;
	unsigned int u4;
};


Object* ActorSpeedChannel_Actor_float_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0x3f800000;
	return apThis;
}
}   // namespace ns_ActorSpeedChannel_Actor_float_ctor

// @f4 0x140f62a70
namespace ns_ActorSpeedChannel_Actor_float_Reset {
extern char FixedStrings_strSpeed;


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
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void GetGraphVariableFloat(const void* asVariable, float& arValue) const;
};

class TESObjectREFR
{
public:
    char pad00[0x48];
    IAnimationGraphManagerHolder animGraph;     // 0x48

    float GetScale() const;
};

class Actor : public TESObjectREFR
{
};

template <class T, class V>
class ActorSpeedChannel
{
public:
    V LastSpeed;    // 0x00
    V fScale;       // 0x04

protected:
    void Reset(const T& arActorC);
};

// src: PC_PDB_2019 0x140f62a70
template <class T, class V>
void ActorSpeedChannel<T, V>::Reset(const T& arActorC)
{
    arActorC.animGraph.GetGraphVariableFloat(&FixedStrings_strSpeed, LastSpeed);
    V scale = arActorC.GetScale();
    fScale = scale;
    if (!(scale >= 1.192092896e-07F /* FLT_EPSILON */))
        fScale = 1.0f;
}

template class ActorSpeedChannel<Actor, float>;
}   // namespace ns_ActorSpeedChannel_Actor_float_Reset

// @f4 0x140f62ad0
namespace ns_ActorPitchChannel_Actor_float_operator_call {
class ScaledValueSource;
extern float RAD_TO_DEG_ActorAnimationChannels;                          // the scale
float Actor_GetPitch(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (Actor_GetPitch) times RAD_TO_DEG_ActorAnimationChannels to the fifth.
void ActorPitchChannel_Actor_float_operator_call(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = Actor_GetPitch(source) * RAD_TO_DEG_ActorAnimationChannels;
}
}   // namespace ns_ActorPitchChannel_Actor_float_operator_call

// @f4 0x140f62b00
namespace ns_ActorRollChannel_Actor_float_operator_call {
class ScaledValueSource;
extern float RAD_TO_DEG_ActorAnimationChannels;                          // the scale
float Actor_GetRoll(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (Actor_GetRoll) times RAD_TO_DEG_ActorAnimationChannels to the fifth.
void ActorRollChannel_Actor_float_operator_call(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = Actor_GetRoll(source) * RAD_TO_DEG_ActorAnimationChannels;
}
}   // namespace ns_ActorRollChannel_Actor_float_operator_call

// @f4 0x140f62b30
namespace ns_ActorTurnDeltaChannel_Actor_float_ctor {
struct Integer {
    int value;
};

Integer* ActorTurnDeltaChannel_Actor_float_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_ActorTurnDeltaChannel_Actor_float_ctor

// @f4 0x140f62ca0
namespace ns_ActorTurnDeltaChannel_Actor_float_Reset {
struct Callback
{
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
    virtual void unknown090();
    virtual void unknown098(const char* source, void* context);
};

struct Object
{
    uint8_t unknown000[0x48];
    Callback callback;
};

extern unsigned char FixedStrings_strTurnDelta[];

void ActorTurnDeltaChannel_Actor_float_Reset(void* context, Object* object)
{
    object->callback.unknown098((const char*)FixedStrings_strTurnDelta, context);
}
}   // namespace ns_ActorTurnDeltaChannel_Actor_float_Reset

// @f4 0x140f62cd0
namespace ns_ActorPitchDeltaChannel_Actor_float_operator_call {
class ScaledValueSource;
extern float RAD_TO_DEG_ActorAnimationChannels;                          // the scale
float Actor_GetPitchSpeed(ScaledValueSource* source);      // the value scaled

// src: the function's name is not known. Writes the fourth argument's value (Actor_GetPitchSpeed) times RAD_TO_DEG_ActorAnimationChannels to the fifth.
void ActorPitchDeltaChannel_Actor_float_operator_call(void* a, void* b, void* c, ScaledValueSource* source, float* result)
{
    *result = Actor_GetPitchSpeed(source) * RAD_TO_DEG_ActorAnimationChannels;
}
}   // namespace ns_ActorPitchDeltaChannel_Actor_float_operator_call

// @f4 0x140f62d00
namespace ns_ActorDirectionChannel_Actor_float_ctor {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* ActorDirectionChannel_Actor_float_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace ns_ActorDirectionChannel_Actor_float_ctor

// @f4 0x140f62d20
namespace ns_ActorDirectionChannel_Actor_float_operator_call {
// src: PDB 1.10.155 (class BSFixedString)
class BSFixedString;

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators this function passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_TURN_RIGHT = 0x60,
    DO_ACTION_TURN_LEFT = 0x61,
    DO_ACTION_TURN_STOP = 0x62,
    DO_ACTION_MOVE_FORWARD = 0x63,
    DO_ACTION_MOVE_BACKWARD = 0x64,
    DO_ACTION_MOVE_LEFT = 0x65,
    DO_ACTION_MOVE_RIGHT = 0x66
};

// src: PC_PDB_2019 0x140e39300 (QueueAnimationAction); src: PDB 1.10.155 (class, member and its parameter)
class AIProcess
{
public:
    void QueueAnimationAction(const DEFAULT_OBJECT& arAction);
};

class BSPathingLocation;

// src: PDB 1.10.155 (struct IMovementState: the virtual functions up to DoGetRotationSpeed in the PDB's order; the size, 0x8)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation&) const;
    virtual void DoGetLocation(NiPoint3&) const;
    virtual void DoGetEulerAngles(NiPoint3&) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
};

// src: PDB 1.10.155 (class ActorState: base; the size, 0x10)
class ActorState : public IMovementState
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;

    bool GetFreezeGraphLocomotionChannel() const;  // src: PC_PDB_2019 0x140db79c0
    float GetDirection();                          // src: PC_PDB_2019 0x140db8860
    float GetDesiredSpeed() const;                 // src: PC_PDB_2019 0x140db8820

    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// a float constant with no name in the shared map (src: PDB 1.10.155)
extern const float TWOPI_ActorAnimationChannels;

// src: PDB 1.10.155 (class template and its members)
template <class TActor, class TChannelValue>
class ActorDirectionChannel
{
public:
    TChannelValue LastDirection;  // 00
    bool bLastFrozen;      // 04

protected:
    void operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC, const TActor& arActorC,
                    TChannelValue& arfVal);
};

// src: PC_PDB_2019 0x140f62d20 (function name and the locals)
template <>
void ActorDirectionChannel<Actor, float>::operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC,
                                                     const Actor& arActorC, float& arfVal)
{
    bool bfreezeDirection = false;
    arActorC.GetGraphVariableImpl(2, bfreezeDirection);
    if ((!bfreezeDirection && arActorC.GetFreezeGraphLocomotionChannel()) || (bfreezeDirection && bfreezeDirection == bLastFrozen))
    {
        arfVal = LastDirection;
        bLastFrozen = bfreezeDirection;
    }
    else
    {
        float fDir = const_cast<Actor&>(arActorC).GetDirection();  // Q14: the raw direction before wrapping, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
        const float fTwoPi = TWOPI_ActorAnimationChannels;  // Q14: the two-pi constant, kept for the bytes (549 B with it, 568 B without; the PDB lists no such local)
        arfVal = fDir;
        if (fTwoPi >= 0.0f)
        {
            if (fDir > fTwoPi)
                arfVal = fmodf(fDir, fTwoPi);
            else if (!(fDir >= 0.0f))
                arfVal = fmodf(fDir, fTwoPi) + fTwoPi;
        }
        arfVal /= fTwoPi;

        if (abAllowEventQueuesC)
        {
            int isyncForward = 0;
            if (arActorC.GetGraphVariableImpl(13, isyncForward))
            {
                bool bSyncForward = isyncForward == 0;  // Q14: whether the graph wants forward sync, kept for the bytes (549 B with it, 555 B without; the PDB lists no such local)
                float fSpeedFactor = (!bSyncForward && arActorC.GetDesiredSpeed() > 5.0f) ? -1.0f : 1.0f;  // Q14: the signed speed factor before scaling, kept for the bytes (549 B with it, 598 B without; the PDB lists no such local)
                fSpeedFactor *= 0.025f;
                bool bOutsideZone = !(arfVal >= fSpeedFactor + 0.25f) || arfVal + 1.1920928955078125e-07f >= 0.75f - fSpeedFactor;  // Q14: whether the wrapped direction lies in the turn zone, kept for the bytes (549 B with it, 586 B without; the PDB lists no such local)
                if (bSyncForward != bOutsideZone)
                {
                    DEFAULT_OBJECT eAction = bOutsideZone ? DO_ACTION_MOVE_FORWARD : DO_ACTION_MOVE_BACKWARD;  // Q14: the action to queue, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
                    if (arActorC.pCurrentProcess)
                        arActorC.pCurrentProcess->QueueAnimationAction(eAction);
                }
            }

            bool bLastInHalf = LastDirection > 0.0f && !(LastDirection > 0.5f);  // Q14: whether the stored direction lies in the first half, kept for the bytes (with the next flag: 549 B with both, 568 B without both; the PDB lists no such local)
            bool bCurrInHalf = arfVal > 0.0f && !(arfVal > 0.5f);  // Q14: whether the new direction lies in the first half, kept for the bytes (with the previous flag: 549 B with both, 568 B without both; the PDB lists no such local)
            if (bLastInHalf != bCurrInHalf)
            {
                DEFAULT_OBJECT eAction = bCurrInHalf ? DO_ACTION_MOVE_RIGHT : DO_ACTION_MOVE_LEFT;  // Q14: the action to queue, kept for the bytes (549 B with it, 549 B without but the bytes still differ; the PDB lists no such local)
                if (arActorC.pCurrentProcess)
                    arActorC.pCurrentProcess->QueueAnimationAction(eAction);
            }
        }

        LastDirection = arfVal;
    }
    bLastFrozen = bfreezeDirection;
}
}   // namespace ns_ActorDirectionChannel_Actor_float_operator_call

// @f4 0x140f62f50
namespace ns_ActorDirectionChannel_Actor_float_Reset {
extern unsigned char FixedStrings_strDirection[];

class Object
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
    virtual void unknown088(int count, uint32_t* values);
    virtual void unknown090();
    virtual void unknown098(void* source, uint32_t* values);
};

struct Container
{
    uint8_t unknown000[0x48];
    Object object;
};

void ActorDirectionChannel_Actor_float_Reset(uint32_t* target, Container* container)
{
    container->object.unknown098(FixedStrings_strDirection, target);
    container->object.unknown088(2, target + 1);
}
}   // namespace ns_ActorDirectionChannel_Actor_float_Reset

// @f4 0x140f62fa0
namespace ns_ActorDirectionDegreesChannel_Actor_float_ctor {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* ActorDirectionDegreesChannel_Actor_float_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace ns_ActorDirectionDegreesChannel_Actor_float_ctor

// @f4 0x140f62fc0
namespace ns_ActorDirectionDegreesChannel_Actor_float_operator_call {
// src: PC_PDB_2019 RAD_TO_DEG
extern const float RAD_TO_DEG_ActorAnimationChannels;

class BSFixedString;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

// src: RTTI and modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    unsigned int refCount;
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and PC_PDB_2019 0x140d4d1e0
class IAnimationGraphManagerHolder {
public:
    bool GetGraphVariable(unsigned int index, bool& value) const
    {
        return GetGraphVariableImpl(index, value);
    }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    // The unused virtual slots are named by their position in the interface.
    virtual void UnknownGraphOperation02();
    virtual void UnknownGraphOperation03();
    virtual void UnknownGraphOperation04();
    virtual void UnknownGraphOperation05();
    virtual void UnknownGraphOperation06();
    virtual void UnknownGraphOperation07();
    virtual void UnknownGraphOperation08();
    virtual void UnknownGraphOperation09();
    virtual void UnknownGraphOperation10();
    virtual void UnknownGraphOperation11();
    virtual void UnknownGraphOperation12();
    virtual void UnknownGraphOperation13();
    virtual void UnknownGraphOperation14();
    virtual void UnknownGraphOperation15();
    virtual void UnknownGraphOperation16();
    virtual bool GetGraphVariableImpl(unsigned int index, bool& value) const;
};

// src: RTTI
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder {
};

// src: PC_PDB_2019 0x140db79c0 and 0x140db8860
class Actor : public TESObjectREFR {
public:
    bool GetFreezeGraphLocomotionChannel() const;
    float GetDirection();
};

// src: PC_PDB_2019 0x140f62fc0
template <class ActorType, class ValueType>
class ActorDirectionDegreesChannel {
protected:
    void operator()(const BSFixedString&, bool, const ActorType& actor, ValueType& direction);

private:
    float LastDirection;
    bool bLastFrozen;
};

// src: PC_PDB_2019 0x140f62fc0
template <class ActorType, class ValueType>
void ActorDirectionDegreesChannel<ActorType, ValueType>::operator()(
    const BSFixedString&, bool, const ActorType& actor, ValueType& direction)
{
    // src: reasoned name for the graph variable read by this channel
    const unsigned int freezeDirectionIndex = 2;
    bool frozen = false;
    actor.GetGraphVariable(freezeDirectionIndex, frozen);

    if ((!frozen && actor.GetFreezeGraphLocomotionChannel()) || (frozen && frozen == bLastFrozen)) {
        direction = LastDirection;
    } else {
        const float minDirection = -180.0f;
        const float maxDirection = 180.0f;
        const float fullTurn = 360.0f;
        direction = -(const_cast<ActorType&>(actor).GetDirection() * RAD_TO_DEG_ActorAnimationChannels);

        if (direction > maxDirection) {
            direction = fmodf(direction - minDirection, fullTurn) - maxDirection;
        } else if (!(direction >= minDirection)) {
            direction = fmodf(direction - minDirection, fullTurn) + maxDirection;
        }

        LastDirection = direction;
    }
    bLastFrozen = frozen;
}

template void ActorDirectionDegreesChannel<Actor, float>::operator()(
    const BSFixedString&, bool, const Actor&, float&);
}   // namespace ns_ActorDirectionDegreesChannel_Actor_float_operator_call

// @f4 0x140f630c0
namespace ns_ActorDirectionDegreesChannel_Actor_float_Reset {
extern unsigned char FixedStrings_strDirection[];

class Object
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
    virtual void unknown088(int count, uint32_t* values);
    virtual void unknown090();
    virtual void unknown098(void* source, uint32_t* values);
};

struct Container
{
    uint8_t unknown000[0x48];
    Object object;
};

void ActorDirectionDegreesChannel_Actor_float_Reset(uint32_t* target, Container* container)
{
    container->object.unknown098(FixedStrings_strDirection, target);
    container->object.unknown088(2, target + 1);
}
}   // namespace ns_ActorDirectionDegreesChannel_Actor_float_Reset

// @f4 0x140f63110
namespace ns_HandleWeaponSpeedChannel {
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct TESObjectWEAP;

struct BGSObjectInstanceT
{
    uint8_t pad0[8];
    void* object;
};

struct CountedObject
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct ParseContext
{
    void* unk00;
    CountedObject* object;
};

void Actor_GetCurrentWeapon(Actor const& actor, BGSObjectInstanceT* weapon, BGSEquipIndex equipIndex);
float CombatFormulas_CalcWeaponAnimationSpeed(Actor const& actor, BGSObjectInstanceT* weapon, BGSEquipIndex equipIndex);

// src: PC_PDB_2019 0x140f63110
void HandleWeaponSpeedChannel(BGSEquipIndex aEquipIndex, Actor const& arActorC, float& arfVal)
{
    BGSObjectInstanceT weapon;
    Actor_GetCurrentWeapon(arActorC, &weapon, aEquipIndex);
    float value = CombatFormulas_CalcWeaponAnimationSpeed(arActorC, &weapon, aEquipIndex);
    CountedObject* counted = (CountedObject *)(weapon.object);
    arfVal = value;
    if (counted != 0 && _InterlockedDecrement(&counted->refCount) == 0)
        counted->Release(1);
}
}   // namespace ns_HandleWeaponSpeedChannel

// @f4 0x140f63180
namespace ns_ActorWeaponSpeedChannel_Actor_float_operator_call {
class Actor;

struct Counted
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;                 // 0x08
};

struct WeaponInstance
{
    void* object;                           // 0x00
    Counted* extra;               // 0x08

    ~WeaponInstance() throw()
    {
        Counted* counted = extra;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0)
            counted->Delete(1);
    }
};

struct EquipIndex
{
    uint32_t index;
};

WeaponInstance* Actor_GetCurrentWeapon(const Actor* actor, WeaponInstance* result, EquipIndex slot) throw();
float CombatFormulas_CalcWeaponAnimationSpeed(const Actor* actor, const WeaponInstance* weapon, EquipIndex slot) throw();

class Channel
{
public:
    void ActorWeaponSpeedChannel_Actor_float_operator_call(const void* animationName, bool flag, const Actor& actor, float& speed);
};

void Channel::ActorWeaponSpeedChannel_Actor_float_operator_call(const void* animationName, bool flag, const Actor& actor, float& speed)
{
    EquipIndex slot = { 0 };
    WeaponInstance weapon;
    Actor_GetCurrentWeapon(&actor, &weapon, slot);
    speed = CombatFormulas_CalcWeaponAnimationSpeed(&actor, &weapon, slot);
}
}   // namespace ns_ActorWeaponSpeedChannel_Actor_float_operator_call

// @f4 0x140f63240
namespace ns_ActorWantBlockChannel_Actor_int_operator_call {
struct Arg3;
struct Arg4;

struct Arg3
{
	char pad00[0x134];
	unsigned int u134;
};

struct Arg4
{
	unsigned int u0;
};

Arg4* ActorWantBlockChannel_Actor_int_operator_call(void*, void*, void*, Arg3* apArg3, Arg4* apArg4)
{
	apArg4->u0 = (apArg3->u134 >> 4) & 1;
	return apArg4;
}
}   // namespace ns_ActorWantBlockChannel_Actor_int_operator_call

// @f4 0x140f63260
namespace ns_ActorTimeDeltaChannel_Actor_float_operator_call {
float VATS_GetUpdateMult(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;

uint64_t ActorTimeDeltaChannel_Actor_float_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value41 = BSTSingletonSDMBase_pinstanceS_VATS;
    const float value191 = appTimer_fDelta;
    const float callResult271 = VATS_GetUpdateMult(value41, arg4);
    *reinterpret_cast<float*>(arg5) = (callResult271 * value191);
    return arg5;
}
}   // namespace ns_ActorTimeDeltaChannel_Actor_float_operator_call

// @f4 0x140f632a0
namespace ns_ActorWardHealthChannel_Actor_float_operator_call {
extern "C" {
float Actor_GetMaxWardPower(void* subject);
void* BSTSingletonImplicit_ActorValue_QInstance();
}

// Global service block; its context is passed to the subject's helper.
struct GlobalsBlock {
    unsigned char prefix[0x270];
    void* context;
};

// Polymorphic helper embedded in the subject.  Its scaling member produces the
// value that is divided by the subject's factor.
struct SubjectHelper {
    virtual void prepare() {}
    virtual float scale(void* context) { return 0.0f; }
};

struct Subject {
    unsigned char prefix[0x58];
    SubjectHelper helper;
};

void ActorWardHealthChannel_Actor_float_operator_call(int category, int kind, int flags, Subject* subject, float* result)
{
    float factor = Actor_GetMaxWardPower(subject);
    float output = 0.0f;
    if (factor > 0.0f) {
        GlobalsBlock* globals = static_cast<GlobalsBlock*>(BSTSingletonImplicit_ActorValue_QInstance());
        float value = subject->helper.scale(globals->context);
        output = value / factor;
    }
    *result = output;
}
}   // namespace ns_ActorWardHealthChannel_Actor_float_operator_call

// @f4 0x140f63310
namespace ns_ActorCopyGraphVariableChannel_Actor_float_operator_call {
// The interface at 0x48 of the target (virtual 0x98).
class ActorCopyGraphVariableChannel_Actor_float_operator_call_Interface
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12();
    virtual void* Handle(void* a, void* b); // 0x98
};

struct ActorCopyGraphVariableChannel_Actor_float_operator_call_Target
{
    uint8_t                 unk00[0x48];
    ActorCopyGraphVariableChannel_Actor_float_operator_call_Interface handler; // 0x48
};

// Reasoned: a forwarding callback (the first and third arguments are not used).
void* ActorCopyGraphVariableChannel_Actor_float_operator_call(void*, void* a, void*, ActorCopyGraphVariableChannel_Actor_float_operator_call_Target* target, void* b)
{
    return target->handler.Handle(a, b);
}
}   // namespace ns_ActorCopyGraphVariableChannel_Actor_float_operator_call

// @f4 0x140f63330
namespace ns_ActorCopyGraphVariableChannel_Actor_int_operator_call {
struct Slot48
{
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
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0(void*, void*);
};

struct Object
{
    uint8_t unknown000[0x48];
    Slot48 unknown048;
};

void ActorCopyGraphVariableChannel_Actor_int_operator_call(void* first, void* second, void* third, Object* object, void* fourth)
{
    object->unknown048.unknown0a0(second, fourth);
}
}   // namespace ns_ActorCopyGraphVariableChannel_Actor_int_operator_call

// @f4 0x140f63350
namespace ns_ActorCCSuportChannel_Actor_bool_operator_call {
uint64_t Actor_GetCharController(uint64_t);

uint64_t ActorCCSuportChannel_Actor_bool_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = Actor_GetCharController(arg4);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x300);
        *reinterpret_cast<uint8_t*>(arg5) = (static_cast<uint8_t>((value2 >> 8)) & 1);
        return arg5;
    }
    *reinterpret_cast<uint8_t*>(arg5) = 0;
    return arg5;
}
}   // namespace ns_ActorCCSuportChannel_Actor_bool_operator_call

// @f4 0x140f63390
namespace ns_ActorCCOnStairsChannel_Actor_bool_operator_call {
uint64_t Actor_GetCharController(uint64_t);

uint64_t ActorCCOnStairsChannel_Actor_bool_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = Actor_GetCharController(arg4);
    if (!(callResult1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x303);
        *reinterpret_cast<uint8_t*>(arg5) = (static_cast<uint8_t>(static_cast<uint32_t>(value2)) & 1);
        return arg5;
    }
    *reinterpret_cast<uint8_t*>(arg5) = 0;
    return arg5;
}
}   // namespace ns_ActorCCOnStairsChannel_Actor_bool_operator_call

// @f4 0x140f633d0
namespace ns_ActorCCNormDotUpChannel_Actor_float_operator_call {
extern __declspec(align(16)) float bhkCharacterController_UpVecSC[4];
extern float real_3f800000;

void* Actor_GetCharController(void* object);

struct Transform
{
    uint8_t unk000[0x280];
    __declspec(align(16)) float components[4];
};

void ActorCCNormDotUpChannel_Actor_float_operator_call(void* unused1, void* unused2, void* unused3, void* object, float* result)
{
    Transform* transform = (Transform*)Actor_GetCharController(object);
    if (transform)
    {
        __m128 scaled = _mm_mul_ps(*(__m128*)transform->components, *(__m128*)bhkCharacterController_UpVecSC);
        __m128 sumYX = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55), _mm_shuffle_ps(scaled, scaled, 0));
        __m128 total = _mm_add_ps(sumYX, _mm_shuffle_ps(scaled, scaled, 0xaa));
        _mm_store_ss(result, total);
    }
    else
    {
        *result = real_3f800000;
    }
}
}   // namespace ns_ActorCCNormDotUpChannel_Actor_float_operator_call

// @f4 0x140f63620
namespace ns_ActorMovementDeltaSmoothedChannel_Actor_float_operator_call {
extern const float real_3f800000;

float RotationSpeedQuadraticSmoother(float current, float target, float* p0, float* p1, float a, float b, float c) throw();

struct Obj
{
    virtual void v0();
    virtual float Compute(void* arg);
    float value;        // 0x08
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;

    void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* unused1, void* unused2, void* arg, float* out);
};

void Obj::ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* unused1, void* unused2, void* arg, float* out)
{
    float target = Compute(arg);
    float result = RotationSpeedQuadraticSmoother(value, target, &f0c, &f10, f14, f18, f1c);
    *out = result;
    float a = result < 0.0f ? -result : result;
    if (!(a >= real_3f800000))
        *out = 0.0f;
    value = *out;
}
}   // namespace ns_ActorMovementDeltaSmoothedChannel_Actor_float_operator_call

// @f4 0x140f636a0
namespace ns_ActorMovementDeltaSmoothedChannel_Actor_float_Reset {
struct Object
{
    virtual void unknown000();
    virtual float unknown008();
    float value008;
    uint32_t unknown00c;
    uint32_t unknown010;
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Object* object)
{
    float value = object->unknown008();
    object->unknown00c = 0;
    object->unknown010 = 0;
    object->value008 = value;
}
}   // namespace ns_ActorMovementDeltaSmoothedChannel_Actor_float_Reset

// @f4 0x140f636d0
namespace ns_ActorSpeedSmoothedChannel_Actor_float_ctor {
extern unsigned char ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];
extern unsigned char ActorSpeedSmoothedChannel_Actor_float_vftable[];
extern float fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
extern float fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
extern float fRotationSpeedBlendOutTimeSC_uValue_str;

uint64_t ActorSpeedSmoothedChannel_Actor_float_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorMovementDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = fRotationSpeedBlendOutTimeSC_uValue_str;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorSpeedSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace ns_ActorSpeedSmoothedChannel_Actor_float_ctor

// @f4 0x140f63730
namespace ns_ActorSpeedSmoothedChannel_Actor_float_dtor {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = ActorMovementDeltaSmoothedChannel_Actor_float_vftable;
}
}   // namespace ns_ActorSpeedSmoothedChannel_Actor_float_dtor

// @f4 0x140f63750
namespace ns_ActorSpeedSmoothedChannel_Actor_float_Reset {
float TESObjectREFR_GetScale(uint64_t);

float ActorSpeedSmoothedChannel_Actor_float_Reset(uint64_t arg1, uint64_t arg2)
{
    const float callResult121 = TESObjectREFR_GetScale(arg2);
    const float value171 = 1.1920929e-07f;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult121;
    if (!(callResult121 >= value171)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    }
    return callResult121;
}
}   // namespace ns_ActorSpeedSmoothedChannel_Actor_float_Reset

// @f4 0x140f63790
namespace ns_ActorSpeedSmoothedChannel_Actor_float_GetCurrentMovementDelta {
struct ScaledResultOwner {
    uint8_t unk00[0x20];
    float scale;   // 20
};

class ScaledResultSource;
float Actor_GetDesiredSpeed(ScaledResultSource* source);   // the value scaled

// src: the function's name is not known. Returns Actor_GetDesiredSpeed(second argument) times the owner's +0x20 scale.
float ActorSpeedSmoothedChannel_Actor_float_GetCurrentMovementDelta(ScaledResultOwner* owner, ScaledResultSource* source)
{
    return Actor_GetDesiredSpeed(source) * owner->scale;
}
}   // namespace ns_ActorSpeedSmoothedChannel_Actor_float_GetCurrentMovementDelta

// @f4 0x140f637c0
namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_ctor {
// Smoothing parameters (the float values of three game settings).
extern float fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
extern float fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
extern float fPlayerFirstSpeedBlendOutTimeSC_uValue_str;

// vtable of PlayerFirstSpeedSmoothedChannel<Actor, float>
extern const void* PlayerFirstSpeedSmoothedChannel_Actor_float_vftable[];

// src: RTTI (??_7?$PlayerFirstSpeedSmoothedChannel@VActor@@M@@6B@ stored by this constructor)
struct PlayerFirstSpeedSmoothedChannel
{
    const void* const* vtable;  // 00
    uint64_t current;           // 08
    float value;                // 10
    float smoothRate;           // 14
    float minDelta;             // 18
    float maxDelta;             // 1C
    float scale;                // 20

    void InitSmoothing(float rate, float minimum, float maximum)
    {
        current = 0;
        value = 0.0f;
        smoothRate = rate;
        minDelta = minimum;
        maxDelta = maximum;
        scale = 1.0f;
    }

    PlayerFirstSpeedSmoothedChannel* PlayerFirstSpeedSmoothedChannel_Actor_float_ctor();
};

// Constructor: clears the running state and loads the smoothing parameters.
PlayerFirstSpeedSmoothedChannel* PlayerFirstSpeedSmoothedChannel::PlayerFirstSpeedSmoothedChannel_Actor_float_ctor()
{
    InitSmoothing(fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC_uValue_str, fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC_uValue_str, fPlayerFirstSpeedBlendOutTimeSC_uValue_str);
    vtable = PlayerFirstSpeedSmoothedChannel_Actor_float_vftable;
    return this;
}
}   // namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_ctor

// @f4 0x140f63810
namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_dtor {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = ActorMovementDeltaSmoothedChannel_Actor_float_vftable;
}
}   // namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_dtor

// @f4 0x140f63830
namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_Reset {
float TESObjectREFR_GetScale(uint64_t);

float PlayerFirstSpeedSmoothedChannel_Actor_float_Reset(uint64_t arg1, uint64_t arg2)
{
    const float callResult121 = TESObjectREFR_GetScale(arg2);
    const float value171 = 1.1920929e-07f;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult121;
    if (!(callResult121 >= value171)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    }
    return callResult121;
}
}   // namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_Reset

// @f4 0x140f63870
namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_GetCurrentMovementDelta {
struct ScaledResultOwner {
    uint8_t unk00[0x20];
    float scale;   // 20
};

class ScaledResultSource;
float Actor_GetDesiredSpeed(ScaledResultSource* source);   // the value scaled

// src: the function's name is not known. Returns Actor_GetDesiredSpeed(second argument) times the owner's +0x20 scale.
float PlayerFirstSpeedSmoothedChannel_Actor_float_GetCurrentMovementDelta(ScaledResultOwner* owner, ScaledResultSource* source)
{
    return Actor_GetDesiredSpeed(source) * owner->scale;
}
}   // namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_GetCurrentMovementDelta

// @f4 0x140f638a0
namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_ctor {
extern unsigned char ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];
extern unsigned char ActorTurnDeltaSmoothedChannel_Actor_float_vftable[];
extern float fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
extern float fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
extern float fRotationSpeedBlendOutTimeSC_uValue_str;

uint64_t ActorTurnDeltaSmoothedChannel_Actor_float_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorMovementDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = fRotationSpeedBlendOutTimeSC_uValue_str;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorTurnDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_ctor

// @f4 0x140f638f0
namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_dtor {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = ActorMovementDeltaSmoothedChannel_Actor_float_vftable;
}
}   // namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_dtor

// @f4 0x140f63910
namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_GetCurrentMovementDelta {
struct Result
{
    uint8_t unknown000[0x8];
    float value;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(Result* result);
};

struct Outer
{
    uint8_t unknown000[0x128];
    SubObject subObject;
};

extern float RAD_TO_DEG_ActorAnimationChannels;

float ActorTurnDeltaSmoothedChannel_Actor_float_GetCurrentMovementDelta(void* context, Outer* object)
{
    Result result;
    Result* resultPointer = &result;
    object->subObject.unknown040(resultPointer);
    return -(RAD_TO_DEG_ActorAnimationChannels * result.value);
}
}   // namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_GetCurrentMovementDelta

// @f4 0x140f63950
namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_ctor {
extern unsigned char ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];
extern unsigned char PlayerPitchDeltaSmoothedChannel_Actor_float_vftable[];
extern float fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
extern float fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
extern float fRotationSpeedBlendOutTimeSC_uValue_str;

uint64_t PlayerPitchDeltaSmoothedChannel_Actor_float_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorMovementDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = fRotationSpeedBlendOutTimeSC_uValue_str;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(PlayerPitchDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_ctor

// @f4 0x140f639a0
namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_dtor {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = ActorMovementDeltaSmoothedChannel_Actor_float_vftable;
}
}   // namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_dtor

// @f4 0x140f639c0
namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_GetCurrentMovementDelta {
extern float RAD_TO_DEG_ActorAnimationChannels;  // the scale

float Actor_GetPitchSpeed(void* object);  // the measured value

// src: reasoned name (the first parameter is the unused owner). Returns the object's value scaled by RAD_TO_DEG_ActorAnimationChannels.
float PlayerPitchDeltaSmoothedChannel_Actor_float_GetCurrentMovementDelta(void* owner, void* object)
{
    return Actor_GetPitchSpeed(object) * RAD_TO_DEG_ActorAnimationChannels;
}
}   // namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_GetCurrentMovementDelta

// @f4 0x140f639e0
namespace ns_PlayerDirectionSmoothedChannel_Actor_float_ctor {
struct Integer {
    int value;
};

Integer* PlayerDirectionSmoothedChannel_Actor_float_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_PlayerDirectionSmoothedChannel_Actor_float_ctor

// @f4 0x140f63b70
namespace ns_PlayerDirectionSmoothedChannel_Actor_float_Reset {
struct Object;

struct Object
{
	float f0;
};

unsigned __int64 Actor_GetDirection(unsigned __int64);

void PlayerDirectionSmoothedChannel_Actor_float_Reset(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Actor_GetDirection(auiArg1);
	unsigned __int64 v0 = r0;
	float v1 = apThis->f0 / 6.2831855f;
	apThis->f0 = v1;
}
}   // namespace ns_PlayerDirectionSmoothedChannel_Actor_float_Reset

// @f4 0x140f63ba0
namespace ns_PlayerControllerXSumChannel_Actor_float_ctor {
struct Integer {
    int value;
};

Integer* PlayerControllerXSumChannel_Actor_float_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_PlayerControllerXSumChannel_Actor_float_ctor

// @f4 0x140f63c80
namespace ns_PlayerControllerXSumChannel_Actor_float_Reset {
struct Obj {
    int m_value;
};

void PlayerControllerXSumChannel_Actor_float_Reset(Obj* self) { self->m_value = 0; }
}   // namespace ns_PlayerControllerXSumChannel_Actor_float_Reset

// @f4 0x140f63c90
namespace ns_PlayerControllerYSumChannel_Actor_float_ctor {
struct Integer {
    int value;
};

Integer* PlayerControllerYSumChannel_Actor_float_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_PlayerControllerYSumChannel_Actor_float_ctor

// @f4 0x140f63d80
namespace ns_PlayerControllerYSumChannel_Actor_float_Reset {
struct Obj {
    int m_value;
};

void PlayerControllerYSumChannel_Actor_float_Reset(Obj* self) { self->m_value = 0; }
}   // namespace ns_PlayerControllerYSumChannel_Actor_float_Reset

// @f4 0x140f63d90
namespace ns_PlayerControllerYSmoothedChannel_Actor_float_ctor {
extern unsigned char ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];
extern unsigned char PlayerControllerYSmoothedChannel_Actor_float_vftable[];
extern float fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
extern float fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
extern float fRotationSpeedBlendOutTimeSC_uValue_str;

uint64_t PlayerControllerYSmoothedChannel_Actor_float_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorMovementDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = fRotationSpeedBlendOutTimeSC_uValue_str;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(PlayerControllerYSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace ns_PlayerControllerYSmoothedChannel_Actor_float_ctor

// @f4 0x140f63de0
namespace ns_PlayerControllerYSmoothedChannel_Actor_float_dtor {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = ActorMovementDeltaSmoothedChannel_Actor_float_vftable;
}
}   // namespace ns_PlayerControllerYSmoothedChannel_Actor_float_dtor

// @f4 0x140f63e00
namespace ns_PlayerControllerYSmoothedChannel_Actor_float_GetCurrentMovementDelta {
// src: PC_PDB_2019 (IAnimationGraphManagerHolder: the bool graph variable getter is slot 17)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;   // slot 17 (+0x88)
};

// src: PC_PDB_2019 (TESObjectREFR: the bases before its IAnimationGraphManagerHolder, 0x48 bytes)
class TESObjectREFRHead
{
public:
    virtual ~TESObjectREFRHead();

    char cData08[0x48 - 8];
};

// src: PC_PDB_2019 (Actor: its IAnimationGraphManagerHolder at 0x48)
class Actor : public TESObjectREFRHead, public IAnimationGraphManagerHolder
{
};

// The absolute value of a float.
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// src: PC_PDB_2019 (PlayerControls: this frame's look input, its vertical part at 0x50)
class PlayerControls
{
public:
    char cData00[0x50];
    float fLookInputY;   // 0x50
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;   // PlayerControls::GetSingleton()
extern const float real_c3340000;   // -180: the most the player looks down

// src: PC_PDB_2019 (ActorMovementDeltaSmoothedChannel<T, V>: the smoothed value at 0x08)
template <class T, class V>
class ActorMovementDeltaSmoothedChannel
{
public:
    virtual ~ActorMovementDeltaSmoothedChannel();

private:
    virtual V GetCurrentMovementDelta(const T& arActorC) = 0;

protected:
    V kValue;            // 0x08
    V kTarget;           // 0x0c
    unsigned int uiPad10;
};

// src: PC_PDB_2019 (PlayerControllerYSmoothedChannel<T, V>: the player's vertical look, in degrees)
template <class T, class V>
class PlayerControllerYSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, V>
{
private:
    virtual V GetCurrentMovementDelta(const T& arActorC);

    float fSmoothing[3];   // 0x14
};

// The vertical look the player asks for this frame (in degrees, added to the current value and kept within half a
// turn either way), while the actor's graph allows it; otherwise none.
// src: PC_PDB_2019 0x140f63e00
template <class T, class V>
V PlayerControllerYSmoothedChannel<T, V>::GetCurrentMovementDelta(const T& arActorC)
{
    float fResult = 0.0f;
    bool abacceptInput = false;
    arActorC.GetGraphVariableImpl(15, abacceptInput);
    if (abacceptInput)
    {
        const float fDelta = BSTSingletonSDMBase_pinstanceS_PlayerControls->fLookInputY * 180.0f;
        if (NiAbs(fDelta) > 1.0f)
        {
            fResult = fDelta + this->kValue;
            if (fResult > 180.0f)
                fResult = 180.0f;
            else if (!(fResult >= real_c3340000))
                fResult = real_c3340000;
        }
    }
    return fResult;
}

template class PlayerControllerYSmoothedChannel<Actor, float>;
}   // namespace ns_PlayerControllerYSmoothedChannel_Actor_float_GetCurrentMovementDelta

// @f4 0x140f63e90
namespace ns_PlayerControllerXSmoothedChannel_Actor_float_ctor {
extern unsigned char ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];
extern unsigned char PlayerControllerXSmoothedChannel_Actor_float_vftable[];
extern float fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
extern float fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
extern float fRotationSpeedBlendOutTimeSC_uValue_str;

uint64_t PlayerControllerXSmoothedChannel_Actor_float_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ActorMovementDeltaSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = fRotationSpeedDeltaSmoothedMaxSpeedSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = fRotationSpeedDeltaSmoothedMaxAccelerationSC_uValue_str;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = fRotationSpeedBlendOutTimeSC_uValue_str;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(PlayerControllerXSmoothedChannel_Actor_float_vftable);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace ns_PlayerControllerXSmoothedChannel_Actor_float_ctor

// @f4 0x140f63ee0
namespace ns_PlayerControllerXSmoothedChannel_Actor_float_dtor {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const ActorMovementDeltaSmoothedChannel_Actor_float_vftable[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = ActorMovementDeltaSmoothedChannel_Actor_float_vftable;
}
}   // namespace ns_PlayerControllerXSmoothedChannel_Actor_float_dtor

// @f4 0x140f63f90
namespace ns_PlayerControllerXRawChannel_Actor_float_operator_call {
struct Type;
struct Arg4;

struct Type
{
	char pad00[0x54];
	float f54;
};

struct Arg4
{
	float f0;
};

extern Type* BSTSingletonSDMBase_pinstanceS_PlayerControls;

Arg4* PlayerControllerXRawChannel_Actor_float_operator_call(void*, void*, void*, void*, Arg4* apArg4)
{
	float v0 = BSTSingletonSDMBase_pinstanceS_PlayerControls->f54 * 100.0f;
	apArg4->f0 = v0;
	return apArg4;
}
}   // namespace ns_PlayerControllerXRawChannel_Actor_float_operator_call

// @f4 0x140f63fc0
namespace ns_PlayerControllerYRawChannel_Actor_float_operator_call {
class Actor;
class BSFixedString;

struct NiPoint2
{
    float x;
    float y;
};

class PlayerControlsData
{
public:
    NiPoint2 moveInputVec;            // 00
    NiPoint2 lookInputVec;            // 08
    NiPoint2 lookInputVecNormalized;  // 10
};

class PlayerControls
{
public:
    uint8_t inputAndEventSinkBases[0x44];  // 00: BSInputEventReceiver, the event sinks, IMovementPlayerControls
    PlayerControlsData data;               // 44
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;  // PlayerControls singleton

// src: RTTI ".?AV?$PlayerControllerYRawChannel@VActor@@M@@"; operator() is the channel's value functor
template <class TOwner, class TValue>
class PlayerControllerYRawChannel
{
public:
    void operator()(BSFixedString& channelName, bool initial, TOwner& owner, TValue& value)
    {
        value = BSTSingletonSDMBase_pinstanceS_PlayerControls->data.lookInputVecNormalized.y * 100.0f;
    }
};

template class PlayerControllerYRawChannel<Actor, float>;
}   // namespace ns_PlayerControllerYRawChannel_Actor_float_operator_call

// @f4 0x140f63ff0
namespace ns_ActorAnimationChannels_lambda_d2ad92b6_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ActorAnimationChannels_lambda_d2ad92b6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_ActorAnimationChannels_lambda_d2ad92b6_ctor

// @f4 0x140f64000
namespace ns_ActorAnimationChannels_lambda_d2ad92b6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorAnimationChannels_lambda_d2ad92b6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorAnimationChannels_lambda_d2ad92b6_operator_call

// @f4 0x140f64080
namespace ns_ActorAnimationChannels_lambda_73380843_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorAnimationChannels_lambda_73380843_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorAnimationChannels_lambda_73380843_operator_call

// @f4 0x140f64110
namespace ns_ActorAnimationChannels_lambda_d682d955_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorAnimationChannels_lambda_d682d955_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_d682d955_operator_call

// @f4 0x140f64160
namespace ns_ActorAnimationChannels_lambda_d682d955_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorAnimationChannels_lambda_d682d955_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_d682d955_helper_func_cdecl

// @f4 0x140f641e0
namespace ns_ActorAnimationChannels_lambda_9cc2ae15_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorAnimationChannels_lambda_9cc2ae15_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_9cc2ae15_operator_call

// @f4 0x140f64200
namespace ns_ActorAnimationChannels_lambda_9cc2ae15_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorAnimationChannels_lambda_9cc2ae15_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_ActorAnimationChannels_lambda_9cc2ae15_helper_func_cdecl

// @f4 0x140f64270
namespace ns_ActorAnimationChannels_lambda_779f9797_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t ActorAnimationChannels_lambda_779f9797_operator_call(const FormTypeFilter* filter, TESForm* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_ActorAnimationChannels_lambda_779f9797_operator_call

// @f4 0x140f642b0
namespace ns_ActorAnimationChannels_lambda_302b879f_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorAnimationChannels_lambda_302b879f_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ActorAnimationChannels_lambda_302b879f_operator_call

// @f4 0x140f642f0
namespace ns_ActorAnimationChannels_lambda_4b2399ff_operator_call {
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

uint32_t ActorAnimationChannels_lambda_4b2399ff_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_ActorAnimationChannels_lambda_4b2399ff_operator_call

// @f4 0x140f64320
namespace ns_BSTObjectArena_ctor_AnimationSpeedInformationTypes {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_AnimationSpeedInformationTypes(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_AnimationSpeedInformationTypes

// @f4 0x140f64490
namespace ns_ActorMovementDeltaSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorMovementDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorMovementDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorMovementDeltaSmoothedChannel<Actor, float>::~ActorMovementDeltaSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorMovementDeltaSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x140f644e0
namespace ns_ActorSpeedSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class ActorSpeedSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$ActorSpeedSmoothedChannel@VActor@@M@@)
template <>
class ActorSpeedSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorSpeedSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorSpeedSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorSpeedSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorSpeedSmoothedChannel<Actor, float>::~ActorSpeedSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorSpeedSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x140f64530
namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class ActorTurnDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$ActorTurnDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorTurnDeltaSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorTurnDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorTurnDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTurnDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorTurnDeltaSmoothedChannel<Actor, float>::~ActorTurnDeltaSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorTurnDeltaSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x140f64580
namespace ns_PlayerControllerXSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerControllerXSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerControllerXSmoothedChannel@VActor@@M@@)
template <>
class PlayerControllerXSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerControllerXSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerControllerXSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerControllerXSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerControllerXSmoothedChannel<Actor, float>::~PlayerControllerXSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerControllerXSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x140f645d0
namespace ns_PlayerControllerYSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerControllerYSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerControllerYSmoothedChannel@VActor@@M@@)
template <>
class PlayerControllerYSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerControllerYSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerControllerYSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerControllerYSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerControllerYSmoothedChannel<Actor, float>::~PlayerControllerYSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerControllerYSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x140f64620
namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerFirstSpeedSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerFirstSpeedSmoothedChannel@VActor@@M@@)
template <>
class PlayerFirstSpeedSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerFirstSpeedSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerFirstSpeedSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFirstSpeedSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerFirstSpeedSmoothedChannel<Actor, float>::~PlayerFirstSpeedSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerFirstSpeedSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x140f64670
namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerPitchDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerPitchDeltaSmoothedChannel@VActor@@M@@)
template <>
class PlayerPitchDeltaSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerPitchDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerPitchDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerPitchDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerPitchDeltaSmoothedChannel<Actor, float>::~PlayerPitchDeltaSmoothedChannel();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerPitchDeltaSmoothedChannel_Actor_float_scalar_deleting_dtor

// @f4 0x142ab2a90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels

// @f4 0x142ab2ac0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorAnimationChannels {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorAnimationChannels()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorAnimationChannels

// @f4 0x142ab2ad0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels

// @f4 0x142ab2ae0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels

// @f4 0x142ab2af0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels

// @f4 0x142ab2b00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels

// @f4 0x142ab2b10
namespace ns_init_DEG_15_ActorAnimationChannels {
extern float DEG_1_ActorAnimationChannels;
extern float DEG_15_ActorAnimationChannels;

// Derives one global setting from another at startup.
void init_DEG_15_ActorAnimationChannels()
{
    DEG_15_ActorAnimationChannels = DEG_1_ActorAnimationChannels * 15.0f;
}
}   // namespace ns_init_DEG_15_ActorAnimationChannels

// @f4 0x142ab2b30
namespace ns_init_DEG_1_ActorAnimationChannels {
extern float DEG_TO_RAD_ActorAnimationChannels;
extern float DEG_1_ActorAnimationChannels;

void init_DEG_1_ActorAnimationChannels()
{
    DEG_1_ActorAnimationChannels = DEG_TO_RAD_ActorAnimationChannels;
}
}   // namespace ns_init_DEG_1_ActorAnimationChannels

// @f4 0x142ab2b50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorAnimationChannels {
extern unsigned char EmptyIdentifierSC_ActorAnimationChannels[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorAnimationChannels()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorAnimationChannels, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorAnimationChannels

// @f4 0x142ab2b60
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorAnimationChannels {
extern float fHk2BSScaleSC_ActorAnimationChannels;
extern float fBS2HkScaleSC_ActorAnimationChannels;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ActorAnimationChannels()
{
    fBS2HkScaleSC_ActorAnimationChannels = 1.0f / fHk2BSScaleSC_ActorAnimationChannels;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorAnimationChannels

// @f4 0x142ab2fe0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorAnimationChannels {
extern float DEG_15_ActorAnimationChannels;
extern float fMaxAngleToConsiderForwardC_ActorAnimationChannels;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorAnimationChannels()
{
    fMaxAngleToConsiderForwardC_ActorAnimationChannels = DEG_15_ActorAnimationChannels;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorAnimationChannels

// @f4 0x142ab3000
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorAnimationChannels {
extern float DEG_15_ActorAnimationChannels;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorAnimationChannels;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorAnimationChannels()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorAnimationChannels = DEG_15_ActorAnimationChannels;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorAnimationChannels

// @f4 0x142ab3090
namespace ns_init_fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC;
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation"
void InitINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation()
{
    INISettingCollection::Register(&fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC, 10.0f);
    atexit_atonexit(DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation);
}
}   // namespace ns_init_fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC

// @f4 0x142ab31e0
namespace ns_init_fRotationSpeedDeltaSmoothedMaxAccelerationSC {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRotationSpeedDeltaSmoothedMaxAccelerationSC;
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRotationSpeedDeltaSmoothedMaxAcceleration:Animation"
void InitINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation()
{
    INISettingCollection::Register(&fRotationSpeedDeltaSmoothedMaxAccelerationSC, 5.0f);
    atexit_atonexit(DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation);
}
}   // namespace ns_init_fRotationSpeedDeltaSmoothedMaxAccelerationSC

// @f4 0x142ab32c0
namespace ns_init_Movement_Constants_fSmallAngleS_ActorAnimationChannels {
extern float DEG_1_ActorAnimationChannels;
extern float fSmallAngleS_ActorAnimationChannels;

void init_Movement_Constants_fSmallAngleS_ActorAnimationChannels()
{
    fSmallAngleS_ActorAnimationChannels = DEG_1_ActorAnimationChannels;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorAnimationChannels

// @f4 0x142ab32e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorAnimationChannels {
extern float DEG_1_ActorAnimationChannels;
extern float fSmallAngleSpeedS_ActorAnimationChannels;

void init_Movement_Constants_fSmallAngleSpeedS_ActorAnimationChannels()
{
    fSmallAngleSpeedS_ActorAnimationChannels = DEG_1_ActorAnimationChannels;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorAnimationChannels

// @f4 0x142ab3300
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorAnimationChannels {
extern float fBS2HkScaleSC_ActorAnimationChannels;
extern float vBS2HkScaleSC_ActorAnimationChannels;
extern float vBS2HkScaleSC_m128_f32_1_ActorAnimationChannels;
extern float vBS2HkScaleSC_m128_f32_2_ActorAnimationChannels;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ActorAnimationChannels()
{
    vBS2HkScaleSC_ActorAnimationChannels = fBS2HkScaleSC_ActorAnimationChannels;
    vBS2HkScaleSC_m128_f32_1_ActorAnimationChannels = fBS2HkScaleSC_ActorAnimationChannels;
    vBS2HkScaleSC_m128_f32_2_ActorAnimationChannels = fBS2HkScaleSC_ActorAnimationChannels;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorAnimationChannels

// @f4 0x142ab3330
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorAnimationChannels {
extern float fHk2BSScaleSC_ActorAnimationChannels;
extern float vHk2BSScaleSC_ActorAnimationChannels;
extern float vHk2BSScaleSC_m128_f32_1_ActorAnimationChannels;
extern float vHk2BSScaleSC_m128_f32_2_ActorAnimationChannels;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ActorAnimationChannels()
{
    vHk2BSScaleSC_ActorAnimationChannels = fHk2BSScaleSC_ActorAnimationChannels;
    vHk2BSScaleSC_m128_f32_1_ActorAnimationChannels = fHk2BSScaleSC_ActorAnimationChannels;
    vHk2BSScaleSC_m128_f32_2_ActorAnimationChannels = fHk2BSScaleSC_ActorAnimationChannels;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorAnimationChannels

// @f4 0x142be6e40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();

    long countAndFlags;
};

struct HandleSlot
{
    HandleObject* object;
    uint32_t generation;

    void Release()
    {
        HandleObject* reference = object;
        if (reference && (_InterlockedDecrement(&reference->countAndFlags) & 0x3ff) == 0)
        {
            reference->DeleteThis();
        }
    }
};

const int32_t handleSlotCount = 1 << 21;
extern HandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels()
{
    int32_t index = handleSlotCount - 1;
    HandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleSlotCount;
    for (; index >= 0; --index)
    {
        --slot;
        slot->Release();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorAnimationChannels

// @f4 0x142be6ea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorAnimationChannels

// @f4 0x142be6eb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorAnimationChannels

// @f4 0x142be6ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorAnimationChannels

// @f4 0x142be6ed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorAnimationChannels

// @f4 0x142be6ee0
namespace ns_atexit_fControllerIronSightMultSC {
struct INISetting
{
    const void* vtable;
};

struct INISettingCollection
{
    virtual void Destroy();
    virtual void Register(INISetting* setting);
    virtual void Unregister(INISetting* setting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern INISetting fControllerIronSightMultSC;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(INISetting* setting);

void atexit_fControllerIronSightMultSC()
{
    fControllerIronSightMultSC.vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Unregister(&fControllerIronSightMultSC);
    Setting_dtor(&fControllerIronSightMultSC);
}
}   // namespace ns_atexit_fControllerIronSightMultSC

// @f4 0x142be6f20
namespace ns_atexit_fControllerXMaxSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fControllerXMaxSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerXMax:Animation" (the key of the setting at fControllerXMaxSC)
void DestroyINISetting_fControllerXMax_Animation()
{
	fControllerXMaxSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fControllerXMaxSC));
	Setting_dtor(&fControllerXMaxSC);
}
}   // namespace ns_atexit_fControllerXMaxSC

// @f4 0x142be6f60
namespace ns_atexit_fControllerXOffsetSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fControllerXOffsetSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerXOffset:Animation" (the key of the setting at fControllerXOffsetSC)
void DestroyINISetting_fControllerXOffset_Animation()
{
	fControllerXOffsetSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fControllerXOffsetSC));
	Setting_dtor(&fControllerXOffsetSC);
}
}   // namespace ns_atexit_fControllerXOffsetSC

// @f4 0x142be6fa0
namespace ns_atexit_fControllerXSpeedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fControllerXSpeedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerXSpeed:Animation" (the key of the setting at fControllerXSpeedSC)
void DestroyINISetting_fControllerXSpeed_Animation()
{
	fControllerXSpeedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fControllerXSpeedSC));
	Setting_dtor(&fControllerXSpeedSC);
}
}   // namespace ns_atexit_fControllerXSpeedSC

// @f4 0x142be6fe0
namespace ns_atexit_fControllerYMaxSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fControllerYMaxSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerYMax:Animation" (the key of the setting at fControllerYMaxSC)
void DestroyINISetting_fControllerYMax_Animation()
{
	fControllerYMaxSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fControllerYMaxSC));
	Setting_dtor(&fControllerYMaxSC);
}
}   // namespace ns_atexit_fControllerYMaxSC

// @f4 0x142be7020
namespace ns_atexit_fControllerYOffsetSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fControllerYOffsetSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerYOffset:Animation" (the key of the setting at fControllerYOffsetSC)
void DestroyINISetting_fControllerYOffset_Animation()
{
	fControllerYOffsetSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fControllerYOffsetSC));
	Setting_dtor(&fControllerYOffsetSC);
}
}   // namespace ns_atexit_fControllerYOffsetSC

// @f4 0x142be7060
namespace ns_atexit_fControllerYSpeedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fControllerYSpeedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fControllerYSpeed:Animation" (the key of the setting at fControllerYSpeedSC)
void DestroyINISetting_fControllerYSpeed_Animation()
{
	fControllerYSpeedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fControllerYSpeedSC));
	Setting_dtor(&fControllerYSpeedSC);
}
}   // namespace ns_atexit_fControllerYSpeedSC

// @f4 0x142be70a0
namespace ns_atexit_fDirectionDeadZoneS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDirectionDeadZoneS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDirectionDeadZone" (the key of the setting at fDirectionDeadZoneS)
void DestroyINISetting_fDirectionDeadZone()
{
	fDirectionDeadZoneS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDirectionDeadZoneS));
	Setting_dtor(&fDirectionDeadZoneS);
}
}   // namespace ns_atexit_fDirectionDeadZoneS

// @f4 0x142be70e0
namespace ns_atexit_fDirectionSmoothedAccelerationSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDirectionSmoothedAccelerationSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDirectionSmoothedAcceleration:Animation" (the key of the setting at fDirectionSmoothedAccelerationSC)
void DestroyINISetting_fDirectionSmoothedAcceleration_Animation()
{
	fDirectionSmoothedAccelerationSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDirectionSmoothedAccelerationSC));
	Setting_dtor(&fDirectionSmoothedAccelerationSC);
}
}   // namespace ns_atexit_fDirectionSmoothedAccelerationSC

// @f4 0x142be7120
namespace ns_atexit_fDirectionSmoothedMaxSpeedSC {
// A static INI setting: only its vtable pointer is touched here.
struct Setting {
    const void* const* vtable;
};

// src: RTTI (the vtable stored in the singleton is INISettingCollection's)
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern Setting fDirectionSmoothedMaxSpeedSC;
extern const void* SettingT_INISettingCollection_vftable[];

// Destroys the static setting at exit: restores its SettingT<INISettingCollection> vtable, removes it from the
// INI setting collection and runs the base Setting destructor.
void atexit_fDirectionSmoothedMaxSpeedSC()
{
    fDirectionSmoothedMaxSpeedSC.vtable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->RemoveSetting(&fDirectionSmoothedMaxSpeedSC);
    Setting_dtor(&fDirectionSmoothedMaxSpeedSC);
}
}   // namespace ns_atexit_fDirectionSmoothedMaxSpeedSC

// @f4 0x142be7160
namespace ns_atexit_fPlayerFirstSpeedBlendOutTimeSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPlayerFirstSpeedBlendOutTimeSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPlayerFirstSpeedBlendOutTime:Animation" (the key of the setting at fPlayerFirstSpeedBlendOutTimeSC)
void DestroyINISetting_fPlayerFirstSpeedBlendOutTime_Animation()
{
	fPlayerFirstSpeedBlendOutTimeSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPlayerFirstSpeedBlendOutTimeSC));
	Setting_dtor(&fPlayerFirstSpeedBlendOutTimeSC);
}
}   // namespace ns_atexit_fPlayerFirstSpeedBlendOutTimeSC

// @f4 0x142be71a0
namespace ns_atexit_fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxAcceleration:Animation" (the key of the setting at fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC)
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxAcceleration_Animation()
{
	fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC));
	Setting_dtor(&fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC);
}
}   // namespace ns_atexit_fPlayerFirstSpeedDeltaSmoothedMaxAccelerationSC

// @f4 0x142be71e0
namespace ns_atexit_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPlayerFirstSpeedDeltaSmoothedMaxSpeed:Animation" (the key of the setting at fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC)
void DestroyINISetting_fPlayerFirstSpeedDeltaSmoothedMaxSpeed_Animation()
{
	fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC));
	Setting_dtor(&fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC);
}
}   // namespace ns_atexit_fPlayerFirstSpeedDeltaSmoothedMaxSpeedSC

// @f4 0x142be7220
namespace ns_atexit_fRotationSpeedBlendOutTimeSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fRotationSpeedBlendOutTimeSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fRotationSpeedBlendOutTime:Animation" (the key of the setting at fRotationSpeedBlendOutTimeSC)
void DestroyINISetting_fRotationSpeedBlendOutTime_Animation()
{
	fRotationSpeedBlendOutTimeSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fRotationSpeedBlendOutTimeSC));
	Setting_dtor(&fRotationSpeedBlendOutTimeSC);
}
}   // namespace ns_atexit_fRotationSpeedBlendOutTimeSC

// @f4 0x142be7260
namespace ns_atexit_fRotationSpeedDeltaSmoothedMaxAccelerationSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fRotationSpeedDeltaSmoothedMaxAccelerationSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fRotationSpeedDeltaSmoothedMaxAcceleration:Animation" (the key of the setting at fRotationSpeedDeltaSmoothedMaxAccelerationSC)
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxAcceleration_Animation()
{
	fRotationSpeedDeltaSmoothedMaxAccelerationSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fRotationSpeedDeltaSmoothedMaxAccelerationSC));
	Setting_dtor(&fRotationSpeedDeltaSmoothedMaxAccelerationSC);
}
}   // namespace ns_atexit_fRotationSpeedDeltaSmoothedMaxAccelerationSC

// @f4 0x142be72a0
namespace ns_atexit_fRotationSpeedDeltaSmoothedMaxSpeedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fRotationSpeedDeltaSmoothedMaxSpeedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fRotationSpeedDeltaSmoothedMaxSpeed:Animation" (the key of the setting at fRotationSpeedDeltaSmoothedMaxSpeedSC)
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation()
{
	fRotationSpeedDeltaSmoothedMaxSpeedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fRotationSpeedDeltaSmoothedMaxSpeedSC));
	Setting_dtor(&fRotationSpeedDeltaSmoothedMaxSpeedSC);
}
}   // namespace ns_atexit_fRotationSpeedDeltaSmoothedMaxSpeedSC
