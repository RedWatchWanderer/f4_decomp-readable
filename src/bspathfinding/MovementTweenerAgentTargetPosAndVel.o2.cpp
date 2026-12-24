// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142550140
namespace ns_MovementTweenerAgentTargetPosAndVel_LoadGame {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void ReadUInt64(unsigned __int64& arValue);
    virtual void ReadInt64(__int64& arValue);
    virtual void ReadUInt32(unsigned int& arValue);
    virtual void ReadInt32(int& arValue);
    virtual void ReadUInt16(unsigned short& arValue);
    virtual void ReadInt16(short& arValue);
    virtual void ReadUInt8(unsigned char& arValue);
    virtual void ReadInt8(char& arValue);
    virtual void ReadBool(bool& arValue);
};

inline void LoadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

class IMovementControllerRegisterInterface;

class MovementTweenerAgent
{
public:
    virtual ~MovementTweenerAgent();

protected:
    unsigned int uiRefCount;
    void* pMovementController;
    void* pMovementAgentData;
};

class IMovementSetCorrectionData
{
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState
{
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent,
                                            public IMovementSetCorrectionData,
                                            public IMovementQueryTweenerState
{
public:
    struct StateData
    {
        NiPoint3 Location;
        NiPoint3 Rotation;
        float fTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    NiPoint3 GoalLocation;
    NiPoint3 EndVelocity;
    NiPoint3 GoalRotation;
    NiPoint3 EndRotSpeed;
    unsigned int MyID;
    float fStartTime;
    float fEndTime;
    float fStartTimeRotate;
    float fEndTimeRotate;
    float fClipTime;
    bool UpdateToFaceTarget;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// src: PC_PDB_2019 0x142550140
void MovementTweenerAgentTargetPosAndVel::LoadGame(BSPathingStreamRead& arStream)
{
    LoadPoint(arStream, GoalLocation);
    LoadPoint(arStream, EndVelocity);
    LoadPoint(arStream, GoalRotation);
    LoadPoint(arStream, EndRotSpeed);
    arStream.ReadFloat(fStartTime);
    arStream.ReadFloat(fEndTime);
    arStream.ReadFloat(fClipTime);
    arStream.ReadFloat(State.fTime);
    LoadPoint(arStream, State.Location);
    LoadPoint(arStream, State.Rotation);
    arStream.ReadBool(UpdateToFaceTarget);
    arStream.ReadFloat(fStartTimeRotate);
    arStream.ReadFloat(fEndTimeRotate);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_LoadGame

// @f4 0x1425502d0
namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrectionData {
struct Vec3
{
    float x, y, z;
};

struct Params
{
    char pad00[0x0c];
    Vec3 position;        // 0x0c
    char pad18[0x3c - 0x18];
    Vec3 velocity;        // 0x3c
    char pad48[0x54 - 0x48];
    Vec3 target;          // 0x54
    float values[5];                // 0x60
};

struct Agent_1425502d0
{
    char pad00[0x20];
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(Agent_1425502d0* self, Params* params, Vec3* position,
                   Vec3* velocity, Vec3* target,
                   float a, float b, float c, float d, float e);

struct Tweener
{
    Agent_1425502d0* Agent() { return (Agent_1425502d0*)((char*)this - 0x20); }
    void MovementTweenerAgentTargetPosAndVel_SetCorrectionData(Params* p);
};

void Tweener::MovementTweenerAgentTargetPosAndVel_SetCorrectionData(Params* p)
{
    MovementTweenerAgentTargetPosAndVel_SetCorrection(Agent(), p, &p->position, &p->velocity, &p->target,
                  p->values[0], p->values[1], p->values[2], p->values[3], p->values[4]);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrectionData

// @f4 0x142550330
namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerActive {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 1 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Answers whether
// the time at +0x20 lies in the window [+0x58, +0x5C).
bool MovementTweenerAgentTargetPosAndVel_GetTweenerActive(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float time = fields[0x20 / 4];
    return time >= fields[0x58 / 4] && !(time >= fields[0x5C / 4]);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerActive

// @f4 0x142550350
namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 2 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Returns the time
// left until the end of the window (+0x5C minus +0x20), or 0 when none is left.
float MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float left = fields[0x5C / 4] - fields[0x20 / 4];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining

// @f4 0x142550370
namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrection {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x18];
    unsigned char m30;
    uint8_t pad31[0xb];
    unsigned char m3c;
    uint8_t pad3d[0xf];
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    float m80;
    float m84;
    float m88;
    float m8c;
    float m90;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
};

struct Object4
{
    int m0;
    int m4;
    int m8;
};

struct Object5
{
    int m0;
    int m4;
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, Object3*, Object4*);
    virtual void vf4(void*);
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(Object2* apArg1, Object* apArg2, Object3* apArg3, Object4* apArg4, Object5* apArg5, float apArg6, float apArg7, float apArg8, float apArg9, float apArg10)
{
    apArg1->m4c = apArg2->m0;
    apArg1->m50 = apArg2->m4;
    apArg1->m54 = apArg2->m8;
    apArg1->m64 = apArg3->m0;
    apArg1->m68 = apArg3->m4;
    apArg1->m6c = apArg3->m8;
    apArg1->m58 = apArg4->m0;
    apArg1->m5c = apArg4->m4;
    apArg1->m60 = apArg4->m8;
    apArg1->m70 = apArg5->m0;
    apArg1->m74 = apArg5->m4;
    (&apArg1->m78)[0] = apArg5->m8;
    Object6* value2 = apArg1->m10;
    apArg1->m80 = apArg6;
    apArg1->m84 = apArg7;
    apArg1->m88 = apArg8;
    apArg1->m8c = apArg9;
    apArg1->m90 = apArg10;
    value2->vf3(&apArg1->m30, apArg3, apArg4);
    apArg1->m10->vf4(&apArg1->m3c);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrection

// @f4 0x142550440
namespace ns_MovementTweenerAgentTargetPosAndVel_GetCorrectionLocations {
extern "C" {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern char  IMovementQueryAnimDeltas_TypeString;
}

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static inline NiPoint3A operator-(NiPoint3A a, const NiPoint3A& b)
{
    *reinterpret_cast<__m128*>(&a) =
        _mm_sub_ps(*reinterpret_cast<const __m128*>(&a),
                   *reinterpret_cast<const __m128*>(&b));
    return a;
}

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual void* vf1() = 0;
    virtual void* vf2() = 0;
    virtual void* GetController(const char* a) = 0;   // +0x18
};

class IAnimDeltaInterface {
public:
    virtual ~IAnimDeltaInterface() {}
    virtual void vf1() = 0;
    virtual void GetAnimDeltas(float time, NiPoint3A& outDelta, NiPoint3A& outRotDelta) = 0;  // +0x10
};

class IMovementQueryInterface {
public:
    virtual ~IMovementQueryInterface() {}
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void GetCurrentLocation(NiPoint3A& out) = 0;  // +0x18
    virtual void GetCurrentEuler(NiPoint3A& out) = 0;     // +0x20
};

class MovementTweenerAgent {
public:
    virtual ~MovementTweenerAgent() {}
    uint64_t field08;
    IMovementQueryInterface* pQuery;
    uint64_t field18;
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData() {}
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState() {}
};

struct StateData {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t f12;
    uint32_t f16;
    uint32_t f20;
    float f24;
};

class MovementTweenerAgentTargetPosAndVel
    : public MovementTweenerAgent
    , public IMovementSetCorrectionData
    , public IMovementQueryTweenerState
{
public:
    StateData State;                                   // +0x30
    NiPoint3 GoalLocation;                             // +0x4C
    NiPoint3 EndVelocity;                              // +0x58
    NiPoint3 GoalRotation;                             // +0x64
    NiPoint3 EndRotSpeed;                              // +0x70
    uint32_t MyID;                                     // +0x7C
    float fStartTime;                                  // +0x80
    float fEndTime;                                    // +0x84
    float fStartTimeRotate;                            // +0x88
    float fEndTimeRotate;                              // +0x8C
    float fClipTime;                                   // +0x90
    bool UpdateToFaceTarget;                           // +0x94
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98

    // src: PC_PDB_2019 0x142550440
    void GetCorrectionLocations(NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal);
};

void MovementTweenerAgentTargetPosAndVel::GetCorrectionLocations(
    NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal)
{
    NiPoint3A remainingAnimDelta(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    NiPoint3A remainingAnimRotDelta(NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z);

    IMovementControllerRegisterInterface* const reg = pRegisterInterface;
    if (reg) {
        void* const controller = reg->GetController(&IMovementQueryAnimDeltas_TypeString);
        if (controller) {
            static_cast<IAnimDeltaInterface*>(controller)->GetAnimDeltas(
                fClipTime - State.f24, remainingAnimDelta, remainingAnimRotDelta);
        }
    }

    NiPoint3A currentLocation;
    pQuery->GetCurrentLocation(currentLocation);

    arOutDeltaToGoal.x = GoalLocation.x;
    arOutDeltaToGoal.y = GoalLocation.y;
    arOutDeltaToGoal.z = GoalLocation.z;
    arOutDeltaToGoal = arOutDeltaToGoal - currentLocation;
    arOutDeltaToGoal = arOutDeltaToGoal - remainingAnimDelta;

    NiPoint3A currentEuler;
    pQuery->GetCurrentEuler(currentEuler);

    arOutDeltaRotToGoal.x = GoalRotation.x;
    arOutDeltaRotToGoal.y = GoalRotation.y;
    arOutDeltaRotToGoal.z = GoalRotation.z;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - currentEuler;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - remainingAnimRotDelta;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetCorrectionLocations

// @f4 0x142550560
namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_596[];
extern const void* const AutoRegisterCreator_vftable_260[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator142550560 {
    const void* const* vftable;

    AutoRegisterCreator142550560* AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator142550560* AutoRegisterCreator142550560::AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_596;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_260;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x1425505b0
namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentTargetPosAndVel {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentTargetPosAndVel;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550600
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel {
// src: RTTI - vtables of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>,
// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> and AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>
extern void* AutoRegisterFactory_vftable_596;
extern void* AutoRegisterMovementAgentCreator_vftable_24;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering movement-agent creator: only the vtable pointer is touched here.
struct AutoRegisterMovementAgentCreator {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(AutoRegisterMovementAgentCreator* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* subobject, void* manager, AutoRegisterMovementAgentCreator** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator for MovementTweenerAgentTargetPosAndVel: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel(AutoRegisterMovementAgentCreator* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_596;
    AutoRegisterMovementAgentCreator* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_24;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550740
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550790
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x1425507e0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct MovementAgentCreatorDispatch;
extern const MovementAgentCreatorDispatch IBSTCreator_MovementAgent_vftable;

struct MovementAgentCreator {
    const MovementAgentCreatorDispatch* dispatch;
};

MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->dispatch = &IBSTCreator_MovementAgent_vftable;
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550880
namespace ns_MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerAgentTargetPosAndVel_dtor(void*, int);

void* MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementTweenerAgentTargetPosAndVel_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor

// @f4 0x1425508e0
namespace ns_BSTDerivedCreator_Create_MovementTweenerAgentTargetPosAndVel {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentTargetPosAndVel;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementTweenerAgentTargetPosAndVel_ctor(void* memory);  // MovementTweenerAgentTargetPosAndVel's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentTargetPosAndVel on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return MovementTweenerAgentTargetPosAndVel_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550930
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142550950
namespace ns_MovementTweenerAgentTargetPosAndVel_StateData_Init {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	unsigned int u18;
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementTweenerAgentTargetPosAndVel_StateData_Init(Object* apThis)
{
	apThis->u18 = 0;
	apThis->f0 = NiPoint3_ZERO_2;
	apThis->f4 = NiPoint3_ZERO_y;
	apThis->f8 = NiPoint3_ZERO_z;
	apThis->fc = NiPoint3_ZERO_2;
	float v0 = NiPoint3_ZERO_y;
	apThis->f10 = v0;
	apThis->f14 = NiPoint3_ZERO_z;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_StateData_Init
