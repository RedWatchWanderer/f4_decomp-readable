// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x142503a80
namespace ns_IMovementSelectIdle_dtor {
struct DispatchObject { const void* dispatch; };
extern const char IMovementSelectIdle_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementSelectIdle_dtor(DispatchObject* self)
{
    self->dispatch = IMovementSelectIdle_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementSelectIdle_dtor

// @f4 0x142503aa0
namespace ns_IPathFollowerAction_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathFollowerAction_vftable[];
}

void IPathFollowerAction_dtor(void* self)
{
    *(void**)self = IPathFollowerAction_vftable;
}
}   // namespace ns_IPathFollowerAction_dtor

// @f4 0x142503ac0
namespace ns_IPathFollowerAction_Init {
class IPathFollowerAction;

bool IPathFollowerAction_Init(const IPathFollowerAction*)
{
    return false;
}
}   // namespace ns_IPathFollowerAction_Init

// @f4 0x142503ad0
namespace ns_IMovementQueryPathFollowing_dtor {
struct DispatchObject { const void* dispatch; };
extern const char IMovementQueryPathFollowing_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementQueryPathFollowing_dtor(DispatchObject* self)
{
    self->dispatch = IMovementQueryPathFollowing_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementQueryPathFollowing_dtor

// @f4 0x142503af0
namespace ns_IMovementQueryPathFollowing_HasCurrentGoalAngle {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_HasCurrentGoalAngle(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_HasCurrentGoalAngle

// @f4 0x142503b00
namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocation {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateAnticipatedLocation(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocation

// @f4 0x142503b10
namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection

// @f4 0x142503b20
namespace ns_IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath

// @f4 0x142503b30
namespace ns_IMovementQueryPathFollowing_FindPointOnPath_float_NiPoint3A {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindPointOnPath_float_NiPoint3A(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_FindPointOnPath_float_NiPoint3A

// @f4 0x142503b40
namespace ns_IMovementQueryPathFollowing_FindPointOnPath_float_NiPoint3A_NiPoint3A_float {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindPointOnPath_float_NiPoint3A_NiPoint3A_float(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_FindPointOnPath_float_NiPoint3A_NiPoint3A_float

// @f4 0x142503b50
namespace ns_IMovementQueryPathFollowing_FindClosestPointOnPath_NiPoint3A_float_NiPoint3A_NiPoint3A {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindClosestPointOnPath_NiPoint3A_float_NiPoint3A_NiPoint3A(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_FindClosestPointOnPath_NiPoint3A_float_NiPoint3A_NiPoint3A

// @f4 0x142503b60
namespace ns_IMovementQueryPathFollowing_GetDistanceToParameter {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetDistanceToParameter(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetDistanceToParameter

// @f4 0x142503b70
namespace ns_IMovementQueryPathFollowing_GetDistanceToStoppingPoint {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetDistanceToStoppingPoint(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetDistanceToStoppingPoint

// @f4 0x142503b80
namespace ns_IMovementQueryPathFollowing_GetStoppingPoint {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetStoppingPoint(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetStoppingPoint

// @f4 0x142503b90
namespace ns_IMovementQueryPathFollowing_GetNextAction {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetNextAction(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetNextAction

// @f4 0x142503ba0
namespace ns_IMovementQueryPathFollowing_GetNumNodesRemaining {
int IMovementQueryPathFollowing_GetNumNodesRemaining()
{
    return -1;
}
}   // namespace ns_IMovementQueryPathFollowing_GetNumNodesRemaining

// @f4 0x142503bb0
namespace ns_IMovementQueryPathFollowing_GetNextNode {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetNextNode(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_GetNextNode

// @f4 0x142503bc0
namespace ns_IMovementQueryPathFollowing_GetLastNode {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetLastNode(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_GetLastNode

// @f4 0x142503bd0
namespace ns_IMovementQueryPathFollowing_GetLastNodeIndex {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetLastNodeIndex(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_GetLastNodeIndex

// @f4 0x142503be0
namespace ns_IMovementQueryPathFollowing_INodeVisitor_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementQueryPathFollowing_INodeVisitor_vftable[];
}

void IMovementQueryPathFollowing_INodeVisitor_dtor(void* self)
{
    *(void**)self = IMovementQueryPathFollowing_INodeVisitor_vftable;
}
}   // namespace ns_IMovementQueryPathFollowing_INodeVisitor_dtor

// @f4 0x142503c00
namespace ns_IMovementQueryPathFollowing_IterateOverNextNodes {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_IterateOverNextNodes(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_IterateOverNextNodes

// @f4 0x142503c10
namespace ns_IMovementQueryPathFollowing_GetCurrentPathDirection {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetCurrentPathDirection(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetCurrentPathDirection

// @f4 0x142503c20
namespace ns_IMovementQueryPathFollowing_IsPathFollowerTurningInPlace {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_IsPathFollowerTurningInPlace(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_IsPathFollowerTurningInPlace

// @f4 0x142503c30
namespace ns_CheckParameterReachedFunctor_ctor {
struct Object
{
	void** pVtable;
	unsigned int uiValue;
};
extern void* CheckParameterReachedFunctor_vftable[];
void ICheckEndReachedFunctor_ctor(Object* apThis);

Object* CheckParameterReachedFunctor_ctor(Object* apThis)
{
	ICheckEndReachedFunctor_ctor(apThis);
	apThis->pVtable = CheckParameterReachedFunctor_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_CheckParameterReachedFunctor_ctor

// @f4 0x142503c90
namespace ns_CheckParameterReachedFunctor_IsEndReached {
// src: PC_PDB_2019 0x142503c90

extern float real_40a00000;
extern float real_3dcccccd;
extern float real_3f800000;

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;
};

struct PathFollowerStateUpdateData;
class BSPathingSolution;

struct IMovementState {
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual float GetCurrentParameter() const;
    bool CanMoveVertical() const;
};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
};

struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    void* spRequest;
    BSPathingSolution* spPath;
    IMovementState* rMovementState;
    void* pRegisterInterface;
    NiPoint3A const* rCurrentPointOnPath;
    float fCurrentParameter;
    float fDistanceToGoal;
    float fTimeDelta;
};

struct ICheckEndReachedFunctor {
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const = 0;
};

struct CheckParameterReachedFunctor : ICheckEndReachedFunctor {
    float fParameter;
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const;
};

bool CheckParameterReachedFunctor::IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const
{
    bool bReached = !(fParameter > arUpdateData.fCurrentParameter);
    if (!bReached) {
        if (!(arUpdateData.rMovementState->GetCurrentParameter() >= real_40a00000)) {
            bool bClose = !((fParameter - real_3dcccccd) > arUpdateData.fCurrentParameter);
            if (bClose)
                return bClose;

            NiPoint3A parameterLocation;
            _mm_store_ps((float*)&parameterLocation, _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            arUpdateData.spPath->ComputeLocationFromParameter(fParameter, parameterLocation);

            if (!arUpdateData.rMovementState->CanMoveVertical()) {
                __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                       _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
                __m128 vX = _mm_mul_ss(vD, vD);
                vD = _mm_shuffle_ps(vD, vD, 0x55);
                vD = _mm_mul_ss(vD, vD);
                __m128 vSum = _mm_add_ss(vX, vD);
                float fDist = _mm_cvtss_f32(vSum);
                if (fDist >= real_3f800000) return false; return true;
            }

            __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                   _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            __m128 vSqr = _mm_mul_ps(vD, vD);
            __m128 vShuf = _mm_shuffle_ps(vSqr, vSqr, 0x99);
            vSqr = _mm_add_ss(vSqr, vShuf);
            vShuf = _mm_shuffle_ps(vShuf, vShuf, 0x55);
            vSqr = _mm_add_ss(vSqr, vShuf);
            float fDist3 = _mm_cvtss_f32(vSqr);
            if (fDist3 >= real_3f800000) return false; return true;
        }
    }
    return bReached;
}
}   // namespace ns_CheckParameterReachedFunctor_IsEndReached

// @f4 0x142503da0
namespace ns_CheckParameterReachedFunctor_SaveGame {
// An object that takes a float through its second virtual slot.
struct FloatSink
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct FloatHolder
{
	void* m_unk00;  // 00
	float m_value;  // 08

	void CheckParameterReachedFunctor_SaveGame(FloatSink* a_sink) const;
};

// Hands the float to the sink.
void FloatHolder::CheckParameterReachedFunctor_SaveGame(FloatSink* a_sink) const
{
	a_sink->SetValue(m_value);
}
}   // namespace ns_CheckParameterReachedFunctor_SaveGame

// @f4 0x142503dc0
namespace ns_CheckParameterReachedFunctor_LoadGame {
struct CheckParameterReachedFunctor;

struct Visitor {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckParameterReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void CheckParameterReachedFunctor_LoadGame(CheckParameterReachedFunctor* object, Visitor* visitor)
{
    visitor->Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace ns_CheckParameterReachedFunctor_LoadGame

// @f4 0x142503de0
namespace ns_CheckGoalReachedFunctor_ctor {
struct Object
{
	void** pVtable;
	unsigned int uiValue;
};
extern void* CheckGoalReachedFunctor_vftable[];
void ICheckEndReachedFunctor_ctor(Object* apThis);

Object* CheckGoalReachedFunctor_ctor(Object* apThis)
{
	ICheckEndReachedFunctor_ctor(apThis);
	apThis->pVtable = CheckGoalReachedFunctor_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_CheckGoalReachedFunctor_ctor

// @f4 0x142503ff0
namespace ns_CheckGoalReachedFunctor_SaveGame {
// An object that takes a float through its second virtual slot.
struct FloatSink
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct FloatHolder
{
	void* m_unk00;  // 00
	float m_value;  // 08

	void CheckGoalReachedFunctor_SaveGame(FloatSink* a_sink) const;
};

// Hands the float to the sink.
void FloatHolder::CheckGoalReachedFunctor_SaveGame(FloatSink* a_sink) const
{
	a_sink->SetValue(m_value);
}
}   // namespace ns_CheckGoalReachedFunctor_SaveGame

// @f4 0x142506460
namespace ns_MovementAgentPathFollowerStandard_FindPointOnPath_float_NiPoint3A {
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

struct Point3
{
    float x, y, z;
};

struct PathCurve
{
    char unk00[0xA0];
    uint32_t pointCount;        // 0xa0
};

extern const float real_3f800000;
extern const float real_bf800000;

bool BSPathingSolution_FindPointOnPath(PathCurve* curve, float t, float length, bool flags, float* distance, Point3* point, float scale) throw();

class MovementAgentPathFollowerStandard
{
public:
    virtual void v0();
    bool MovementAgentPathFollowerStandard_FindPointOnPath(float length, Point3* outPoint);

    char pad08[0x168 - 0x8];
    float currentT;                         // 0x168
    char pad16c[0x178 - 0x16c];
    BSReadWriteLock lock;         // 0x178
    uint32_t state;                         // 0x180
    char pad184[0x190 - 0x184];
    PathCurve* volatile curve;             // 0x190
};

bool MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_FindPointOnPath(float length, Point3* outPoint)
{
    BSAutoWriteLock guard(&lock);
    bool result = false;
    uint32_t s = state;
    if (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8
        || s == 13 || s == 15 || s == 16 || s == 17)
    {
        PathCurve* c = curve;
        if (c && c->pointCount != 0)
        {
            float distance = real_bf800000;
            result = BSPathingSolution_FindPointOnPath(curve, currentT, length, true, &distance, outPoint, real_3f800000);
        }
    }
    return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_FindPointOnPath_float_NiPoint3A

// @f4 0x142506780
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToCurrentGoal {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
float MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal(const void*, float);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct PathingData {
    uint8_t m00[0xa0];
    uint32_t sizeA0;
};

struct MovementAgentPathFollowerStandard {
    uint8_t m00[0x190];
    float dist190;
    uint8_t m194[12];
    BSReadWriteLock lock1a0;
    uint32_t state1a8;
    uint8_t m1ac[12];
    PathingData* path1b8;
};

struct PathFollowerSub {
    uint8_t m00[0x168];
    float dist168;
    uint8_t m16c[12];
    BSReadWriteLock lock178;
    uint32_t state180;
    uint8_t m184[12];
    PathingData* path190;
    const MovementAgentPathFollowerStandard* Base() const {
        return (const MovementAgentPathFollowerStandard*)((const char*)this - 0x28);
    }
};

// src: PC_PDB_2019 0x142506780
bool fn_142506780(const PathFollowerSub* self, float* afDist) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lock178);
    const MovementAgentPathFollowerStandard* base = self->Base();
    uint32_t s = base->state1a8;
    bool res;
    if ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17)
        && base->path1b8 && base->path1b8->sizeA0 && self->path190) {
        res = true;
        *afDist = MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal(base, self->dist168);
    } else {
        res = false;
    }
    return res;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToCurrentGoal

// @f4 0x142506830
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: reasoned layout from this function: the path's settings (a 2-bit mode at +0x83)
struct StandardPathSettings {
    uint8_t unk00[0x83];
    uint8_t mode;  // 83 (low two bits)
};

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardPathNodes {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardTimeView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;              // 178
    void* unk180;
    StandardPathSettings* settings;    // 188
    StandardPathNodes* path;           // 190
    uint8_t unk198[0x1b8 - 0x198];
    float time;                        // 1B8
};

// src: RTTI (slot 18 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Under the follower's read lock runs MovementAgentPathFollowerStandard_GetDistanceToParameterImpl at the follower's time, or at the last node for a path in
// mode 1.
bool MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint(PathFollowerStandardTimeView* part, void* result)
{
    BSAutoReadLock locker(&part->lock);
    float time = part->time;
    if (part->settings && (part->settings->mode & 3) == 1) {
        time = static_cast<float>(part->path->nodeCount - 1);
    }
    return MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28), time, result);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint

// @f4 0x1425068d0
namespace ns_MovementAgentPathFollowerStandard_GetStoppingPoint {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : pLock(lock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class NiPoint3A
{
public:
    float x, y, z, w;
};

class BSPathingRequest
{
public:
    char pad00[0x83];
    uint8_t ucFlags;                // 0x83
};

class BSPathingSolution
{
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const throw();

    char pad00[0xa0];
    uint32_t uiNumNodes;            // 0xa0
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    char pad08[0x10];
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const;

private:
    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const throw();

public:
    char pad030[0x1a0 - 0x30];
    mutable BSReadWriteLock Lock;                       // 0x1a0
    uint32_t eState;                                    // 0x1a8
    BSTSmartPointer<BSPathingRequest> spRequest;        // 0x1b0
    BSTSmartPointer<BSPathingSolution> spPath;          // 0x1b8
    char pad1c0[0x1e0 - 0x1c0];
    float fPointOnRadiusParameter;                      // 0x1e0
};

// src: PC_PDB_2019 0x1425068d0
bool MovementAgentPathFollowerStandard::GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const
{
    BSAutoReadLock lock(&Lock);
    float fParameter = fPointOnRadiusParameter;
    if (spRequest && (spRequest->ucFlags & 3) == 1)
        fParameter = (float)(spPath->uiNumNodes - 1);
    if (spPath
        && GetDistanceToParameterImpl(fParameter, arfRetDistance)
        && spPath->ComputeLocationFromParameter(fParameter, arRetStoppingPoint))
        return true;
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetStoppingPoint

// @f4 0x1425069b0
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToParameter {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardBaseView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;  // 178 (MovementAgentPathFollowerStandard + 1A0)
};

// src: RTTI (slot 17 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Runs MovementAgentPathFollowerStandard_GetDistanceToParameterImpl on the full follower under the follower's read lock.
bool MovementAgentPathFollowerStandard_GetDistanceToParameter(PathFollowerStandardBaseView* base, float time, void* result)
{
    BSAutoReadLock locker(&base->lock);
    return MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(base) - 0x28), time, result);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToParameter

// @f4 0x142506a20
namespace ns_MovementAgentPathFollowerStandard_GetNextAction {
class MovementMessage;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint64_t unk00[6];
    BSPathingLocation& operator=(const BSPathingLocation& rhs);
};

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

class BSPathingSolution
{
public:
    uint64_t unk00[18];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodesA;

    const BSPathingNode* GetNode(uint32_t index) const
    {
        return index < NodesA.size ? &NodesA[index] : 0;
    }
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    uint64_t unk10;
};

class IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_STATE
    {
        kState0 = 0
    };

    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const;

    uint64_t unk30[47];
    PATH_FOLLOWER_STATE eState;
    uint32_t unk1AC;
    void* spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    uint64_t unk1C0[5];
    uint32_t unk1E8;
    uint32_t uiNextNodeWithAction;

    bool IsInPathState() const
    {
        uint32_t s = static_cast<uint32_t>(eState);
        return s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17;
    }
    bool HasPath() const
    {
        return IsInPathState() && spPath.pPtr && spPath.pPtr->NodesA.size != 0;
    }
};

// src: PC_PDB_2019 0x142506a20
bool MovementAgentPathFollowerStandard::GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const
{
    if (HasPath() && uiNextNodeWithAction < spPath.pPtr->NodesA.size)
    {
        const BSPathingNode& node = spPath.pPtr->NodesA[uiNextNodeWithAction];
        bool bFound = node.GetActionAtNode(aspOutAction);
        if (bFound)
        {
            arfOutParameter = static_cast<float>(uiNextNodeWithAction);
            arOutLocation = node.Location;
        }
        return bFound;
    }
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetNextAction

// @f4 0x142506c60
namespace ns_MovementAgentPathFollowerStandard_GetCurrentPathDirection {
// The agent that owns the path follower; slot 3 writes its current position.
struct MovementAgent {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPosition(__m128* position);
};

struct MovementPath {
    char unknown00[0xa0];
    int32_t pointCount;  // A0
};

struct MovementParameters {
    char unknown00[0xc0];
    float speed;  // C0
};

// A 16-byte aligned point (x, y, z, w).
struct PathPoint {
    float x, y, z, w;
};

// The offset between two points, as a 16-byte vector.
struct PathOffset {
    __m128 v;
};

inline PathOffset operator-(const PathPoint& a, const __m128& b)
{
    PathOffset result = { _mm_sub_ps(_mm_load_ps(&a.x), b) };
    return result;
}

// States 1-4, 6-8, 13 and 15-17 follow a path.
inline bool IsFollowingState(uint32_t state)
{
    return state == 1 || state == 2 || state == 3 || state == 4 || state == 6 || state == 7 || state == 8 ||
           state == 13 || state == 15 || state == 16 || state == 17;
}

// Follow the path from `start` towards `target`.
bool PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(MovementPath* path, const PathOffset* offset, float speed, float radius, const PathPoint* target, void* result);

// The path-following interface of MovementAgentPathFollowerStandard (it sits 0x18 bytes into the object).
struct MovementAgentPathFollowerStandard {
    void* vftable;                   // 000
    char unknown008[0x150];
    PathPoint target;                // 158
    float radius;                    // 168
    char unknown16c[0x14];
    uint32_t state;                  // 180
    MovementParameters* parameters;  // 188
    MovementPath* path;              // 190

    bool GetCurrentPathDirection(void* result);
};

// src: RTTI - MovementAgentPathFollowerStandard, virtual function slot 26.
bool MovementAgentPathFollowerStandard::GetCurrentPathDirection(void* result)
{
    if (!IsFollowingState(state))
    {
        return false;
    }
    if (path == NULL || path->pointCount == 0)
    {
        return false;
    }
    MovementAgent* agent = *reinterpret_cast<MovementAgent**>(reinterpret_cast<char*>(this) - 0x18);
    __m128 position;
    agent->GetPosition(&position);
    float speed = parameters->speed;
    PathOffset offset = target - position;
    return PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(path, &offset, speed, radius, &target, result);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentPathDirection

// @f4 0x142506d10
namespace ns_MovementAgentPathFollowerStandard_GetNumNodesRemaining {
struct PathPoints
{
    uint8_t unk00[0xa0];
    uint32_t count;  // A0
};

struct PathFollower
{
    uint8_t unk00[0x168];
    float progress;  // 168
    uint8_t unk16C[0x190 - 0x16c];
    PathPoints* path;  // 190

    int32_t MovementAgentPathFollowerStandard_GetNumNodesRemaining() const;
};

// Returns how many points of the path are left after the current one, or -1 without a path.
int32_t PathFollower::MovementAgentPathFollowerStandard_GetNumNodesRemaining() const
{
    int32_t result = -1;
    if (path)
    {
        uint32_t current = static_cast<uint32_t>(progress);
        result = path->count - current - 1;
    }
    return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetNumNodesRemaining

// @f4 0x142506e80
namespace ns_MovementAgentPathFollowerStandard_IsPathFollowerTurningInPlace {
extern char IMovementQueryState_TypeString;

class BSPathingFaceTarget
{
public:
    bool HasFaceTarget() const;
};

struct FaceTargetHolder
{
    virtual ~FaceTargetHolder();
    virtual BSPathingFaceTarget* Get();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void v08();
    virtual void v10();
    virtual FaceTargetHolder* GetData(const void* key);
};

struct MovementController;
bool IMovementState_RequestedMoving(MovementController* p);

class MovementAgent
{
public:
    virtual ~MovementAgent();
    void* unk08;
    MovementController* pController;
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };

class IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT { kNone, kOne, kTwo, kThree, kFour };
    virtual ~IMovementQueryPathFollowing();
    virtual void v08() const;
    virtual void v10() const;
    virtual void v18() const;
    virtual bool IsFollowing() const = 0;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const = 0;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing
{
public:
    virtual bool IsFollowing() const;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const;
    char pad30[0x198 - 0x30];
    IMovementControllerRegisterInterface* pRegisterInterface;
    char pad1a0[8];
    int eState;
};

// src: PC_PDB_2019 0x142506e80
IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT MovementAgentPathFollowerStandard::IsPathFollowerTurningInPlace() const
{
    if (IsFollowing())
    {
        switch (eState)
        {
        case 3:
            return kOne;
        case 7:
            return kThree;
        case 16:
        case 17:
            return kTwo;
        }
    }
    else if (pRegisterInterface)
    {
        FaceTargetHolder* h = pRegisterInterface->GetData(&IMovementQueryState_TypeString);
        if (h && h->Get()->HasFaceTarget() && !IMovementState_RequestedMoving(pController))
            return kFour;
    }
    return kNone;
}
}   // namespace ns_MovementAgentPathFollowerStandard_IsPathFollowerTurningInPlace
