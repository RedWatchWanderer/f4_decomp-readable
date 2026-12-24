// Functions of bspathfinding/MovementStateFollowPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"
#include <DirectXMath.h>

// @f4 0x14254e6c0
namespace ns_MovementStateFollowPath_ctor {
// MovementStateFollowPath: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateFollowPath {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementStateFollowPath and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const MovementStateFollowPath_vftable[];
extern const void* const MovementStateFollowPath_vftable_2[];
// base-class constructor
void MovementAgent_ctor(MovementStateFollowPath* object);

// src: RTTI: constructor of MovementStateFollowPath
MovementStateFollowPath* ConstructMovementStateFollowPath(MovementStateFollowPath* object)
{
    MovementAgent_ctor(object);
    object->vtable = MovementStateFollowPath_vftable;
    object->interfaceVtable = MovementStateFollowPath_vftable_2;
    object->unk20 = nullptr;
    return object;
}
}   // namespace ns_MovementStateFollowPath_ctor

// @f4 0x14254e700
namespace ns_MovementStateFollowPath_dtor {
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

extern int S4_MovementStateFollowPath;
extern unsigned char IMovementState_vftable[];
extern unsigned char MovementStateFollowPath_vftable[];
extern unsigned char MovementStateFollowPath_vftable_2[];
extern unsigned char typeString_MovementStateFollowPath[];
void* BSFixedString_ctor_char(void*, const char*);
void MovementAgent_dtor(Object*);
void* IMovementInterface_dtor(void*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void MovementStateFollowPath_dtor(Object* apArg1)
{
    apArg1->m0 = MovementStateFollowPath_vftable;
    apArg1->m18 = MovementStateFollowPath_vftable_2;
    if (apArg1->m20 != 0)
    {
        if ((S4_MovementStateFollowPath & 1) == 0)
        {
            S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
            BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
            atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
        }
        apArg1->m20->vf4(typeString_MovementStateFollowPath);
        apArg1->m20 = 0;
    }
    apArg1->m18 = IMovementState_vftable;
    IMovementInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace ns_MovementStateFollowPath_dtor

// @f4 0x14254e7a0
namespace ns_MovementStateFollowPath_GetAgentType {
extern int S4_MovementStateFollowPath;
extern unsigned char typeString_MovementStateFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void* MovementStateFollowPath_GetAgentType()
{
    if ((S4_MovementStateFollowPath & 1) == 0)
    {
        S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
        BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
        atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
    }
    return typeString_MovementStateFollowPath;
}
}   // namespace ns_MovementStateFollowPath_GetAgentType

// @f4 0x14254e800
namespace ns_MovementStateFollowPath_QClassAgentType {
extern int S4_MovementStateFollowPath;
extern unsigned char typeString_MovementStateFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void* MovementStateFollowPath_QClassAgentType()
{
    if ((S4_MovementStateFollowPath & 1) == 0)
    {
        S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
        BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
        atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
    }
    return typeString_MovementStateFollowPath;
}
}   // namespace ns_MovementStateFollowPath_QClassAgentType

// @f4 0x14254e860
namespace ns_MovementStateFollowPath_GetAgentSaveType {
class MovementStateFollowPath;

bool MovementStateFollowPath_GetAgentSaveType(const MovementStateFollowPath*)
{
    return false;
}
}   // namespace ns_MovementStateFollowPath_GetAgentSaveType

// @f4 0x14254e870
namespace ns_MovementStateFollowPath_QClassAgentSaveType {
// Always false (a trivial override).
bool MovementStateFollowPath_QClassAgentSaveType()
{
    return false;
}
}   // namespace ns_MovementStateFollowPath_QClassAgentSaveType

// @f4 0x14254e880
namespace ns_MovementStateFollowPath_GetPipelineStageInterface {
class MovementStateFollowPath;

int MovementStateFollowPath_GetPipelineStageInterface(const MovementStateFollowPath*)
{
    return 0;
}
}   // namespace ns_MovementStateFollowPath_GetPipelineStageInterface

// @f4 0x14254e890
namespace ns_MovementStateFollowPath_RegisterWithController {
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

extern Object typeString_MovementStateFollowPath;
extern uint32_t S4_MovementStateFollowPath;
extern char string_2688[];
extern uint8_t atexit_MovementStateFollowPath_QClassAgentType_typeString_address;

void BSFixedString_ctor_char(Object* self, const char* text);
void atexit_atonexit(void* target);

void MovementStateFollowPath_RegisterWithController(Event* __restrict event, MovementState* state)
{
    event->state = state;
    void* outParam = &event->outParam;
    uint32_t flags = S4_MovementStateFollowPath;
    if ((flags & 1) == 0)
    {
        S4_MovementStateFollowPath = flags | 1;
        BSFixedString_ctor_char(&typeString_MovementStateFollowPath, string_2688);
        atexit_atonexit(&atexit_MovementStateFollowPath_QClassAgentType_typeString_address);
    }
    state->unk08(&typeString_MovementStateFollowPath, outParam);
}
}   // namespace ns_MovementStateFollowPath_RegisterWithController

// @f4 0x14254e900
namespace ns_MovementStateFollowPath_UnregisterWithController {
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

extern int S4_MovementStateFollowPath;
extern unsigned char typeString_MovementStateFollowPath[];
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void MovementStateFollowPath_UnregisterWithController(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        if ((S4_MovementStateFollowPath & 1) == 0)
        {
            S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
            BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
            atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
        }
        apArg1->m20->vf4(typeString_MovementStateFollowPath);
        apArg1->m20 = 0;
    }
}
}   // namespace ns_MovementStateFollowPath_UnregisterWithController

// @f4 0x14254e970
namespace ns_MovementStateFollowPath_GetBaseMovementState {
void* MovementStateFollowPath_GetBaseMovementState(void* self) {
    return *(void**)((char*)self - 8);
}
}   // namespace ns_MovementStateFollowPath_GetBaseMovementState

// @f4 0x14254e980
namespace ns_MovementStateFollowPath_DoGetLocation {
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
};

struct BSFixedString
{
    const char* pcString;
};

class BSPathingLocation;
class IMovementInterface;
class IMovementState;

extern unsigned char IMovementQueryPathFollowing_TypeString[];  // IMovementQueryPathFollowing::TypeString, src: PDB 1.10.155

// src: PDB 1.10.155 (IMovementInterface / IMovementState)
class IMovementInterface
{
public:
    virtual ~IMovementInterface() = 0;                                                                      // 00
};

class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                                                        // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0;                            // 02
    virtual void DoGetLocation(NiPoint3* arRetLocation) = 0;                                                // 03
};

// src: RTTI (MovementStateFollowPath : MovementAgent, MovementStateTransformOverride; PDB 1.10.155)
class MovementStateTransformOverride : public IMovementState
{
};

// src: PDB 1.10.155 (IMovementControllerRegisterInterface_vtbl: RegisterInterface / GetInterface x2 / UnregisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                                                    // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0;                        // 02
    virtual const IMovementInterface* GetInterface(const BSFixedString* acsTypeString) const = 0;            // 03
    virtual void UnregisterInterface(const BSFixedString* acsTypeString) = 0;                                // 04
};

// src: PDB 1.10.155 (IMovementQueryPathFollowing_vtbl, slot 16 = FindClosestPointOnPath at vtable offset 0x80)
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing() = 0;                                                             // 00
    virtual bool QLastGoalReached() = 0;                                                                    // 01
    virtual bool QLastPathInterrupted() = 0;                                                                // 02
    virtual float QCurrentPathParameter() = 0;                                                              // 03
    virtual bool IsPathing() = 0;                                                                           // 04
    virtual bool IsMoving() = 0;                                                                            // 05
    virtual bool GetCurrentRequest(void* apRequest) = 0;                                                    // 06
    virtual bool GetCurrentPath(void* apPath) = 0;                                                          // 07
    virtual bool GetCurrentGoalAndRadius(NiPoint3* arRetGoal, float* afRetRadius) = 0;                      // 08
    virtual bool GetDistanceToCurrentGoal(float* afRetDistance) = 0;                                        // 09
    virtual bool HasCurrentGoalAngle() = 0;                                                                 // 0A
    virtual bool CalculateAnticipatedLocation(float afAhead, NiPoint3* arRetLocation) = 0;                  // 0B
    virtual bool CalculateAnticipatedLocationAndDirection(float afAhead, NiPoint3* arRetLocation, NiPoint3* arRetDirection) = 0; // 0C
    virtual bool CalculateMaximumSpeedToFollowPath(float afX, float afY, float afZ, float afA, float afB, float afC, float* afRet) = 0; // 0D
    virtual bool FindPointOnPath(float afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection, float* afRet) = 0;         // 0E
    virtual bool FindPointOnPathFromParameter(float afParameter, NiPoint3A* arRetPoint) = 0;                // 0F
    virtual bool FindClosestPointOnPath(const NiPoint3A* acpLocation, const float& afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection) = 0; // 10
};

// src: PDB 1.10.155 (MovementAgent : BSIntrusiveRefCounted, member pMovementState)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    unsigned long uiRefCount;         // BSIntrusiveRefCounted
    IMovementState* pMovementState;   // +0x10, the base movement state this agent drives
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x20, src: PDB 1.10.155
    void DoGetLocation(NiPoint3* arRetLocation);               // IMovementState slot 03
};

// 0x14254e980 - MovementStateFollowPath::DoGetLocation // src: RTTI (vtable slot 3), PDB 1.10.155
void MovementStateFollowPath::DoGetLocation(NiPoint3* arRetLocation)
{
    NiPoint3A actorLoc;
    NiPoint3A tempLocation;
    NiPoint3A ignoreTangent;
    IMovementQueryPathFollowing* pQuery;

    pMovementState->DoGetLocation(&actorLoc);

    if (pRegisterInterface != nullptr &&
        ((pQuery = reinterpret_cast<IMovementQueryPathFollowing*>(pRegisterInterface->GetInterface(
              (const BSFixedString*)IMovementQueryPathFollowing_TypeString))) != nullptr) &&
        pQuery->FindClosestPointOnPath(&actorLoc, 0.0f, &tempLocation, &ignoreTangent)) {
        arRetLocation->x = tempLocation.x;
        arRetLocation->y = tempLocation.y;
        arRetLocation->z = tempLocation.z;
    } else {
        arRetLocation->x = actorLoc.x;
        arRetLocation->y = actorLoc.y;
        arRetLocation->z = actorLoc.z;
    }
}
}   // namespace ns_MovementStateFollowPath_DoGetLocation

// @f4 0x14254ea40
namespace ns_MovementStateFollowPath_DoGetEulerAngles {
// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString IMovementQueryTweener_TypeString;

// The tween interface a movement controller publishes: destructor, GetTransform, GetCCTransform (MovementTweenerArbiter).
class IMovementQueryTweener : public IMovementInterface {
public:
    virtual bool GetTransform(NiTransform& arTransform) const = 0;
};

// The wrapped state as this function reads it: IMovementState's slot 4 is GetEulerAngles (the shared header leaves it unnamed,
// and without the NiPoint3& it takes).
struct IMovementStateEuler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementStateEuler* pMovementState;
};

// Introduces the DoGet... implementation slots the derived states override (vtable slot 4: DoGetEulerAngles).
struct MovementStateTransformOverride : IMovementState {
private:
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const = 0;
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float fZAngle, float fXAngle, float fYAngle, NiMatrix3& kRot);
}

// Q14: the inline NiMatrix3::Transpose(NiMatrix3&), shaped like its kept copies 0x14013f2c0 / 0x14013f260: DirectX's 4x4
// transpose of the three padded rows and g_XMIdentityR3; the fourth row is not stored.
static inline void TransposeNiMatrix3(const NiMatrix3& arMat, NiMatrix3& result)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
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

// src: PC_PDB_2019 0x14254ea40

void MovementStateFollowPath::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    NiPoint3 baseEulerAngles;
    pMovementState->GetEulerAngles(baseEulerAngles);

    IMovementControllerRegisterInterface* pRegister = pRegisterInterface;
    if (pRegister)
    {
        const IMovementQueryTweener* pTweener = static_cast<const IMovementQueryTweener*>(
            pRegister->GetMutableInterface(IMovementQueryTweener_TypeString));
        if (pTweener)
        {
            NiMatrix3 actorRot;
            MovementUtils::ComputeRotationFromEulerAngles(baseEulerAngles.z, baseEulerAngles.x, baseEulerAngles.y, actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 transposed;
            TransposeNiMatrix3(tweenerXForm.m_Rotate, transposed);
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(transposed, actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }

    arRetEulerAngles = baseEulerAngles;
}
}   // namespace ns_MovementStateFollowPath_DoGetEulerAngles

// @f4 0x14254ee10
namespace ns_MovementStateFollowPath_DoGetAnimationSpeed {
class MovementStateFollowPath_DoGetAnimationSpeed_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct MovementStateFollowPath_DoGetAnimationSpeed_Outer
{
    MovementStateFollowPath_DoGetAnimationSpeed_Target* target;
};

struct MovementStateFollowPath_DoGetAnimationSpeed_Inner
{
    void MovementStateFollowPath_DoGetAnimationSpeed();
};

void MovementStateFollowPath_DoGetAnimationSpeed_Inner::MovementStateFollowPath_DoGetAnimationSpeed()
{
    reinterpret_cast<MovementStateFollowPath_DoGetAnimationSpeed_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}
}   // namespace ns_MovementStateFollowPath_DoGetAnimationSpeed

// @f4 0x14254ee30
namespace ns_MovementStateFollowPath_DoGetCurrentSpeed {
class MovementStateFollowPath_DoGetCurrentSpeed_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct MovementStateFollowPath_DoGetCurrentSpeed_Outer
{
    MovementStateFollowPath_DoGetCurrentSpeed_Target* target;
};

struct MovementStateFollowPath_DoGetCurrentSpeed_Inner
{
    void MovementStateFollowPath_DoGetCurrentSpeed();
};

void MovementStateFollowPath_DoGetCurrentSpeed_Inner::MovementStateFollowPath_DoGetCurrentSpeed()
{
    reinterpret_cast<MovementStateFollowPath_DoGetCurrentSpeed_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}
}   // namespace ns_MovementStateFollowPath_DoGetCurrentSpeed

// @f4 0x14254ee50
namespace ns_MovementStateFollowPath_DoGetRotationSpeed {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO_2;

// Interface id passed to the controller's interface lookup (name unknown).
extern const char IMovementQueryTweener_TypeString[];

// The interface IMovementQueryTweener_TypeString identifies (name unknown): slot 3 reports a translation and a heading change.
class IMovementQueryHeadingDelta
{
public:
    virtual ~IMovementQueryHeadingDelta();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void GetDelta(NiPoint3& arTranslation, float& arHeading) const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementStateTransformOverride; slot 8 is DoGetRotationSpeed)
struct MovementStateTransformOverride
{
    virtual ~MovementStateTransformOverride();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const = 0;
};

// src: PC_PDB_2019 (MovementAgent, reduced; the field at 0x10 is the transform the state falls back to, reasoned name)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pName;                                        // 08
    MovementStateTransformOverride* pBaseTransform;     // 10
};

// src: PC_PDB_2019 (MovementStateFollowPath)
class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;

    IMovementControllerRegisterInterface* pRegisterInterface;   // 20
};

// src: PC_PDB_2019 0x14254ee50 (BSPathfinding/MovementStateFollowPath.cpp)
// The rotation speed of the fallback transform; when the controller offers a heading change, it is taken off the
// rotation speed's z.
void MovementStateFollowPath::DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const
{
    arOutRotationSpeed = NiPoint3_ZERO_2;
    if (pRegisterInterface)
    {
        IMovementQueryHeadingDelta* pQuery = (IMovementQueryHeadingDelta*)pRegisterInterface->QueryInterface(IMovementQueryTweener_TypeString);
        if (pQuery)
        {
            NiPoint3 kTranslation = NiPoint3_ZERO_2;
            float fHeading = 0.0f;
            pQuery->GetDelta(kTranslation, fHeading);
            NiPoint3 kRotationSpeed;
            pBaseTransform->DoGetRotationSpeed(kRotationSpeed);
            arOutRotationSpeed.x = kRotationSpeed.x;
            arOutRotationSpeed.y = kRotationSpeed.y;
            arOutRotationSpeed.z = kRotationSpeed.z - fHeading;
            return;
        }
    }
    pBaseTransform->DoGetRotationSpeed(arOutRotationSpeed);
}
}   // namespace ns_MovementStateFollowPath_DoGetRotationSpeed
