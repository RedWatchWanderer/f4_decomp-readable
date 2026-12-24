// Functions of bspathfinding/MovementStateTweener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "IMovementInterface.h"
#include <DirectXMath.h>

// @f4 0x14254d690
namespace ns_MovementStateTweener_ctor {
// MovementStateTweener: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateTweener {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementStateTweener and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const MovementStateTweener_vftable[];
extern const void* const MovementStateTweener_vftable_2[];
// base-class constructor
void MovementAgent_ctor(MovementStateTweener* object);

// src: RTTI: constructor of MovementStateTweener
MovementStateTweener* ConstructMovementStateTweener(MovementStateTweener* object)
{
    MovementAgent_ctor(object);
    object->vtable = MovementStateTweener_vftable;
    object->interfaceVtable = MovementStateTweener_vftable_2;
    object->unk20 = nullptr;
    return object;
}
}   // namespace ns_MovementStateTweener_ctor

// @f4 0x14254d6d0
namespace ns_MovementStateTweener_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int S4_MovementStateTweener;
extern unsigned char IMovementState_vftable[];
extern unsigned char MovementStateTweener_vftable[];
extern unsigned char MovementStateTweener_vftable_2[];
extern unsigned char typeString_MovementStateTweener[];
void* BSFixedString_ctor_char(void*, const char*);
void MovementAgent_dtor(Object*);
void* IMovementInterface_dtor(void*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void MovementStateTweener_dtor(Object* apArg1)
{
    apArg1->m0 = MovementStateTweener_vftable;
    apArg1->m18 = MovementStateTweener_vftable_2;
    if (apArg1->m20 != 0)
    {
        if ((S4_MovementStateTweener & 1) == 0)
        {
            S4_MovementStateTweener = S4_MovementStateTweener | 1;
            BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
            atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
        }
        apArg1->m20->vf4(typeString_MovementStateTweener);
        apArg1->m20 = 0;
    }
    apArg1->m18 = IMovementState_vftable;
    IMovementInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace ns_MovementStateTweener_dtor

// @f4 0x14254d770
namespace ns_MovementStateTweener_GetAgentType {
extern int S4_MovementStateTweener;
extern unsigned char typeString_MovementStateTweener[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void* MovementStateTweener_GetAgentType()
{
    if ((S4_MovementStateTweener & 1) == 0)
    {
        S4_MovementStateTweener = S4_MovementStateTweener | 1;
        BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
        atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
    }
    return typeString_MovementStateTweener;
}
}   // namespace ns_MovementStateTweener_GetAgentType

// @f4 0x14254d7d0
namespace ns_MovementStateTweener_QClassAgentType {
extern int S4_MovementStateTweener;
extern unsigned char typeString_MovementStateTweener[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void* MovementStateTweener_QClassAgentType()
{
    if ((S4_MovementStateTweener & 1) == 0)
    {
        S4_MovementStateTweener = S4_MovementStateTweener | 1;
        BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
        atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
    }
    return typeString_MovementStateTweener;
}
}   // namespace ns_MovementStateTweener_QClassAgentType

// @f4 0x14254d830
namespace ns_MovementStateTweener_GetAgentSaveType {
class MovementStateTweener;

bool MovementStateTweener_GetAgentSaveType(const MovementStateTweener*)
{
    return true;
}
}   // namespace ns_MovementStateTweener_GetAgentSaveType

// @f4 0x14254d840
namespace ns_MovementStateTweener_QClassAgentSaveType {
// Always true (a trivial override).
bool MovementStateTweener_QClassAgentSaveType()
{
    return true;
}
}   // namespace ns_MovementStateTweener_QClassAgentSaveType

// @f4 0x14254d850
namespace ns_MovementStateTweener_GetPipelineStageInterface {
class MovementStateTweener;

int MovementStateTweener_GetPipelineStageInterface(const MovementStateTweener*)
{
    return 0;
}
}   // namespace ns_MovementStateTweener_GetPipelineStageInterface

// @f4 0x14254d860
namespace ns_MovementStateTweener_RegisterWithController {
struct Object
{
    void* unk00;
};

struct MovementState
{
    virtual void unk00();
    virtual void unk08(Object* name, void* outParam);
};

struct Event
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* outParam;
    MovementState* state;
};

extern Object typeString_MovementStateTweener;
extern uint32_t S4_MovementStateTweener;
extern char string_2687[];
extern uint8_t atexit_MovementStateTweener_QClassAgentType_typeString_address;

void BSFixedString_ctor_char(Object* self, const char* text);
void atexit_atonexit(void* target);

void MovementStateFollowPath_RegisterWithController(Event* __restrict event, MovementState* state)
{
    event->state = state;
    void* outParam = &event->outParam;
    uint32_t flags = S4_MovementStateTweener;
    if ((flags & 1) == 0)
    {
        S4_MovementStateTweener = flags | 1;
        BSFixedString_ctor_char(&typeString_MovementStateTweener, string_2687);
        atexit_atonexit(&atexit_MovementStateTweener_QClassAgentType_typeString_address);
    }
    state->unk08(&typeString_MovementStateTweener, outParam);
}
}   // namespace ns_MovementStateTweener_RegisterWithController

// @f4 0x14254d8d0
namespace ns_MovementStateTweener_UnregisterWithController {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

extern int S4_MovementStateTweener;
extern unsigned char typeString_MovementStateTweener[];
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void MovementStateTweener_UnregisterWithController(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((S4_MovementStateTweener & 1) == 0)
        {
            S4_MovementStateTweener = S4_MovementStateTweener | 1;
            BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
            atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
        }
        apArg1->m20->vf4(typeString_MovementStateTweener);
        apArg1->m20 = 0;
    }
}
}   // namespace ns_MovementStateTweener_UnregisterWithController

// @f4 0x14254d940
namespace ns_MovementStateTweener_GetBaseMovementState {
void* MovementStateTweener_GetBaseMovementState(void* self) {
    return *(void**)((char*)self - 8);
}
}   // namespace ns_MovementStateTweener_GetBaseMovementState

// @f4 0x14254dc00
namespace ns_MovementStateTweener_DoGetEulerAngles {
class BSFixedString;

// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString IMovementQueryTweener_TypeString;

// The tween interface a movement controller publishes; GetTransform is the slot after IMovementInterface's destructor.
class IMovementQueryTweener : public IMovementInterface {
public:
    virtual void GetTransform(NiTransform& arTransform) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

// The movement state as the tweener reads it: GetRotation is a plain member function, DoGetEulerAngles is vtable slot 4
// (slots 1 and 2 have no known name; the tweener overrides them).
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementState* pMovementState;
};

struct MovementStateTransformOverride : IMovementState {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

// Q14: the inline NiMatrix3::Transpose(), shaped like its kept copy 0x14013f260: DirectX's 4x4 transpose of the three rows
// and g_XMIdentityR3; the fourth row is not stored.
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
    return result;
}

// Q14: the inline NiMatrix3::operator*(const NiMatrix3&), shaped like its kept copy 0x14013e380: row i of the result
// combines the rows of arLhs with the elements of arRhs's row i (arRhs * arLhs). The row loads are staged as the original
// stages them.
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    __m128 a2 = _mm_load_ps(arLhs.m_pEntry[2].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), a2)));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), a2)));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), a2)));
    return result;
}

// src: PC_PDB_2019 0x14254dc00

void MovementStateTweener::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    if (pRegisterInterface) {
        const IMovementQueryTweener* pQueryTweener = static_cast<const IMovementQueryTweener*>(
            pRegisterInterface->GetMutableInterface(IMovementQueryTweener_TypeString));
        if (pQueryTweener) {
            NiMatrix3 actorRot;
            pMovementState->GetRotation(actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pQueryTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(TransposeNiMatrix3(tweenerXForm.m_Rotate), actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }
    pMovementState->DoGetEulerAngles(arRetEulerAngles);
}
}   // namespace ns_MovementStateTweener_DoGetEulerAngles

// @f4 0x14254df90
namespace ns_MovementStateTweener_DoGetAnimationSpeed {
struct ContainerAllocatorFunctor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct BSTArrayHeapAllocator;

void MovementStateTweener_DoGetAnimationSpeed(BSTArrayHeapAllocator* allocator)
{
    ContainerAllocatorFunctor* functor = *(ContainerAllocatorFunctor**)((uint8_t*)allocator - 8);
    functor->unk30();
}
}   // namespace ns_MovementStateTweener_DoGetAnimationSpeed

// @f4 0x14254dfb0
namespace ns_MovementStateTweener_DoGetCurrentSpeed {
// An object with at least eight virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

// MovementStateTweener_DoGetCurrentSpeed: forwards to the object whose pointer sits just before this sub-object.  src: reasoned name (placeholder kept)
void MovementStateTweener_DoGetCurrentSpeed(char* self)
{
    VirtualOwner* owner = *(VirtualOwner**)(self - 8);
    owner->unk38();
}
}   // namespace ns_MovementStateTweener_DoGetCurrentSpeed

// @f4 0x14254dfd0
namespace ns_MovementStateTweener_DoGetRotationSpeed {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(const Point3& other) : x(other.x), y(other.y), z(other.z) {}

    Point3& operator=(const Point3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class MovementState
{
public:
    virtual ~MovementState();
    virtual void Reset();
    virtual void Update();
    virtual void GetVelocity(Point3& velocity, float& blend);
};

class MovementStateProvider
{
public:
    virtual ~MovementStateProvider();
    virtual void Reset();
    virtual void Update();
    virtual MovementState* FindState(uint32_t& typeId);
};

struct MovementSource;

struct MovementSourceDispatch
{
    void (*sourceOperations[8])();
    void (*getVelocity)(MovementSource*, Point3&);
};

struct MovementSource
{
    MovementSourceDispatch* dispatch;
};

struct MovementStateTweener
{
    const void* dispatch;
    MovementStateProvider* provider;
};

struct MovementStateOwner
{
    MovementSource* source;
    MovementStateTweener tweener;
};

extern Point3 NiPoint3_ZERO_2;
extern uint32_t IMovementQueryTweener_TypeString;

void MovementStateTweener_DoGetRotationSpeed(MovementStateTweener* tweener, Point3& velocity)
{
    MovementStateProvider* provider = tweener->provider;
    MovementState* state = provider ? provider->FindState(IMovementQueryTweener_TypeString) : 0;
    velocity = NiPoint3_ZERO_2;
    MovementStateOwner* owner = reinterpret_cast<MovementStateOwner*>(
        reinterpret_cast<char*>(tweener) - offsetof(MovementStateOwner, tweener));
    if (state) {
        Point3 previous(NiPoint3_ZERO_2);
        float blend = 0.0f;
        state->GetVelocity(previous, blend);
        Point3 current;
        owner->source->dispatch->getVelocity(owner->source, current);
        velocity = current;
    } else {
        owner->source->dispatch->getVelocity(owner->source, velocity);
    }
}
}   // namespace ns_MovementStateTweener_DoGetRotationSpeed
