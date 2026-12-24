// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1410b5890
namespace ns_CombatUtilities_CheckStraightPathNavmeshFast {
extern const __m128 DirectX_g_XMInfinity;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    bool operator==(const NiPoint3& p) const { return x == p.x && y == p.y && z == p.z; }
};

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __forceinline __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A(__m128 a) { put(a); }
    __m128 get() const { return _mm_load_ps(&x); }
    void put(__m128 a) { _mm_store_ps(&x, a); }
    void Unitize()
    {
        __m128 direction = get();
        PackedFloat4 squares = _mm_mul_ps(direction, direction);
        PackedFloat4 yz = permute<0x99>(squares);
        PackedFloat4 sum = _mm_add_ss(squares, yz);
        sum = _mm_add_ss(sum, permute<0x55>(yz));
        __m128 length = _mm_sqrt_ps(permute<0>(sum));
        __m128 unit = _mm_div_ps(direction, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        unit = _mm_and_ps(unit, nonzero);
        put(_mm_and_ps(unit, finite));
    }
    NiPoint3A operator*(float f) const { return _mm_mul_ps(_mm_set1_ps(f), get()); }
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    NiPoint3A operator+(const NiPoint3& p) const { return NiPoint3A(x + p.x, y + p.y, z + p.z); }
};

inline float NiMax(float a, float b)
{
    if (a > b)
        return a;
    return b;
}
inline float NiMin(float a, float b)
{
    if (a < b)
        return a;
    return b;
}

class Actor;
class BSNavmeshInfo;

class TESObjectREFR {
public:
    void* vtbl;
    char formData[0x1a - 8];
    unsigned char formType;
    char refData[0xd0 - 0x1b];
    NiPoint3 location;
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR {
public:
    unsigned char GetTraversalFlags() const;
    bool FightsInWater() const;
    bool GoesOverWater() const;
    float GetFloatHeight() const;
    bool IsFlyer() const { return (*(bool (***)(const Actor*))this)[90](this); }
};
extern float Actor_GetForwardLength(Actor const* self);
extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR const* self);

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

class BSNavmesh {
public:
    char pad0[0x28];
    BSNavmeshTriangle* triangles;
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;
};
extern BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh const* self);

class BSNavmeshInfo {
public:
    char pad0[0x40];
    BSNavmesh* navmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 location;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Check() = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    float fMaxHeight;
    float fMinHeight;
    unsigned char flags;
    FindTriangleForLocationTraversableFilter(unsigned char aFlags, float a, float b);
    virtual bool Check();
};

class BSPathingLocation {
public:
    NiPoint3 Location;
    BSNavmeshInfo* pNavmeshInfo;
    char pad18[0x10];
    unsigned short sTriangle;
    char pad2a[6];

    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation(const NiPoint3&, const BSNavmeshInfo*, unsigned short);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshInfo();
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arRetLocation) const;
    float GetNavMeshHeightOffset();
    bool HasNavMeshData() const;
    bool IsWithinHeight(float afMaxHeight) { return GetNavMeshHeightOffset() < afMaxHeight; }
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_3;

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};
extern TES* tes_2;

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
};

struct FindMatchingEdgeFunctorUseHandles {
};

class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    bool c0;
    bool c1;
    bool d;
    bool e;
    bool f;
    CombatPathingSearchPolicyStandard() : a(0), b(0), c0(false), c1(false), d(true), e(false), f(false) {}
    void Setup(Actor* apActor);
};

namespace CombatNavmeshUtilities {
struct CheckStraightPathLineOfSightFilter {
    CombatPathingSearchPolicyStandard policy;
    CheckStraightPathLineOfSightFilter(TESObjectREFR* apRef) { policy.Setup(apRef->AsActor()); }
};
struct CheckNavmeshLineOfSightFilter : FindMatchingEdgeFunctorUseHandles {
};
}

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& s, const NiPoint3& g) : rStartLocation(s), rGoalLocation(g) {}
};
extern bool BSNavmeshRaycast_Cast_CombatUtilities_2(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);
extern bool BSNavmeshRaycast_Cast_CombatUtilities(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);

static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return BSNavmeshRaycast_Cast_CombatUtilities_2(&r, m, f, o);
}
static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return BSNavmeshRaycast_Cast_CombatUtilities(&r, m, f, o);
}

namespace CombatNavmeshUtilities {
template <class Filter>
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                    const Filter& arFilter, FindMatchingEdgeFunctorUseHandles& arMatcher)
{
    bool clear = false;
    if (arStart.ResolveNavMeshInfo() && arStart.HasNavMeshData()) {
        BSFastNavmeshEdgeLocation start;
        start.navmesh = arStart.pNavmeshInfo->navmesh;
        start.triangle = arStart.sTriangle;
        start.location = arStart.Location;
        BSNavmeshRaycast raycast(start, arEnd);
        start.edge = -1;
        BSFastNavmeshEdgeLocation hit;
        clear = Cast(raycast, arMatcher, arFilter, hit);
        if (hit.navmesh->triangles[hit.triangle].traversalFlags & 4) {
            hit.location.z = NiMax(hit.location.z, NiMin(arEnd.z, tes_2->GetWaterHeight(hit.location)));
        } else if (!clear) {
            hit.navmesh->ComputeTriangleZForLocation(hit.triangle, hit.location, hit.location.z);
        }
        arIntersection = BSPathingLocation(hit.location, BSNavmesh_QNavmeshInfo(hit.navmesh), hit.triangle);
    } else {
        arIntersection = arStart;
    }
    return clear;
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                           const CheckStraightPathLineOfSightFilter& arFilter)
{
    FindMatchingEdgeFunctorUseHandles matcher;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, arFilter, matcher);
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection)
{
    CheckNavmeshLineOfSightFilter filter;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, filter, filter);
}
}

extern float fCombatPathingStraightPathRadiusMin_uValue_str;
extern const float real_7f7fffff;

class CombatUtilities {
public:
    static bool CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation,
                                             float afMinDistance);
};

// src: PC_PDB_2019 0x1410b5890
bool CombatUtilities::CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& arStartLocation,
                                                   NiPoint3& arEndLocation, float afMinDistance)
{
    Actor* pActor = apRef->AsActor();
    BSPathingLocation startPathingLocation((pActor && pActor->location == arStartLocation)
                                               ? BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(pActor)
                                               : BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(arStartLocation, apRef));
    NiPoint3A moveVector(arEndLocation - arStartLocation);
    moveVector.z = 0.0f;
    moveVector.Unitize();
    float fRadius = NiMax(pActor ? Actor_GetForwardLength(pActor) : TESObjectREFR_GetModelBoundSize(apRef), fCombatPathingStraightPathRadiusMin_uValue_str);
    bool bResult = false;
    NiPoint3A extendedEndLocation = moveVector * fRadius + arEndLocation;
    FindTriangleForLocationTraversableFilter filter(pActor ? pActor->GetTraversalFlags() : 3,
                                                    (pActor && pActor->IsFlyer()) ? real_7f7fffff : 180.0f, 64.0f);
    BSFastNavmeshTriLocation startTriangleLocation;
    if (startPathingLocation.ResolveNavMeshInfo(filter) && startPathingLocation.GetFastNavMeshTriLocation(startTriangleLocation) &&
        startPathingLocation.IsWithinHeight(filter.fMaxHeight)) {
        if (!(startTriangleLocation.navmesh->triangles[startTriangleLocation.triangle].traversalFlags & 4) ||
            (pActor && (pActor->FightsInWater() || pActor->GoesOverWater()))) {
            float fMinDistanceSq = afMinDistance < 0.0f ? real_7f7fffff : (fRadius + afMinDistance) * (fRadius + afMinDistance);
            BSPathingLocation intersection;
            CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter losFilter(apRef);
            float fDistanceSq = real_7f7fffff;
            if (!CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation, extendedEndLocation, intersection, losFilter)) {
                float dx = startPathingLocation.Location.x - intersection.Location.x;
                float dy = startPathingLocation.Location.y - intersection.Location.y;
                fDistanceSq = dx * dx + dy * dy;
            }
            if (fDistanceSq >= fMinDistanceSq) {
                if (fDistanceSq < real_7f7fffff)
                    arEndLocation = moveVector * (sqrtf(fDistanceSq) - fRadius) + arStartLocation;
                BSPathingLocation intersection2;
                bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(intersection, arEndLocation, intersection2);
                if (!bResult)
                    bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation, arEndLocation, intersection2);
                arEndLocation = intersection2.Location;
                arEndLocation.z += pActor ? pActor->GetFloatHeight() : 0.0f;
            }
        }
    } else {
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatUtilities_CheckStraightPathNavmeshFast

// @f4 0x1410b9320
namespace ns_CalculateAnticipatedPathLocationAndDirection {
// src: PDB 1.10.155 (the function's name, parameter and local names; class, member, method and parameter names,
//      layouts; NiPoint3::ZERO and DEG_1)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-, operator+=, operator*=,
// GetZAngleFromVector, GetUnclampedZAngleFromVector)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    NiPoint3& operator*=(float fScalar)
    {
        x *= fScalar;
        y *= fScalar;
        z *= fScalar;
        return *this;
    }

    float GetZAngleFromVector() const;
    float GetUnclampedZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (DecRefCount): the low ten bits of the count word are the references, which the game's own copy
// of DecRefCount (0x14000aa20) tests
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion)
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

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

class BSPathingRequest;
class BSPathingSolution;

// src: PDB 1.10.155 (base, virtual slots 0-12, QClassType)
class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool QLastGoalReached() const = 0;
    virtual bool QLastPathInterrupted() const = 0;
    virtual float QCurrentPathParameter() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3&) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float, NiPoint3&, NiPoint3&) const;

    // IMovementQueryPathFollowing::TypeString (src: PDB 1.10.155), the name the interface is registered under, which
    // the shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString IMovementQueryPathFollowing_TypeString;

inline const BSFixedString& IMovementQueryPathFollowing::QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}

// src: PDB 1.10.155 (virtual slots 0-4)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
};

// src: PDB 1.10.155 (GetMount, QMovementControllerNPC, GetLookAtTarget, GetActorRotation)
class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>&) const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    bool GetLookAtTarget(NiPoint3& arPoint) const;
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
};

// src: PDB 1.10.155 (names and parameter names)
namespace ActorUtils
{
    void ApplyActorRotation(const NiPoint3& arActorRotation, NiPoint3& arVector);
    void ApplyActorRotationInverse(const NiPoint3& arActorRotation, NiPoint3& arVector);
}

// src: PDB 1.10.155 (name and parameter names)
float GetAngleDelta(float afStartAngle, float afTargetAngle);

// src: PDB 1.10.155 (NiAbs and its parameter), as the game's copy of it (0x1400dab70) is
inline float NiAbs(float fValue)
{
    return fabs(fValue);
}

// src: f4decomp symbol map
extern SettingT<INISettingCollection> fBackPedalAngle;

// NiPoint3::ZERO and DEG_1 (src: PDB 1.10.155), read through their placeholders since the shared map does not name
// them here.
extern const NiPoint3 NiPoint3_ZERO_2;
extern const float DEG_1_CombatUtilities;

// src: PC_PDB_2019 0x1410b91a0 (function name, parameter name); src: PDB 1.10.155 (local name)
// The actor that moves for this one: its mount while it rides, else itself.
static Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? spmount : apActor;
}

// CalculateAnticipatedPathLocationAndDirection (src: PDB 1.10.155; file-static in the original, which the shared map
// does not name). Where the actor is expected to be after afTime along the path it follows, and the direction it
// moves in: asks the path-following interface of the moving actor (its mount while it rides). When the actor looks
// at a target more than the back-pedal angle away from that direction, the direction is reversed. A rider's location
// is the mount's, moved by the rider's offset from the mount, and the direction is turned from the mount's rotation
// to the rider's.
bool CalculateAnticipatedPathLocationAndDirection_CombatUtilities(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3& arDirection)
{
    bool bResult = false;
    Actor* pActor = GetControllingActor(apActor);
    if (pActor && pActor->QMovementControllerNPC().GetPtr())
    {
        IMovementQueryPathFollowing* pPathFollowing =
            pActor->QMovementControllerNPC()->GetInterface<IMovementQueryPathFollowing>();
        if (pPathFollowing && pPathFollowing->CalculateAnticipatedLocationAndDirection(afTime, arLocation, arDirection))
        {
            NiPoint3 lookAtTarget = NiPoint3_ZERO_2;
            if (pActor->GetLookAtTarget(lookAtTarget) && (arDirection.x != 0.0f || arDirection.y != 0.0f))
            {
                NiPoint3 vec = lookAtTarget - arLocation;
                float fdirectionAngle = arDirection.GetZAngleFromVector();
                float flookAngle = fdirectionAngle;
                if (vec.x != 0.0f || vec.y != 0.0f)
                    flookAngle = vec.GetUnclampedZAngleFromVector();
                arDirection *= NiAbs(GetAngleDelta(flookAngle, fdirectionAngle)) > fBackPedalAngle.uValue.f * DEG_1_CombatUtilities
                                   ? -1.0f
                                   : 1.0f;
            }

            if (apActor != pActor)
            {
                arLocation += apActor->data.Location - pActor->data.Location;
                NiPoint3 actorRotation;
                ActorUtils::ApplyActorRotationInverse(pActor->GetActorRotation(actorRotation), arDirection);
                ActorUtils::ApplyActorRotation(apActor->GetActorRotation(actorRotation), arDirection);
            }

            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CalculateAnticipatedPathLocationAndDirection

// @f4 0x1410b9b60
namespace ns_CalculateActorRange_lambda_303410dd_lambda_45b2f58a {
class TESForm;
class TESObjectWEAP;
class TESObjectREFR {};
class EquippedItem;
class AIProcess;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    AIProcess* GetCurrentProcess() const {
        struct ProcessField { AIProcess* pCurrentProcess; };
        return reinterpret_cast<const ProcessField*>(
            reinterpret_cast<const char*>(this) + 0x300)->pCurrentProcess;
    }
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance&);
    static bool IsActorUsingUnarmed(Actor*);
    static float CalculateItemAccurateRange(Actor&, TESObjectREFR*, const BGSObjectInstance&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

struct OffensiveItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::IsOffensiveItem(item);
    }
};

struct AccurateItemRange {
    Actor& actor;
    TESObjectREFR*& target;
    float operator()(const BGSObjectInstance& item) const {
        return CombatUtilities::CalculateItemAccurateRange(actor, target, item, 0);
    }
};

struct AccurateAttackRangeVisitor {
    const OffensiveItemFilter& item;
    const AccurateItemRange& range;
    float& result;
};

namespace BSContainer { enum ForEachResult { Continue, Stop }; }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor&) const;
};

typedef BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess*);
extern "C" const EquippedItems* AIProcess_GetEquippedItemArray(AIProcess*);

template<class ItemFunctor, class RangeFunctor>
float CalculateActorRange(Actor*, TESObjectREFR*, const ItemFunctor&, const RangeFunctor&);

// src: PC_PDB_2019 0x1410b9b60
template<>
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const OffensiveItemFilter& arItemFunctor,
                          const AccurateItemRange& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->GetCurrentProcess()) {
        AIProcess* process = apActor->GetCurrentProcess();
        {
            AccurateAttackRangeVisitor visitor = { arItemFunctor, arRangeFunctor, frange };
            BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
            if (const EquippedItems* items = AIProcess_GetEquippedItemArray(process))
                items->ForEach(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace ns_CalculateActorRange_lambda_303410dd_lambda_45b2f58a

// @f4 0x1410b9df0
namespace ns_CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a {
class AIProcess;
class TESObjectWEAP : public TESForm {
public:
    signed char WeaponType() const {
        return reinterpret_cast<const signed char*>(this)[0x2cf];
    }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class Actor : public TESObjectREFR {
public:
    AIProcess* CurrentProcess() const {
        return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300);
    }
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatRange {
public:
    float minimum;
    float maximum;
};

class CombatUtilities {
public:
    static bool IsActorUsingUnarmed(Actor*);
    static void CalculateItemRanges(Actor*, const BGSObjectInstance&, CombatRange&, TESForm*);
    static float GetAttackerTargetExtents(const TESObjectREFR*, const TESObjectREFR*);
};

struct MeleeItemFilter {
    bool operator()(const BGSObjectInstance& item) const {
        return item.object->cFormType == 43 &&
            static_cast<unsigned>(static_cast<TESObjectWEAP*>(item.object)->WeaponType() + 1) <= 7;
    }
};

struct MeleeRangeFunctor {
    Actor*& actor;

    float operator()(const BGSObjectInstance& item) const {
        Actor* currentActor = actor;
        CombatRange range;
        range.minimum = 0.0f;
        range.maximum = 0.0f;
        CombatUtilities::CalculateItemRanges(currentActor, item, range, 0);
        return range.maximum;
    }
};

struct EquippedRangeVisitor {
    const MeleeItemFilter& filter;
    const MeleeRangeFunctor& calculate;
    float& range;
};

class EquippedItem;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void ForEach(const EquippedRangeVisitor&);
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock();
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray();
};

// src: PC_PDB_2019 0x1410b9df0
float CalculateActorRange(Actor* apActor, TESObjectREFR* apTarget,
                          const MeleeItemFilter& arItemFunctor,
                          const MeleeRangeFunctor& arRangeFunctor) {
    float frange = 0.0f;
    if (apActor && apActor->CurrentProcess()) {
        AIProcess* process = apActor->CurrentProcess();
        {
            EquippedRangeVisitor visitor = {arItemFunctor, arRangeFunctor, frange};
            BSAutoLock<BSSpinLock> guard(process->AIProcess_GetEquippedItemArrayLock());
            if (auto items = process->AIProcess_GetEquippedItemArray())
                items->ForEach(visitor);
        }
        if (frange == 0.0f && arItemFunctor(apActor->GetUnarmedWeapon()) &&
            CombatUtilities::IsActorUsingUnarmed(apActor))
            frange = arRangeFunctor(apActor->GetUnarmedWeapon());
        if (frange > 0.0f)
            frange += CombatUtilities::GetAttackerTargetExtents(apActor, apTarget);
    }
    return frange;
}
}   // namespace ns_CalculateActorRange_lambda_5479c1d4_lambda_cb0c6d3a
