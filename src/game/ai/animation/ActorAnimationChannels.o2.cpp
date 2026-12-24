// Functions of game/ai/animation/ActorAnimationChannels in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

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

extern uint64_t BSTSingletonSDMBase_pinstanceS_57;
extern float appTimer_fDelta;

uint64_t ActorTimeDeltaChannel_Actor_float_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value41 = BSTSingletonSDMBase_pinstanceS_57;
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

float RotationSpeedQuadraticSmoother_float_float_float_float_float_float_float(float current, float target, float* p0, float* p1, float a, float b, float c) throw();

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
    float result = RotationSpeedQuadraticSmoother_float_float_float_float_float_float_float(value, target, &f0c, &f10, f14, f18, f1c);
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

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_85;   // PlayerControls::GetSingleton()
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
        const float fDelta = BSTSingletonSDMBase_pinstanceS_85->fLookInputY * 180.0f;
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

extern Type* BSTSingletonSDMBase_pinstanceS_85;

Arg4* PlayerControllerXRawChannel_Actor_float_operator_call(void*, void*, void*, void*, Arg4* apArg4)
{
	float v0 = BSTSingletonSDMBase_pinstanceS_85->f54 * 100.0f;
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

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_85;  // PlayerControls singleton

// src: RTTI ".?AV?$PlayerControllerYRawChannel@VActor@@M@@"; operator() is the channel's value functor
template <class TOwner, class TValue>
class PlayerControllerYRawChannel
{
public:
    void operator()(BSFixedString& channelName, bool initial, TOwner& owner, TValue& value)
    {
        value = BSTSingletonSDMBase_pinstanceS_85->data.lookInputVecNormalized.y * 100.0f;
    }
};

template class PlayerControllerYRawChannel<Actor, float>;
}   // namespace ns_PlayerControllerYRawChannel_Actor_float_operator_call

// @f4 0x140f63ff0
namespace ns_lambda_d2ad92b6_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_d2ad92b6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_d2ad92b6_ctor
